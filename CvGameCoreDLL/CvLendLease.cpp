// CvLendLease.cpp (added by Trait Workshop)
//
// LendLease of the traits: the player lends units to another civilization (the popup of CvPlayer::launchLendLeasePopup,
// then CvPlayer::lendLease and CvUnit::lendLease on every computer) and gets research, gold and attitude for them, and the
// AI that lends (CvPlayerAI::AI_doLendLease).

#include "CvGameCoreDLL.h"
#include "CvGlobals.h"
#include "CvArea.h"
#include "CvGameAI.h"
#include "CvMap.h"
#include "CvPlot.h"
#include "CvRandom.h"
#include "CvTeamAI.h"
#include "CvGameCoreUtils.h"
#include "CvPlayerAI.h"
#include "CvPlayer.h"
#include "CvArtFileMgr.h"
#include "CvDiploParameters.h"
#include "CvInitCore.h"
#include "CyArgsList.h"
#include "CvInfos.h"
#include "CvPopupInfo.h"
#include "FProfiler.h"
#include "CvGameTextMgr.h"
#include "CyCity.h"
#include "CyPlot.h"
#include "CyUnit.h"
#include "CyPlayer.h"
#include "CvEventReporter.h"
#include "CvDLLInterfaceIFaceBase.h"
#include "CvDLLEntityIFaceBase.h"
#include "CvDLLEngineIFaceBase.h"
#include "CvDLLFAStarIFaceBase.h"
#include "CvDLLPythonIFaceBase.h"
#include "CvUnit.h"
#include "CvCity.h"
#include "FAStarNode.h"

// LendLease of the traits (added by Trait Workshop): the action button Lend-Lease sends the selected units to the capital of a
// civilization at peace. See CvUnit::canLendLease, launchLendLeasePopup and lendLease
bool CvPlayer::isLendLease() const
{
	return hasTraitFlag(&CvTraitInfo::isLendLease);
}

int CvPlayer::getLendLeaseResearchPercent() const
{
	return sumTraitValues(&CvTraitInfo::getLendLeaseResearchPercent);
}

int CvPlayer::getLendLeaseGoldPercent() const
{
	return sumTraitValues(&CvTraitInfo::getLendLeaseGoldPercent);
}

int CvPlayer::getLendLeaseAttitudeChange() const
{
	return sumTraitValues(&CvTraitInfo::getLendLeaseAttitudeChange);
}

// Not written (0) or above 4: 4, the most of the trade attitude of BtS (CvPlayerAI::AI_getTradeAttitude)
int CvPlayer::getLendLeaseAttitudeLimit() const
{
	int iLimit = sumTraitValues(&CvTraitInfo::getLendLeaseAttitudeLimit);

	if (iLimit <= 0 || iLimit > 4)
	{
		iLimit = 4;
	}

	return iLimit;
}

// Lend-lease only to the civilizations with Open Borders, team mates and own vassals without it (CvUnit::getLendLeaseDenial)
bool CvPlayer::isLendLeaseOpenBordersOnly() const
{
	return hasTraitFlag(&CvTraitInfo::isLendLeaseOpenBordersOnly);
}

// Lend-lease only for the military units, the units with bMilitaryProduction (CvUnit::getLendLeaseDenial)
bool CvPlayer::isLendLeaseMilitaryOnly() const
{
	return hasTraitFlag(&CvTraitInfo::isLendLeaseMilitaryOnly);
}

// The civilizations that can receive lend-lease from this player: alive, met, not at war, with a capital. Team mates and
// vassals too, the barbarians not
bool CvPlayer::canLendLeaseTo(PlayerTypes eTarget) const
{
	if (eTarget < 0 || eTarget >= MAX_CIV_PLAYERS || eTarget == getID())
	{
		return false;
	}

	CvPlayer& kTarget = GET_PLAYER(eTarget);

	if (!kTarget.isAlive() || kTarget.getCapitalCity() == NULL)
	{
		return false;
	}

	if (!GET_TEAM(getTeam()).isHasMet(kTarget.getTeam()) || atWar(getTeam(), kTarget.getTeam()))
	{
		return false;
	}

	return true;
}

// The units of apUnits (the selection or a group) and their cargo that eTarget can receive now (CvUnit::getLendLeaseDenial),
// each transport before its cargo. iNumUnits: how many units and cargo there are. szDenial: the reason of the first unit that
// cannot go (empty if all can)
void CvPlayer::getLendLeaseUnits(const std::vector<CvUnit*>& apUnits, PlayerTypes eTarget, std::vector<CvUnit*>& apSent, int& iNumUnits, CvWString& szDenial) const
{
	std::vector<CvUnit*> apAll;
	std::vector<CvUnit*> apCargo;
	const char* szKey;
	uint i;
	uint j;

	for (i = 0; i < apUnits.size(); i++)
	{
		if (std::find(apAll.begin(), apAll.end(), apUnits[i]) == apAll.end())
		{
			apAll.push_back(apUnits[i]);
		}

		apCargo.clear();
		apUnits[i]->getCargoUnits(apCargo);
		for (j = 0; j < apCargo.size(); j++)
		{
			if (std::find(apAll.begin(), apAll.end(), apCargo[j]) == apAll.end())
			{
				apAll.push_back(apCargo[j]);
			}
		}
	}

	iNumUnits = (int)apAll.size();
	apSent.clear();
	szDenial.clear();

	for (i = 0; i < apAll.size(); i++)
	{
		szKey = apAll[i]->getLendLeaseDenial(eTarget);
		if (szKey == NULL)
		{
			apSent.push_back(apAll[i]);
		}
		else if (szDenial.empty())
		{
			szDenial = gDLL->getText(szKey);
		}
	}
}

// The production cost of the units for this player, summed before any of them leaves (the cost of a unit can depend on how
// many units of its class the player has). The percents are taken of the sum, not of each unit
static int getLendLeaseCost(const CvPlayer& kPlayer, const std::vector<CvUnit*>& apUnits)
{
	int iCost = 0;
	uint i;

	for (i = 0; i < apUnits.size(); i++)
	{
		iCost += kPlayer.getProductionNeeded(apUnits[i]->getUnitType());
	}

	return iCost;
}

// The popup of the action button Lend-Lease (CvGame::handleAction, on the computer of the active player only): a button for
// each civilization that can receive some of the selected units (leader, civilization, its wars, its attitude, research and
// gold), and greyed lines with the reason for the others. CvDLLButtonPopup sends the choice as MOD_NET_MESSAGE_LEND_LEASE
void CvPlayer::launchLendLeasePopup()
{
	std::vector<CvUnit*> apSelected;
	std::vector<CvUnit*> apSent;
	CLLNode<IDInfo>* pSelectedUnitNode;
	CvUnit* pLoopUnit;
	CvPopupInfo* pInfo;
	CvWString szBody;
	CvWString szName;
	CvWString szButton;
	CvWString szWars;
	CvWString szDenial;
	CvWString szTemp;
	int iFlags = 0;
	int iNumUnits;
	int iCost;
	int iI;
	int iJ;

	pSelectedUnitNode = gDLL->getInterfaceIFace()->headSelectionListNode();
	while (pSelectedUnitNode != NULL)
	{
		pLoopUnit = ::getUnit(pSelectedUnitNode->m_data);
		pSelectedUnitNode = gDLL->getInterfaceIFace()->nextSelectionListNode(pSelectedUnitNode);

		if (pLoopUnit != NULL && pLoopUnit->getOwnerINLINE() == getID())
		{
			apSelected.push_back(pLoopUnit);
		}
	}

	if (apSelected.empty())
	{
		return;
	}

	pInfo = new CvPopupInfo(BUTTONPOPUP_PYTHON);
	pInfo->setOnClickedPythonCallback("claudeLendLease");
	szBody = gDLL->getText("TXT_KEY_POPUP_LEND_LEASE");

	for (iI = 0; iI < MAX_CIV_PLAYERS; iI++)
	{
		if (!canLendLeaseTo((PlayerTypes)iI))
		{
			continue;
		}

		CvPlayerAI& kTarget = GET_PLAYER((PlayerTypes)iI);

		getLendLeaseUnits(apSelected, (PlayerTypes)iI, apSent, iNumUnits, szDenial);
		szName = gDLL->getText("TXT_KEY_LEND_LEASE_CIV", kTarget.getNameKey(), kTarget.getCivilizationShortDescriptionKey());

		if (apSent.empty())
		{
			szTemp.Format(SETCOLR L"%s: %s" ENDCOLR, TEXT_COLOR("COLOR_LIGHT_GREY"), szName.GetCString(), szDenial.GetCString());
			szBody += NEWLINE;
			szBody += szTemp;
			continue;
		}

		szButton = szName;

		// The civilizations at war with it that this player has met
		szWars.clear();
		for (iJ = 0; iJ < MAX_CIV_PLAYERS; iJ++)
		{
			CvPlayer& kEnemy = GET_PLAYER((PlayerTypes)iJ);
			if (kEnemy.isAlive() && atWar(kTarget.getTeam(), kEnemy.getTeam()) && GET_TEAM(getTeam()).isHasMet(kEnemy.getTeam()))
			{
				if (!szWars.empty())
				{
					szWars += L", ";
				}
				szWars += kEnemy.getCivilizationShortDescription();
			}
		}
		szButton += L" / ";
		if (szWars.empty())
		{
			szButton += gDLL->getText("TXT_KEY_LEND_LEASE_NO_WARS");
		}
		else
		{
			szButton += gDLL->getText("TXT_KEY_LEND_LEASE_WARS", szWars.GetCString());
		}

		if (!kTarget.isHuman())
		{
			szButton += L" / ";
			szButton += gDLL->getText("TXT_KEY_LEND_LEASE_ATTITUDE", GC.getAttitudeInfo(kTarget.AI_getAttitude(getID())).getDescription());
		}

		iCost = getLendLeaseCost(*this, apSent);
		szButton += L" / ";
		szButton += gDLL->getText("TXT_KEY_LEND_LEASE_REWARD", (iCost * getLendLeaseResearchPercent()) / 100, (iCost * getLendLeaseGoldPercent()) / 100);

		if ((int)apSent.size() < iNumUnits)
		{
			szButton += L" ";
			szButton += gDLL->getText("TXT_KEY_LEND_LEASE_PART", (int)apSent.size(), iNumUnits);
		}

		pInfo->addPythonButton(szButton, GC.getLeaderHeadInfo(kTarget.getLeaderType()).getButton());
		iFlags |= (1 << iI);
	}

	if (iFlags == 0)
	{
		szBody += NEWLINE;
		szBody += gDLL->getText("TXT_KEY_LEND_LEASE_NO_TARGET");
	}

	pInfo->addPythonButton(gDLL->getText("TXT_KEY_POPUP_CANCEL"), "");
	pInfo->setFlags(iFlags);
	pInfo->setText(szBody);
	gDLL->getInterfaceIFace()->addPopup(pInfo, getID(), true);
}

// The choice of the popup of Lend-Lease, sent to every computer as MOD_NET_MESSAGE_LEND_LEASE: the group of the unit iUnitID
// and its cargo go to the capital of eTarget (the units that it can receive). This player gets research and gold of the
// production cost, and the trade attitude of eTarget goes up once for the whole batch
void CvPlayer::lendLease(PlayerTypes eTarget, int iUnitID)
{
	CvUnit* pHeadUnit = getUnit(iUnitID);
	CvUnit* pLoopUnit;
	CvUnit* pNewUnit;
	CvUnit* pFirstNewUnit = NULL;
	CLLNode<IDInfo>* pUnitNode;
	std::vector<CvUnit*> apGroup;
	std::vector<CvUnit*> apSent;
	std::vector<int> aiCosts;
	CvWString szDenial;
	CvWString szBuffer;
	int iNumUnits;
	int iCost = 0;
	int iCount = 0;
	int iResearch;
	int iGold;
	uint i;

	if (pHeadUnit == NULL || !isLendLease() || !canLendLeaseTo(eTarget) || !pHeadUnit->canLendLease(true))
	{
		return;
	}

	pUnitNode = pHeadUnit->getGroup()->headUnitNode();
	while (pUnitNode != NULL)
	{
		pLoopUnit = ::getUnit(pUnitNode->m_data);
		pUnitNode = pHeadUnit->getGroup()->nextUnitNode(pUnitNode);

		if (pLoopUnit != NULL)
		{
			apGroup.push_back(pLoopUnit);
		}
	}

	getLendLeaseUnits(apGroup, eTarget, apSent, iNumUnits, szDenial);

	// The costs before any unit leaves
	for (i = 0; i < apSent.size(); i++)
	{
		aiCosts.push_back(getProductionNeeded(apSent[i]->getUnitType()));
	}

	for (i = 0; i < apSent.size(); i++)
	{
		// Checked again: the units sent before count for the limits of the unit classes of the receiver
		if (apSent[i]->getLendLeaseDenial(eTarget) != NULL)
		{
			continue;
		}

		pNewUnit = apSent[i]->lendLease(eTarget);
		if (pNewUnit != NULL)
		{
			iCost += aiCosts[i];
			iCount++;
			if (pFirstNewUnit == NULL)
			{
				pFirstNewUnit = pNewUnit;
			}
		}
	}

	if (iCount == 0)
	{
		return;
	}

	iResearch = (iCost * getLendLeaseResearchPercent()) / 100;
	if (iResearch > 0)
	{
		receiveResearch(iResearch);
	}

	iGold = (iCost * getLendLeaseGoldPercent()) / 100;
	if (iGold != 0)
	{
		changeGold(iGold);
	}

	changeLendLeaseAttitude(eTarget);

	CvCity* pCapital = GET_PLAYER(eTarget).getCapitalCity();

	szBuffer = gDLL->getText("TXT_KEY_LEND_LEASE_SENT", iCount, GET_PLAYER(eTarget).getNameKey(), iResearch, iGold);
	gDLL->getInterfaceIFace()->addMessage(getID(), true, GC.getEVENT_MESSAGE_TIME(), szBuffer, "AS2D_UNITGIFTED", MESSAGE_TYPE_INFO, pFirstNewUnit->getButton(), (ColorTypes)GC.getInfoTypeForString("COLOR_WHITE"));

	szBuffer = gDLL->getText("TXT_KEY_LEND_LEASE_RECEIVED", getNameKey(), iCount, pCapital->getNameKey());
	gDLL->getInterfaceIFace()->addMessage(eTarget, false, GC.getEVENT_MESSAGE_TIME(), szBuffer, "AS2D_UNITGIFTED", MESSAGE_TYPE_INFO, pFirstNewUnit->getButton(), (ColorTypes)GC.getInfoTypeForString("COLOR_WHITE"), pCapital->getX_INLINE(), pCapital->getY_INLINE(), true, true);
}

// iAttitudeChange of LendLease: raises the trade attitude of eTarget towards this player (CvPlayerAI::AI_getTradeAttitude,
// "(grant value + trade value) / ((turns since met + 1) * 5)", 0 to 4) by adding just enough peacetime grant value, up to
// iAttitudeLimit. It fades as in BtS: the divisor grows each turn. As AI_changePeacetimeGrantValue does, the enemies of
// eTarget like this player less
void CvPlayer::changeLendLeaseAttitude(PlayerTypes eTarget)
{
	CvPlayerAI& kTarget = GET_PLAYER(eTarget);
	int iCurrent = kTarget.AI_getTradeAttitude(getID());
	int iGoal = std::min(iCurrent + getLendLeaseAttitudeChange(), getLendLeaseAttitudeLimit());
	int iDivisor;
	int iValue;

	if (iGoal <= iCurrent)
	{
		return;
	}

	iDivisor = (GET_TEAM(kTarget.getTeam()).AI_getHasMetCounter(getTeam()) + 1) * 5;
	iValue = kTarget.AI_getPeacetimeGrantValue(getID()) + std::max(0, kTarget.AI_getPeacetimeTradeValue(getID()) - GET_PLAYER(getID()).AI_getPeacetimeTradeValue(eTarget));

	if (iGoal * iDivisor > iValue)
	{
		kTarget.AI_changePeacetimeGrantValue(getID(), iGoal * iDivisor - iValue);
	}
}

// The action button Lend-Lease (COMMAND_LEND_LEASE, LendLease of the traits, added by Trait Workshop): shown on the units of a
// player with bLendLease in its own cities. Usable when a civilization at peace can receive the unit now. Pressing it opens
// the popup of CvPlayer::launchLendLeasePopup (CvGame::handleAction), the units go in CvPlayer::lendLease
bool CvUnit::canLendLease(bool bTestVisible)
{
	CvPlot* pPlot = plot();
	int iI;

	if (!GET_PLAYER(getOwnerINLINE()).isLendLease())
	{
		return false;
	}

	if (!pPlot->isCity() || pPlot->getOwnerINLINE() != getOwnerINLINE())
	{
		return false;
	}

	if (bTestVisible)
	{
		return true;
	}

	for (iI = 0; iI < MAX_CIV_PLAYERS; iI++)
	{
		if (GET_PLAYER(getOwnerINLINE()).canLendLeaseTo((PlayerTypes)iI) && getLendLeaseDenial((PlayerTypes)iI) == NULL)
		{
			return true;
		}
	}

	return false;
}

// The text key of the reason why eTarget cannot receive this unit by lend-lease now, NULL if it can (added by Trait Workshop).
// The conditions of canGift that do not depend on the plot, the unit in a city of its owner, and a coastal capital for
// ships. The civilization itself is checked by CvPlayer::canLendLeaseTo; the conditions of bOpenBordersOnly and
// bMilitaryOnly are here, so that the popup lists the civilization with the reason
const char* CvUnit::getLendLeaseDenial(PlayerTypes eTarget)
{
	CvPlayerAI& kTarget = GET_PLAYER(eTarget);
	CvCity* pCapital = kTarget.getCapitalCity();
	CvPlot* pPlot = plot();
	int iCorp;

	if (pCapital == NULL)
	{
		return "TXT_KEY_LEND_LEASE_DENIAL_NO_CAPITAL";
	}

	// LendLease/bOpenBordersOnly: team mates and the vassals of the owner need no Open Borders
	if (GET_PLAYER(getOwnerINLINE()).isLendLeaseOpenBordersOnly() && kTarget.getTeam() != getTeam() &&
		!GET_TEAM(kTarget.getTeam()).isVassal(getTeam()) && !GET_TEAM(getTeam()).isOpenBorders(kTarget.getTeam()))
	{
		return "TXT_KEY_LEND_LEASE_DENIAL_OPEN_BORDERS";
	}

	if (isDelayedDeath() || !pPlot->isCity() || pPlot->getOwnerINLINE() != getOwnerINLINE())
	{
		return "TXT_KEY_LEND_LEASE_DENIAL_NOT_IN_CITY";
	}

	for (iCorp = 0; iCorp < GC.getNumCorporationInfos(); ++iCorp)
	{
		if (m_pUnitInfo->getCorporationSpreads(iCorp) > 0)
		{
			return "TXT_KEY_LEND_LEASE_DENIAL_EXECUTIVE";
		}
	}

	// LendLease/bMilitaryOnly: military as for the production modifiers (bMilitaryProduction)
	if (GET_PLAYER(getOwnerINLINE()).isLendLeaseMilitaryOnly() && !m_pUnitInfo->isMilitaryProduction())
	{
		return "TXT_KEY_LEND_LEASE_DENIAL_NOT_MILITARY";
	}

	if (getDomainType() == DOMAIN_SEA && !pCapital->isCoastal(GC.getMIN_WATER_SIZE_FOR_OCEAN()))
	{
		return "TXT_KEY_LEND_LEASE_DENIAL_NOT_COASTAL";
	}

	if (GET_TEAM(kTarget.getTeam()).isUnitClassMaxedOut(getUnitClassType(), GET_TEAM(kTarget.getTeam()).getUnitClassMaking(getUnitClassType())) ||
		kTarget.isUnitClassMaxedOut(getUnitClassType(), kTarget.getUnitClassMaking(getUnitClassType())))
	{
		return "TXT_KEY_LEND_LEASE_DENIAL_MAXED_OUT";
	}

	if (!kTarget.AI_acceptUnit(this))
	{
		return "TXT_KEY_LEND_LEASE_DENIAL_FINANCIAL_TROUBLE";
	}

	return NULL;
}

// Sends this unit to the capital of eTarget by lend-lease (added by Trait Workshop). Unlike gift: the new unit gets the default
// unit AI of its type, it is not loaded (this unit and its cargo are unloaded first; CvPlayer::lendLease sends the cargo on
// its own), and no peacetime grant value is added here (CvPlayer::changeLendLeaseAttitude). Returns the new unit
CvUnit* CvUnit::lendLease(PlayerTypes eTarget)
{
	CvCity* pCapital = GET_PLAYER(eTarget).getCapitalCity();
	CvPlot* pOldPlot = plot();
	PlayerTypes eOwner = getOwnerINLINE();
	CvUnit* pNewUnit;
	std::vector<CvUnit*> aCargoUnits;
	uint i;

	if (pCapital == NULL)
	{
		return NULL;
	}

	setTransportUnit(NULL);
	getCargoUnits(aCargoUnits);
	for (i = 0; i < aCargoUnits.size(); ++i)
	{
		aCargoUnits[i]->setTransportUnit(NULL);
	}

	s_bReplacingUnit = true;	// no PyOnCreated / PyOnDeath
	pNewUnit = GET_PLAYER(eTarget).initUnit(getUnitType(), pCapital->getX_INLINE(), pCapital->getY_INLINE(), ((UnitAITypes)(m_pUnitInfo->getDefaultUnitAIType())));
	if (pNewUnit != NULL)
	{
		pNewUnit->convert(this);
	}
	s_bReplacingUnit = false;

	if (pNewUnit != NULL)
	{
		CvEventReporter::getInstance().unitGifted(pNewUnit, eOwner, pOldPlot);
	}

	return pNewUnit;
}

// LendLease of the traits (added by Trait Workshop): while its team has no war and no war plan, the AI sends a military land unit
// its cities can spare to a friend (pleased or better) with Open Borders that is at war, one a turn. A city keeps its
// AI_neededDefenders most expensive defenders; of the others, the most expensive unit goes first
void CvPlayerAI::AI_doLendLease()
{
	std::vector< std::pair<int, int> > aDefenders;	// minus the production cost and the ID, so that sorting puts the best first
	CLLNode<IDInfo>* pUnitNode;
	CvCity* pLoopCity;
	CvUnit* pLoopUnit;
	CvUnit* pBestUnit = NULL;
	PlayerTypes eTarget = NO_PLAYER;
	int iBestAttitude = 0;
	int iBestCost = 0;
	int iAttitude;
	int iCost;
	int iLoop;
	int iI;

	if (!isLendLease() || GET_TEAM(getTeam()).getAnyWarPlanCount(true) > 0)
	{
		return;
	}

	for (iI = 0; iI < MAX_CIV_PLAYERS; iI++)
	{
		if (canLendLeaseTo((PlayerTypes)iI))
		{
			TeamTypes eTeam = GET_PLAYER((PlayerTypes)iI).getTeam();

			if (GET_TEAM(getTeam()).isOpenBorders(eTeam) && GET_TEAM(eTeam).getAtWarCount(true) > 0 && AI_getAttitude((PlayerTypes)iI) >= ATTITUDE_PLEASED)
			{
				iAttitude = AI_getAttitudeVal((PlayerTypes)iI);

				if (eTarget == NO_PLAYER || iAttitude > iBestAttitude)
				{
					iBestAttitude = iAttitude;
					eTarget = (PlayerTypes)iI;
				}
			}
		}
	}

	if (eTarget == NO_PLAYER)
	{
		return;
	}

	for (pLoopCity = firstCity(&iLoop); pLoopCity != NULL; pLoopCity = nextCity(&iLoop))
	{
		aDefenders.clear();

		pUnitNode = pLoopCity->plot()->headUnitNode();
		while (pUnitNode != NULL)
		{
			pLoopUnit = ::getUnit(pUnitNode->m_data);
			pUnitNode = pLoopCity->plot()->nextUnitNode(pUnitNode);

			if (pLoopUnit->getOwnerINLINE() == getID() && pLoopUnit->getDomainType() == DOMAIN_LAND && pLoopUnit->canDefend() &&
				pLoopUnit->getUnitInfo().isMilitaryProduction())
			{
				aDefenders.push_back(std::make_pair(-getProductionNeeded(pLoopUnit->getUnitType()), pLoopUnit->getID()));
			}
		}

		std::sort(aDefenders.begin(), aDefenders.end());

		for (iI = std::max(0, pLoopCity->AI_neededDefenders()); iI < (int)aDefenders.size(); iI++)
		{
			pLoopUnit = getUnit(aDefenders[iI].second);
			iCost = -aDefenders[iI].first;

			// Not a unit led by a great general, the escort of a settler or a limited unit
			if (pLoopUnit->getLeaderUnitType() != NO_UNIT || pLoopUnit->getGroup()->getHeadUnit()->AI_getUnitAIType() == UNITAI_SETTLE ||
				isLimitedUnitClass((UnitClassTypes)pLoopUnit->getUnitClassType()))
			{
				continue;
			}

			if (iCost > iBestCost && pLoopUnit->getLendLeaseDenial(eTarget) == NULL)
			{
				iBestCost = iCost;
				pBestUnit = pLoopUnit;
			}
		}
	}

	if (pBestUnit != NULL)
	{
		pBestUnit->joinGroup(NULL);	// lendLease sends the whole group
		lendLease(eTarget, pBestUnit->getID());
	}
}
