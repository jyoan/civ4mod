// CvBarbarianAllies.cpp (added by Trait Workshop)
//
// The Barbarian node of the traits: a civilization allied with the barbarians (CvTeam::isBarbarianAlly) and what the
// alliance does: the peace, the sight and the healing, the barbarian units that gather near it or join it
// (CvUnitAI::AI_barbGather, CvUnit::joinPlayer), the cities it hands over to them (CvPlayer::handOverToBarbarians) and
// the military techs and the bonuses it shares with them.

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
#include "CvDefines.h"
#include "CvTeam.h"
#include "CvUnit.h"
#include "CvCity.h"
#include "FAStarNode.h"
#include "CvUnitAI.h"

// Barbarian/bHandOverCities (added by Trait Workshop): AI_isHandOverCity
#define HAND_OVER_CITY_POPULATION	(4)
#define HAND_OVER_CITY_DISTANCE		(8)

// Barbarian/bHandOverCities of the traits (added by Trait Workshop): whether the city can be handed to the barbarians
bool CvPlayer::canHandOverToBarbarians(const CvCity* pCity) const
{
	return ((pCity != NULL) && (pCity->getOwnerINLINE() == getID()) && GET_TEAM(getTeam()).isBarbarianHandOver() &&
		GET_PLAYER(BARBARIAN_PLAYER).isAlive());
}

// Barbarian/bHandOverCities of the traits (added by Trait Workshop): the city becomes a barbarian city the way a gift does (the
// buildings, the revolt, the culture around it), and gets the defenders of a city the barbarians found
void CvPlayer::handOverToBarbarians(CvCity* pCity)
{
	CvWString szBuffer;
	CvPlot* pPlot;
	CvCity* pNewCity;

	if (!canHandOverToBarbarians(pCity))
	{
		return;
	}

	pPlot = pCity->plot();

	szBuffer = gDLL->getText("TXT_KEY_MISC_CITY_HANDED_TO_BARBARIANS", pCity->getNameKey());
	gDLL->getInterfaceIFace()->addMessage(getID(), true, GC.getEVENT_MESSAGE_TIME(), szBuffer, NULL, MESSAGE_TYPE_MAJOR_EVENT, ARTFILEMGR.getInterfaceArtInfo("WORLDBUILDER_CITY_EDIT")->getPath(), (ColorTypes)GC.getInfoTypeForString("COLOR_GREEN"), pPlot->getX_INLINE(), pPlot->getY_INLINE(), true, true);

	GET_PLAYER(BARBARIAN_PLAYER).acquireCity(pCity, false, true, true);	// deletes pCity

	pNewCity = pPlot->getPlotCity();
	if (pNewCity != NULL)
	{
		GET_PLAYER(BARBARIAN_PLAYER).initBarbarianDefenders(pNewCity);
	}
}

// The defenders of a new barbarian city (moved out of found(), added by Trait Workshop): iBarbarianDefenders of the handicap
void CvPlayer::initBarbarianDefenders(CvCity* pCity)
{
	UnitTypes eDefenderUnit;
	int iI;

	eDefenderUnit = pCity->AI_bestUnitAI(UNITAI_CITY_DEFENSE);

	if (eDefenderUnit == NO_UNIT)
	{
		eDefenderUnit = pCity->AI_bestUnitAI(UNITAI_ATTACK);
	}

	if (eDefenderUnit != NO_UNIT)
	{
		for (iI = 0; iI < GC.getHandicapInfo(GC.getGameINLINE().getHandicapType()).getBarbarianInitialDefenders(); iI++)
		{
			initUnit(eDefenderUnit, pCity->getX_INLINE(), pCity->getY_INLINE(), UNITAI_CITY_DEFENSE);
		}
	}
}

// Barbarian/bUnitsJoin of the traits (added by Trait Workshop): the barbarian units in the lands of this player join it, at the
// start of its turn. Not the animals, nor the units carrying or carried
void CvPlayer::doBarbarianUnitsJoin()
{
	CvWString szBuffer;
	std::vector<int> aiUnits;
	CvUnit* pLoopUnit;
	CvUnit* pNewUnit;
	int iLoop;
	uint iI;

	if (!GET_TEAM(getTeam()).isBarbarianUnitsJoin())
	{
		return;
	}

	// The IDs first: a unit that joins leaves the list
	for (pLoopUnit = GET_PLAYER(BARBARIAN_PLAYER).firstUnit(&iLoop); pLoopUnit != NULL; pLoopUnit = GET_PLAYER(BARBARIAN_PLAYER).nextUnit(&iLoop))
	{
		if (pLoopUnit->plot() != NULL && pLoopUnit->plot()->getOwnerINLINE() == getID() && !pLoopUnit->isDelayedDeath() &&
			!pLoopUnit->isAnimal() && !pLoopUnit->isCargo() && !pLoopUnit->hasCargo())
		{
			aiUnits.push_back(pLoopUnit->getID());
		}
	}

	for (iI = 0; iI < aiUnits.size(); iI++)
	{
		pLoopUnit = GET_PLAYER(BARBARIAN_PLAYER).getUnit(aiUnits[iI]);
		if (pLoopUnit == NULL)
		{
			continue;
		}

		pNewUnit = pLoopUnit->joinPlayer(getID());
		if (pNewUnit != NULL)
		{
			szBuffer = gDLL->getText("TXT_KEY_MISC_BARBARIAN_JOINED", pNewUnit->getNameKey());
			gDLL->getInterfaceIFace()->addMessage(getID(), false, GC.getEVENT_MESSAGE_TIME(), szBuffer, "AS2D_UNITGIFTED", MESSAGE_TYPE_INFO, pNewUnit->getButton(), (ColorTypes)GC.getInfoTypeForString("COLOR_GREEN"), pNewUnit->getX_INLINE(), pNewUnit->getY_INLINE(), true, true);
		}
	}
}

// Barbarian/iGatherRange of the traits (added by Trait Workshop)
int CvPlayer::getBarbarianGatherRange() const
{
	return sumTraitValues(&CvTraitInfo::getBarbarianGatherRange);
}

// Barbarian/bShareMilitaryTech of the traits (added by Trait Workshop): at the start of the turn, the techs of the team that a
// military unit of the barbarians needs (its techs and the techs to use its resources) go to the barbarians
void CvPlayer::doBarbarianTechShare()
{
	CvWString szBuffer;
	std::vector<bool> abMilitary(GC.getNumTechInfos(), false);
	std::vector<int> aiBonuses;
	TechTypes eTech;
	UnitTypes eUnit;
	int iI, iJ;
	uint iK;

	if (!hasTraitFlag(&CvTraitInfo::isBarbarianShareMilitaryTech) || GET_TEAM(getTeam()).isAtWar(BARBARIAN_TEAM))
	{
		return;
	}

	for (iI = 0; iI < GC.getNumUnitClassInfos(); iI++)
	{
		eUnit = (UnitTypes)GET_PLAYER(BARBARIAN_PLAYER).getCivilizationUnit(iI);
		if (eUnit == NO_UNIT)
		{
			continue;
		}

		// Combat units that can be built: no nukes, no animals
		const CvUnitInfo& kUnit = GC.getUnitInfo(eUnit);
		if ((kUnit.getCombat() <= 0 && kUnit.getAirCombat() <= 0) || kUnit.getNukeRange() != -1 || kUnit.getProductionCost() < 0 || kUnit.isAnimal())
		{
			continue;
		}

		if (kUnit.getPrereqAndTech() != NO_TECH)
		{
			abMilitary[kUnit.getPrereqAndTech()] = true;
		}
		for (iJ = 0; iJ < GC.getNUM_UNIT_AND_TECH_PREREQS(); iJ++)
		{
			if (kUnit.getPrereqAndTechs(iJ) != NO_TECH)
			{
				abMilitary[kUnit.getPrereqAndTechs(iJ)] = true;
			}
		}

		aiBonuses.clear();
		aiBonuses.push_back(kUnit.getPrereqAndBonus());
		for (iJ = 0; iJ < GC.getNUM_UNIT_PREREQ_OR_BONUSES(); iJ++)
		{
			aiBonuses.push_back(kUnit.getPrereqOrBonuses(iJ));
		}
		for (iK = 0; iK < aiBonuses.size(); iK++)
		{
			if (aiBonuses[iK] == NO_BONUS)
			{
				continue;
			}

			const CvBonusInfo& kBonus = GC.getBonusInfo((BonusTypes)aiBonuses[iK]);
			if (kBonus.getTechReveal() != NO_TECH)
			{
				abMilitary[kBonus.getTechReveal()] = true;
			}
			if (kBonus.getTechCityTrade() != NO_TECH)
			{
				abMilitary[kBonus.getTechCityTrade()] = true;
			}
		}
	}

	for (iI = 0; iI < GC.getNumTechInfos(); iI++)
	{
		eTech = (TechTypes)iI;
		if (abMilitary[iI] && !GC.getTechInfo(eTech).isDisable() && GET_TEAM(getTeam()).isHasTech(eTech) && !GET_TEAM(BARBARIAN_TEAM).isHasTech(eTech))
		{
			GET_TEAM(BARBARIAN_TEAM).setHasTech(eTech, true, BARBARIAN_PLAYER, false, false);

			szBuffer = gDLL->getText("TXT_KEY_MISC_BARBARIAN_LEARNED_TECH", GC.getTechInfo(eTech).getTextKeyWide());
			gDLL->getInterfaceIFace()->addMessage(getID(), false, GC.getEVENT_MESSAGE_TIME(), szBuffer, NULL, MESSAGE_TYPE_INFO, GC.getTechInfo(eTech).getButton(), (ColorTypes)GC.getInfoTypeForString("COLOR_GREEN"));
		}
	}
}

// Barbarian/bUseBonuses of the traits (added by Trait Workshop): counts at the start of the turn the resources in the lands of
// the barbarian cities that are in the trade network of the capital; CvPlot::updatePlotGroupBonus adds them to it
void CvPlayer::updateBarbarianBonuses()
{
	std::vector<int> aiBonus(GC.getNumBonusInfos(), 0);
	CvCity* pCapital;
	CvCity* pCity;
	CvPlotGroup* pPlotGroup;
	CvPlot* pLoopPlot;
	BonusTypes eBonus;
	bool bChanged;
	int iI;

	pCapital = getCapitalCity();
	pPlotGroup = ((pCapital != NULL) ? pCapital->plot()->getPlotGroup(getID()) : NULL);

	if (pPlotGroup != NULL && hasTraitFlag(&CvTraitInfo::isBarbarianUseBonuses))
	{
		for (iI = 0; iI < GC.getMapINLINE().numPlotsINLINE(); iI++)
		{
			pLoopPlot = GC.getMapINLINE().plotByIndexINLINE(iI);
			if (pLoopPlot->getOwnerINLINE() != BARBARIAN_PLAYER)
			{
				continue;
			}

			// The city that can work the plot, connected to the capital
			pCity = pLoopPlot->getWorkingCity();
			if (pCity == NULL || !pCity->isBarbarian() || pCity->plot()->getPlotGroup(getID()) != pPlotGroup)
			{
				continue;
			}

			eBonus = pLoopPlot->getNonObsoleteBonusType(getTeam());
			if (eBonus != NO_BONUS && GET_TEAM(getTeam()).isHasTech((TechTypes)GC.getBonusInfo(eBonus).getTechCityTrade()))
			{
				aiBonus[eBonus]++;
			}
		}
	}

	bChanged = false;
	for (iI = 0; iI < GC.getNumBonusInfos(); iI++)
	{
		if (aiBonus[iI] != m_paiBarbarianBonus[iI])
		{
			bChanged = true;
		}
	}
	if (!bChanged)
	{
		return;
	}

	if (pCapital != NULL)
	{
		pCapital->plot()->updatePlotGroupBonus(false);
	}
	for (iI = 0; iI < GC.getNumBonusInfos(); iI++)
	{
		m_paiBarbarianBonus[iI] = aiBonus[iI];
	}
	if (pCapital != NULL)
	{
		pCapital->plot()->updatePlotGroupBonus(true);
	}
}

int CvPlayer::getBarbarianBonus(BonusTypes eBonus) const
{
	return m_paiBarbarianBonus[eBonus];
}

// bBarbarianAlly of the traits (added by Trait Workshop, as FFH2): a living player of the team has such a trait
bool CvTeam::isBarbarianAlly() const
{
	if (isBarbarian())
	{
		return false;
	}

	return hasPlayerTraitFlag(&CvTraitInfo::isBarbarianAlly);
}

// After a player of the team gains or loses a trait with bBarbarianAlly (added by Trait Workshop): peace with the barbarians, or
// the barbarians declare war again. CvGame::initDiplomacy handles the traits at the start of the game
void CvTeam::updateBarbarianAlly()
{
	if (isBarbarian() || !isAlive() || !GET_TEAM(BARBARIAN_TEAM).isAlive())
	{
		return;
	}

	if (isBarbarianAlly())
	{
		if (isAtWar(BARBARIAN_TEAM))
		{
			makePeace(BARBARIAN_TEAM);
		}
	}
	else if (!isAtWar(BARBARIAN_TEAM))
	{
		GET_TEAM(BARBARIAN_TEAM).declareWar(getID(), false, NO_WARPLAN);
	}
}

// bPermanentAlliance of the traits (added by Trait Workshop): an ally of the barbarians with such a trait
bool CvTeam::isBarbarianPermanentAlliance() const
{
	return isBarbarianAlly() && hasPlayerTraitFlag(&CvTraitInfo::isBarbarianPermanentAlliance);
}

// One of the two is the barbarian team and the other has isBarbarianPermanentAlliance (added by Trait Workshop)
bool CvTeam::isPermanentBarbarianPeace(TeamTypes eTeam) const
{
	if (isBarbarian())
	{
		return GET_TEAM(eTeam).isBarbarianPermanentAlliance();
	}

	return GET_TEAM(eTeam).isBarbarian() && isBarbarianPermanentAlliance();
}

// bHeal of the traits (added by Trait Workshop): only while at peace with the barbarians
bool CvTeam::isBarbarianHeal() const
{
	if (isBarbarian() || isAtWar(BARBARIAN_TEAM))
	{
		return false;
	}

	return hasPlayerTraitFlag(&CvTraitInfo::isBarbarianHeal);
}

// bHandOverCities of the traits (added by Trait Workshop): an ally of the barbarians with such a trait
bool CvTeam::isBarbarianHandOver() const
{
	return isBarbarianAlly() && !isAtWar(BARBARIAN_TEAM) && hasPlayerTraitFlag(&CvTraitInfo::isBarbarianHandOverCities);
}

// bCityView of the traits (added by Trait Workshop)
bool CvTeam::isBarbarianCityView() const
{
	return !isBarbarian() && hasPlayerTraitFlag(&CvTraitInfo::isBarbarianCityView);
}

// bUnitsJoin of the traits (added by Trait Workshop): an ally of the barbarians with such a trait
bool CvTeam::isBarbarianUnitsJoin() const
{
	return isBarbarianAlly() && !isAtWar(BARBARIAN_TEAM) && hasPlayerTraitFlag(&CvTraitInfo::isBarbarianUnitsJoin);
}

// bSpawnInSight of the traits (added by Trait Workshop): an ally of the barbarians with such a trait
bool CvTeam::isBarbarianSpawnInSight() const
{
	return isBarbarianAlly() && !isAtWar(BARBARIAN_TEAM) && hasPlayerTraitFlag(&CvTraitInfo::isBarbarianSpawnInSight);
}

// Barbarian/iGatherRange of the traits (added by Trait Workshop): the largest of the players of the team, 0 if the team is not
// an ally of the barbarians
int CvTeam::getBarbarianGatherRange() const
{
	int iRange;
	int iI;

	if (!isBarbarianAlly() || isAtWar(BARBARIAN_TEAM))
	{
		return 0;
	}

	iRange = 0;
	for (iI = 0; iI < MAX_CIV_PLAYERS; iI++)
	{
		if (GET_PLAYER((PlayerTypes)iI).isAlive() && GET_PLAYER((PlayerTypes)iI).getTeam() == getID())
		{
			iRange = std::max(iRange, GET_PLAYER((PlayerTypes)iI).getBarbarianGatherRange());
		}
	}

	return iRange;
}

// bBarbarianVision of the traits (added by Trait Workshop): a living player of the team has such a trait
bool CvTeam::isBarbarianVision() const
{
	if (isBarbarian())
	{
		return false;
	}

	return hasPlayerTraitFlag(&CvTraitInfo::isBarbarianVision);
}

// The team sees what the barbarians see (their units, animals included, and their cities) while isBarbarianVision (added by
// Trait Workshop). Uses the stolen visibility of BtS (the Steal Plans mission of the spies): a timer of turns, which this keeps at
// 2 or more. Called when a player of the team gains or loses such a trait (it starts or ends at once), at the start of the
// game, and in doTurn after the timers count down (bTurn: only tops it up, so a trait lost by other means ends within 2
// turns)
void CvTeam::updateBarbarianVision(bool bTurn)
{
	if (isBarbarian())
	{
		return;
	}

	if (isAlive() && isBarbarianVision())
	{
		if (getStolenVisibilityTimer(BARBARIAN_TEAM) < 2)
		{
			setStolenVisibilityTimer(BARBARIAN_TEAM, 2);
		}
	}
	else if (!bTurn)
	{
		setStolenVisibilityTimer(BARBARIAN_TEAM, 0);
	}
}

// A unit of the barbarians becomes a unit of eNewOwner (Barbarian/bUnitsJoin of the traits, added by Trait Workshop): the same
// type on the same plot, with its experience, promotions and damage, and the default unit AI of the type. It has the free
// promotions of the new owner too. Returns the new unit; this one is gone
CvUnit* CvUnit::joinPlayer(PlayerTypes eNewOwner)
{
	std::vector<bool> abFreePromotion;
	CvUnit* pNewUnit;
	int iI;

	s_bReplacingUnit = true;	// no PyOnCreated / PyOnDeath
	pNewUnit = GET_PLAYER(eNewOwner).initUnit(getUnitType(), getX_INLINE(), getY_INLINE(), ((UnitAITypes)(m_pUnitInfo->getDefaultUnitAIType())));
	if (pNewUnit != NULL)
	{
		// The free promotions of the new owner, which convert takes away
		for (iI = 0; iI < GC.getNumPromotionInfos(); iI++)
		{
			abFreePromotion.push_back(pNewUnit->isHasPromotion((PromotionTypes)iI));
		}

		pNewUnit->convert(this);

		for (iI = 0; iI < GC.getNumPromotionInfos(); iI++)
		{
			if (abFreePromotion[iI])
			{
				pNewUnit->setHasPromotion(((PromotionTypes)iI), true);
			}
		}
	}
	s_bReplacingUnit = false;

	return pNewUnit;
}

// Barbarian/bHandOverCities of the traits (added by Trait Workshop): whether the AI hands a city it captured to the barbarians
// rather than keeping it: a small one or one far from its capital, but no holy city, no city with a world wonder, no city
// it founded itself and never its only city
bool CvPlayerAI::AI_isHandOverCity(CvCity* pCity) const
{
	CvCity* pCapital = getCapitalCity();

	if (!canHandOverToBarbarians(pCity) || pCapital == NULL || pCapital == pCity || getNumCities() <= 1)
	{
		return false;
	}

	if (pCity->isHolyCity() || pCity->hasActiveWorldWonder() || pCity->getOriginalOwner() == getID())
	{
		return false;
	}

	return (pCity->getPopulation() <= HAND_OVER_CITY_POPULATION ||
		plotDistance(pCity->getX_INLINE(), pCity->getY_INLINE(), pCapital->getX_INLINE(), pCapital->getY_INLINE()) > HAND_OVER_CITY_DISTANCE);
}

// Barbarian/iGatherRange of the traits (added by Trait Workshop): a barbarian unit with nothing to raid nearby walks to the
// nearest city, within the range, of a team that gathers the barbarians (a sea unit to the water beside it). In the lands
// of that player it joins it (Barbarian/bUnitsJoin)
bool CvUnitAI::AI_barbGather()
{
	CvCity* pLoopCity;
	CvPlot* pLoopPlot;
	CvPlot* pTargetPlot;
	CvPlot* pBestPlot;
	CvPlot* pEndTurnPlot;
	int iBestDistance;
	int iDistance;
	int iRange;
	int iLoop;
	int iI, iJ;

	pBestPlot = NULL;
	iBestDistance = MAX_INT;

	for (iI = 0; iI < MAX_CIV_PLAYERS; iI++)
	{
		CvPlayer& kPlayer = GET_PLAYER((PlayerTypes)iI);
		if (!kPlayer.isAlive())
		{
			continue;
		}

		iRange = GET_TEAM(kPlayer.getTeam()).getBarbarianGatherRange();
		if (iRange <= 0)
		{
			continue;
		}

		for (pLoopCity = kPlayer.firstCity(&iLoop); pLoopCity != NULL; pLoopCity = kPlayer.nextCity(&iLoop))
		{
			iDistance = stepDistance(getX_INLINE(), getY_INLINE(), pLoopCity->getX_INLINE(), pLoopCity->getY_INLINE());
			if (iDistance > iRange || iDistance >= iBestDistance)
			{
				continue;
			}

			pTargetPlot = NULL;
			if (getDomainType() == DOMAIN_SEA)
			{
				for (iJ = 0; iJ < NUM_DIRECTION_TYPES; iJ++)
				{
					pLoopPlot = plotDirection(pLoopCity->getX_INLINE(), pLoopCity->getY_INLINE(), ((DirectionTypes)iJ));
					if (pLoopPlot != NULL && pLoopPlot->isWater() && pLoopPlot->area() == area() &&
						pLoopPlot->getOwnerINLINE() == pLoopCity->getOwnerINLINE())
					{
						pTargetPlot = pLoopPlot;
						break;
					}
				}
			}
			else if (pLoopCity->area() == area())
			{
				pTargetPlot = pLoopCity->plot();
			}

			if (pTargetPlot != NULL && (atPlot(pTargetPlot) || generatePath(pTargetPlot, 0, true)))
			{
				pBestPlot = pTargetPlot;
				iBestDistance = iDistance;
			}
		}
	}

	if (pBestPlot == NULL)
	{
		return false;
	}

	// One turn at a time, so that the unit still attacks what comes near on the way
	if (!atPlot(pBestPlot) && generatePath(pBestPlot, 0, true))
	{
		pEndTurnPlot = getPathEndTurnPlot();
		if (!atPlot(pEndTurnPlot))
		{
			getGroup()->pushMission(MISSION_MOVE_TO, pEndTurnPlot->getX_INLINE(), pEndTurnPlot->getY_INLINE());
			return true;
		}
	}

	getGroup()->pushMission(MISSION_SKIP);
	return true;
}
