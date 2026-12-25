// CvBuyCity.cpp (added by Trait Workshop)
//
// BuyCity of the espionage missions. The mission that buys a city (iBuyCityCostFactor) is in the DLL of BtS, but no mission of BtS
// uses it: in a war the garrison stayed in the bought city, the price did not depend on the city, and the AI did not know it.
// Here: where the mission is possible (bNoCapital, bArmy), its price (iCostPerPopulation, iCostPerDefender), the unit that
// marches in while the garrison leaves, the help texts, and the AI: its spies wait in the cities that its army is close to
// (CvUnitAI::AI_buyCitySpy) and its espionage points are kept for them (CvPlayerAI::AI_isSavingForBuyCity).

#include "CvGameCoreDLL.h"
#include "CvGlobals.h"
#include "CvGameAI.h"
#include "CvMap.h"
#include "CvPlot.h"
#include "CvCity.h"
#include "CvSelectionGroup.h"
#include "CvTeamAI.h"
#include "CvPlayerAI.h"
#include "CvUnitAI.h"
#include "CvGameCoreUtils.h"
#include "CvGameTextMgr.h"
#include "CvArtFileMgr.h"
#include "CvInfos.h"
#include "CvDLLInterfaceIFaceBase.h"


// --- CvPlayer

// The mission buys a city, and it is open to the player (its cost, PrereqOrTraits, DisableTraits and tech)
bool CvPlayer::isBuyCityMissionOpen(EspionageMissionTypes eMission) const
{
	const CvEspionageMissionInfo& kMission = GC.getEspionageMissionInfo(eMission);

	if (kMission.getBuyCityCostFactor() <= 0 || kMission.getCost() == -1 || !isEspionageMissionAllowed(eMission))
	{
		return false;
	}

	return (kMission.getTechPrereq() == NO_TECH || GET_TEAM(getTeam()).isHasTech((TechTypes)kMission.getTechPrereq()));
}

bool CvPlayer::hasBuyCityMission() const
{
	int iI;

	for (iI = 0; iI < GC.getNumEspionageMissionInfos(); iI++)
	{
		if (isBuyCityMissionOpen((EspionageMissionTypes)iI))
		{
			return true;
		}
	}

	return false;
}

// The unit can march into a city that was bought
static bool canMarchIntoCity(const CvUnit* pUnit)
{
	return (pUnit->getDomainType() == DOMAIN_LAND && pUnit->canFight() && !pUnit->isNoCapture() && !pUnit->isHiddenNationality() && !pUnit->isCargo() && !pUnit->isDelayedDeath());
}

// BuyCity/bArmy: the strongest unit of the player next to the city, which marches in. NULL when there is none
CvUnit* CvPlayer::getBuyCityUnit(const CvCity* pCity) const
{
	CvUnit* pBestUnit = NULL;
	int iBestStrength = 0;
	int iI;

	for (iI = 0; iI < NUM_DIRECTION_TYPES; iI++)
	{
		CvPlot* pLoopPlot = plotDirection(pCity->getX_INLINE(), pCity->getY_INLINE(), (DirectionTypes)iI);
		CLLNode<IDInfo>* pUnitNode = ((pLoopPlot != NULL) ? pLoopPlot->headUnitNode() : NULL);

		while (pUnitNode != NULL)
		{
			CvUnit* pLoopUnit = ::getUnit(pUnitNode->m_data);
			pUnitNode = pLoopPlot->nextUnitNode(pUnitNode);

			if (pLoopUnit != NULL && pLoopUnit->getOwnerINLINE() == getID() && canMarchIntoCity(pLoopUnit))
			{
				int iStrength = pLoopUnit->currCombatStr(NULL, NULL);
				if (iStrength > iBestStrength)
				{
					iBestStrength = iStrength;
					pBestUnit = pLoopUnit;
				}
			}
		}
	}

	return pBestUnit;
}

// The city can be bought by the mission: bNoCapital and bArmy (its cost, tech and traits aside)
bool CvPlayer::canBuyCity(EspionageMissionTypes eMission, const CvCity* pCity) const
{
	const CvEspionageMissionInfo& kMission = GC.getEspionageMissionInfo(eMission);

	if (GC.getGameINLINE().isOption(GAMEOPTION_ONE_CITY_CHALLENGE) && isHuman())
	{
		return false;
	}

	if (kMission.isBuyCityNoCapital() && pCity->isCapital())
	{
		return false;
	}

	return (!kMission.isBuyCityArmy() || (atWar(getTeam(), pCity->getTeam()) && getBuyCityUnit(pCity) != NULL));
}

// The units that defend the city, for the price: all that are not of our team
int CvPlayer::countBuyCityDefenders(const CvCity* pCity) const
{
	CvPlot* pPlot = pCity->plot();
	CLLNode<IDInfo>* pUnitNode = pPlot->headUnitNode();
	int iCount = 0;

	while (pUnitNode != NULL)
	{
		CvUnit* pLoopUnit = ::getUnit(pUnitNode->m_data);
		pUnitNode = pPlot->nextUnitNode(pUnitNode);

		if (pLoopUnit != NULL && pLoopUnit->getTeam() != getTeam() && pLoopUnit->canDefend())
		{
			iCount++;
		}
	}

	return iCount;
}

// The part of the price that depends on the city, in percent (100: no change): iCostPerPopulation for each citizen after the first
// and iCostPerDefender for each unit that defends it. Also 100 for the other missions
int CvPlayer::getBuyCityCostModifier(EspionageMissionTypes eMission, const CvCity* pCity) const
{
	const CvEspionageMissionInfo& kMission = GC.getEspionageMissionInfo(eMission);
	int iModifier = 100;

	if (kMission.getBuyCityCostFactor() > 0)
	{
		iModifier *= std::max(0, 100 + kMission.getBuyCityCostPerPopulation() * (pCity->getPopulation() - 1));
		iModifier /= 100;
		iModifier *= std::max(0, 100 + kMission.getBuyCityCostPerDefender() * countBuyCityDefenders(pCity));
		iModifier /= 100;
	}

	return iModifier;
}

// The enemies of the team leave the plot for the nearest place where they can be. The spies stay
static void pushOutEnemies(CvPlot* pPlot, TeamTypes eTeam)
{
	std::vector<IDInfo> aUnits;
	CLLNode<IDInfo>* pUnitNode;
	int iI;

	for (pUnitNode = pPlot->headUnitNode(); pUnitNode != NULL; pUnitNode = pPlot->nextUnitNode(pUnitNode))
	{
		aUnits.push_back(pUnitNode->m_data);
	}

	for (iI = 0; iI < (int)aUnits.size(); iI++)
	{
		CvUnit* pLoopUnit = ::getUnit(aUnits[iI]);

		// The cargo of a ship goes with it
		if (pLoopUnit != NULL && pLoopUnit->atPlot(pPlot) && !pLoopUnit->isCargo() && pLoopUnit->isEnemy(eTeam) && !pLoopUnit->canCoexistWithEnemyUnit(eTeam))
		{
			pLoopUnit->jumpToNearestValidPlot();
		}
	}
}

// The part of doEspionageMission for the mission that buys a city. BtS only had acquireCity(pCity, false, true, true) here: the
// population and the buildings stay. With BuyCity/bArmy a unit next to the city marches in, and the enemies in it have to leave.
// szTargetMessage: what the owner is told
void CvPlayer::buyCity(EspionageMissionTypes eMission, CvCity* pCity, CvWString& szTargetMessage)
{
	CvPlot* pPlot = pCity->plot();
	PlayerTypes eOldOwner = pCity->getOwnerINLINE();
	TeamTypes eOldTeam = pCity->getTeam();
	bool bArmy = GC.getEspionageMissionInfo(eMission).isBuyCityArmy();
	CvUnit* pUnit = (bArmy ? getBuyCityUnit(pCity) : NULL);
	IDInfo kUnit;
	CvWString szName;
	CvWString szBuffer;
	CvCity* pNewCity;
	int iI;

	if (pUnit != NULL)
	{
		kUnit = pUnit->getIDInfo();
	}
	szName.Format(L"%s (%s)", pCity->getName().GetCString(), GET_PLAYER(eOldOwner).getName());

	acquireCity(pCity, false, true, true);	// deletes the old city

	pNewCity = pPlot->getPlotCity();
	if (pNewCity == NULL || pNewCity->getOwnerINLINE() != getID())
	{
		return;
	}

	// JustWar/bRecovery of the traits: the owner did not give the city away
	pNewCity->setCededBy(eOldOwner, false);
	GC.getGameINLINE().updateJustWars();

	if (bArmy)
	{
		pushOutEnemies(pPlot, getTeam());

		pUnit = ::getUnit(kUnit);
		if (pUnit != NULL)
		{
			pUnit->setXY(pPlot->getX_INLINE(), pPlot->getY_INLINE());
			pUnit->finishMoves();

			szBuffer = gDLL->getText("TXT_KEY_ESPIONAGE_CITY_GATES_OPENED", pNewCity->getNameKey(), pUnit->getNameKey());
			gDLL->getInterfaceIFace()->addMessage(getID(), true, GC.getEVENT_MESSAGE_TIME(), szBuffer, "AS2D_CITYCAPTURE", MESSAGE_TYPE_MAJOR_EVENT, ARTFILEMGR.getInterfaceArtInfo("WORLDBUILDER_CITY_EDIT")->getPath(), (ColorTypes)GC.getInfoTypeForString("COLOR_GREEN"), pPlot->getX_INLINE(), pPlot->getY_INLINE(), true, true);
		}

		szTargetMessage = gDLL->getText("TXT_KEY_ESPIONAGE_TARGET_CITY_GATES", pNewCity->getNameKey());
	}
	pPlot->verifyUnitValidPlot();	// also the units of others, who may not enter our territory

	if (atWar(getTeam(), eOldTeam))
	{
		GET_TEAM(getTeam()).AI_changeWarSuccess(eOldTeam, GC.getDefineINT("WAR_SUCCESS_CITY_CAPTURING"));	// for the peace talks, as a captured city
	}

	// The others are told as of a captured city (CvPlayer::acquireCity)
	szBuffer = gDLL->getText("TXT_KEY_MISC_CITY_BOUGHT_BY", szName.GetCString(), getCivilizationDescriptionKey());
	for (iI = 0; iI < MAX_PLAYERS; iI++)
	{
		if (GET_PLAYER((PlayerTypes)iI).isAlive() && iI != getID() && iI != eOldOwner && pNewCity->isRevealed(GET_PLAYER((PlayerTypes)iI).getTeam(), false))
		{
			gDLL->getInterfaceIFace()->addMessage((PlayerTypes)iI, false, GC.getEVENT_MESSAGE_TIME(), szBuffer, "AS2D_CITYCAPTURED", MESSAGE_TYPE_MAJOR_EVENT, ARTFILEMGR.getInterfaceArtInfo("WORLDBUILDER_CITY_EDIT")->getPath(), (ColorTypes)GC.getInfoTypeForString("COLOR_RED"), pPlot->getX_INLINE(), pPlot->getY_INLINE(), true, true);
		}
	}
	GC.getGameINLINE().addReplayMessage(REPLAY_MESSAGE_MAJOR_EVENT, getID(), szBuffer, pPlot->getX_INLINE(), pPlot->getY_INLINE(), (ColorTypes)GC.getInfoTypeForString("COLOR_WARNING_TEXT"));
}


// --- CvPlayerAI

// The average price of the cities of the team that the missions can buy, for a spy that waited in the city as long as it helps
// (BuyCity/bArmy aside). 0: there is none
int CvPlayerAI::AI_getBuyCityCost(TeamTypes eTeam) const
{
	int iWaitPercent = std::max(0, 100 - getRuleValue(TRAIT_RULE_MAX_FORTIFY_TURNS) * getRuleValue(TRAIT_RULE_ESPIONAGE_EACH_TURN_UNIT_COST_DECREASE));
	int iTotal = 0;
	int iCount = 0;
	int iLoop;
	int iI, iJ;

	for (iI = 0; iI < GC.getNumEspionageMissionInfos(); iI++)
	{
		const CvEspionageMissionInfo& kMission = GC.getEspionageMissionInfo((EspionageMissionTypes)iI);

		if (!isBuyCityMissionOpen((EspionageMissionTypes)iI))
		{
			continue;
		}

		// The base price of CvPlayer::getEspionageMissionBaseCost
		int iBaseCost = kMission.getCost() + (kMission.getBuyCityCostFactor() * GC.getGameSpeedInfo(GC.getGameINLINE().getGameSpeedType()).getGrowthPercent()) / 10000;

		for (iJ = 0; iJ < MAX_CIV_PLAYERS; iJ++)
		{
			const CvPlayer& kLoopPlayer = GET_PLAYER((PlayerTypes)iJ);

			if (kLoopPlayer.isAlive() && kLoopPlayer.getTeam() == eTeam)
			{
				for (CvCity* pLoopCity = kLoopPlayer.firstCity(&iLoop); pLoopCity != NULL; pLoopCity = kLoopPlayer.nextCity(&iLoop))
				{
					if (!kMission.isBuyCityNoCapital() || !pLoopCity->isCapital())
					{
						iTotal += (((iBaseCost * getEspionageMissionCostModifier((EspionageMissionTypes)iI, (PlayerTypes)iJ, pLoopCity->plot())) / 100) * iWaitPercent) / 100;
						iCount++;
					}
				}
			}
		}
	}

	return ((iCount > 0) ? ((iTotal / iCount) * GET_TEAM(getTeam()).getNumMembers()) : 0);
}

// AI_bestPlotEspionage: in a war with the team, the points are kept for its cities, up to the price of two
bool CvPlayerAI::AI_isSavingForBuyCity(TeamTypes eTeam) const
{
	if (eTeam == NO_TEAM || !atWar(getTeam(), eTeam) || !hasBuyCityMission())
	{
		return false;
	}

	return (GET_TEAM(getTeam()).getEspionagePointsAgainstTeam(eTeam) < 2 * AI_getBuyCityCost(eTeam));
}

// AI_doCommerce: the espionage a turn against a team that we are at war with or going to attack, to buy one of its cities in 15
// turns
int CvPlayerAI::AI_getBuyCitySpending(TeamTypes eTeam) const
{
	if (GET_TEAM(getTeam()).AI_getWarPlan(eTeam) == NO_WARPLAN || !hasBuyCityMission())
	{
		return 0;
	}

	return std::max(0, (AI_getBuyCityCost(eTeam) - GET_TEAM(getTeam()).getEspionagePointsAgainstTeam(eTeam)) / 15);
}

// How much of our army is close to an enemy city that a mission can buy: the units that can march in, within 3 plots and not in a
// city, those next to it 3 times. Without BuyCity/bArmy, 1 more. 0: the city cannot be bought, or no army is close
int CvPlayerAI::AI_getBuyCityArmy(const CvCity* pCity) const
{
	bool bMission = false;
	bool bNeedArmy = true;
	int iCount;
	int iDX, iDY;
	int iI;

	if (!atWar(getTeam(), pCity->getTeam()))
	{
		return 0;
	}

	for (iI = 0; iI < GC.getNumEspionageMissionInfos(); iI++)
	{
		const CvEspionageMissionInfo& kMission = GC.getEspionageMissionInfo((EspionageMissionTypes)iI);

		if (isBuyCityMissionOpen((EspionageMissionTypes)iI) && !(kMission.isBuyCityNoCapital() && pCity->isCapital()))
		{
			bMission = true;
			bNeedArmy = (bNeedArmy && kMission.isBuyCityArmy());
		}
	}

	if (!bMission)
	{
		return 0;
	}

	iCount = (bNeedArmy ? 0 : 1);

	for (iDX = -3; iDX <= 3; iDX++)
	{
		for (iDY = -3; iDY <= 3; iDY++)
		{
			CvPlot* pLoopPlot = plotXY(pCity->getX_INLINE(), pCity->getY_INLINE(), iDX, iDY);
			CLLNode<IDInfo>* pUnitNode = ((pLoopPlot != NULL && !pLoopPlot->isCity()) ? pLoopPlot->headUnitNode() : NULL);

			while (pUnitNode != NULL)
			{
				CvUnit* pLoopUnit = ::getUnit(pUnitNode->m_data);
				pUnitNode = pLoopPlot->nextUnitNode(pUnitNode);

				if (pLoopUnit != NULL && pLoopUnit->getOwnerINLINE() == getID() && canMarchIntoCity(pLoopUnit))
				{
					iCount += ((std::max(abs(iDX), abs(iDY)) <= 1) ? 3 : 1);
				}
			}
		}
	}

	return iCount;
}

// The best mission that the spy can buy the city with now. NO_ESPIONAGEMISSION: none
EspionageMissionTypes CvPlayerAI::AI_bestBuyCityMission(CvCity* pCity, const CvUnit* pSpyUnit) const
{
	EspionageMissionTypes eBestMission = NO_ESPIONAGEMISSION;
	int iBestCost = MAX_INT;
	int iI;

	for (iI = 0; iI < GC.getNumEspionageMissionInfos(); iI++)
	{
		EspionageMissionTypes eMission = (EspionageMissionTypes)iI;

		if (isBuyCityMissionOpen(eMission) && canDoEspionageMission(eMission, pCity->getOwnerINLINE(), pCity->plot(), -1, pSpyUnit))
		{
			int iCost = getEspionageMissionCost(eMission, pCity->getOwnerINLINE(), pCity->plot(), -1, pSpyUnit);
			if (iCost < iBestCost)
			{
				iBestCost = iCost;
				eBestMission = eMission;
			}
		}
	}

	return eBestMission;
}


// --- CvUnitAI

// AI_spyMove: in a war, a spy waits in an enemy city that our army is close to and buys it as soon as it can. False: nothing to do
// for these missions
bool CvUnitAI::AI_buyCitySpy(int iMaxPath)
{
	CvPlayerAI& kOwner = GET_PLAYER(getOwnerINLINE());
	CvCity* pPlotCity = plot()->getPlotCity();
	CvPlot* pBestPlot = NULL;
	CvPlot* pBestMovePlot = NULL;
	int iBestValue = 0;
	int iPathTurns;
	int iLoop;
	int iI;

	if (!kOwner.hasBuyCityMission())
	{
		return false;
	}

	if (pPlotCity != NULL && kOwner.AI_getBuyCityArmy(pPlotCity) > 0)
	{
		if (canEspionage(plot()))
		{
			EspionageMissionTypes eMission = kOwner.AI_bestBuyCityMission(pPlotCity, this);
			if (eMission != NO_ESPIONAGEMISSION && (espionage(eMission, -1) || isDelayedDeath()))
			{
				return true;
			}
		}

		getGroup()->pushMission(MISSION_SKIP, -1, -1, 0, false, false, MISSIONAI_ATTACK_SPY, plot());
		return true;
	}

	for (iI = 0; iI < MAX_CIV_PLAYERS; iI++)
	{
		const CvPlayer& kLoopPlayer = GET_PLAYER((PlayerTypes)iI);

		if (!kLoopPlayer.isAlive() || !atWar(getTeam(), kLoopPlayer.getTeam()))
		{
			continue;
		}

		for (CvCity* pLoopCity = kLoopPlayer.firstCity(&iLoop); pLoopCity != NULL; pLoopCity = kLoopPlayer.nextCity(&iLoop))
		{
			CvPlot* pLoopPlot = pLoopCity->plot();

			if (pLoopCity->area() == area() && pLoopPlot->isRevealed(getTeam(), false) && AI_plotValid(pLoopPlot))
			{
				int iArmy = kOwner.AI_getBuyCityArmy(pLoopCity);

				if (iArmy > 0 && kOwner.AI_plotTargetMissionAIs(pLoopPlot, MISSIONAI_ATTACK_SPY, getGroup()) == 0)
				{
					if (generatePath(pLoopPlot, 0, true, &iPathTurns) && iPathTurns <= iMaxPath)
					{
						int iValue = (100 * std::min(iArmy, 12)) / (iPathTurns + 2);

						if (iValue > iBestValue)
						{
							iBestValue = iValue;
							pBestPlot = pLoopPlot;
							pBestMovePlot = getPathEndTurnPlot();
						}
					}
				}
			}
		}
	}

	if (pBestPlot == NULL || pBestMovePlot == NULL)
	{
		return false;
	}

	if (atPlot(pBestMovePlot))
	{
		getGroup()->pushMission(MISSION_SKIP, -1, -1, 0, false, false, MISSIONAI_ATTACK_SPY, pBestPlot);
	}
	else
	{
		getGroup()->pushMission(MISSION_MOVE_TO, pBestMovePlot->getX_INLINE(), pBestMovePlot->getY_INLINE(), 0, false, false, MISSIONAI_ATTACK_SPY, pBestPlot);
	}

	return true;
}


// --- CvGameTextMgr

// setEspionageCostHelp: who marches in and who leaves (BuyCity/bArmy)
void CvGameTextMgr::setEspionageCostHelpBuyCity(CvWStringBuffer& szBuffer, const CvEspionageMissionInfo& kMission, const CvPlayer& kPlayer, const CvPlot* pPlot)
{
	CvCity* pCity = ((pPlot != NULL) ? pPlot->getPlotCity() : NULL);

	if (kMission.getBuyCityCostFactor() > 0 && kMission.isBuyCityArmy() && pCity != NULL)
	{
		CvUnit* pUnit = kPlayer.getBuyCityUnit(pCity);

		if (pUnit != NULL)
		{
			szBuffer.append(gDLL->getText("TXT_KEY_ESPIONAGE_HELP_BUY_CITY_ARMY", pUnit->getNameKey()));
			szBuffer.append(NEWLINE);
		}
	}
}

// setEspionageCostHelp: the modifiers of CvPlayer::getBuyCityCostModifier. iModifier: the product of the modifiers so far
void CvGameTextMgr::setEspionageCostHelpBuyCityMods(CvWStringBuffer& szBuffer, const CvEspionageMissionInfo& kMission, const CvPlayer& kPlayer, const CvCity* pCity, int& iModifier)
{
	int iTempModifier;

	if (kMission.getBuyCityCostFactor() <= 0)
	{
		return;
	}

	iTempModifier = kMission.getBuyCityCostPerPopulation() * (pCity->getPopulation() - 1);
	if (iTempModifier != 0)
	{
		szBuffer.append(NEWLINE);
		szBuffer.append(gDLL->getText("TXT_KEY_ESPIONAGE_POPULATION_MOD", iTempModifier));
		iModifier *= std::max(0, 100 + iTempModifier);
		iModifier /= 100;
	}

	iTempModifier = kMission.getBuyCityCostPerDefender() * kPlayer.countBuyCityDefenders(pCity);
	if (iTempModifier != 0)
	{
		szBuffer.append(NEWLINE);
		szBuffer.append(gDLL->getText("TXT_KEY_ESPIONAGE_DEFENDERS_MOD", iTempModifier, kPlayer.countBuyCityDefenders(pCity)));
		iModifier *= std::max(0, 100 + iTempModifier);
		iModifier /= 100;
	}
}
