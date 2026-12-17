// CvTunnels.cpp (added by Trait Workshop)
//
// bTunnel of the improvements: tunnels through the mountain ranges, the peaks joined to each other
// (CvMap::calculatePeakRanges). A range with two entrances or more (CvPlot::isTunnelActive) lets land units through
// (CvUnit::canUseTunnel), and the AI of the workers builds the entrances (CvUnitAI::AI_tunnelTerritory).

#include "CvGameCoreDLL.h"
#include "CvPlot.h"
#include "CvCity.h"
#include "CvUnit.h"
#include "CvGlobals.h"
#include "CvArea.h"
#include "CvGameAI.h"
#include "CvDLLInterfaceIFaceBase.h"
#include "CvDLLSymbolIFaceBase.h"
#include "CvDLLEntityIFaceBase.h"
#include "CvDLLPlotBuilderIFaceBase.h"
#include "CvDLLEngineIFaceBase.h"
#include "CvDLLFlagEntityIFaceBase.h"
#include "CvMap.h"
#include "CvPlayerAI.h"
#include "CvTeamAI.h"
#include "CvGameCoreUtils.h"
#include "CvRandom.h"
#include "CvDLLFAStarIFaceBase.h"
#include "CvInfos.h"
#include "FProfiler.h"
#include "CvArtFileMgr.h"
#include "CyArgsList.h"
#include "CvDLLPythonIFaceBase.h"
#include "CvEventReporter.h"
#include <algorithm>
#include "CvPlotGroup.h"
#include "CvFractal.h"
#include "CvMapGenerator.h"
#include "FAStarNode.h"
#include "CvInitCore.h"
#include "CvDLLIniParserIFaceBase.h"
#include "CyUnit.h"
#include "CyPlot.h"
#include "CvPopupInfo.h"
#include "CvUnitAI.h"

// Tunnels through the mountain ranges (bTunnel of the improvements, added by Trait Workshop). A range is the peaks joined to each
// other (CvMap::calculatePeakRanges). With two entrances or more, its peaks are passable for the land units that can use the
// tunnel there (CvUnit::canUseTunnel: as roads, not in the territory of an enemy at war without isEnemyRoute), at the least
// cost, but they cannot stop there; they count as routes for the trade network. Units and the trade network go between the
// range and the other plots only at an entrance.
bool CvPlot::isTunnelEntrance() const
{
	return (isPeak() && getImprovementType() != NO_IMPROVEMENT && GC.getImprovementInfo(getImprovementType()).isTunnel());
}

int CvPlot::getPeakRangeTunnels() const
{
	if (!isPeak())
	{
		return 0;
	}

	return GC.getMapINLINE().getPeakRangeTunnels(GC.getMapINLINE().getPlotPeakRange(GC.getMapINLINE().plotNumINLINE(getX_INLINE(), getY_INLINE())));
}

bool CvPlot::isTunnelActive() const
{
	return (isPeak() && getPeakRangeTunnels() >= 2);
}

// A step between this plot and the adjacent pToPlot, for the units that go through the tunnel and for the trade network:
// within a range, or at an entrance
bool CvPlot::isTunnelStep(const CvPlot* pToPlot) const
{
	bool bFrom = isTunnelActive();
	bool bTo = pToPlot->isTunnelActive();

	if (bFrom == bTo)
	{
		return true;	// both in the range (adjacent peaks are in the same one), or neither
	}

	return (bFrom ? isTunnelEntrance() : pToPlot->isTunnelEntrance());
}

// After a tunnel entrance or a peak changes: the ranges, the trade network of every player and the paths
void CvPlot::updateTunnels()
{
	int iI;

	GC.getMapINLINE().setPeakRangesDirty();

	// Building the map: the plot groups and the paths come later
	if (!GC.getGameINLINE().isFinalInitialized())
	{
		return;
	}

	for (iI = 0; iI < MAX_PLAYERS; iI++)
	{
		if (GET_PLAYER((PlayerTypes)iI).isAlive())
		{
			GET_PLAYER((PlayerTypes)iI).updatePlotGroups();
		}
	}

	gDLL->getFAStarIFace()->ForceReset(&GC.getPathFinder());
	gDLL->getFAStarIFace()->ForceReset(&GC.getInterfacePathFinder());
}

// Mountain ranges for the tunnels (added by Trait Workshop): the peaks joined to each other in the 8 directions, and the number of
// tunnel entrances (improvements with bTunnel) on each range. Not saved: the map and the improvements are, so every computer
// gets the same ranges. Computed again after a peak or a tunnel entrance changes (setPeakRangesDirty)
void CvMap::calculatePeakRanges()
{
	std::vector<int> aiStack;
	CvPlot* pPlot;
	CvPlot* pAdjacentPlot;
	int iNumPlots = numPlotsINLINE();
	int iRange;
	int iIndex;
	int iAdjacentIndex;
	int iI;
	int iJ;

	m_aiPlotPeakRange.assign(iNumPlots, -1);
	m_aiPeakRangeTunnels.clear();

	for (iI = 0; iI < iNumPlots; iI++)
	{
		pPlot = plotByIndexINLINE(iI);
		if (!pPlot->isPeak() || m_aiPlotPeakRange[iI] != -1)
		{
			continue;
		}

		iRange = (int)m_aiPeakRangeTunnels.size();
		m_aiPeakRangeTunnels.push_back(0);
		m_aiPlotPeakRange[iI] = iRange;
		aiStack.push_back(iI);

		while (!aiStack.empty())
		{
			iIndex = aiStack.back();
			aiStack.pop_back();
			pPlot = plotByIndexINLINE(iIndex);

			if (pPlot->isTunnelEntrance())
			{
				m_aiPeakRangeTunnels[iRange]++;
			}

			for (iJ = 0; iJ < NUM_DIRECTION_TYPES; iJ++)
			{
				pAdjacentPlot = plotDirection(pPlot->getX_INLINE(), pPlot->getY_INLINE(), ((DirectionTypes)iJ));
				if (pAdjacentPlot != NULL && pAdjacentPlot->isPeak())
				{
					iAdjacentIndex = plotNumINLINE(pAdjacentPlot->getX_INLINE(), pAdjacentPlot->getY_INLINE());
					if (m_aiPlotPeakRange[iAdjacentIndex] == -1)
					{
						m_aiPlotPeakRange[iAdjacentIndex] = iRange;
						aiStack.push_back(iAdjacentIndex);
					}
				}
			}
		}
	}

	m_bPeakRangesCalculated = true;
}

void CvMap::ensurePeakRanges() const
{
	if (!m_bPeakRangesCalculated)
	{
		const_cast<CvMap*>(this)->calculatePeakRanges();
	}
}

int CvMap::getPlotPeakRange(int iPlotIndex) const
{
	ensurePeakRanges();
	if (iPlotIndex < 0 || iPlotIndex >= (int)m_aiPlotPeakRange.size())
	{
		return -1;
	}
	return m_aiPlotPeakRange[iPlotIndex];
}

int CvMap::getPeakRangeTunnels(int iRange) const
{
	ensurePeakRanges();
	if (iRange < 0 || iRange >= (int)m_aiPeakRangeTunnels.size())
	{
		return 0;
	}
	return m_aiPeakRangeTunnels[iRange];
}

void CvMap::setPeakRangesDirty()
{
	m_bPeakRangesCalculated = false;
}

// A tunnel (bTunnel of the improvements, added by Trait Workshop): a land unit goes through the peaks of a range with two entrances
// or more, as on a road: not in the territory of an enemy at war, unless it can use enemy roads (CvPlot::getUnitRouteType)
bool CvUnit::canUseTunnel(const CvPlot* pPlot) const
{
	if (getDomainType() != DOMAIN_LAND || !pPlot->isTunnelActive())
	{
		return false;
	}

	return (!isEnemy(pPlot->getTeam(), pPlot) || isEnemyRoute());
}

// A plot that the unit can enter only through the tunnel (added by Trait Workshop): it cannot stop there (pathDestValid) and goes in
// and out of the range only at an entrance (pathValid)
bool CvUnit::isTunnelOnlyPlot(const CvPlot* pPlot) const
{
	return (pPlot->isImpassable() && canUseTunnel(pPlot) && !canMoveImpassable() && !canEnterImpassablePlot(pPlot, false));
}

// A plot where the AI may build a tunnel entrance (bTunnel, added by Trait Workshop): a peak of its owner next to a passable land
// plot of the owner, from which the units come in and go out
static bool isTunnelEntranceSite(const CvPlot* pPlot, PlayerTypes ePlayer)
{
	CvPlot* pAdjacentPlot;
	int iI;

	if (!pPlot->isPeak() || pPlot->getOwnerINLINE() != ePlayer || pPlot->isTunnelEntrance())
	{
		return false;
	}

	for (iI = 0; iI < NUM_DIRECTION_TYPES; iI++)
	{
		pAdjacentPlot = plotDirection(pPlot->getX_INLINE(), pPlot->getY_INLINE(), ((DirectionTypes)iI));
		if (pAdjacentPlot != NULL && !pAdjacentPlot->isWater() && !pAdjacentPlot->isImpassable() && pAdjacentPlot->getOwnerINLINE() == ePlayer)
		{
			return true;
		}
	}

	return false;
}

// Returns true if a mission was pushed...
// bTunnel of the improvements (added by Trait Workshop): the worker builds the entrance that opens a mountain range, two entrances at
// least 3 plots apart. On a range with one entrance (of any player) the site farthest from it; on a range without any the
// site that has another site farthest from it (the second worker builds that one). Ranges with two entrances get no more.
// The value is the distance between the entrances, divided by the path turns
bool CvUnitAI::AI_tunnelTerritory()
{
	PROFILE_FUNC();

	static const int MIN_TUNNEL_DISTANCE = 3;

	std::vector<BuildTypes> aeBuilds;
	std::vector<CvPlot*> apSites;
	std::vector<CvPlot*> apEntrances;
	CvPlot* pLoopPlot;
	CvPlot* pOtherPlot;
	CvPlot* pBestPlot;
	BuildTypes eBestBuild;
	int iRange;
	int iBestValue;
	int iValue;
	int iDistance;
	int iPathTurns;
	int iI;
	unsigned int uiJ;
	unsigned int uiK;

	for (iI = 0; iI < GC.getNumBuildInfos(); iI++)
	{
		const CvBuildInfo& kBuild = GC.getBuildInfo((BuildTypes)iI);
		if (kBuild.getImprovement() != NO_IMPROVEMENT && GC.getImprovementInfo((ImprovementTypes)kBuild.getImprovement()).isTunnel() && hasBuild((BuildTypes)iI) &&
			(kBuild.getTechPrereq() == NO_TECH || GET_TEAM(getTeam()).isHasTech((TechTypes)kBuild.getTechPrereq())) && GET_PLAYER(getOwnerINLINE()).hasPrereqOrTrait(kBuild.getPrereqOrTraitsVector()))
		{
			aeBuilds.push_back((BuildTypes)iI);
		}
	}

	if (aeBuilds.empty())
	{
		return false;
	}

	CvMap& kMap = GC.getMapINLINE();

	for (iI = 0; iI < kMap.numPlotsINLINE(); iI++)
	{
		pLoopPlot = kMap.plotByIndexINLINE(iI);

		if (!pLoopPlot->isPeak() || pLoopPlot->getPeakRangeTunnels() >= 2)
		{
			continue;
		}

		if (pLoopPlot->isTunnelEntrance())
		{
			apEntrances.push_back(pLoopPlot);
		}
		else if (isTunnelEntranceSite(pLoopPlot, getOwnerINLINE()))
		{
			apSites.push_back(pLoopPlot);
		}
	}

	CvPlayerAI& kOwner = GET_PLAYER(getOwnerINLINE());
	iBestValue = 0;
	pBestPlot = NULL;
	eBestBuild = NO_BUILD;

	for (uiJ = 0; uiJ < apSites.size(); uiJ++)
	{
		pLoopPlot = apSites[uiJ];
		iRange = kMap.getPlotPeakRange(kMap.plotNumINLINE(pLoopPlot->getX_INLINE(), pLoopPlot->getY_INLINE()));

		// The distance to the entrance of the range, or to the farthest other site
		iDistance = 0;
		if (pLoopPlot->getPeakRangeTunnels() == 1)
		{
			for (uiK = 0; uiK < apEntrances.size(); uiK++)
			{
				pOtherPlot = apEntrances[uiK];
				if (kMap.getPlotPeakRange(kMap.plotNumINLINE(pOtherPlot->getX_INLINE(), pOtherPlot->getY_INLINE())) == iRange)
				{
					iDistance = plotDistance(pLoopPlot->getX_INLINE(), pLoopPlot->getY_INLINE(), pOtherPlot->getX_INLINE(), pOtherPlot->getY_INLINE());
				}
			}
		}
		else
		{
			for (uiK = 0; uiK < apSites.size(); uiK++)
			{
				pOtherPlot = apSites[uiK];
				if (pOtherPlot != pLoopPlot && kMap.getPlotPeakRange(kMap.plotNumINLINE(pOtherPlot->getX_INLINE(), pOtherPlot->getY_INLINE())) == iRange)
				{
					iDistance = std::max(iDistance, plotDistance(pLoopPlot->getX_INLINE(), pLoopPlot->getY_INLINE(), pOtherPlot->getX_INLINE(), pOtherPlot->getY_INLINE()));
				}
			}
		}

		if (iDistance < MIN_TUNNEL_DISTANCE)
		{
			continue;
		}

		if (!AI_plotValid(pLoopPlot) || pLoopPlot->isVisibleEnemyUnit(this) || kOwner.AI_plotTargetMissionAIs(pLoopPlot, MISSIONAI_BUILD, getGroup()) > 0)
		{
			continue;
		}

		for (uiK = 0; uiK < aeBuilds.size(); uiK++)
		{
			if (!canBuild(pLoopPlot, aeBuilds[uiK]))
			{
				continue;
			}

			if (generatePath(pLoopPlot, 0, true, &iPathTurns))
			{
				iValue = (iDistance * 1000) / (iPathTurns + 1);

				if (iValue > iBestValue)
				{
					iBestValue = iValue;
					pBestPlot = pLoopPlot;
					eBestBuild = aeBuilds[uiK];
				}
			}
			break;
		}
	}

	if (pBestPlot != NULL)
	{
		if (!atPlot(pBestPlot))
		{
			getGroup()->pushMission(MISSION_MOVE_TO, pBestPlot->getX_INLINE(), pBestPlot->getY_INLINE(), 0, false, false, MISSIONAI_BUILD, pBestPlot);
		}
		getGroup()->pushMission(MISSION_BUILD, eBestBuild, -1, 0, (getGroup()->getLengthMissionQueue() > 0), false, MISSIONAI_BUILD, pBestPlot);
		return true;
	}

	return false;
}
