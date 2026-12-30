// CvUnitAITags.cpp (added by Trait Workshop)
//
// The other functions of CvUnitAI added by Trait Workshop, moved out of CvUnitAI.cpp: the workers that are used up by a
// build, and the soldiers that build roads and forts (Construction of the promotions).

#include "CvGameCoreDLL.h"
#include "CvUnitAI.h"
#include "CvMap.h"
#include "CvArea.h"
#include "CvPlot.h"
#include "CvGlobals.h"
#include "CvGameAI.h"
#include "CvTeamAI.h"
#include "CvPlayerAI.h"
#include "CvGameCoreUtils.h"
#include "CvRandom.h"
#include "CyUnit.h"
#include "CyArgsList.h"
#include "CvDLLPythonIFaceBase.h"
#include "CvInfos.h"
#include "FProfiler.h"
#include "FAStarNode.h"
#include "CvDLLInterfaceIFaceBase.h"
#include "CvDLLFAStarIFaceBase.h"

// Returns true if a mission was pushed...
// RefugeImprovements (the Byzantine stratiotes, added by Trait Workshop): with an enemy near, the worker goes to the nearest of
// these improvements in the own territory and stays in it, or to a city when there is none
bool CvUnitAI::AI_workerRefuge()
{
	PROFILE_FUNC();

	CvPlot* pLoopPlot;
	CvPlot* pBestPlot = NULL;
	int iBestTurns = MAX_INT;
	int iPathTurns;
	int iI;

	if (m_pUnitInfo->getNumRefugeImprovements() == 0 || GET_PLAYER(getOwnerINLINE()).AI_getPlotDanger(plot(), 2) == 0)
	{
		return false;
	}

	if (plot()->getOwnerINLINE() == getOwnerINLINE() && m_pUnitInfo->isRefugeImprovement(plot()->getImprovementType()))
	{
		getGroup()->pushMission(MISSION_SKIP);
		return true;
	}

	for (iI = 0; iI < GC.getMapINLINE().numPlotsINLINE(); iI++)
	{
		pLoopPlot = GC.getMapINLINE().plotByIndexINLINE(iI);

		if (pLoopPlot->getOwnerINLINE() != getOwnerINLINE() || pLoopPlot->area() != area() || !m_pUnitInfo->isRefugeImprovement(pLoopPlot->getImprovementType()))
		{
			continue;
		}
		// not one far away: the path search of every fort of a large empire would be slow
		if (stepDistance(getX_INLINE(), getY_INLINE(), pLoopPlot->getX_INLINE(), pLoopPlot->getY_INLINE()) > 6 || pLoopPlot->isVisibleEnemyUnit(this))
		{
			continue;
		}
		if (generatePath(pLoopPlot, MOVE_SAFE_TERRITORY, true, &iPathTurns) && iPathTurns < iBestTurns)
		{
			iBestTurns = iPathTurns;
			pBestPlot = pLoopPlot;
		}
	}

	if (pBestPlot != NULL)
	{
		getGroup()->pushMission(MISSION_MOVE_TO, pBestPlot->getX_INLINE(), pBestPlot->getY_INLINE(), MOVE_SAFE_TERRITORY);
		return true;
	}

	return AI_retreatToCity();
}

// Returns true if a mission was pushed...
// Workers with the missions of great people (the Aztec Macehualli, added by Trait Workshop): the AI sacrifices a worker that the
// area does not need, as a great person would: hurry a wonder (AI_hurry), a trade mission worth at least half the cost of
// the unit (AI_trade) or a great work in a city under culture pressure (AI_greatWork). Only a unit alone in its group,
// because the mission is done by every unit of the group that can do it
bool CvUnitAI::AI_workerSacrifice()
{
	PROFILE_FUNC();

	if (isHuman() || getGroup()->getNumUnits() > 1)
	{
		return false;
	}

	// On an improvement on water (bMakesPassable): the area is the lake, which needs no workers, so every worker there would count
	// as one too many
	if (plot()->isWater())
	{
		return false;
	}

	bool bHurry = (m_pUnitInfo->getBaseHurry() > 0 || m_pUnitInfo->getHurryMultiplier() > 0);
	bool bTrade = (m_pUnitInfo->getBaseTrade() > 0 || m_pUnitInfo->getTradeMultiplier() > 0);
	bool bGreatWork = (m_pUnitInfo->getGreatWorkCulture() > 0);

	if (!bHurry && !bTrade && !bGreatWork)
	{
		return false;
	}

	CvPlayerAI& kOwner = GET_PLAYER(getOwnerINLINE());
	if (kOwner.AI_totalAreaUnitAIs(area(), UNITAI_WORKER) <= kOwner.AI_neededWorkers(area()))
	{
		return false;
	}

	if (bHurry && AI_hurry())
	{
		return true;
	}

	if (bTrade && AI_trade(std::max(1, kOwner.getProductionNeeded(getUnitType()) / 2)))
	{
		return true;
	}

	if (bGreatWork && AI_greatWork())
	{
		return true;
	}

	return false;
}

// Construction of the promotions (added by Trait Workshop): a single soldier with nothing better to do in peace builds a road on a
// plot of the owner within iMaxPath turns that touches a city or a road, so the network grows from what is there. Improved
// bonuses first, then improvements. Returns true if a mission was pushed...
bool CvUnitAI::AI_soldierRoute(int iMaxPath)
{
	PROFILE_FUNC();

	CvPlot* pLoopPlot;
	CvPlot* pAdjacentPlot;
	CvPlot* pBestPlot = NULL;
	bool bConnected;
	int iSearchRange;
	int iPathTurns;
	int iValue;
	int iBestValue = 0;
	int iDX, iDY;
	int iI;

	if (!isConstruction() || getGroup()->getNumUnits() != 1 || !canBuildRoute() || plot()->getOwnerINLINE() != getOwnerINLINE())
	{
		return false;
	}

	if (GET_TEAM(getTeam()).getAtWarCount(true) > 0)	// preparing a war does not stop the work
	{
		return false;
	}

	iSearchRange = AI_searchRange(iMaxPath);

	for (iDX = -(iSearchRange); iDX <= iSearchRange; iDX++)
	{
		for (iDY = -(iSearchRange); iDY <= iSearchRange; iDY++)
		{
			pLoopPlot = plotXY(getX_INLINE(), getY_INLINE(), iDX, iDY);

			if (pLoopPlot == NULL || pLoopPlot->getOwnerINLINE() != getOwnerINLINE() || pLoopPlot->isRoute() || pLoopPlot->isCity() || !AI_plotValid(pLoopPlot))
			{
				continue;
			}

			bConnected = false;
			for (iI = 0; iI < NUM_DIRECTION_TYPES; iI++)
			{
				pAdjacentPlot = plotDirection(pLoopPlot->getX_INLINE(), pLoopPlot->getY_INLINE(), ((DirectionTypes)iI));
				if (pAdjacentPlot != NULL && pAdjacentPlot->getOwnerINLINE() == getOwnerINLINE() && (pAdjacentPlot->isCity() || pAdjacentPlot->isRoute()))
				{
					bConnected = true;
					break;
				}
			}

			if (!bConnected || getGroup()->getBestBuildRoute(pLoopPlot) == NO_ROUTE || pLoopPlot->isVisibleEnemyUnit(this))
			{
				continue;
			}

			if (GET_PLAYER(getOwnerINLINE()).AI_plotTargetMissionAIs(pLoopPlot, MISSIONAI_BUILD, getGroup()) > 0)
			{
				continue;
			}

			if (GET_PLAYER(getOwnerINLINE()).AI_getPlotDanger(pLoopPlot, 2) > 0 || !generatePath(pLoopPlot, MOVE_SAFE_TERRITORY, true, &iPathTurns) || iPathTurns > iMaxPath)
			{
				continue;
			}

			iValue = 1000;
			if (pLoopPlot->getImprovementType() != NO_IMPROVEMENT)
			{
				iValue *= ((pLoopPlot->getNonObsoleteBonusType(getTeam()) != NO_BONUS) ? 4 : 2);
			}
			iValue /= (iPathTurns + 1);

			if (iValue > iBestValue)
			{
				iBestValue = iValue;
				pBestPlot = pLoopPlot;
			}
		}
	}

	if (pBestPlot != NULL)
	{
		getGroup()->pushMission(MISSION_ROUTE_TO, pBestPlot->getX_INLINE(), pBestPlot->getY_INLINE(), MOVE_SAFE_TERRITORY, false, false, MISSIONAI_BUILD, pBestPlot);
		return true;
	}

	return false;
}

// Construction of the promotions (added by Trait Workshop): a stack in enemy territory beside an enemy city builds a fort that
// works there (bEnemyTerritory) before it attacks, if it takes two turns at most. The soldiers build directly, without a
// mission, so that the siege units of the group can bombard in the same turn. Returns true if some unit built (no mission is
// pushed)
bool CvUnitAI::AI_soldierFort()
{
	PROFILE_FUNC();

	CLLNode<IDInfo>* pUnitNode;
	CvUnit* pLoopUnit;
	CvPlot* pAdjacentPlot;
	ImprovementTypes eImprovement;
	BuildTypes eBestBuild = NO_BUILD;
	std::vector<CvUnit*> apBuilders;
	bool bCity = false;
	bool bBuilt = false;
	int iBestTime = MAX_INT;
	int iTime;
	int iRate = 0;
	int iI;

	if (!isEnemy(plot()->getTeam()) || plot()->isCity() || plot()->isEnemyTerritoryImprovement(getTeam()))
	{
		return false;
	}

	for (iI = 0; iI < NUM_DIRECTION_TYPES; iI++)
	{
		pAdjacentPlot = plotDirection(getX_INLINE(), getY_INLINE(), ((DirectionTypes)iI));
		if (pAdjacentPlot != NULL && pAdjacentPlot->isCity() && isEnemy(pAdjacentPlot->getTeam()))
		{
			bCity = true;
			break;
		}
	}

	if (!bCity)
	{
		return false;
	}

	pUnitNode = getGroup()->headUnitNode();

	while (pUnitNode != NULL)
	{
		pLoopUnit = ::getUnit(pUnitNode->m_data);
		pUnitNode = getGroup()->nextUnitNode(pUnitNode);

		if (pLoopUnit->isConstruction() && pLoopUnit->canMove() && pLoopUnit->bombardRate() == 0)
		{
			apBuilders.push_back(pLoopUnit);
			iRate += pLoopUnit->workRate(false);
		}
	}

	if (iRate <= 0)
	{
		return false;
	}

	for (iI = 0; iI < GC.getNumBuildInfos(); iI++)
	{
		eImprovement = (ImprovementTypes)GC.getBuildInfo((BuildTypes)iI).getImprovement();
		if (eImprovement != NO_IMPROVEMENT && GC.getImprovementInfo(eImprovement).isEnemyTerritory() && GC.getImprovementInfo(eImprovement).getDefenseModifier() > 0 && apBuilders[0]->canBuild(plot(), (BuildTypes)iI))
		{
			iTime = plot()->getBuildTime((BuildTypes)iI) - plot()->getBuildProgress((BuildTypes)iI);
			if (iTime < iBestTime)
			{
				iBestTime = iTime;
				eBestBuild = (BuildTypes)iI;
			}
		}
	}

	if (eBestBuild == NO_BUILD || iBestTime > 2 * iRate)
	{
		return false;
	}

	for (iI = 0; iI < (int)apBuilders.size(); iI++)
	{
		if (apBuilders[iI]->canBuild(plot(), eBestBuild))
		{
			bBuilt = true;
			if (apBuilders[iI]->build(eBestBuild))
			{
				break;
			}
		}
	}

	return bBuilt;
}

// A part of AI_plotValid for land units (added by Trait Workshop): bMakesPassable of the improvements on water. A water plot has the
// area of its lake or sea, so the test of the area there leaves out the plots where a worker can build such an improvement, and
// for a unit that stands on one every land plot. The land beside the water counts as the area of both. Whether there is a way is
// left to generatePath, as for the plots of the same area
bool CvUnitAI::AI_isPassableWaterValid(const CvPlot* pPlot) const
{
	int iLandArea = getArea();

	if (plot()->isWater())
	{
		if (isCargo())
		{
			return false;
		}

		iLandArea = plot()->getNearestLandArea();

		if (!pPlot->isWater())
		{
			return (pPlot->getArea() == iLandArea);
		}
	}
	else if (!pPlot->isWater())
	{
		return false;
	}

	if (!pPlot->isImprovementPassable())
	{
		if (workRate(true) <= 0 || pPlot->getOwnerINLINE() != getOwnerINLINE() || !canEnterImpassablePlot(pPlot))
		{
			return false;
		}
	}

	return (pPlot->getNearestLandArea() == iLandArea);
}


// How much an attacking unit counts as the army, for the escort below (added by Trait Workshop): the guards of the cities do not
static int armyWeight(UnitAITypes eUnitAI)
{
	switch (eUnitAI)
	{
	case UNITAI_ATTACK_CITY:
		return 4;
	case UNITAI_ATTACK:
	case UNITAI_COLLATERAL:
		return 2;
	case UNITAI_PILLAGE:
	case UNITAI_COUNTER:
	case UNITAI_RESERVE:
		return 1;
	default:
		return 0;
	}
}


// The army of a player on a plot
static int armyValue(const CvPlot* pPlot, PlayerTypes ePlayer)
{
	CLLNode<IDInfo>* pUnitNode = pPlot->headUnitNode();
	int iValue = 0;

	while (pUnitNode != NULL)
	{
		CvUnit* pLoopUnit = ::getUnit(pUnitNode->m_data);
		pUnitNode = pPlot->nextUnitNode(pUnitNode);

		if (pLoopUnit->getOwnerINLINE() == ePlayer && pLoopUnit->canFight())
		{
			iValue += armyWeight(pLoopUnit->AI_getUnitAIType());
		}
	}

	return iValue;
}


// StackPromotions of the traits (added by Trait Workshop): a unit that does not fight and gives promotions to the units on its
// plot (a great general, a commander). The AI keeps one of each such class, the oldest, with its main attacking army instead of
// spending it. It joins the group of the army at the start of a turn, so that both march with the promotions. As the AI takes the
// head unit out of a group when it regroups, at the end of a turn the unit goes after the army again.
// Only the units of UNITAI_GENERAL: the other great people with such promotions are settled or spent by the AI as usual.
bool CvUnitAI::AI_isEscort() const
{
	CvUnit* pLoopUnit;
	int iLoop;

	if (isHuman() || isCargo() || AI_getUnitAIType() != UNITAI_GENERAL || !isStackPromotionSource())
	{
		return false;
	}

	CvPlayerAI& kPlayer = GET_PLAYER(getOwnerINLINE());

	for (pLoopUnit = kPlayer.firstUnit(&iLoop); pLoopUnit != NULL; pLoopUnit = kPlayer.nextUnit(&iLoop))
	{
		if (pLoopUnit->getUnitClassType() == getUnitClassType() && !pLoopUnit->canFight() && pLoopUnit->getID() < getID())
		{
			return false;
		}
	}

	return true;
}


// The escort in the turn of the units (AI_generalMove): it waits, as the army may not have moved yet (a unit with a mission of
// more than a turn moves after all the others). Returns false for every other unit, which moves as usual
bool CvUnitAI::AI_escortMove()
{
	if (!AI_isEscort())
	{
		return false;
	}

	if (getGroup()->getNumUnits() > 1)
	{
		joinGroup(NULL);
		return true;
	}

	// it keeps its moves for AI_followArmy, also when the army has left it
	getGroup()->pushMission(MISSION_SKIP);
	return true;
}


// The escort at the start of the turn: into the group of the army on its plot, so that they march together. A promotion for
// movement would be lost by the units that walk off the plot of an escort that does not move with them
void CvUnitAI::AI_joinArmy()
{
	CLLNode<IDInfo>* pUnitNode;
	CvSelectionGroup* pBestGroup = NULL;
	int iBestValue = 0;

	if (!AI_isEscort() || getGroup()->canFight())
	{
		return;
	}

	pUnitNode = plot()->headUnitNode();
	while (pUnitNode != NULL)
	{
		CvUnit* pLoopUnit = ::getUnit(pUnitNode->m_data);
		pUnitNode = plot()->nextUnitNode(pUnitNode);

		if (pLoopUnit->getOwnerINLINE() == getOwnerINLINE() && pLoopUnit->canFight() && pLoopUnit->getDomainType() == getDomainType())
		{
			int iValue = armyWeight(pLoopUnit->AI_getUnitAIType()) * pLoopUnit->getGroup()->getNumUnits();

			if (iValue > iBestValue)
			{
				iBestValue = iValue;
				pBestGroup = pLoopUnit->getGroup();
			}
		}
	}

	if (pBestGroup != NULL)
	{
		joinGroup(pBestGroup);
	}
}


// The escort at the end of the turn: to the plot of the army, or a turn towards it
void CvUnitAI::AI_followArmy()
{
	CvSelectionGroup* pLoopGroup;
	CvUnit* pLoopUnit;
	CvPlot* pBestPlot = NULL;
	CvPlot* pMovePlot;
	int iBestValue = 0;
	int iValue;
	int iPathTurns;
	int iLoop;

	if (!canMove() || !AI_isEscort())
	{
		return;
	}

	CvPlayerAI& kPlayer = GET_PLAYER(getOwnerINLINE());

	// the army: the larger, the better, and the nearer. MOVE_IGNORE_DANGER: the pathfinder of the AI keeps a unit that does not
	// fight away from every plot with an enemy near it, so also from an army at the front
	for (pLoopGroup = kPlayer.firstSelectionGroup(&iLoop); pLoopGroup != NULL; pLoopGroup = kPlayer.nextSelectionGroup(&iLoop))
	{
		pLoopUnit = pLoopGroup->getHeadUnit();

		if (pLoopUnit == NULL || !pLoopUnit->canFight() || pLoopUnit->getDomainType() != getDomainType() || pLoopUnit->area() != area())
		{
			continue;
		}

		iValue = armyValue(pLoopUnit->plot(), getOwnerINLINE()) * 100;

		// no path to find when it cannot be the best from here
		if (iValue / 4 <= iBestValue)
		{
			continue;
		}

		iPathTurns = 0;
		if (!atPlot(pLoopUnit->plot()) && !generatePath(pLoopUnit->plot(), MOVE_IGNORE_DANGER, true, &iPathTurns))
		{
			continue;
		}

		iValue /= (iPathTurns + 4);
		if (iValue > iBestValue)
		{
			iBestValue = iValue;
			pBestPlot = pLoopUnit->plot();
		}
	}

	if (pBestPlot != NULL && atPlot(pBestPlot))
	{
		return;
	}

	// not with that army: out of the group that it marched with
	if (getGroup()->getNumUnits() > 1)
	{
		joinGroup(NULL);
	}

	if (pBestPlot != NULL)
	{
		if (generatePath(pBestPlot, MOVE_IGNORE_DANGER, true))
		{
			pMovePlot = getPathEndTurnPlot();

			// alone it does not end its move in the land of an enemy or near one
			if (pMovePlot != NULL && !atPlot(pMovePlot) && (pMovePlot == pBestPlot
				|| ((!pMovePlot->isOwned() || !GET_TEAM(getTeam()).isAtWar(pMovePlot->getTeam())) && kPlayer.AI_getPlotDanger(pMovePlot, 2) == 0)))
			{
				getGroup()->pushMission(MISSION_MOVE_TO, pMovePlot->getX_INLINE(), pMovePlot->getY_INLINE(), MOVE_IGNORE_DANGER, false, false, MISSIONAI_GROUP, pBestPlot);
				return;
			}
		}
	}

	// it cannot get closer to an army: it waits where it is, but not alone near an enemy
	if (!plot()->isCity() && armyValue(plot(), getOwnerINLINE()) == 0 && (pBestPlot == NULL || kPlayer.AI_getPlotDanger(plot(), 2) > 0))
	{
		AI_retreatToCity();
	}
}
