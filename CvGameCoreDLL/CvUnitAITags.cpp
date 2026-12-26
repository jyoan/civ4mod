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
