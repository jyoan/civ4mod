// CvUnitTags.cpp (added by Trait Workshop)
//
// The other functions of CvUnit added by Trait Workshop, moved out of CvUnit.cpp: the promotions given at the turn and in
// combat (their events are in CvUnitEvents.cpp), the flags and sums of the promotion tags (hasPromotionFlag, sumPromotionValues), the
// combat modifiers, the moves on rivers, into impassable plots and foreign forts, the builds of soldiers and of forced
// labor, the features the units spread and the shipwrecks.
//
// At the end: the larger parts of the mod in move, pillage, baseMoves, maxCombatStr, getExtraCombatPercent and
// setHasPromotion.

#include "CvGameCoreDLL.h"
#include "CvUnit.h"
#include "CvArea.h"
#include "CvPlot.h"
#include "CvCity.h"
#include "CvGlobals.h"
#include "CvGameCoreUtils.h"
#include "CvGameAI.h"
#include "CvMap.h"
#include "CvPlayerAI.h"
#include "CvRandom.h"
#include "CvTeamAI.h"
#include "CyUnit.h"
#include "CyArgsList.h"
#include "CyPlot.h"
#include "CvDLLEntityIFaceBase.h"
#include "CvDLLInterfaceIFaceBase.h"
#include "CvDLLEngineIFaceBase.h"
#include "CvEventReporter.h"
#include "CvDLLPythonIFaceBase.h"
#include "CvDLLFAStarIFaceBase.h"
#include "CvInfos.h"
#include "FProfiler.h"
#include "CvPopupInfo.h"
#include "CvArtFileMgr.h"
#include "CvGameTextMgr.h"

// Status promotions at the start of the owner's turn, after healing (added by Trait Workshop):
// iFreeXPPerTurn (up to iFreeXPCap), bRemovedWhenHealed and iExpireChance
void CvUnit::doTurnPromotions()
{
	int iOldExperience = getExperience();
	int iI;

	for (iI = 0; iI < GC.getNumPromotionInfos(); iI++)
	{
		if (isHasPromotion((PromotionTypes)iI))
		{
			CvPromotionInfo& kPromotion = GC.getPromotionInfo((PromotionTypes)iI);

			// iTurns: counted from the turn in which the unit was made
			if (kPromotion.getFreeXPPerTurn() > 0
				&& (kPromotion.getFreeXPTurns() <= 1 || (GC.getGameINLINE().getGameTurn() - getGameTurnCreated()) % getPresenceTurns(kPromotion.getFreeXPTurns()) == 0))
			{
				// Not from combat: no experience modifiers and no great general points
				changeExperience(kPromotion.getFreeXPPerTurn(), kPromotion.getFreeXPCap());
			}

			if (kPromotion.isRemovedWhenHealed() && (getDamage() == 0))
			{
				setHasPromotion((PromotionTypes)iI, false);
			}
			else if (kPromotion.getExpireChance() > 0)
			{
				if (GC.getGameINLINE().getSorenRandNum(100, "Promotion expire") < kPromotion.getExpireChance())
				{
					setHasPromotion((PromotionTypes)iI, false);
				}
			}
		}
	}

	// doTurn tested this before the experience was added
	if (getExperience() != iOldExperience)
	{
		testPromotionReady();
	}
}

// Promotion effects at the end of a normal combat (added by Trait Workshop). this is the attacker; both units still exist.
// The effects are judged from the promotions the units had in the combat: first the survivors lose their
// bRemovedByCombat promotions, then a surviving opponent gets the PromotionCombatApply promotions, and then
// the winner (the survivor whose opponent died) gets its PromotionVictory promotions, iGoldFromCombat,
// iCombatGoldStealPercent, iCombatHealPercent and iCombatCapturePercent (added up over its promotions), the
// enslavement (each promotion in turn) and iCombatPromotionStealChance (added up).
void CvUnit::doCombatPromotions(CvUnit* pDefender, CvUnit*& pUpgradeUnit, UnitTypes& eUpgradeType)
{
	int aiCostCommerce[NUM_COMMERCE_TYPES];
	int iExperiencePercent = 0;
	int iPromotionStealCount = 0;
	bool bStealAllPromotions = false;
	bool bUpgradeToLoser = false;
	CvWString szBuffer;
	CvUnit* apUnits[2];
	std::vector<PromotionTypes> aaePromotions[2];
	CvUnit* pWinner;
	CvUnit* pLoser;
	CvUnit* pCapturedUnit;
	int iWinner;
	int iGold = 0;
	int iGoldPerStrength = 0;
	int iCapturePercent = 0;
	int iHeal = 0;
	int iGoldStealPercent = 0;
	int iGoldStealMax = 0;
	int iGoldStolen;
	int iPromotionStealChance = 0;
	bool bCaptured = false;
	bool bUnitCombat;
	std::vector<PromotionTypes> aeStealablePromotions;
	PromotionTypes eStolenPromotion;
	UnitClassTypes eEnslavedUnitClass;
	UnitTypes eEnslavedUnit;
	int iJ;
	int iUnit;
	int iI;

	pUpgradeUnit = NULL;
	eUpgradeType = NO_UNIT;
	for (iI = 0; iI < NUM_COMMERCE_TYPES; iI++)
	{
		aiCostCommerce[iI] = 0;
	}

	apUnits[0] = this;
	apUnits[1] = pDefender;

	for (iUnit = 0; iUnit < 2; iUnit++)
	{
		for (iI = 0; iI < GC.getNumPromotionInfos(); iI++)
		{
			if (apUnits[iUnit]->isHasPromotion((PromotionTypes)iI))
			{
				aaePromotions[iUnit].push_back((PromotionTypes)iI);
			}
		}
	}

	for (iUnit = 0; iUnit < 2; iUnit++)
	{
		if (!apUnits[iUnit]->isDead())
		{
			for (iI = 0; iI < (int)aaePromotions[iUnit].size(); iI++)
			{
				if (GC.getPromotionInfo(aaePromotions[iUnit][iI]).isRemovedByCombat())
				{
					apUnits[iUnit]->setHasPromotion(aaePromotions[iUnit][iI], false);
				}
			}
		}
	}

	// iUnit gives its PromotionCombatApply promotions to the opponent (1 - iUnit), even when iUnit died
	for (iUnit = 0; iUnit < 2; iUnit++)
	{
		if (!apUnits[1 - iUnit]->isDead())
		{
			for (iI = 0; iI < (int)aaePromotions[iUnit].size(); iI++)
			{
				CvPromotionInfo& kPromotion = GC.getPromotionInfo(aaePromotions[iUnit][iI]);

				if (kPromotion.getPromotionCombatApply() != NO_PROMOTION)
				{
					if (GC.getGameINLINE().getSorenRandNum(100, "Promotion combat apply") < kPromotion.getPromotionCombatApplyChance())
					{
						apUnits[1 - iUnit]->setHasPromotion((PromotionTypes)kPromotion.getPromotionCombatApply(), true);
					}
				}
			}
		}
	}

	// A suicide attacker dies even when it wins; nobody wins when the attacker withdraws
	iWinner = -1;
	if (pDefender->isDead() && !isDead() && !isSuicide())
	{
		iWinner = 0;
	}
	else if (isDead() && !pDefender->isDead())
	{
		iWinner = 1;
	}

	if (iWinner != -1)
	{
		for (iI = 0; iI < (int)aaePromotions[iWinner].size(); iI++)
		{
			CvPromotionInfo& kPromotion = GC.getPromotionInfo(aaePromotions[iWinner][iI]);

			if (kPromotion.getPromotionVictory() != NO_PROMOTION)
			{
				if (GC.getGameINLINE().getSorenRandNum(100, "Promotion victory") < kPromotion.getPromotionVictoryChance())
				{
					apUnits[iWinner]->setHasPromotion((PromotionTypes)kPromotion.getPromotionVictory(), true);
				}
			}

			iGold += kPromotion.getGoldFromCombat();
			iGoldPerStrength += kPromotion.getCombatGoldPerStrength();
			iCapturePercent += apUnits[iWinner]->getCapturePercent(aaePromotions[iWinner][iI], apUnits[1 - iWinner]);
			iHeal += kPromotion.getCombatHealPercent();
			iGoldStealPercent += kPromotion.getCombatGoldStealPercent();
			iGoldStealMax += kPromotion.getCombatGoldStealMax();
			iPromotionStealChance += kPromotion.getCombatPromotionStealChance();
			for (iJ = 0; iJ < NUM_COMMERCE_TYPES; iJ++)
			{
				aiCostCommerce[iJ] += kPromotion.getCombatCostCommercePercent(iJ);
			}
			iExperiencePercent += kPromotion.getCombatExperiencePercent();
			if (kPromotion.getCombatPromotionStealCount() < 0)
			{
				bStealAllPromotions = true;
			}
			else
			{
				iPromotionStealCount += kPromotion.getCombatPromotionStealCount();
			}
			bUpgradeToLoser = (bUpgradeToLoser || kPromotion.isUpgradeToLoser());
		}

		pWinner = apUnits[iWinner];
		pLoser = apUnits[1 - iWinner];

		// iCombatGoldPerStrength of the promotions of the winner (added by Trait Workshop): a % of the base strength of the loser's
		// unit type (barbarians and animals too), scaled by iTrainPercent of the game speed
		if (iGoldPerStrength > 0)
		{
			iGold += (pLoser->getUnitInfo().getCombat() * iGoldPerStrength * GC.getGameSpeedInfo(GC.getGameINLINE().getGameSpeedType()).getTrainPercent()) / 10000;
		}

		if (iGold > 0)
		{
			GET_PLAYER(pWinner->getOwnerINLINE()).changeGold(iGold);

			szBuffer = gDLL->getText("TXT_KEY_MISC_GOLD_FROM_COMBAT", pWinner->getNameKey(), iGold);
			gDLL->getInterfaceIFace()->addMessage(pWinner->getOwnerINLINE(), true, GC.getEVENT_MESSAGE_TIME(), szBuffer, NULL, MESSAGE_TYPE_INFO, pWinner->getButton(), (ColorTypes)GC.getInfoTypeForString("COLOR_GREEN"), pWinner->getX_INLINE(), pWinner->getY_INLINE());
		}

		// iCombatGoldStealPercent: from the treasury of the loser's owner, up to iCombatGoldStealMax (0: no limit)
		if (iGoldStealPercent > 0)
		{
			iGoldStolen = (std::max(0, GET_PLAYER(pLoser->getOwnerINLINE()).getGold()) * iGoldStealPercent) / 100;
			if (iGoldStealMax > 0)
			{
				iGoldStolen = std::min(iGoldStolen, iGoldStealMax);
			}

			if (iGoldStolen > 0)
			{
				GET_PLAYER(pLoser->getOwnerINLINE()).changeGold(-iGoldStolen);
				GET_PLAYER(pWinner->getOwnerINLINE()).changeGold(iGoldStolen);

				szBuffer = gDLL->getText("TXT_KEY_MISC_GOLD_STOLEN", pWinner->getNameKey(), iGoldStolen);
				gDLL->getInterfaceIFace()->addMessage(pWinner->getOwnerINLINE(), true, GC.getEVENT_MESSAGE_TIME(), szBuffer, "AS2D_GOODY_GOLD", MESSAGE_TYPE_INFO, pWinner->getButton(), (ColorTypes)GC.getInfoTypeForString("COLOR_GREEN"), pWinner->getX_INLINE(), pWinner->getY_INLINE());
				szBuffer = gDLL->getText("TXT_KEY_MISC_GOLD_STOLEN_BY", GC.getUnitInfo(pWinner->getUnitType()).getTextKeyWide(), iGoldStolen);
				gDLL->getInterfaceIFace()->addMessage(pLoser->getOwnerINLINE(), true, GC.getEVENT_MESSAGE_TIME(), szBuffer, NULL, MESSAGE_TYPE_INFO, pWinner->getButton(), (ColorTypes)GC.getInfoTypeForString("COLOR_RED"), pWinner->getX_INLINE(), pWinner->getY_INLINE());
			}
		}

		// iCombatHealPercent (FFH2)
		if (iHeal > 0 && pWinner->getDamage() > 0)
		{
			pWinner->changeDamage(-std::min(iHeal, pWinner->getDamage()), NO_PLAYER);
		}

		// The captured unit is a new unit of the loser's type on the winner's plot. Not from animals (they cannot
		// enter owned plots), not across domains, not onto water for land units (an amphibious attack from a ship),
		// not by barbarians (as with the BtS captures of non-combat units), and not from summoned units that would
		// disappear. A summoned winner makes a unit that disappears with it (FFH2).
		if ((iCapturePercent > 0) && !pLoser->isAnimal() && (pLoser->getDomainType() == pWinner->getDomainType())
			&& ((pWinner->getDomainType() != DOMAIN_LAND) || !pWinner->plot()->isWater())
			&& !GET_PLAYER(pWinner->getOwnerINLINE()).isBarbarian() && (pLoser->getDuration() == 0))
		{
			if (GC.getGameINLINE().getSorenRandNum(100, "Combat capture") < iCapturePercent)
			{
				pCapturedUnit = GET_PLAYER(pWinner->getOwnerINLINE()).initUnit(pLoser->getUnitType(), pWinner->getX_INLINE(), pWinner->getY_INLINE());

				if (pCapturedUnit != NULL)
				{
					bCaptured = true;
					pCapturedUnit->setDuration(pWinner->getDuration());
					pCapturedUnit->finishMoves();

					szBuffer = gDLL->getText("TXT_KEY_MISC_YOU_CAPTURED_UNIT", GC.getUnitInfo(pLoser->getUnitType()).getTextKeyWide());
					gDLL->getInterfaceIFace()->addMessage(pWinner->getOwnerINLINE(), true, GC.getEVENT_MESSAGE_TIME(), szBuffer, "AS2D_UNITCAPTURE", MESSAGE_TYPE_INFO, pCapturedUnit->getButton(), (ColorTypes)GC.getInfoTypeForString("COLOR_GREEN"), pWinner->getX_INLINE(), pWinner->getY_INLINE());
				}
			}
		}

		// Enslavement: each promotion of the winner with iEnslavementChance tries in turn, with the unit class it gives
		// for the loser's unit class (EnslavementUnitClasses, or EnslavedUnitClass). Not after a capture, and with the
		// limits of the captures; the new unit (of the winner's civilization for the class) has to fit the winner's plot
		if (!bCaptured && !pLoser->isAnimal() && !GET_PLAYER(pWinner->getOwnerINLINE()).isBarbarian() && (pLoser->getDuration() == 0))
		{
			for (iI = 0; iI < (int)aaePromotions[iWinner].size(); iI++)
			{
				CvPromotionInfo& kPromotion = GC.getPromotionInfo(aaePromotions[iWinner][iI]);

				if (kPromotion.getEnslavementChance() <= 0)
				{
					continue;
				}

				eEnslavedUnitClass = (UnitClassTypes)kPromotion.getEnslavedUnitClassFor(pLoser->getUnitClassType());
				if (eEnslavedUnitClass == NO_UNITCLASS)
				{
					continue;
				}

				eEnslavedUnit = (UnitTypes)GET_PLAYER(pWinner->getOwnerINLINE()).getCivilizationUnit(eEnslavedUnitClass);
				if (eEnslavedUnit == NO_UNIT || !canInitUnitOnPlot(eEnslavedUnit, pWinner->plot(), pWinner->getOwnerINLINE()))
				{
					continue;
				}

				if (GC.getGameINLINE().getSorenRandNum(100, "Enslavement") < kPromotion.getEnslavementChance())
				{
					pCapturedUnit = GET_PLAYER(pWinner->getOwnerINLINE()).initUnit(eEnslavedUnit, pWinner->getX_INLINE(), pWinner->getY_INLINE());

					if (pCapturedUnit != NULL)
					{
						pCapturedUnit->setDuration(pWinner->getDuration());
						pCapturedUnit->finishMoves();

						szBuffer = gDLL->getText("TXT_KEY_MISC_UNIT_ENSLAVED", pWinner->getNameKey(), GC.getUnitInfo(pLoser->getUnitType()).getTextKeyWide(), GC.getUnitInfo(eEnslavedUnit).getTextKeyWide());
						gDLL->getInterfaceIFace()->addMessage(pWinner->getOwnerINLINE(), true, GC.getEVENT_MESSAGE_TIME(), szBuffer, "AS2D_UNITCAPTURE", MESSAGE_TYPE_INFO, pCapturedUnit->getButton(), (ColorTypes)GC.getInfoTypeForString("COLOR_GREEN"), pWinner->getX_INLINE(), pWinner->getY_INLINE());
						szBuffer = gDLL->getText("TXT_KEY_MISC_UNIT_ENSLAVED_BY", GC.getUnitInfo(pWinner->getUnitType()).getTextKeyWide(), pLoser->getNameKey(), GC.getUnitInfo(eEnslavedUnit).getTextKeyWide());
						gDLL->getInterfaceIFace()->addMessage(pLoser->getOwnerINLINE(), true, GC.getEVENT_MESSAGE_TIME(), szBuffer, NULL, MESSAGE_TYPE_INFO, pCapturedUnit->getButton(), (ColorTypes)GC.getInfoTypeForString("COLOR_RED"), pWinner->getX_INLINE(), pWinner->getY_INLINE());
					}

					break;
				}
			}
		}

		// iCombatPromotionStealChance: one promotion the loser had during the combat and the winner does not have, but not
		// the leader promotions of great generals and not the status promotions (no UnitCombats)
		if (iPromotionStealChance > 0)
		{
			for (iI = 0; iI < (int)aaePromotions[1 - iWinner].size(); iI++)
			{
				eStolenPromotion = aaePromotions[1 - iWinner][iI];

				if (pWinner->isHasPromotion(eStolenPromotion) || GC.getPromotionInfo(eStolenPromotion).isLeader())
				{
					continue;
				}

				bUnitCombat = false;
				for (iJ = 0; iJ < GC.getNumUnitCombatInfos(); iJ++)
				{
					if (GC.getPromotionInfo(eStolenPromotion).getUnitCombat(iJ))
					{
						bUnitCombat = true;
						break;
					}
				}

				if (bUnitCombat)
				{
					aeStealablePromotions.push_back(eStolenPromotion);
				}
			}

			if (!aeStealablePromotions.empty())
			{
				if (GC.getGameINLINE().getSorenRandNum(100, "Promotion steal") < iPromotionStealChance)
				{
					eStolenPromotion = aeStealablePromotions[GC.getGameINLINE().getSorenRandNum((int)aeStealablePromotions.size(), "Stolen promotion")];
					pWinner->setHasPromotion(eStolenPromotion, true);

					szBuffer = gDLL->getText("TXT_KEY_MISC_PROMOTION_STOLEN", pWinner->getNameKey(), GC.getPromotionInfo(eStolenPromotion).getTextKeyWide());
					gDLL->getInterfaceIFace()->addMessage(pWinner->getOwnerINLINE(), true, GC.getEVENT_MESSAGE_TIME(), szBuffer, NULL, MESSAGE_TYPE_INFO, GC.getPromotionInfo(eStolenPromotion).getButton(), (ColorTypes)GC.getInfoTypeForString("COLOR_GREEN"), pWinner->getX_INLINE(), pWinner->getY_INLINE());
					szBuffer = gDLL->getText("TXT_KEY_MISC_PROMOTION_STOLEN_BY", GC.getUnitInfo(pWinner->getUnitType()).getTextKeyWide(), GC.getPromotionInfo(eStolenPromotion).getTextKeyWide());
					gDLL->getInterfaceIFace()->addMessage(pLoser->getOwnerINLINE(), true, GC.getEVENT_MESSAGE_TIME(), szBuffer, NULL, MESSAGE_TYPE_INFO, GC.getPromotionInfo(eStolenPromotion).getButton(), (ColorTypes)GC.getInfoTypeForString("COLOR_RED"), pWinner->getX_INLINE(), pWinner->getY_INLINE());
				}
			}
		}

		// CostCommercePercents, iExperiencePercent, iStealCount and bUpgradeToLoser (added by Trait Workshop). From an animal only
		// the commerces; not for barbarian winners
		if (!GET_PLAYER(pWinner->getOwnerINLINE()).isBarbarian())
		{
			pWinner->doCombatCostCommerces(pLoser, aiCostCommerce);

			if (!pLoser->isAnimal())
			{
				if (iExperiencePercent > 0 && pLoser->getExperience() > 0)
				{
					pWinner->changeExperience((pLoser->getExperience() * iExperiencePercent) / 100);
					pWinner->testPromotionReady();
				}

				if (bStealAllPromotions || iPromotionStealCount > 0)
				{
					pWinner->stealCombatPromotions(pLoser, aaePromotions[1 - iWinner], (bStealAllPromotions ? -1 : iPromotionStealCount));
				}

				if (bUpgradeToLoser)
				{
					eUpgradeType = pWinner->getCombatUpgradeType(pLoser);
					if (eUpgradeType != NO_UNIT)
					{
						pUpgradeUnit = pWinner;
					}
				}
			}
		}
	}
}

// CostCommercePercents of the promotions (added by Trait Workshop): aiPercents (added up) of the production cost of the loser's unit
// type, scaled by iTrainPercent of the game speed. Gold goes to the treasury, research to the current research, culture to the
// capital and espionage to the points against the loser's team (not against barbarians). Units nobody can build (animals) give
// nothing
void CvUnit::doCombatCostCommerces(const CvUnit* pLoser, const int* aiPercents)
{
	CvPlayer& kPlayer = GET_PLAYER(getOwnerINLINE());
	CvWString szBuffer;
	CvCity* pCapital;
	TechTypes eTech;
	int iCost;
	int iAmount;
	int iI;

	iCost = (GC.getUnitInfo(pLoser->getUnitType()).getProductionCost() * GC.getGameSpeedInfo(GC.getGameINLINE().getGameSpeedType()).getTrainPercent()) / 100;
	if (iCost <= 0)
	{
		return;
	}

	for (iI = 0; iI < NUM_COMMERCE_TYPES; iI++)
	{
		iAmount = (iCost * aiPercents[iI]) / 100;
		if (iAmount <= 0)
		{
			continue;
		}

		switch (iI)
		{
		case COMMERCE_GOLD:
			kPlayer.changeGold(iAmount);
			break;

		case COMMERCE_RESEARCH:
			eTech = kPlayer.getCurrentResearch();
			if (eTech == NO_TECH)
			{
				continue;
			}
			GET_TEAM(getTeam()).changeResearchProgress(eTech, iAmount, getOwnerINLINE());
			break;

		case COMMERCE_CULTURE:
			pCapital = kPlayer.getCapitalCity();
			if (pCapital == NULL)
			{
				continue;
			}
			pCapital->changeCulture(getOwnerINLINE(), iAmount, true, true);
			break;

		case COMMERCE_ESPIONAGE:
			if (pLoser->getTeam() == getTeam() || GET_PLAYER(pLoser->getOwnerINLINE()).isBarbarian())
			{
				continue;
			}
			GET_TEAM(getTeam()).changeEspionagePointsAgainstTeam(pLoser->getTeam(), iAmount);
			break;

		default:
			continue;
		}

		szBuffer = gDLL->getText("TXT_KEY_MISC_COMMERCE_FROM_COMBAT", getNameKey(), iAmount, GC.getCommerceInfo((CommerceTypes)iI).getChar());
		gDLL->getInterfaceIFace()->addMessage(getOwnerINLINE(), true, GC.getEVENT_MESSAGE_TIME(), szBuffer, NULL, MESSAGE_TYPE_INFO, getButton(), (ColorTypes)GC.getInfoTypeForString("COLOR_GREEN"), getX_INLINE(), getY_INLINE());
	}
}

// Whether ePromotion still waits for a prerequisite among aePending (the promotions still to be taken), so a line is taken in
// its order (Combat I before Combat II). An OR prerequisite waits only when the unit has neither of them
static bool isWaitingForStolenPrereq(const CvUnit* pUnit, PromotionTypes ePromotion, const std::vector<PromotionTypes>& aePending)
{
	CvPromotionInfo& kPromotion = GC.getPromotionInfo(ePromotion);
	PromotionTypes ePrereq = (PromotionTypes)kPromotion.getPrereqPromotion();
	PromotionTypes eOr1 = (PromotionTypes)kPromotion.getPrereqOrPromotion1();
	PromotionTypes eOr2 = (PromotionTypes)kPromotion.getPrereqOrPromotion2();

	if (ePrereq != NO_PROMOTION && std::find(aePending.begin(), aePending.end(), ePrereq) != aePending.end())
	{
		return true;
	}

	if ((eOr1 != NO_PROMOTION && pUnit->isHasPromotion(eOr1)) || (eOr2 != NO_PROMOTION && pUnit->isHasPromotion(eOr2)))
	{
		return false;
	}

	if (eOr1 != NO_PROMOTION && std::find(aePending.begin(), aePending.end(), eOr1) != aePending.end())
	{
		return true;
	}

	if (eOr2 != NO_PROMOTION && std::find(aePending.begin(), aePending.end(), eOr2) != aePending.end())
	{
		return true;
	}

	return false;
}

// iStealCount of the promotions (added by Trait Workshop): up to iCount (-1: all) promotions the loser had in the combat and this
// unit does not have, even ones it could not choose, but not the leader promotions of great generals and not the status promotions
// (no UnitCombats). Each one is picked at random among those whose prerequisites are not still waiting
void CvUnit::stealCombatPromotions(const CvUnit* pLoser, const std::vector<PromotionTypes>& aeLoserPromotions, int iCount)
{
	std::vector<PromotionTypes> aePending;
	std::vector<PromotionTypes> aeReady;
	CvWString szBuffer;
	PromotionTypes ePromotion;
	bool bUnitCombat;
	int iI;
	int iJ;

	for (iI = 0; iI < (int)aeLoserPromotions.size(); iI++)
	{
		ePromotion = aeLoserPromotions[iI];
		if (isHasPromotion(ePromotion) || GC.getPromotionInfo(ePromotion).isLeader())
		{
			continue;
		}

		bUnitCombat = false;
		for (iJ = 0; iJ < GC.getNumUnitCombatInfos(); iJ++)
		{
			if (GC.getPromotionInfo(ePromotion).getUnitCombat(iJ))
			{
				bUnitCombat = true;
				break;
			}
		}

		if (bUnitCombat)
		{
			aePending.push_back(ePromotion);
		}
	}

	while (!aePending.empty() && iCount != 0)
	{
		aeReady.clear();
		for (iI = 0; iI < (int)aePending.size(); iI++)
		{
			if (!isWaitingForStolenPrereq(this, aePending[iI], aePending))
			{
				aeReady.push_back(aePending[iI]);
			}
		}

		if (aeReady.empty())
		{
			break;
		}

		ePromotion = aeReady[GC.getGameINLINE().getSorenRandNum((int)aeReady.size(), "Stolen promotions")];
		aePending.erase(std::find(aePending.begin(), aePending.end(), ePromotion));
		setHasPromotion(ePromotion, true);
		if (iCount > 0)
		{
			iCount--;
		}

		szBuffer = gDLL->getText("TXT_KEY_MISC_PROMOTION_STOLEN", getNameKey(), GC.getPromotionInfo(ePromotion).getTextKeyWide());
		gDLL->getInterfaceIFace()->addMessage(getOwnerINLINE(), true, GC.getEVENT_MESSAGE_TIME(), szBuffer, NULL, MESSAGE_TYPE_INFO, GC.getPromotionInfo(ePromotion).getButton(), (ColorTypes)GC.getInfoTypeForString("COLOR_GREEN"), getX_INLINE(), getY_INLINE());
		szBuffer = gDLL->getText("TXT_KEY_MISC_PROMOTION_STOLEN_BY", GC.getUnitInfo(getUnitType()).getTextKeyWide(), GC.getPromotionInfo(ePromotion).getTextKeyWide());
		gDLL->getInterfaceIFace()->addMessage(pLoser->getOwnerINLINE(), true, GC.getEVENT_MESSAGE_TIME(), szBuffer, NULL, MESSAGE_TYPE_INFO, GC.getPromotionInfo(ePromotion).getButton(), (ColorTypes)GC.getInfoTypeForString("COLOR_RED"), getX_INLINE(), getY_INLINE());
	}
}

// bUpgradeToLoser of the promotions (added by Trait Workshop): the unit of this player's civilization for the loser's unit class
// (so a unique unit of the loser gives this civilization's unit), when that class is anywhere further along the upgrade line of
// this unit (the upgrades of each unit type of this civilization on the way). NO_UNIT otherwise
UnitTypes CvUnit::getCombatUpgradeType(const CvUnit* pLoser) const
{
	std::vector<int> aiClasses;
	std::vector<bool> abSeen(GC.getNumUnitClassInfos(), false);
	UnitClassTypes eLoserClass = (UnitClassTypes)pLoser->getUnitClassType();
	UnitTypes eLoopUnit;
	UnitTypes eUnit;
	int iNext;
	int iI;

	if (eLoserClass == NO_UNITCLASS || eLoserClass == getUnitClassType())
	{
		return NO_UNIT;
	}

	aiClasses.push_back(getUnitClassType());
	abSeen[getUnitClassType()] = true;

	for (iNext = 0; iNext < (int)aiClasses.size(); iNext++)
	{
		eLoopUnit = (iNext == 0) ? getUnitType() : (UnitTypes)GET_PLAYER(getOwnerINLINE()).getCivilizationUnit(aiClasses[iNext]);
		if (eLoopUnit == NO_UNIT)
		{
			continue;
		}

		for (iI = 0; iI < GC.getNumUnitClassInfos(); iI++)
		{
			if (GC.getUnitInfo(eLoopUnit).getUpgradeUnitClass(iI) && !abSeen[iI])
			{
				if (iI == eLoserClass)
				{
					eUnit = (UnitTypes)GET_PLAYER(getOwnerINLINE()).getCivilizationUnit(iI);
					if (eUnit != NO_UNIT && canInitUnitOnPlot(eUnit, plot(), getOwnerINLINE()))
					{
						return eUnit;
					}
					return NO_UNIT;
				}

				abSeen[iI] = true;
				aiClasses.push_back(iI);
			}
		}
	}

	return NO_UNIT;
}

// bUpgradeToLoser (added by Trait Workshop): as CvUnit::upgrade, but free, without its checks, keeping the moves and the whole
// experience. Called at the end of updateCombat, so the old unit has advanced; convert() kills it with a delay
void CvUnit::upgradeFromCombat(UnitTypes eUnit)
{
	CvWString szBuffer;
	CvUnit* pNewUnit;

	if (isDelayedDeath() || isDead())
	{
		return;
	}

	szBuffer = gDLL->getText("TXT_KEY_MISC_UNIT_UPGRADED_FROM_COMBAT", getNameKey(), GC.getUnitInfo(eUnit).getTextKeyWide());

	s_bReplacingUnit = true;	// no OnCreated / OnDeath
	pNewUnit = GET_PLAYER(getOwnerINLINE()).initUnit(eUnit, getX_INLINE(), getY_INLINE(), AI_getUnitAIType());
	if (pNewUnit == NULL)
	{
		s_bReplacingUnit = false;
		return;
	}

	pNewUnit->joinGroup(getGroup());
	pNewUnit->convert(this);
	s_bReplacingUnit = false;

	gDLL->getInterfaceIFace()->addMessage(pNewUnit->getOwnerINLINE(), true, GC.getEVENT_MESSAGE_TIME(), szBuffer, "AS2D_UNITCAPTURE", MESSAGE_TYPE_INFO, pNewUnit->getButton(), (ColorTypes)GC.getInfoTypeForString("COLOR_GREEN"), pNewUnit->getX_INLINE(), pNewUnit->getY_INLINE());
}

// Whether a new unit of the type can be made on the plot (added by Trait Workshop, for summons and enslavement): a city or fort
// of the player's team takes any unit, otherwise land units need land and sea units water, and air units are not made.
// Also not beyond the national, team or world limit of the unit class
bool CvUnit::canInitUnitOnPlot(UnitTypes eUnit, const CvPlot* pPlot, PlayerTypes ePlayer)
{
	CvUnitInfo& kUnit = GC.getUnitInfo(eUnit);
	UnitClassTypes eUnitClass = (UnitClassTypes)kUnit.getUnitClassType();
	TeamTypes eTeam = GET_PLAYER(ePlayer).getTeam();

	if (!pPlot->isCity(true, eTeam) && !kUnit.isCanMoveAllTerrain())
	{
		switch (kUnit.getDomainType())
		{
		case DOMAIN_SEA:
			if (!pPlot->isWater())
			{
				return false;
			}
			break;

		case DOMAIN_LAND:
		case DOMAIN_IMMOBILE:
			if (pPlot->isWater())
			{
				return false;
			}
			break;

		default:
			return false;
		}
	}

	if (GC.getGameINLINE().isUnitClassMaxedOut(eUnitClass) || GET_TEAM(eTeam).isUnitClassMaxedOut(eUnitClass) || GET_PLAYER(ePlayer).isUnitClassMaxedOut(eUnitClass))
	{
		return false;
	}

	return true;
}

// bForcedLabor of the promotions (added by Trait Workshop): the build on pPlot finishes at once. This unit and the other units of
// the owner with bForcedLabor that work on the same build of pPlot (on pPlot, or next to it for a build with
// bFromAdjacentPlot) stay immobile for the turns the build would still have taken at their combined work rate (this turn
// counts as one), so they share the turns evenly and move again on the same turn as without forced labor
bool CvUnit::forcedLaborBuild(BuildTypes eBuild, CvPlot* pPlot)
{
	std::vector<CvUnit*> apWorkers;
	CLLNode<IDInfo>* pUnitNode;
	CvPlot* pLoopPlot;
	CvUnit* pLoopUnit;
	bool bFinished;
	int iNumPlots;
	int iRate;
	int iBuildLeft;
	int iTurns;
	int iI;
	uint uiI;

	apWorkers.push_back(this);
	iRate = workRate(true);

	iNumPlots = (GC.getBuildInfo(eBuild).isFromAdjacentPlot() ? (NUM_DIRECTION_TYPES + 1) : 1);

	for (iI = 0; iI < iNumPlots; iI++)
	{
		pLoopPlot = ((iI == 0) ? pPlot : plotDirection(pPlot->getX_INLINE(), pPlot->getY_INLINE(), (DirectionTypes)(iI - 1)));

		if (pLoopPlot == NULL)
		{
			continue;
		}

		pUnitNode = pLoopPlot->headUnitNode();

		while (pUnitNode != NULL)
		{
			pLoopUnit = ::getUnit(pUnitNode->m_data);
			pUnitNode = pLoopPlot->nextUnitNode(pUnitNode);

			if (pLoopUnit != this && pLoopUnit->getOwnerINLINE() == getOwnerINLINE() && pLoopUnit->isForcedLabor() && pLoopUnit->getImmobileTimer() == 0 && pLoopUnit->getBuildType() == eBuild && pLoopUnit->getBuildPlot() == pPlot)
			{
				apWorkers.push_back(pLoopUnit);
				iRate += pLoopUnit->workRate(true);
			}
		}
	}

	iBuildLeft = pPlot->getBuildTime(eBuild) - pPlot->getBuildProgress(eBuild);

	if (iRate <= 0 || iBuildLeft <= 0 || workRate(false) <= 0)
	{
		return pPlot->changeBuildProgress(eBuild, workRate(false), getTeam());
	}

	iTurns = (iBuildLeft + iRate - 1) / iRate;

	bFinished = pPlot->changeBuildProgress(eBuild, iBuildLeft, getTeam());

	for (uiI = 0; uiI < apWorkers.size(); uiI++)
	{
		if (apWorkers[uiI] != this)
		{
			apWorkers[uiI]->finishMoves();

			// Their build is done: the mission of another group would stay in its queue while it cannot move
			if (apWorkers[uiI]->getGroup() != getGroup() && apWorkers[uiI]->getGroup()->getLengthMissionQueue() == 1)
			{
				apWorkers[uiI]->getGroup()->clearMissionQueue();
			}
		}

		// The timer drops by one at the end of this turn, so the units move again on the turn after the build would have finished
		apWorkers[uiI]->changeImmobileTimer(iTurns);
	}

	return bFinished;
}

// True if UpgradeAnywhereUnitCombats lets this unit upgrade on its current plot outside its team's territory
bool CvUnit::isUpgradeAnywhere() const
{
	if (getUnitCombatType() == NO_UNITCOMBAT)
	{
		return false;
	}

	bool bEnemyTerritory = (plot()->isOwned() && GET_TEAM(getTeam()).isAtWar(plot()->getTeam()));
	return GET_PLAYER(getOwnerINLINE()).isUpgradeAnywhere(getUnitCombatType(), bEnemyTerritory);
}

// Added by Trait Workshop: the plot of the build in the mission. iData2 of MISSION_BUILD is the plot picked for a build with
// bFromAdjacentPlot, -1 otherwise
CvPlot* CvUnit::getBuildPlot() const
{
	CLLNode<MissionData>* pMissionNode = getGroup()->headMissionQueueNode();

	if (pMissionNode != NULL && pMissionNode->m_data.eMissionType == MISSION_BUILD && pMissionNode->m_data.iData2 >= 0)
	{
		CvPlot* pBuildPlot = GC.getMapINLINE().plotByIndexINLINE(pMissionNode->m_data.iData2);

		if (pBuildPlot != NULL)
		{
			return pBuildPlot;
		}
	}

	return plot();
}

// With bRiverNavigation of the promotions (added by Trait Workshop)
bool CvUnit::isRiverNavigation() const
{
	return (m_iRiverNavigationCount > 0);
}

// With bRiverAttack of the promotions (added by Trait Workshop)
bool CvUnit::isRiverAttack() const
{
	return (m_iRiverAttackCount > 0);
}

// With bForcedLabor of the promotions (added by Trait Workshop)
bool CvUnit::isForcedLabor() const
{
	return (m_iForcedLaborCount > 0);
}

// With Construction of the promotions (added by Trait Workshop): a soldier that can build
bool CvUnit::isConstruction() const
{
	return (m_iConstructionCount > 0);
}

// A build of the unit type, or of Construction of the promotions (added by Trait Workshop)
bool CvUnit::hasBuild(BuildTypes eBuild) const
{
	int iI;

	if (m_pUnitInfo->getBuilds(eBuild))
	{
		return true;
	}

	if (isConstruction())
	{
		for (iI = 0; iI < GC.getNumPromotionInfos(); iI++)
		{
			if (GC.getPromotionInfo((PromotionTypes)iI).isConstruction() && isHasPromotion((PromotionTypes)iI) && GC.getPromotionInfo((PromotionTypes)iI).isConstructionBuild(eBuild))
			{
				return true;
			}
		}
	}

	return false;
}

// bInlandCanals of the traits of the owner (added by Trait Workshop): this ship may enter a fort (bActsAsCity) outside the territory
// of our team, in no territory (CvPlot::isFriendlyCity is false there) or in that of another team, not a city, with no visible
// enemy unit. CvUnit::canMoveInto checks the territory itself (open borders or war). CvSelectionGroup::isAmphibPlot uses it
// too, so that a coastal fort is not taken for a landing plot
bool CvUnit::canEnterForeignCanalFort(const CvPlot* pPlot) const
{
	if (getDomainType() != DOMAIN_SEA || !GET_PLAYER(getOwnerINLINE()).isInlandCanals())
	{
		return false;
	}

	if (pPlot->isCity() || pPlot->getImprovementType() == NO_IMPROVEMENT || !GC.getImprovementInfo(pPlot->getImprovementType()).isActsAsCity())
	{
		return false;
	}

	if (pPlot->getTeam() == getTeam())
	{
		return false;
	}

	return !pPlot->isVisibleEnemyUnit(this);
}

// The ship can stay on this land plot by sailing up the river (bRiverNavigation, added by Trait Workshop): a plot by a river
// that is no city. Cities keep the rules of BtS (friendly cities only, canals). Which plot it may come from is checked by
// CvPlot::isRiverPassage in the path finder
bool CvUnit::canSailOnRiver(const CvPlot* pPlot) const
{
	if (getDomainType() != DOMAIN_SEA || m_iRiverNavigationCount <= 0)
	{
		return false;
	}

	return (!pPlot->isWater() && pPlot->isRiver() && !pPlot->isCity());
}

// With bFreeEmbark of the promotions (added by Trait Workshop)
bool CvUnit::isFreeEmbark() const
{
	return (m_iFreeEmbarkCount > 0);
}

// The passage iPassage of the promotion is for the impassable pPlot. Checked in the order of CvPlot::isImpassable: the peak,
// the feature, the terrain.
static bool isImpassablePlotPassageMatch(const CvPromotionInfo& kPromotion, int iPassage, const CvPlot* pPlot, TerrainTypes ePeakTerrain)
{
	if (pPlot->isPeak())
	{
		return (kPromotion.getImpassablePlotPassageTerrain(iPassage) == ePeakTerrain);
	}

	if (pPlot->getFeatureType() != NO_FEATURE)
	{
		return (kPromotion.getImpassablePlotPassageFeature(iPassage) == pPlot->getFeatureType());
	}

	return (kPromotion.getImpassablePlotPassageTerrain(iPassage) == pPlot->getTerrainType());
}

// The promotions with ImpassablePlotPassages (added by Trait Workshop): the path finder asks for them at every impassable plot. The infos do
// not change after the start: the list is made once
static const std::vector<int>& getPassagePromotions()
{
	static std::vector<int> aiPromotions;
	static int iNumInfos = 0;
	int iI;

	if (iNumInfos != GC.getNumPromotionInfos())
	{
		iNumInfos = GC.getNumPromotionInfos();
		aiPromotions.clear();
		for (iI = 0; iI < iNumInfos; iI++)
		{
			if (GC.getPromotionInfo((PromotionTypes)iI).getNumImpassablePlotPassages() > 0)
			{
				aiPromotions.push_back(iI);
			}
		}
	}

	return aiPromotions;
}

// ImpassablePlotPassages of the unit's promotions (added by Trait Workshop): the lowest damage percent of the promotions that let
// it enter the impassable pPlot, -1 if none does. TERRAIN_PEAK stands for peak plots. Checked in the order of
// CvPlot::isImpassable: the peak, the feature, the terrain.
int CvUnit::getImpassablePlotPassageDamage(const CvPlot* pPlot) const
{
	TerrainTypes ePeakTerrain;
	int iBestDamage = -1;
	int iI, iJ;

	// A passable improvement makes the plot safe: it needs no passage (added by Trait Workshop)
	if (!pPlot->isImpassable() || pPlot->isImprovementPassable())
	{
		return -1;
	}

	// PassableTerrainsInBorders / PassableFeaturesInBorders of the owner's traits (added by Trait Workshop): no damage in our territory
	if (getDomainType() == DOMAIN_LAND && pPlot->getTeam() == getTeam() && GET_PLAYER(getOwnerINLINE()).isTraitPassableInBorders(pPlot))
	{
		return 0;
	}

	ePeakTerrain = getPeakTerrain();

	const std::vector<int>& aiPromotions = getPassagePromotions();
	for (iI = 0; iI < (int)aiPromotions.size(); iI++)
	{
		CvPromotionInfo& kPromotion = GC.getPromotionInfo((PromotionTypes)aiPromotions[iI]);

		if (isHasPromotion((PromotionTypes)aiPromotions[iI]))
		{
			for (iJ = 0; iJ < kPromotion.getNumImpassablePlotPassages(); iJ++)
			{
				if (isImpassablePlotPassageMatch(kPromotion, iJ, pPlot, ePeakTerrain) && (iBestDamage == -1 || kPromotion.getImpassablePlotPassageDamage(iJ) < iBestDamage))
				{
					iBestDamage = kPromotion.getImpassablePlotPassageDamage(iJ);
				}
			}
		}
	}

	return iBestDamage;
}

// iExtraMoveCost of ImpassablePlotPassages (added by Trait Workshop): the lowest of the passages of the plot, 0 if there is none
int CvUnit::getImpassablePlotPassageMoveCost(const CvPlot* pPlot) const
{
	TerrainTypes ePeakTerrain;
	int iBestCost = -1;
	int iI, iJ;

	if (!pPlot->isImpassable())
	{
		return 0;
	}

	// PassableTerrainsInBorders / PassableFeaturesInBorders of the owner's traits (added by Trait Workshop)
	if (getDomainType() == DOMAIN_LAND && pPlot->getTeam() == getTeam() && GET_PLAYER(getOwnerINLINE()).isTraitPassableInBorders(pPlot))
	{
		return 0;
	}

	ePeakTerrain = getPeakTerrain();

	const std::vector<int>& aiPromotions = getPassagePromotions();
	for (iI = 0; iI < (int)aiPromotions.size(); iI++)
	{
		CvPromotionInfo& kPromotion = GC.getPromotionInfo((PromotionTypes)aiPromotions[iI]);

		if (isHasPromotion((PromotionTypes)aiPromotions[iI]))
		{
			for (iJ = 0; iJ < kPromotion.getNumImpassablePlotPassages(); iJ++)
			{
				if (isImpassablePlotPassageMatch(kPromotion, iJ, pPlot, ePeakTerrain) && (iBestCost == -1 || kPromotion.getImpassablePlotPassageMoveCost(iJ) < iBestCost))
				{
					iBestCost = kPromotion.getImpassablePlotPassageMoveCost(iJ);
				}
			}
		}
	}

	return std::max(0, iBestCost);
}

// bRemoveFeature of ImpassablePlotPassages (added by Trait Workshop): a passage of one of the promotions removes the feature. A
// feature on water is only removed by a ship: a land unit would stand on the water.
bool CvUnit::isImpassablePlotPassageRemoveFeature(const CvPlot* pPlot) const
{
	int iI, iJ;

	if (pPlot->getFeatureType() == NO_FEATURE || pPlot->isPeak() || !pPlot->isImpassable())
	{
		return false;
	}

	if (pPlot->isWater() && getDomainType() != DOMAIN_SEA)
	{
		return false;
	}

	const std::vector<int>& aiPromotions = getPassagePromotions();
	for (iI = 0; iI < (int)aiPromotions.size(); iI++)
	{
		CvPromotionInfo& kPromotion = GC.getPromotionInfo((PromotionTypes)aiPromotions[iI]);

		if (isHasPromotion((PromotionTypes)aiPromotions[iI]))
		{
			for (iJ = 0; iJ < kPromotion.getNumImpassablePlotPassages(); iJ++)
			{
				if (kPromotion.isImpassablePlotPassageRemoveFeature(iJ) && kPromotion.getImpassablePlotPassageFeature(iJ) == pPlot->getFeatureType())
				{
					return true;
				}
			}
		}
	}

	return false;
}

// iRiverCrossingDamagePercent of the promotions, the sum (added by Trait Workshop)
int CvUnit::getRiverCrossingDamagePercent() const
{
	return sumPromotionValues(&CvPromotionInfo::getRiverCrossingDamagePercent);
}

// FeatureSpreads (added by Trait Workshop): the plot can get the feature. Without bForce, as the features that grow by themselves
// (CvPlot::doFeature): no feature, no improvement, a bonus that allows it. With bForce, as the fallout of a nuke: land that
// is not impassable and not a city, over any feature that is not nuke immune; a permanent improvement or a landmark keeps it
static bool canSpreadFeatureToPlot(const CvPlot* pPlot, FeatureTypes eFeature, bool bForce)
{
	if (pPlot->getFeatureType() == eFeature)
	{
		return false;
	}

	if (bForce)
	{
		if (pPlot->isCity() || pPlot->isWater() || pPlot->isImpassable())
		{
			return false;
		}

		if (pPlot->getFeatureType() != NO_FEATURE && GC.getFeatureInfo(pPlot->getFeatureType()).isNukeImmune())
		{
			return false;
		}

		if (pPlot->getImprovementType() != NO_IMPROVEMENT)
		{
			CvImprovementInfo& kImprovement = GC.getImprovementInfo(pPlot->getImprovementType());
			if (kImprovement.isPermanent() || kImprovement.getUniqueChance() > 0)
			{
				return false;
			}
		}

		return true;
	}

	if (!pPlot->canHaveFeature(eFeature) || pPlot->getImprovementType() != NO_IMPROVEMENT)
	{
		return false;
	}

	return (pPlot->getBonusType() == NO_BONUS || GC.getBonusInfo(pPlot->getBonusType()).isFeature(eFeature));
}

// FeatureSpreads of the promotions (added by Trait Workshop): at the end of the turn, each plot in range (iSpreadRange around the
// unit, without its own plot with bNotOwnPlot) gets the feature with iSpreadChance %. bForce removes the improvement
void CvUnit::doFeatureSpreads()
{
	CvPlot* pLoopPlot;
	FeatureTypes eFeature;
	bool bForce;
	int iRange;
	int iI, iJ, iDX, iDY;

	for (iI = 0; iI < GC.getNumPromotionInfos(); iI++)
	{
		if (!isHasPromotion((PromotionTypes)iI))
		{
			continue;
		}

		CvPromotionInfo& kPromotion = GC.getPromotionInfo((PromotionTypes)iI);
		for (iJ = 0; iJ < kPromotion.getNumFeatureSpreads(); iJ++)
		{
			eFeature = (FeatureTypes)kPromotion.getFeatureSpreadFeature(iJ);
			bForce = kPromotion.isFeatureSpreadForce(iJ);
			iRange = kPromotion.getFeatureSpreadRange(iJ);

			for (iDX = -iRange; iDX <= iRange; iDX++)
			{
				for (iDY = -iRange; iDY <= iRange; iDY++)
				{
					if (iDX == 0 && iDY == 0 && kPromotion.isFeatureSpreadNotOwnPlot(iJ))
					{
						continue;
					}

					pLoopPlot = plotXY(getX_INLINE(), getY_INLINE(), iDX, iDY);
					if (pLoopPlot != NULL && canSpreadFeatureToPlot(pLoopPlot, eFeature, bForce))
					{
						if (GC.getGameINLINE().getSorenRandNum(100, "Promotion Feature Spread") < kPromotion.getFeatureSpreadChance(iJ))
						{
							if (bForce)
							{
								pLoopPlot->setImprovementType(NO_IMPROVEMENT);
							}
							pLoopPlot->setFeatureType(eFeature);
						}
					}
				}
			}
		}
	}
}

// bHiddenNationality of the unit (BtS) or of its promotions (added by Trait Workshop, as FFH2). Cargo shows the nationality of its
// transport
bool CvUnit::isHiddenNationality() const
{
	if (isCargo() && !getTransportUnit()->isHiddenNationality())
	{
		return false;
	}

	return (isHidingUnit() && !GC.getGameINLINE().isNoHiddenNationality());	// Law/bNoHiddenNationality of the votes (CvLaws.cpp)
}

// A promotion of the unit says yes (added by Trait Workshop)
bool CvUnit::hasPromotionFlag(bool (CvPromotionInfo::*pGetter)() const) const
{
	int iI;

	for (iI = 0; iI < GC.getNumPromotionInfos(); iI++)
	{
		if ((GC.getPromotionInfo((PromotionTypes)iI).*pGetter)() && isHasPromotion((PromotionTypes)iI))
		{
			return true;
		}
	}

	return false;
}

// The promotions of the unit that say yes (added by Trait Workshop)
int CvUnit::countPromotions(bool (CvPromotionInfo::*pGetter)() const) const
{
	int iCount = 0;
	int iI;

	for (iI = 0; iI < GC.getNumPromotionInfos(); iI++)
	{
		if ((GC.getPromotionInfo((PromotionTypes)iI).*pGetter)() && isHasPromotion((PromotionTypes)iI))
		{
			iCount++;
		}
	}

	return iCount;
}

// The sum of a value of the promotions of the unit (added by Trait Workshop)
int CvUnit::sumPromotionValues(int (CvPromotionInfo::*pGetter)() const) const
{
	int iSum = 0;
	int iI;

	for (iI = 0; iI < GC.getNumPromotionInfos(); iI++)
	{
		if (isHasPromotion((PromotionTypes)iI))
		{
			iSum += (GC.getPromotionInfo((PromotionTypes)iI).*pGetter)();
		}
	}

	return iSum;
}

// The values of the promotions that setHasPromotion keeps up to date but the saves do not hold (added by Trait Workshop): after
// loading
void CvUnit::updatePromotionCounts()
{
	m_iCombatPercentInBorders = sumPromotionValues(&CvPromotionInfo::getCombatPercentInBorders);
	m_iCombatPercentOverseas = sumPromotionValues(&CvPromotionInfo::getCombatPercentOverseas);
	m_iCombatPercentForeignTerritory = sumPromotionValues(&CvPromotionInfo::getCombatPercentForeignTerritory);
	m_iFlatlandCombatPercent = sumPromotionValues(&CvPromotionInfo::getFlatlandCombatPercent);
	m_iFlatlandWithdrawal = sumPromotionValues(&CvPromotionInfo::getFlatlandWithdrawal);
	m_iCoastalCombatPercent = sumPromotionValues(&CvPromotionInfo::getCoastalCombatPercent);
	m_iBarbarianCombatPercent = sumPromotionValues(&CvPromotionInfo::getBarbarianCombatPercent);
	m_iOtherReligionCombatPercent = sumPromotionValues(&CvPromotionInfo::getOtherReligionCombatPercent);
	m_iStateReligionCityAttack = sumPromotionValues(&CvPromotionInfo::getStateReligionCityAttack);
	m_iConqueredCityAttack = sumPromotionValues(&CvPromotionInfo::getConqueredCityAttack);
	m_iRivalTerritoryCount = countPromotions(&CvPromotionInfo::isRivalTerritory);
	m_iRiverNavigationCount = countPromotions(&CvPromotionInfo::isRiverNavigation);
	m_iRiverAttackCount = countPromotions(&CvPromotionInfo::isRiverAttack);
	m_iForcedLaborCount = countPromotions(&CvPromotionInfo::isForcedLabor);
	m_iConstructionCount = countPromotions(&CvPromotionInfo::isConstruction);
	m_iConstructionWorkRate = sumPromotionValues(&CvPromotionInfo::getConstructionWorkRate);
	m_iFreeEmbarkCount = countPromotions(&CvPromotionInfo::isFreeEmbark);
	m_iBuildingCombatCount = countPromotions(&CvPromotionInfo::isBuildingCombat);
	m_iEncirclementCount = countPromotions(&CvPromotionInfo::isEncirclement);
	updateFacingPromotions();
	m_iBonusCombatCount = countPromotions(&CvPromotionInfo::isBonusCombat);
	m_iCivicCombatCount = countPromotions(&CvPromotionInfo::isCivicCombat);
	m_iAttackFromPlotCount = countPromotions(&CvPromotionInfo::isAttackFromPlot);
	m_iWarWearinessCombatPercent = sumPromotionValues(&CvPromotionInfo::getWarWearinessCombatPercent);
	m_iWarWearinessCombatMaxPercent = sumPromotionValues(&CvPromotionInfo::getWarWearinessCombatMaxPercent);
	m_iStrongerEnemyCombatPercent = sumPromotionValues(&CvPromotionInfo::getStrongerEnemyCombatPercent);
	m_iFormerMasterCombatPercent = sumPromotionValues(&CvPromotionInfo::getFormerMasterCombatPercent);
	m_iRevengeCombatPercent = sumPromotionValues(&CvPromotionInfo::getRevengeCombatPercent);
	m_iJustWarCombatPercent = sumPromotionValues(&CvPromotionInfo::getJustWarCombatPercent);
	m_iDefenseCombatPercent = sumPromotionValues(&CvPromotionInfo::getDefenseCombatPercent);
	m_iTechGapPerTech = sumPromotionValues(&CvPromotionInfo::getTechGapPerTech);
	m_iTechGapPerTechCost = sumPromotionValues(&CvPromotionInfo::getTechGapPerTechCost);
	m_iTechGapMaxPercent = sumPromotionValues(&CvPromotionInfo::getTechGapMaxPercent);
	m_iAttitudeCombatCount = countPromotions(&CvPromotionInfo::isAttitudeCombat);
	m_iPresenceCount = countPromotions(&CvPromotionInfo::isPresence);
	m_iAnarchyCombatPercent = sumPromotionValues(&CvPromotionInfo::getAnarchyCombatPercent);
	m_iGoldenAgeCombatPercent = sumPromotionValues(&CvPromotionInfo::getGoldenAgeCombatPercent);
	m_iNoDamagePenaltyCount = countPromotions(&CvPromotionInfo::isNoDamagePenalty);
	m_iAIControlCount = countPromotions(&CvPromotionInfo::isAIControl);
	m_iHiddenNationalityCount = countPromotions(&CvPromotionInfo::isHiddenNationality);
	CvPlot::resetUnitIndex();	// CvSpeed.cpp
	m_iMoveStopCount = countPromotions(&CvPromotionInfo::hasMoveStop);

	// BonusAffinities of the unit type and the promotions it has
	int iBonus;
	int iPromotion;
	m_aiBonusAffinity.clear();
	for (iBonus = 0; iBonus < GC.getNumBonusInfos(); iBonus++)
	{
		if (m_pUnitInfo != NULL)
		{
			changeBonusAffinity((BonusTypes)iBonus, m_pUnitInfo->getBonusAffinity(iBonus));
		}

		for (iPromotion = 0; iPromotion < GC.getNumPromotionInfos(); iPromotion++)
		{
			if (isHasPromotion((PromotionTypes)iPromotion))
			{
				changeBonusAffinity((BonusTypes)iBonus, GC.getPromotionInfo((PromotionTypes)iPromotion).getBonusAffinity(iBonus));
			}
		}
	}
}

// BonusAffinities of the unit type and its promotions (added by Trait Workshop, FFH2)
int CvUnit::getBonusAffinity(BonusTypes eBonus) const
{
	return ((eBonus > -1) && (eBonus < (int)m_aiBonusAffinity.size())) ? m_aiBonusAffinity[eBonus] : 0;
}

void CvUnit::changeBonusAffinity(BonusTypes eBonus, int iChange)
{
	if (iChange != 0)
	{
		if (m_aiBonusAffinity.empty())
		{
			m_aiBonusAffinity.resize(GC.getNumBonusInfos(), 0);
		}
		m_aiBonusAffinity[eBonus] += iChange;
	}
}

// The strength from BonusAffinities: for each bonus, the affinity times the copies the owner has (in the trade network of the
// capital, CvPlayer::getNumAvailableBonuses). Worked out each time, so it follows the bonuses at once (added by Trait Workshop)
int CvUnit::getBonusAffinityStrength() const
{
	int iStrength = 0;
	int iI;

	if (m_aiBonusAffinity.empty() || getOwnerINLINE() == NO_PLAYER)
	{
		return 0;
	}

	for (iI = 0; iI < (int)m_aiBonusAffinity.size(); iI++)
	{
		if (m_aiBonusAffinity[iI] != 0)
		{
			iStrength += m_aiBonusAffinity[iI] * GET_PLAYER(getOwnerINLINE()).getNumAvailableBonuses((BonusTypes)iI);
		}
	}

	return iStrength;
}

// BuildingCombatPercents of the promotions (added by Trait Workshop): for each promotion, the % of each item times the buildings
// of the owner (CvPlayer::getNumActiveBuildingsForCombat), capped by iBuildingCombatMaxPercent of the promotion; added up
// over the promotions. Worked out each time, so it follows the buildings at once
int CvUnit::getBuildingCombatPercent() const
{
	int iPercent = 0;
	int iPromotionPercent;
	int iMaxPercent;
	int iPromotion;
	int iI;

	if (m_iBuildingCombatCount <= 0 || getOwnerINLINE() == NO_PLAYER)
	{
		return 0;
	}

	for (iPromotion = 0; iPromotion < GC.getNumPromotionInfos(); iPromotion++)
	{
		if (!isHasPromotion((PromotionTypes)iPromotion))
		{
			continue;
		}

		CvPromotionInfo& kPromotion = GC.getPromotionInfo((PromotionTypes)iPromotion);
		if (!kPromotion.isBuildingCombat())
		{
			continue;
		}

		iPromotionPercent = 0;
		for (iI = 0; iI < kPromotion.getNumBuildingCombatPercents(); iI++)
		{
			iPromotionPercent += kPromotion.getBuildingCombatPercent(iI) * GET_PLAYER(getOwnerINLINE()).getNumActiveBuildingsForCombat((BuildingClassTypes)kPromotion.getBuildingCombatBuildingClass(iI),
				(SpecialBuildingTypes)kPromotion.getBuildingCombatSpecialBuilding(iI), kPromotion.isBuildingCombatStateReligion(iI));
		}

		iMaxPercent = kPromotion.getBuildingCombatMaxPercent();
		if (iMaxPercent >= 0 && iPromotionPercent > iMaxPercent)
		{
			iPromotionPercent = iMaxPercent;
		}

		iPercent += iPromotionPercent;
	}

	return iPercent;
}

// BonusCombatPercents of the promotions (added by Trait Workshop): for each promotion, the % of each bonus times the copies the
// owner has (in the trade network of the capital, CvPlayer::getNumAvailableBonuses: imports count), capped by
// iBonusCombatMaxPercent of the promotion (0: no cap); added up over the promotions. Worked out each time, so it follows the
// bonuses at once
int CvUnit::getBonusCombatPercent() const
{
	int iPercent = 0;
	int iPromotionPercent;
	int iPromotion;
	int iBonus;

	if (m_iBonusCombatCount <= 0 || getOwnerINLINE() == NO_PLAYER)
	{
		return 0;
	}

	for (iPromotion = 0; iPromotion < GC.getNumPromotionInfos(); iPromotion++)
	{
		if (!isHasPromotion((PromotionTypes)iPromotion))
		{
			continue;
		}

		CvPromotionInfo& kPromotion = GC.getPromotionInfo((PromotionTypes)iPromotion);
		if (!kPromotion.isBonusCombat())
		{
			continue;
		}

		iPromotionPercent = 0;
		for (iBonus = 0; iBonus < GC.getNumBonusInfos(); iBonus++)
		{
			if (kPromotion.getBonusCombatPercent(iBonus) != 0)
			{
				iPromotionPercent += kPromotion.getBonusCombatPercent(iBonus) * GET_PLAYER(getOwnerINLINE()).getNumAvailableBonuses((BonusTypes)iBonus);
			}
		}

		if (kPromotion.getBonusCombatMaxPercent() > 0 && iPromotionPercent > kPromotion.getBonusCombatMaxPercent())
		{
			iPromotionPercent = kPromotion.getBonusCombatMaxPercent();
		}

		iPercent += iPromotionPercent;
	}

	return iPercent;
}

// AttackFromTerrains / AttackFromFeatures of the promotions (added by Trait Workshop): the attack % of this unit attacking from
// pPlot. A peak counts as TERRAIN_PEAK (not its terrain), hills count as their terrain and TERRAIN_HILL, and the feature
// adds its own %
int CvUnit::getAttackFromPlotPercent(const CvPlot* pPlot) const
{
	TerrainTypes eHillTerrain;
	TerrainTypes ePeakTerrain;
	int iPercent = 0;
	int iPromotion;

	if (m_iAttackFromPlotCount <= 0 || pPlot == NULL)
	{
		return 0;
	}

	eHillTerrain = getHillTerrain();
	ePeakTerrain = getPeakTerrain();

	for (iPromotion = 0; iPromotion < GC.getNumPromotionInfos(); iPromotion++)
	{
		if (!isHasPromotion((PromotionTypes)iPromotion))
		{
			continue;
		}

		CvPromotionInfo& kPromotion = GC.getPromotionInfo((PromotionTypes)iPromotion);
		if (!kPromotion.isAttackFromPlot())
		{
			continue;
		}

		if (pPlot->isPeak())
		{
			iPercent += kPromotion.getAttackFromTerrainPercent(ePeakTerrain);
		}
		else
		{
			iPercent += kPromotion.getAttackFromTerrainPercent(pPlot->getTerrainType());
			if (pPlot->isHills())
			{
				iPercent += kPromotion.getAttackFromTerrainPercent(eHillTerrain);
			}
		}

		if (pPlot->getFeatureType() != NO_FEATURE)
		{
			iPercent += kPromotion.getAttackFromFeaturePercent(pPlot->getFeatureType());
		}
	}

	return iPercent;
}

// iWarWearinessCombatPercent of the promotions (added by Trait Workshop): combat % against the units of ePlayer, the percent of
// unhappiness the war weariness against it would cause (CvPlayer::getWarWearinessAngerPercentAgainst) times the % of the
// promotions, capped by their iWarWearinessCombatMaxPercent (0: no cap). The values are added up over the promotions
int CvUnit::getWarWearinessCombatModifier(PlayerTypes ePlayer) const
{
	int iModifier;

	if (m_iWarWearinessCombatPercent == 0 || getOwnerINLINE() == NO_PLAYER)
	{
		return 0;
	}

	iModifier = GET_PLAYER(getOwnerINLINE()).getWarWearinessAngerPercentAgainst(ePlayer) * m_iWarWearinessCombatPercent / 100;
	if (m_iWarWearinessCombatMaxPercent > 0 && iModifier > m_iWarWearinessCombatMaxPercent)
	{
		iModifier = m_iWarWearinessCombatMaxPercent;
	}

	return iModifier;
}

// iStrongerEnemyCombatPercent of the promotions (added by Trait Workshop): combat % against the units of ePlayer when ePlayer has
// more power than the owner (CvPlayer::getPower, the military power of the info screens). Not the barbarians
int CvUnit::getStrongerEnemyCombatModifier(PlayerTypes ePlayer) const
{
	if (m_iStrongerEnemyCombatPercent == 0 || getOwnerINLINE() == NO_PLAYER || ePlayer == NO_PLAYER || ePlayer == getOwnerINLINE())
	{
		return 0;
	}

	if (GET_PLAYER(ePlayer).isBarbarian() || GET_PLAYER(ePlayer).getTeam() == getTeam())
	{
		return 0;
	}

	return (GET_PLAYER(ePlayer).getPower() > GET_PLAYER(getOwnerINLINE()).getPower()) ? m_iStrongerEnemyCombatPercent : 0;
}

// iFormerMasterCombatPercent of the promotions (added by Trait Workshop): combat % against the units of ePlayer when its team is or
// was the master of the team of the owner (CvTeam::isMasterOrFormerMaster)
int CvUnit::getFormerMasterCombatModifier(PlayerTypes ePlayer) const
{
	if (m_iFormerMasterCombatPercent == 0 || getOwnerINLINE() == NO_PLAYER || ePlayer == NO_PLAYER || ePlayer == getOwnerINLINE())
	{
		return 0;
	}

	return GET_TEAM(getTeam()).isMasterOrFormerMaster(GET_PLAYER(ePlayer).getTeam()) ? m_iFormerMasterCombatPercent : 0;
}

// ConditionalCombat/iRevenge of the promotions (added by Trait Workshop): combat % against the units of ePlayer when ePlayer has
// ever conquered a city of the owner (CvPlayer::isCityConqueredBy, recorded by acquireCity)
int CvUnit::getRevengeCombatModifier(PlayerTypes ePlayer) const
{
	if (m_iRevengeCombatPercent == 0 || getOwnerINLINE() == NO_PLAYER || ePlayer == NO_PLAYER || ePlayer == getOwnerINLINE())
	{
		return 0;
	}

	return GET_PLAYER(getOwnerINLINE()).isCityConqueredBy(ePlayer) ? m_iRevengeCombatPercent : 0;
}

// ConditionalCombat/iFlatland of the promotions (added by Trait Workshop): combat % for a battle on pPlot, the plot that is attacked,
// for both sides as the hills modifiers of BtS
int CvUnit::getFlatlandCombatModifier(const CvPlot* pPlot) const
{
	return ((m_iFlatlandCombatPercent != 0 && pPlot != NULL && pPlot->isOpenFlatland()) ? m_iFlatlandCombatPercent : 0);
}

// ConditionalCombat/iFlatlandWithdrawal of the promotions (added by Trait Workshop): the withdrawal chance of an attack on
// pAttackedPlot. The promotions add to the chance of BtS on open flat land, up to MAX_WITHDRAWAL_PROBABILITY (the other sources can
// be above it). As in BtS there is no withdrawal for a land unit that attacks from the water
int CvUnit::getWithdrawalProbabilityAgainst(const CvPlot* pAttackedPlot) const
{
	int iProbability = withdrawalProbability();

	if (m_iFlatlandWithdrawal == 0 || pAttackedPlot == NULL || !pAttackedPlot->isOpenFlatland())
	{
		return iProbability;
	}

	if (getDomainType() == DOMAIN_LAND && plot()->isWater() && !canEnterImpassablePlot(plot()))
	{
		return iProbability;
	}

	return range(iProbability + m_iFlatlandWithdrawal, 0, std::max(iProbability, getRuleValue(TRAIT_RULE_MAX_WITHDRAWAL_PROBABILITY)));	// RuleChanges of the traits (changed by Trait Workshop)
}

// ConditionalCombat/iBarbarian of the promotions (added by Trait Workshop): combat % against the units of the barbarians, the animals too
int CvUnit::getBarbarianCombatModifier(PlayerTypes ePlayer) const
{
	return ((m_iBarbarianCombatPercent != 0 && ePlayer != NO_PLAYER && GET_PLAYER(ePlayer).isBarbarian()) ? m_iBarbarianCombatPercent : 0);
}

// BarbarianExperience/bNoCap of the promotions (added by Trait Workshop). As in BtS the limit is the one of the opponent
// (CvUnit::maxXPValue: barbarians and animals); with a promotion that removes it, the experience of this unit has no limit
int CvUnit::maxXPValueAgainst(const CvUnit* pOpponent) const
{
	int iMaxValue = pOpponent->maxXPValue();

	if (iMaxValue != MAX_INT && hasPromotionFlag(&CvPromotionInfo::isBarbarianNoXPCap))
	{
		return MAX_INT;
	}

	return iMaxValue;
}

// BarbarianExperience/bGreatGeneral of the promotions (added by Trait Workshop). BtS counts no fight with the barbarians (the
// animals too) for the great general points
bool CvUnit::isGreatGeneralCombatAgainst(const CvUnit* pOpponent) const
{
	return (!pOpponent->isBarbarian() || hasPromotionFlag(&CvPromotionInfo::isBarbarianGreatGeneral));
}

// CombatSpoils of the promotion ePromotion of this unit (added by Trait Workshop), for a victory over pLoser: iCapturePercent (once
// the team has CapturePrereqTech, if there is one), and iBarbarianCapturePercent against a barbarian
int CvUnit::getCapturePercent(PromotionTypes ePromotion, const CvUnit* pLoser) const
{
	const CvPromotionInfo& kPromotion = GC.getPromotionInfo(ePromotion);
	int iPercent = 0;

	if (kPromotion.getCapturePrereqTech() == NO_TECH || GET_TEAM(getTeam()).isHasTech((TechTypes)kPromotion.getCapturePrereqTech()))
	{
		iPercent += kPromotion.getCombatCapturePercent();
	}

	if (pLoser->isBarbarian())
	{
		iPercent += kPromotion.getBarbarianCapturePercent();
	}

	return iPercent;
}

// ConditionalCombat/TechGap of the promotions (added by Trait Workshop): combat % against the units of ePlayer when its team knows
// more technologies than the team of the owner. The technologies are counted twice: iPerTech is the % for each technology of
// the difference of their numbers; iPerTechCost is the % for each average technology of the difference of their research costs
// (the base costs of the XML, not CvTeam::getResearchCost, which changes with the handicap, the cities and the game speed). The
// average technology is the total cost of all the technologies / their number. iMax caps the total (0: no cap). The barbarians
// are a team like any other. A technology with no cost cannot be researched and is not counted
int CvUnit::getTechGapCombatModifier(PlayerTypes ePlayer) const
{
	int iNumTechs;
	int iTotalCost;
	int iOwnCount;
	int iEnemyCount;
	int iOwnCost;
	int iEnemyCost;
	int iCost;
	int iAverageCost;
	int iPercent;
	int iI;

	if ((m_iTechGapPerTech == 0 && m_iTechGapPerTechCost == 0) || getOwnerINLINE() == NO_PLAYER || ePlayer == NO_PLAYER || ePlayer == getOwnerINLINE())
	{
		return 0;
	}

	if (GET_PLAYER(ePlayer).getTeam() == getTeam())
	{
		return 0;
	}

	const CvTeam& kOwnTeam = GET_TEAM(getTeam());
	const CvTeam& kEnemyTeam = GET_TEAM(GET_PLAYER(ePlayer).getTeam());

	iNumTechs = 0;
	iTotalCost = 0;
	iOwnCount = 0;
	iEnemyCount = 0;
	iOwnCost = 0;
	iEnemyCost = 0;

	for (iI = 0; iI < GC.getNumTechInfos(); iI++)
	{
		iCost = GC.getTechInfo((TechTypes)iI).getResearchCost();

		if (iCost > 0)
		{
			iNumTechs++;
			iTotalCost += iCost;

			if (kOwnTeam.isHasTech((TechTypes)iI))
			{
				iOwnCount++;
				iOwnCost += iCost;
			}

			if (kEnemyTeam.isHasTech((TechTypes)iI))
			{
				iEnemyCount++;
				iEnemyCost += iCost;
			}
		}
	}

	if (iNumTechs == 0)
	{
		return 0;
	}

	iPercent = 0;

	if (iEnemyCount > iOwnCount)
	{
		iPercent += (iEnemyCount - iOwnCount) * m_iTechGapPerTech;
	}

	if (iEnemyCost > iOwnCost)
	{
		// the difference in hundredths of an average technology
		iAverageCost = std::max(1, iTotalCost / iNumTechs);
		iPercent += ((iEnemyCost - iOwnCost) * 100 / iAverageCost) * m_iTechGapPerTechCost / 100;
	}

	if (m_iTechGapMaxPercent > 0 && iPercent > m_iTechGapMaxPercent)
	{
		iPercent = m_iTechGapMaxPercent;
	}

	return iPercent;
}

// ConditionalCombat/iDefense of the promotions (added by Trait Workshop): combat % when this unit defends (CvUnit::maxCombatStr)
int CvUnit::getDefenseCombatPercent() const
{
	return m_iDefenseCombatPercent;
}

// AttitudeCombatPercents of the promotions (added by Trait Workshop): for each promotion, the % of each attitude times the AI
// players with that attitude toward the owner (CvPlayer::getAttitudeCombatCount, counted at the start of the turn of the
// owner and when a war is declared or peace is made), capped by iMaxPercent of the promotion; added up over the promotions
int CvUnit::getAttitudeCombatPercent() const
{
	int iPercent = 0;
	int iPromotionPercent;
	int iPromotion;
	int iAttitude;

	if (m_iAttitudeCombatCount <= 0 || getOwnerINLINE() == NO_PLAYER)
	{
		return 0;
	}

	const CvPlayer& kOwner = GET_PLAYER(getOwnerINLINE());
	for (iPromotion = 0; iPromotion < GC.getNumPromotionInfos(); iPromotion++)
	{
		if (!isHasPromotion((PromotionTypes)iPromotion))
		{
			continue;
		}

		CvPromotionInfo& kPromotion = GC.getPromotionInfo((PromotionTypes)iPromotion);
		if (!kPromotion.isAttitudeCombat())
		{
			continue;
		}

		iPromotionPercent = 0;
		for (iAttitude = 0; iAttitude < NUM_ATTITUDE_TYPES; iAttitude++)
		{
			iPromotionPercent += kPromotion.getAttitudeCombatPercent(iAttitude) * kOwner.getAttitudeCombatCount((AttitudeTypes)iAttitude);
		}

		if (kPromotion.getAttitudeCombatMaxPercent() >= 0)
		{
			iPromotionPercent = std::min(iPromotionPercent, kPromotion.getAttitudeCombatMaxPercent());
		}

		iPercent += iPromotionPercent;
	}

	return iPercent;
}

// ConditionalCombat/iAnarchy of the promotions (added by Trait Workshop): while the owner is in anarchy, so the existing units
// change at once
int CvUnit::getAnarchyCombatModifier() const
{
	if (m_iAnarchyCombatPercent == 0 || getOwnerINLINE() == NO_PLAYER || !GET_PLAYER(getOwnerINLINE()).isAnarchy())
	{
		return 0;
	}

	return m_iAnarchyCombatPercent;
}

// ConditionalCombat/iGoldenAge of the promotions (added by Trait Workshop): while the owner is in a golden age
int CvUnit::getGoldenAgeCombatModifier() const
{
	if (m_iGoldenAgeCombatPercent == 0 || getOwnerINLINE() == NO_PLAYER || !GET_PLAYER(getOwnerINLINE()).isGoldenAge())
	{
		return 0;
	}

	return m_iGoldenAgeCombatPercent;
}

// AttitudeCombatPercents of the promotions (added by Trait Workshop): the % of eAttitude of all the promotions times the AI players
// with the attitude, before the caps (for the combat odds)
int CvUnit::getAttitudeCombatPercentOf(AttitudeTypes eAttitude) const
{
	int iPercent = 0;
	int iPromotion;

	if (m_iAttitudeCombatCount <= 0 || getOwnerINLINE() == NO_PLAYER || GET_PLAYER(getOwnerINLINE()).getAttitudeCombatCount(eAttitude) == 0)
	{
		return 0;
	}

	for (iPromotion = 0; iPromotion < GC.getNumPromotionInfos(); iPromotion++)
	{
		if (isHasPromotion((PromotionTypes)iPromotion))
		{
			iPercent += GC.getPromotionInfo((PromotionTypes)iPromotion).getAttitudeCombatPercent(eAttitude);
		}
	}

	return iPercent * GET_PLAYER(getOwnerINLINE()).getAttitudeCombatCount(eAttitude);
}

// Encirclement of the promotions (added by Trait Workshop): around pCenter, the units of the team of this unit that can fight,
// are of the same domain and are not cargo, on each of the 8 plots but pFront (the plot of the enemy unit). The 3 plots on
// the far side from pFront are the rear, the other 4 the sides. Each unit gives iSidePercent or iRearPercent (added up
// over the promotions), counting up to iMaxUnitsPerPlot units on each plot (the largest over the promotions; -1: no
// limit). piSide and piRear, when given, get the two parts. Used for both attacking (pCenter: the defender's plot) and
// defending (pCenter: the plot of this unit)
int CvUnit::getEncirclementPercent(const CvPlot* pCenter, const CvPlot* pFront, int* piSide, int* piRear) const
{
	CLLNode<IDInfo>* pUnitNode;
	CvUnit* pLoopUnit;
	CvPlot* pLoopPlot;
	DirectionTypes eFront;
	int iSidePercent = 0;
	int iRearPercent = 0;
	int iMaxUnits = 0;
	bool bNoMaxUnits = false;
	int iSide = 0;
	int iRear = 0;
	int iCount;
	int iOffset;
	int iI;

	if (piSide != NULL)
	{
		*piSide = 0;
	}
	if (piRear != NULL)
	{
		*piRear = 0;
	}

	if (m_iEncirclementCount <= 0 || pCenter == NULL || pFront == NULL)
	{
		return 0;
	}

	if (stepDistance(pCenter->getX_INLINE(), pCenter->getY_INLINE(), pFront->getX_INLINE(), pFront->getY_INLINE()) != 1)
	{
		return 0;
	}

	for (iI = 0; iI < GC.getNumPromotionInfos(); iI++)
	{
		if (!isHasPromotion((PromotionTypes)iI))
		{
			continue;
		}

		CvPromotionInfo& kPromotion = GC.getPromotionInfo((PromotionTypes)iI);
		if (!kPromotion.isEncirclement())
		{
			continue;
		}

		iSidePercent += kPromotion.getEncirclementSidePercent();
		iRearPercent += kPromotion.getEncirclementRearPercent();
		if (kPromotion.getEncirclementMaxUnitsPerPlot() < 0)
		{
			bNoMaxUnits = true;
		}
		else
		{
			iMaxUnits = std::max(iMaxUnits, kPromotion.getEncirclementMaxUnitsPerPlot());
		}
	}

	if (!bNoMaxUnits && iMaxUnits <= 0)
	{
		return 0;
	}

	eFront = directionXY(pCenter, pFront);

	for (iI = 0; iI < NUM_DIRECTION_TYPES; iI++)
	{
		iOffset = (iI - eFront + NUM_DIRECTION_TYPES) % NUM_DIRECTION_TYPES;
		if (iOffset == 0)
		{
			continue;
		}

		pLoopPlot = plotDirection(pCenter->getX_INLINE(), pCenter->getY_INLINE(), (DirectionTypes)iI);
		if (pLoopPlot == NULL)
		{
			continue;
		}

		iCount = 0;
		pUnitNode = pLoopPlot->headUnitNode();
		while (pUnitNode != NULL && (bNoMaxUnits || iCount < iMaxUnits))
		{
			pLoopUnit = ::getUnit(pUnitNode->m_data);
			pUnitNode = pLoopPlot->nextUnitNode(pUnitNode);

			if (pLoopUnit != this && pLoopUnit->getTeam() == getTeam() && pLoopUnit->getDomainType() == getDomainType() && pLoopUnit->canFight() && !pLoopUnit->isCargo())
			{
				iCount++;
			}
		}

		// the 3 plots opposite to pFront (135 and 180 degrees away) are the rear
		if (iOffset >= 3 && iOffset <= 5)
		{
			iRear += iCount * iRearPercent;
		}
		else
		{
			iSide += iCount * iSidePercent;
		}
	}

	if (piSide != NULL)
	{
		*piSide = iSide;
	}
	if (piRear != NULL)
	{
		*piRear = iRear;
	}

	return (iSide + iRear);
}

// bChooseGoody of the promotions (added by Trait Workshop)
bool CvUnit::isChooseGoody() const
{
	return hasPromotionFlag(&CvPromotionInfo::isChooseGoody);
}

// ConditionalCombat/iCoastal of the promotions (added by Trait Workshop): on land beside an ocean (a port too), or in the shallow water of
// one. The plot of the unit, as iInBorders. Not for aircraft
int CvUnit::getCoastalCombatPercent() const
{
	CvPlot* pPlot = plot();

	if (m_iCoastalCombatPercent == 0 || pPlot == NULL || getDomainType() == DOMAIN_AIR)
	{
		return 0;
	}

	if (pPlot->isWater())
	{
		if (pPlot->getTerrainType() != (TerrainTypes)GC.getDefineINT("SHALLOW_WATER_TERRAIN") || pPlot->area()->getNumTiles() < GC.getMIN_WATER_SIZE_FOR_OCEAN())
		{
			return 0;
		}
	}
	else if (!pPlot->isCoastalLand(GC.getMIN_WATER_SIZE_FOR_OCEAN()))
	{
		return 0;
	}

	return m_iCoastalCombatPercent;
}

// bNoDamagePenalty of the promotions (added by Trait Workshop). Not for aircraft: their strength is airCurrCombatStr()
bool CvUnit::isNoDamagePenalty() const
{
	return (m_iNoDamagePenaltyCount > 0 && getDomainType() != DOMAIN_AIR);
}

// bTunnel: false to leave out the tunnels (isTunnelOnlyPlot)
bool CvUnit::canEnterImpassablePlot(const CvPlot* pPlot, bool bTunnel) const
{
	int iI;

	// Through a tunnel (added by Trait Workshop)
	if (bTunnel && canUseTunnel(pPlot))
	{
		return true;
	}

	// bMakesPassable of the improvement, on impassable and water plots, and the workers that can build it there and could not
	// get there otherwise (added by Trait Workshop). On water only from land, from such an improvement or the plot they are on, or a
	// worker of a civilization with polders would walk across the sea of its borders (isUnbuiltWaterStep does the same for the steps
	// of a path). Not canBuild(): it asks this function for the domain
	if (getDomainType() == DOMAIN_LAND && (pPlot->isImpassable() || pPlot->isWater()))
	{
		if (pPlot->isImprovementPassable())
		{
			return true;
		}

		if (workRate(true) > 0 && (!pPlot->isWater() || atPlot(pPlot) || (plot() != NULL && (!plot()->isWater() || plot()->isImprovementPassable()))))
		{
			for (iI = 0; iI < GC.getNumBuildInfos(); iI++)
			{
				// bTunnel too (added by Trait Workshop): the entrance is built on the peak. Human units build the ones with
				// bFromAdjacentPlot from the plot next to it
				if (hasBuild((BuildTypes)iI) && GC.getBuildInfo((BuildTypes)iI).getImprovement() != NO_IMPROVEMENT && (GC.getImprovementInfo((ImprovementTypes)GC.getBuildInfo((BuildTypes)iI).getImprovement()).isMakesPassable() || GC.getImprovementInfo((ImprovementTypes)GC.getBuildInfo((BuildTypes)iI).getImprovement()).isTunnel()) &&
					!(isHuman() && GC.getBuildInfo((BuildTypes)iI).isFromAdjacentPlot()))
				{
					if (GET_PLAYER(getOwnerINLINE()).canBuild(pPlot, (BuildTypes)iI))
					{
						return true;
					}
				}
			}
		}
	}

	return (getImpassablePlotPassageDamage(pPlot) >= 0);
}

// A step of this unit between two water plots without a bMakesPassable improvement, where only its work lets it in
// (canEnterImpassablePlot): not allowed, so the paths of the workers reach the middle of a lake over finished improvements only
// (added by Trait Workshop)
bool CvUnit::isUnbuiltWaterStep(const CvPlot* pFromPlot, const CvPlot* pToPlot) const
{
	if (getDomainType() != DOMAIN_LAND || !pFromPlot->isWater() || !pToPlot->isWater() || canMoveAllTerrain())
	{
		return false;
	}

	return (!pFromPlot->isImprovementPassable() && !pToPlot->isImprovementPassable() && getImpassablePlotPassageDamage(pToPlot) < 0);
}

// Shipwreck (added by Trait Workshop): the promotion of the unit with the longest Shipwreck/iRange (the first one on a tie), whose
// values all count; NO_PROMOTION if none has one
PromotionTypes CvUnit::getShipwreckPromotion() const
{
	PromotionTypes eBest = NO_PROMOTION;
	int iBestRange = 0;
	int iI;

	for (iI = 0; iI < GC.getNumPromotionInfos(); iI++)
	{
		if (isHasPromotion((PromotionTypes)iI) && GC.getPromotionInfo((PromotionTypes)iI).getShipwreckRange() > iBestRange)
		{
			iBestRange = GC.getPromotionInfo((PromotionTypes)iI).getShipwreckRange();
			eBest = (PromotionTypes)iI;
		}
	}

	return eBest;
}

// Shipwreck (added by Trait Workshop): whether this unit, the cargo of a lost ship, may wash ashore on pPlot. Land units: a land plot
// they could move into (not one passable only through a tunnel). Air units: a city or fort where they could be based, as when
// they rebase. Never an enemy city or a plot with a visible enemy unit. The plot of the ship counts: on a river or in a city
// it is land, and canMoveInto says no for the plot of the unit
bool CvUnit::canShipwreckInto(const CvPlot* pPlot) const
{
	if (pPlot->isEnemyCity(*this) || pPlot->isVisibleEnemyUnit(this))
	{
		return false;
	}

	if (getDomainType() == DOMAIN_LAND)
	{
		if (pPlot->isWater() || isTunnelOnlyPlot(pPlot))
		{
			return false;
		}

		return (atPlot(pPlot) || canMoveInto(pPlot, false, false, true));
	}

	if (getDomainType() == DOMAIN_AIR)
	{
		if (!pPlot->isFriendlyCity(*this, true))
		{
			return false;
		}

		if (atPlot(pPlot))
		{
			// countNumAirUnits leaves out the cargo
			return (m_pUnitInfo->getAirUnitCap() == 0 || pPlot->airUnitSpaceAvailable(getTeam()) > 0);
		}

		return canMoveInto(pPlot, false, false, true);
	}

	return false;
}

// Shipwreck (added by Trait Workshop): moves pCargo, carried by this ship that is being lost, to the nearest plot within the range of
// eShipwreck where it may wash ashore (canShipwreckInto): the fewest steps first, then a plot outside the territories at war
// with it, then the order of the loop (no random numbers). The ship's own plot is nearest. It keeps iHealthPercent of its
// hit points (at least 1) and cannot move this turn. False if there is no such plot: then it dies with the ship.
// The ship is still on its plot; CvUnit::kill calls this for each cargo unit before it kills the rest
bool CvUnit::shipwreckCargo(CvUnit* pCargo, PromotionTypes eShipwreck)
{
	const CvPromotionInfo& kShipwreck = GC.getPromotionInfo(eShipwreck);
	CvPlot* pLoopPlot;
	CvPlot* pBestPlot = NULL;
	int iRange = kShipwreck.getShipwreckRange();
	int iBestValue = MAX_INT;
	int iValue;
	int iPercent;
	int iHitPoints;
	int iDX;
	int iDY;

	if (pCargo->getDomainType() != DOMAIN_LAND && pCargo->getDomainType() != DOMAIN_AIR)
	{
		return false;
	}

	for (iDX = -iRange; iDX <= iRange; iDX++)
	{
		for (iDY = -iRange; iDY <= iRange; iDY++)
		{
			pLoopPlot = plotXY(getX_INLINE(), getY_INLINE(), iDX, iDY);

			if (pLoopPlot != NULL && pCargo->canShipwreckInto(pLoopPlot))
			{
				iValue = std::max(abs(iDX), abs(iDY)) * 2;

				if (pLoopPlot->isOwned() && atWar(pCargo->getTeam(), pLoopPlot->getTeam()))
				{
					iValue++;
				}

				if (iValue < iBestValue)
				{
					iBestValue = iValue;
					pBestPlot = pLoopPlot;
				}
			}
		}
	}

	if (pBestPlot == NULL)
	{
		return false;
	}

	if (pCargo->atPlot(pBestPlot))
	{
		pCargo->setTransportUnit(NULL);
	}
	else
	{
		pCargo->setXY(pBestPlot->getX_INLINE(), pBestPlot->getY_INLINE());
	}

	iPercent = kShipwreck.getShipwreckHealthPercent();
	if (iPercent > 0 && iPercent < 100)
	{
		iHitPoints = std::max(1, (pCargo->currHitPoints() * iPercent) / 100);
		pCargo->setDamage(pCargo->maxHitPoints() - iHitPoints);
	}

	pCargo->finishMoves();

	return true;
}

// iGoldenAgeAdvantageCombatPercent of the promotions (added by Trait Workshop): against the units of ePlayer, when the owner of this
// unit is in a golden age and ePlayer is not (barbarians are never in one)
int CvUnit::getGoldenAgeAdvantageCombatModifier(PlayerTypes ePlayer) const
{
	if (ePlayer == NO_PLAYER || !GET_PLAYER(getOwnerINLINE()).isGoldenAge() || GET_PLAYER(ePlayer).isGoldenAge())
	{
		return 0;
	}

	return sumPromotionValues(&CvPromotionInfo::getGoldenAgeAdvantageCombatPercent);
}

// iOtherReligionCombatPercent of the promotions (added by Trait Workshop): against the units of ePlayer, when the owner of this
// unit has a state religion and ePlayer does not have the same one (no state religion is another one: barbarians too)
int CvUnit::getOtherReligionCombatModifier(PlayerTypes ePlayer) const
{
	ReligionTypes eReligion;

	if (m_iOtherReligionCombatPercent == 0 || ePlayer == NO_PLAYER)
	{
		return 0;
	}

	eReligion = GET_PLAYER(getOwnerINLINE()).getStateReligion();
	if (eReligion == NO_RELIGION || GET_PLAYER(ePlayer).getStateReligion() == eReligion)
	{
		return 0;
	}

	return m_iOtherReligionCombatPercent;
}

// ConditionalCombat/CivicCombatPercents of the promotions (added by Trait Workshop): against the units of ePlayer, for each civic of the
// list ePlayer has adopted (or one that replaces it, isCivicOrReplacing). bNotOwnCivic: not while the owner of this unit has it too.
// The barbarians, and with them the units that hide their nationality (getCombatOwner), have no government. Worked out each time, so it
// follows a revolution at once
int CvUnit::getCivicCombatModifier(PlayerTypes ePlayer) const
{
	int iPercent = 0;
	int iPromotion;
	int iI;

	if (m_iCivicCombatCount <= 0 || getOwnerINLINE() == NO_PLAYER || ePlayer == NO_PLAYER || GET_PLAYER(ePlayer).isBarbarian())
	{
		return 0;
	}

	for (iPromotion = 0; iPromotion < GC.getNumPromotionInfos(); iPromotion++)
	{
		if (!isHasPromotion((PromotionTypes)iPromotion))
		{
			continue;
		}

		const CvPromotionInfo& kPromotion = GC.getPromotionInfo((PromotionTypes)iPromotion);
		for (iI = 0; iI < kPromotion.getNumCivicCombats(); iI++)
		{
			CivicTypes eCivic = (CivicTypes)kPromotion.getCivicCombatCivic(iI);

			if (GET_PLAYER(ePlayer).isCivicOrReplacing(eCivic) &&
				!(kPromotion.isCivicCombatNotOwnCivic(iI) && GET_PLAYER(getOwnerINLINE()).isCivicOrReplacing(eCivic)))
			{
				iPercent += kPromotion.getCivicCombatPercent(iI);
			}
		}
	}

	return iPercent;
}

// iStateReligionCityAttack of the promotions (added by Trait Workshop): attacking a city that has the state religion of the owner
int CvUnit::getStateReligionCityAttackModifier(const CvCity* pCity) const
{
	ReligionTypes eReligion;

	if (m_iStateReligionCityAttack == 0 || pCity == NULL)
	{
		return 0;
	}

	eReligion = GET_PLAYER(getOwnerINLINE()).getStateReligion();
	if (eReligion == NO_RELIGION || !pCity->isHasReligion(eReligion))
	{
		return 0;
	}

	return m_iStateReligionCityAttack;
}

// ConditionalCombat/iConqueredCityAttack of the promotions (added by Trait Workshop): attacking a city whose owner is not its
// original owner (a city someone took from its founder), also when the attacker is the original owner
int CvUnit::getConqueredCityAttackModifier(const CvCity* pCity) const
{
	if (m_iConqueredCityAttack == 0 || pCity == NULL || pCity->getOriginalOwner() == pCity->getOwnerINLINE())
	{
		return 0;
	}

	return m_iConqueredCityAttack;
}

// bFromAdjacentPlot of the builds (added by Trait Workshop): a land unit of a human, which does not enter the water for the
// work, builds a bMakesPassable improvement (a chinampa) on a water plot next to it. An automated worker does not (the AI works
// on its own plot)
bool CvUnit::canBuildFromShore(const CvPlot* pPlot, BuildTypes eBuild) const
{
	ImprovementTypes eImprovement = (ImprovementTypes)GC.getBuildInfo(eBuild).getImprovement();

	return (getDomainType() == DOMAIN_LAND && isHuman() && !isAutomated() && pPlot->isWater() && GC.getBuildInfo(eBuild).isFromAdjacentPlot() &&
		eImprovement != NO_IMPROVEMENT && GC.getImprovementInfo(eImprovement).isMakesPassable() &&
		stepDistance(getX_INLINE(), getY_INLINE(), pPlot->getX_INLINE(), pPlot->getY_INLINE()) <= 1);
}

// A great general can share its experience with the unit, and a goody hut can give it some. Not with bNoGrantedExperience (added by
// Trait Workshop): without it, one great general alone with a unit that cannot fight would give it all of its experience
bool CvUnit::canBeGivenExperience() const
{
	return (!m_pUnitInfo->isNoGrantedExperience() && canAcquirePromotionAny());
}

// EraCombats and bAttackOnlyInOwnBorders (added by Trait Workshop)
void CvGameTextMgr::setUnitHelpGuard(CvWStringBuffer& szString, UnitTypes eUnit)
{
	const CvUnitInfo& kUnit = GC.getUnitInfo(eUnit);
	int iI;

	if (kUnit.isAnyEraCombat())
	{
		CvWString szList;

		for (iI = 0; iI < GC.getNumEraInfos(); iI++)
		{
			if (kUnit.getEraCombat(iI) > 0)
			{
				if (!szList.empty())
				{
					szList += L", ";
				}
				szList += CvWString::format(L"%s %d", GC.getEraInfo((EraTypes)iI).getDescription(), kUnit.getEraCombat(iI));
			}
		}

		szString.append(NEWLINE);
		szString.append(gDLL->getText("TXT_KEY_UNIT_ERA_COMBAT", szList.GetCString()));
	}
	if (kUnit.isAttackOnlyInOwnBorders())
	{
		szString.append(NEWLINE);
		szString.append(gDLL->getText("TXT_KEY_UNIT_ATTACK_ONLY_IN_BORDERS"));
	}
	if (kUnit.isNoGrantedExperience())	// added by Trait Workshop
	{
		szString.append(NEWLINE);
		szString.append(gDLL->getText("TXT_KEY_UNIT_NO_GRANTED_EXPERIENCE"));
	}
}

// iRiverCrossingDamagePercent of the promotions (added by Trait Workshop). The unit does not die: it is in the middle of a
// group move here.
void CvUnit::doMoveEffects(const CvPlot* pOldPlot, CvPlot* pPlot)
{
	if (pOldPlot->isRiverCrossing(directionXY(pOldPlot, pPlot)))
	{
		int iRiverDamage = (maxHitPoints() * getRiverCrossingDamagePercent()) / 100;

		iRiverDamage = std::min(iRiverDamage, maxHitPoints() - 1 - getDamage());
		if (iRiverDamage > 0)
		{
			changeDamage(iRiverDamage, NO_PLAYER);
		}
	}

	// bRemoveFeature of ImpassablePlotPassages (added by Trait Workshop): as an icebreaker. Other units on the feature may have
	// to leave (land units on the ice).
	if (isImpassablePlotPassageRemoveFeature(pPlot))
	{
		pPlot->setFeatureType(NO_FEATURE);
		pPlot->verifyUnitValidPlot();
	}
}

// iPillageHealPercent of the promotions (added by Trait Workshop): each pillage heals this % of the maximum hit points
void CvUnit::doPillagePromotions(const CvPlot* pPlot, ImprovementTypes eTempImprovement)
{
	int iPillageHeal = (sumPromotionValues(&CvPromotionInfo::getPillageHealPercent) * maxHitPoints()) / 100;
	if (iPillageHeal > 0 && getDamage() > 0)
	{
		changeDamage(-std::min(iPillageHeal, getDamage()));
	}

	// iPillageExperience of the promotions (added by Trait Workshop): each pillage of an improvement (not of a route) outside the
	// territory of our team gives this experience. Not combat experience: no great general points, no Leadership
	if (eTempImprovement != NO_IMPROVEMENT && pPlot->getTeam() != getTeam())
	{
		int iPillageExperience = sumPromotionValues(&CvPromotionInfo::getPillageExperience);
		if (iPillageExperience > 0)
		{
			changeExperience(iPillageExperience);
			testPromotionReady();
		}
	}
}

// PyOnPillage of the traits of the pillager and PyOnPillaged of the traits of the owner of the plot (added by Trait Workshop)
void CvUnit::doPillageEvents(CvPlot* pPlot, ImprovementTypes eTempImprovement, RouteTypes eTempRoute)
{
	GET_PLAYER(getOwnerINLINE()).doTraitPythonHook(TRAIT_PYHOOK_PILLAGE, CvTraitHookArgs().addUnit(this).addInt(eTempImprovement).addInt(eTempRoute).addInt(pPlot->getOwnerINLINE()));
	if (pPlot->getOwnerINLINE() != NO_PLAYER && pPlot->getOwnerINLINE() != getOwnerINLINE())
	{
		GET_PLAYER(pPlot->getOwnerINLINE()).doTraitPythonHook(TRAIT_PYHOOK_PILLAGED, CvTraitHookArgs().addPlot(pPlot).addInt(eTempImprovement).addInt(eTempRoute).addInt(getOwnerINLINE()));
	}

	// OnPillage and OnPillaged of the improvement, then OnPillage of the unit and its promotions (added by Trait Workshop)
	if (doImprovementPillageEvents(eTempImprovement, pPlot))
	{
		doUnitEvent(UNIT_EVENT_PILLAGE, CvTraitHookArgs().addUnit(this).addPlot(pPlot).addInt(eTempImprovement).addInt(eTempRoute).addInt(pPlot->getOwnerINLINE()));
	}
}

// iGoldenAgeLandMovesChange / iGoldenAgeSeaMovesChange of the traits of the owner (added by Trait Workshop). The moves used are
// counted, so this counts from the start of the golden age to its end, also in the middle of a turn
int CvUnit::getTraitMoves(int iMoves) const
{
	if (m_pUnitInfo->getMoves() > 0 && GET_PLAYER(getOwnerINLINE()).isGoldenAge())
	{
		iMoves += GET_PLAYER(getOwnerINLINE()).getGoldenAgeMovesChange(getDomainType());
	}

	// iLandMovesChange / iSeaMovesChange of the traits of the owner (added by Trait Workshop), never below one move
	if (m_pUnitInfo->getMoves() > 0)
	{
		int iTraitMoves = GET_PLAYER(getOwnerINLINE()).getTraitMovesChange(getDomainType());
		if (iTraitMoves != 0)
		{
			iMoves = std::max(1, iMoves + iTraitMoves);
		}
	}

	return iMoves;
}

// The modifiers of the promotions added by Trait Workshop in a combat where this unit is attacked by pAttacker on pAttackedPlot
// (a part of maxCombatStr)
int CvUnit::getAttackedCombatModifier(const CvUnit* pAttacker, const CvPlot* pAttackedPlot) const
{
	int iTempModifier = 0;

	iTempModifier += getOtherReligionCombatModifier(pAttacker->getOwnerINLINE());
	iTempModifier -= pAttacker->getOtherReligionCombatModifier(getOwnerINLINE());

	// iGoldenAgeAdvantageCombatPercent of the promotions of both units (added by Trait Workshop)
	iTempModifier += getGoldenAgeAdvantageCombatModifier(pAttacker->getOwnerINLINE());
	iTempModifier -= pAttacker->getGoldenAgeAdvantageCombatModifier(getOwnerINLINE());

	// ConditionalCombat/iDefense of the promotions of this unit, the defender (added by Trait Workshop)
	iTempModifier += getDefenseCombatPercent();

	// Encirclement of the promotions of this unit, the defender: its units around itself (added by Trait Workshop)
	iTempModifier += getEncirclementPercent(pAttackedPlot, pAttacker->plot());

	// ConditionalCombat/Facing of the promotions of this unit, the defender: the side it is attacked on (added by Trait Workshop)
	iTempModifier += getFacingCombatPercent(pAttacker->plot());

	// ConditionalCombat/iRevenge of the promotions of both units (added by Trait Workshop)
	iTempModifier += getRevengeCombatModifier(pAttacker->getOwnerINLINE());
	iTempModifier -= pAttacker->getRevengeCombatModifier(getOwnerINLINE());

	// ConditionalCombat/iJustWar of the promotions of both units (added by Trait Workshop)
	iTempModifier += getJustWarCombatModifier(pAttacker->getCombatOwner(getTeam(), pAttackedPlot));
	iTempModifier -= pAttacker->getJustWarCombatModifier(getCombatOwner(pAttacker->getTeam(), pAttackedPlot));

	// iWarWearinessCombatPercent and iStrongerEnemyCombatPercent of the promotions of both units (added by Trait Workshop)
	iTempModifier += getWarWearinessCombatModifier(pAttacker->getOwnerINLINE());
	iTempModifier -= pAttacker->getWarWearinessCombatModifier(getOwnerINLINE());
	iTempModifier += getStrongerEnemyCombatModifier(pAttacker->getOwnerINLINE());
	iTempModifier -= pAttacker->getStrongerEnemyCombatModifier(getOwnerINLINE());

	// iFormerMasterCombatPercent of the promotions of both units (added by Trait Workshop)
	iTempModifier += getFormerMasterCombatModifier(pAttacker->getOwnerINLINE());
	iTempModifier -= pAttacker->getFormerMasterCombatModifier(getOwnerINLINE());

	// ConditionalCombat/TechGap of the promotions of both units (added by Trait Workshop)
	iTempModifier += getTechGapCombatModifier(pAttacker->getOwnerINLINE());
	iTempModifier -= pAttacker->getTechGapCombatModifier(getOwnerINLINE());

	// ConditionalCombat/CivicCombatPercents of the promotions of both units (added by Trait Workshop)
	iTempModifier += getCivicCombatModifier(pAttacker->getCombatOwner(getTeam(), pAttackedPlot));
	iTempModifier -= pAttacker->getCivicCombatModifier(getCombatOwner(pAttacker->getTeam(), pAttackedPlot));

	// ConditionalCombat/iBarbarian of the promotions of both units (added by Trait Workshop)
	iTempModifier += getBarbarianCombatModifier(pAttacker->getOwnerINLINE());
	iTempModifier -= pAttacker->getBarbarianCombatModifier(getOwnerINLINE());

	return iTempModifier;
}

// ConditionalCombat/iCoastal of the promotions (added by Trait Workshop)
int CvUnit::getConditionalCombatPercent() const
{
	int iPercent = 0;

	iPercent += getCoastalCombatPercent();

	// BuildingCombatPercents of the promotions (added by Trait Workshop)
	iPercent += getBuildingCombatPercent();

	// BonusCombatPercents of the promotions (added by Trait Workshop)
	iPercent += getBonusCombatPercent();

	// ConditionalCombat/iAnarchy and iGoldenAge of the promotions (added by Trait Workshop)
	iPercent += getAnarchyCombatModifier();
	iPercent += getGoldenAgeCombatModifier();

	// AttitudeCombatPercents of the promotions (added by Trait Workshop)
	iPercent += getAttitudeCombatPercent();

	// Presences/iCombatPercent of the promotions of the units in the cities nearby (added by Trait Workshop)
	iPercent += getPresenceCombatPercent();

	return iPercent;
}

// The part of setHasPromotion for the tags added by Trait Workshop
void CvUnit::processPromotionTraitWorkshop(PromotionTypes eIndex, int iChange, bool bNewValue)
{
	int iI;

	m_iCombatPercentInBorders += GC.getPromotionInfo(eIndex).getCombatPercentInBorders() * iChange;
	m_iCombatPercentOverseas += GC.getPromotionInfo(eIndex).getCombatPercentOverseas() * iChange;
	m_iCombatPercentForeignTerritory += GC.getPromotionInfo(eIndex).getCombatPercentForeignTerritory() * iChange;	// added by Trait Workshop
	m_iFlatlandCombatPercent += GC.getPromotionInfo(eIndex).getFlatlandCombatPercent() * iChange;	// added by Trait Workshop
	m_iFlatlandWithdrawal += GC.getPromotionInfo(eIndex).getFlatlandWithdrawal() * iChange;	// added by Trait Workshop
	m_iCoastalCombatPercent += GC.getPromotionInfo(eIndex).getCoastalCombatPercent() * iChange;	// added by Trait Workshop
	m_iBarbarianCombatPercent += GC.getPromotionInfo(eIndex).getBarbarianCombatPercent() * iChange;	// added by Trait Workshop
	m_iOtherReligionCombatPercent += GC.getPromotionInfo(eIndex).getOtherReligionCombatPercent() * iChange;
	m_iStateReligionCityAttack += GC.getPromotionInfo(eIndex).getStateReligionCityAttack() * iChange;
	m_iConqueredCityAttack += GC.getPromotionInfo(eIndex).getConqueredCityAttack() * iChange;
	m_iRivalTerritoryCount += (GC.getPromotionInfo(eIndex).isRivalTerritory() ? iChange : 0);
	m_iRiverNavigationCount += (GC.getPromotionInfo(eIndex).isRiverNavigation() ? iChange : 0);
	m_iRiverAttackCount += (GC.getPromotionInfo(eIndex).isRiverAttack() ? iChange : 0);
	m_iForcedLaborCount += (GC.getPromotionInfo(eIndex).isForcedLabor() ? iChange : 0);
	m_iConstructionCount += (GC.getPromotionInfo(eIndex).isConstruction() ? iChange : 0);
	m_iConstructionWorkRate += GC.getPromotionInfo(eIndex).getConstructionWorkRate() * iChange;
	m_iFreeEmbarkCount += (GC.getPromotionInfo(eIndex).isFreeEmbark() ? iChange : 0);
	m_iBuildingCombatCount += (GC.getPromotionInfo(eIndex).isBuildingCombat() ? iChange : 0);
	m_iEncirclementCount += (GC.getPromotionInfo(eIndex).isEncirclement() ? iChange : 0);
	if (GC.getPromotionInfo(eIndex).isFacing())
	{
		updateFacingPromotions();
	}
	m_iBonusCombatCount += (GC.getPromotionInfo(eIndex).isBonusCombat() ? iChange : 0);
	m_iCivicCombatCount += (GC.getPromotionInfo(eIndex).isCivicCombat() ? iChange : 0);
	m_iAttackFromPlotCount += (GC.getPromotionInfo(eIndex).isAttackFromPlot() ? iChange : 0);
	m_iWarWearinessCombatPercent += GC.getPromotionInfo(eIndex).getWarWearinessCombatPercent() * iChange;
	m_iWarWearinessCombatMaxPercent += GC.getPromotionInfo(eIndex).getWarWearinessCombatMaxPercent() * iChange;
	m_iStrongerEnemyCombatPercent += GC.getPromotionInfo(eIndex).getStrongerEnemyCombatPercent() * iChange;
	m_iFormerMasterCombatPercent += GC.getPromotionInfo(eIndex).getFormerMasterCombatPercent() * iChange;
	m_iRevengeCombatPercent += GC.getPromotionInfo(eIndex).getRevengeCombatPercent() * iChange;
	m_iJustWarCombatPercent += GC.getPromotionInfo(eIndex).getJustWarCombatPercent() * iChange;	// added by Trait Workshop
	m_iDefenseCombatPercent += GC.getPromotionInfo(eIndex).getDefenseCombatPercent() * iChange;
	m_iTechGapPerTech += GC.getPromotionInfo(eIndex).getTechGapPerTech() * iChange;
	m_iTechGapPerTechCost += GC.getPromotionInfo(eIndex).getTechGapPerTechCost() * iChange;
	m_iTechGapMaxPercent += GC.getPromotionInfo(eIndex).getTechGapMaxPercent() * iChange;
	m_iAttitudeCombatCount += (GC.getPromotionInfo(eIndex).isAttitudeCombat() ? iChange : 0);
	m_iPresenceCount += (GC.getPromotionInfo(eIndex).isPresence() ? iChange : 0);
	m_iAnarchyCombatPercent += GC.getPromotionInfo(eIndex).getAnarchyCombatPercent() * iChange;
	m_iGoldenAgeCombatPercent += GC.getPromotionInfo(eIndex).getGoldenAgeCombatPercent() * iChange;
	m_iNoDamagePenaltyCount += (GC.getPromotionInfo(eIndex).isNoDamagePenalty() ? iChange : 0);

	// bAIControl (added by Trait Workshop): the unit leaves its group, as the AI moves it alone
	m_iAIControlCount += (GC.getPromotionInfo(eIndex).isAIControl() ? iChange : 0);
	if (GC.getPromotionInfo(eIndex).isAIControl() && bNewValue && getGroup() != NULL && getGroup()->getNumUnits() > 1)
	{
		joinGroup(NULL);
	}

	m_iMoveStopCount += (GC.getPromotionInfo(eIndex).hasMoveStop() ? iChange : 0);

	// BonusAffinities (added by Trait Workshop)
	for (iI = 0; iI < GC.getNumBonusInfos(); iI++)
	{
		changeBonusAffinity((BonusTypes)iI, GC.getPromotionInfo(eIndex).getBonusAffinity(iI) * iChange);
	}

	// bHiddenNationality (added by Trait Workshop, as FFH2). A unit that shows or hides its nationality stops blockading first (the
	// blockade counts its enemies) and leaves its group (the units of a group all hide it or all show it)
	if (GC.getPromotionInfo(eIndex).isHiddenNationality())
	{
		bool bOldHidden = isHiddenNationality();
		bool bNewHidden = (m_pUnitInfo->isHiddenNationality() || (m_iHiddenNationalityCount + iChange > 0));
		if (bOldHidden != bNewHidden && isBlockading())
		{
			setBlockading(false);
		}
		m_iHiddenNationalityCount += iChange;
		CvPlot::resetUnitIndex();	// the unit is counted in another slot (CvSpeed.cpp)
		if (bOldHidden != isHiddenNationality() && getGroup() != NULL && getGroup()->getNumUnits() > 1)
		{
			joinGroup(NULL, true);
		}
	}
}

// Ships that can all sail up the river into the plot (bRiverNavigation, added by Trait Workshop) go there with their cargo
// instead of landing it, unless an enemy unit is there (ships do not attack land units)
bool CvSelectionGroup::canAllSailInto(const CvPlot* pPlot) const
{
	if (!pPlot->isVisibleEnemyUnit(getHeadOwner()))
	{
		bool bAllSail = (getNumUnits() > 0);
		CLLNode<IDInfo>* pUnitNode = headUnitNode();
		while (pUnitNode != NULL && bAllSail)
		{
			CvUnit* pLoopUnit = ::getUnit(pUnitNode->m_data);
			pUnitNode = nextUnitNode(pUnitNode);
			if (!pLoopUnit->canSailOnRiver(pPlot))
			{
				bAllSail = false;
			}
		}

		if (bAllSail)
		{
			return true;
		}
	}

	return false;
}
