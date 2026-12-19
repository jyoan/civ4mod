// CvRivers.cpp (added by Trait Workshop)
//
// RiverEdge of the builds: the river edges of a plot and their corners (CvPlot::getRiverEdgeCount, getRiverCornerValue),
// digging a river edge when the build finishes (CvPlot::canDigRiver, digRiver) and the AI of the workers that dig rivers
// (CvUnitAI::AI_digRiverTerritory).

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
#include "CvUnitAI.h"
#include "CyUnit.h"
#include "FAStarNode.h"

// The edges of the plot with a river along them, 0 to 4 (added by Trait Workshop): the river crossings to the four cardinal
// directions (a river on the edge between two land plots)
int CvPlot::getRiverEdgeCount() const
{
	int iCount = 0;
	int iI;

	for (iI = 0; iI < NUM_CARDINALDIRECTION_TYPES; iI++)
	{
		if (isRiverCrossing(cardinalDirectionToDirection((CardinalDirectionTypes)iI)))
		{
			iCount++;
		}
	}

	return iCount;
}

// Digging rivers (RiverEdge of a build, added by Trait Workshop). A plot keeps the river flags of its south edge (isNOfRiver)
// and east edge (isWOfRiver); the north and west edges belong to the plots to the north and west.
bool CvPlot::isRiverEdge(DirectionTypes eEdge) const
{
	CvPlot* pPlot;

	switch (eEdge)
	{
	case DIRECTION_NORTH:
		pPlot = plotDirection(getX_INLINE(), getY_INLINE(), DIRECTION_NORTH);
		return (pPlot != NULL && pPlot->isNOfRiver());

	case DIRECTION_EAST:
		return isWOfRiver();

	case DIRECTION_SOUTH:
		return isNOfRiver();

	case DIRECTION_WEST:
		pPlot = plotDirection(getX_INLINE(), getY_INLINE(), DIRECTION_WEST);
		return (pPlot != NULL && pPlot->isWOfRiver());

	default:
		break;
	}

	return false;
}

// How well a new river edge may flow into a corner (the southeast corner of pCornerPlot): 0 the corner touches no river
// edge and no lake, 1 it touches a river edge, 2 a river flows away from it (or reaches the sea there), 3 it touches a lake
static int getRiverCornerValue(const CvPlot* pCornerPlot)
{
	const CvPlot* pNorthEastPlot;
	const CvPlot* pSouthWestPlot;
	const CvPlot* pSouthEastPlot;
	const CvPlot* apPlots[4];
	bool bRiver;
	bool bOutlet;
	bool bSea;
	int iI;

	if (pCornerPlot == NULL)
	{
		return 0;
	}

	pNorthEastPlot = plotDirection(pCornerPlot->getX_INLINE(), pCornerPlot->getY_INLINE(), DIRECTION_EAST);
	pSouthWestPlot = plotDirection(pCornerPlot->getX_INLINE(), pCornerPlot->getY_INLINE(), DIRECTION_SOUTH);
	pSouthEastPlot = plotDirection(pCornerPlot->getX_INLINE(), pCornerPlot->getY_INLINE(), DIRECTION_SOUTHEAST);

	apPlots[0] = pCornerPlot;
	apPlots[1] = pNorthEastPlot;
	apPlots[2] = pSouthWestPlot;
	apPlots[3] = pSouthEastPlot;

	bSea = false;
	for (iI = 0; iI < 4; iI++)
	{
		if (apPlots[iI] != NULL && apPlots[iI]->isWater())
		{
			if (apPlots[iI]->isLake())
			{
				return 3;
			}
			bSea = true;
		}
	}

	// The four edges meeting at the corner: west (the south edge of pCornerPlot), north (its east edge), east (the south
	// edge of the plot to the east) and south (the east edge of the plot to the south)
	bRiver = false;
	bOutlet = false;
	if (pCornerPlot->isNOfRiver())
	{
		bRiver = true;
		bOutlet = bOutlet || (pCornerPlot->getRiverWEDirection() == CARDINALDIRECTION_WEST);
	}
	if (pCornerPlot->isWOfRiver())
	{
		bRiver = true;
		bOutlet = bOutlet || (pCornerPlot->getRiverNSDirection() == CARDINALDIRECTION_NORTH);
	}
	if (pNorthEastPlot != NULL && pNorthEastPlot->isNOfRiver())
	{
		bRiver = true;
		bOutlet = bOutlet || (pNorthEastPlot->getRiverWEDirection() == CARDINALDIRECTION_EAST);
	}
	if (pSouthWestPlot != NULL && pSouthWestPlot->isWOfRiver())
	{
		bRiver = true;
		bOutlet = bOutlet || (pSouthWestPlot->getRiverNSDirection() == CARDINALDIRECTION_SOUTH);
	}

	if (!bRiver)
	{
		return 0;
	}

	return ((bOutlet || bSea) ? 2 : 1);
}

// The two corners of the edge eEdge of pPlot, as the plots with the corner at their southeast, and the flow of a river
// on the edge toward each corner
static void getRiverEdgeCorners(const CvPlot* pPlot, DirectionTypes eEdge, CvPlot** ppCorner1, CardinalDirectionTypes* peFlow1, CvPlot** ppCorner2, CardinalDirectionTypes* peFlow2)
{
	int iX = pPlot->getX_INLINE();
	int iY = pPlot->getY_INLINE();

	switch (eEdge)
	{
	case DIRECTION_NORTH:
		*ppCorner1 = plotDirection(iX, iY, DIRECTION_NORTHWEST);
		*peFlow1 = CARDINALDIRECTION_WEST;
		*ppCorner2 = plotDirection(iX, iY, DIRECTION_NORTH);
		*peFlow2 = CARDINALDIRECTION_EAST;
		break;

	case DIRECTION_EAST:
		*ppCorner1 = plotDirection(iX, iY, DIRECTION_NORTH);
		*peFlow1 = CARDINALDIRECTION_NORTH;
		*ppCorner2 = GC.getMapINLINE().plotINLINE(iX, iY);
		*peFlow2 = CARDINALDIRECTION_SOUTH;
		break;

	case DIRECTION_SOUTH:
		*ppCorner1 = plotDirection(iX, iY, DIRECTION_WEST);
		*peFlow1 = CARDINALDIRECTION_WEST;
		*ppCorner2 = GC.getMapINLINE().plotINLINE(iX, iY);
		*peFlow2 = CARDINALDIRECTION_EAST;
		break;

	case DIRECTION_WEST:
		*ppCorner1 = plotDirection(iX, iY, DIRECTION_NORTHWEST);
		*peFlow1 = CARDINALDIRECTION_NORTH;
		*ppCorner2 = plotDirection(iX, iY, DIRECTION_WEST);
		*peFlow2 = CARDINALDIRECTION_SOUTH;
		break;

	default:
		*ppCorner1 = NULL;
		*peFlow1 = NO_CARDINALDIRECTION;
		*ppCorner2 = NULL;
		*peFlow2 = NO_CARDINALDIRECTION;
		break;
	}
}

// The build may dig its river edge here: both plots of the edge are land of eTeam without a river on the edge, neither
// would have more river edges than iMaxPlotRiverEdges, and a corner of the edge touches a river edge or a lake (not with
// bIgnoreCorners: the AI looks at the edges a dig would open, CvUnitAI::AI_digRiverTerritory)
bool CvPlot::canDigRiver(BuildTypes eBuild, TeamTypes eTeam, bool bIgnoreCorners) const
{
	CvPlot* pOtherPlot;
	CvPlot* pCorner1;
	CvPlot* pCorner2;
	CardinalDirectionTypes eFlow1;
	CardinalDirectionTypes eFlow2;
	DirectionTypes eEdge;
	int iMaxEdges;

	eEdge = (DirectionTypes)GC.getBuildInfo(eBuild).getRiverEdge();
	if (eEdge == NO_DIRECTION || eTeam == NO_TEAM)
	{
		return false;
	}

	pOtherPlot = plotDirection(getX_INLINE(), getY_INLINE(), eEdge);
	if (pOtherPlot == NULL || isWater() || pOtherPlot->isWater())
	{
		return false;
	}

	if (getTeam() != eTeam || pOtherPlot->getTeam() != eTeam)
	{
		return false;
	}

	if (isRiverEdge(eEdge))
	{
		return false;
	}

	iMaxEdges = GC.getBuildInfo(eBuild).getMaxPlotRiverEdges();
	if (iMaxEdges > 0)
	{
		if (getRiverEdgeCount() >= iMaxEdges || pOtherPlot->getRiverEdgeCount() >= iMaxEdges)
		{
			return false;
		}
	}

	if (bIgnoreCorners)
	{
		return true;
	}

	getRiverEdgeCorners(this, eEdge, &pCorner1, &eFlow1, &pCorner2, &eFlow2);
	return (getRiverCornerValue(pCorner1) > 0 || getRiverCornerValue(pCorner2) > 0);
}

// Digs the river edge of the build (when the build is finished): it flows toward the better corner (a lake, then a river
// flowing away, then any river). The plots of the edge owned by eTeam get RiverFeature where it can be.
void CvPlot::digRiver(BuildTypes eBuild, TeamTypes eTeam)
{
	CvPlot* pOtherPlot;
	CvPlot* pCorner1;
	CvPlot* pCorner2;
	CvPlot* apPlots[2];
	CvPlot* pLoopPlot;
	CvCity* pLoopCity;
	CardinalDirectionTypes eFlow1;
	CardinalDirectionTypes eFlow2;
	CardinalDirectionTypes eFlow;
	DirectionTypes eEdge;
	FeatureTypes eFeature;
	ImprovementTypes eImprovement;
	int iDX, iDY;
	int iI;

	eEdge = (DirectionTypes)GC.getBuildInfo(eBuild).getRiverEdge();
	pOtherPlot = (eEdge != NO_DIRECTION) ? plotDirection(getX_INLINE(), getY_INLINE(), eEdge) : NULL;
	if (pOtherPlot == NULL || isRiverEdge(eEdge))
	{
		return;
	}

	getRiverEdgeCorners(this, eEdge, &pCorner1, &eFlow1, &pCorner2, &eFlow2);
	eFlow = (getRiverCornerValue(pCorner2) > getRiverCornerValue(pCorner1)) ? eFlow2 : eFlow1;

	switch (eEdge)
	{
	case DIRECTION_NORTH:
		pOtherPlot->setNOfRiver(true, eFlow);
		break;
	case DIRECTION_EAST:
		setWOfRiver(true, eFlow);
		break;
	case DIRECTION_SOUTH:
		setNOfRiver(true, eFlow);
		break;
	case DIRECTION_WEST:
		pOtherPlot->setWOfRiver(true, eFlow);
		break;
	default:
		break;
	}

	eFeature = (FeatureTypes)GC.getBuildInfo(eBuild).getRiverFeature();
	if (eFeature != NO_FEATURE)
	{
		apPlots[0] = this;
		apPlots[1] = pOtherPlot;
		for (iI = 0; iI < 2; iI++)
		{
			if (apPlots[iI]->getFeatureType() == NO_FEATURE && apPlots[iI]->getTeam() == eTeam && apPlots[iI]->canHaveFeature(eFeature))
			{
				apPlots[iI]->setFeatureType(eFeature);

				// An improvement that cannot stay with the feature keeps the plot as it was
				eImprovement = apPlots[iI]->getImprovementType();
				if (eImprovement != NO_IMPROVEMENT && !apPlots[iI]->canHaveImprovement(eImprovement, eTeam))
				{
					apPlots[iI]->setFeatureType(NO_FEATURE);
				}
			}
		}
	}

	// Fresh water: irrigation, the health of nearby cities and the trade network along rivers
	GC.getMapINLINE().updateIrrigated();

	for (iDX = -2; iDX <= 2; iDX++)
	{
		for (iDY = -2; iDY <= 2; iDY++)
		{
			pLoopPlot = plotXY(getX_INLINE(), getY_INLINE(), iDX, iDY);
			if (pLoopPlot != NULL)
			{
				pLoopCity = pLoopPlot->getPlotCity();
				if (pLoopCity != NULL)
				{
					pLoopCity->updateFreshWaterHealth();
					pLoopCity->updateCityEffects();	// CityCondition/bRiver and bFreshWater of the traits
				}
			}
		}
	}

	GC.getGameINLINE().updatePlotGroups();
}

// RiverEdge (added by Trait Workshop): the build that digs the same edge from the plot on the other side of the edge (the build with
// the opposite RiverEdge and the same RiverFeature, iMaxPlotRiverEdges, iTime and PrereqTech), with that plot in ppOtherPlot.
// NO_BUILD for a build without RiverEdge or without such a build. The progress of the edge is kept once: the builds of the
// south and east edges keep it as the build of the north or west edge of the other plot (getBuildProgress)
BuildTypes CvPlot::getRiverEdgeOtherBuild(BuildTypes eBuild, CvPlot** ppOtherPlot) const
{
	CvPlot* pOtherPlot;
	DirectionTypes eEdge;
	int iOppositeEdge;
	int iI;

	*ppOtherPlot = NULL;

	if (eBuild == NO_BUILD)
	{
		return NO_BUILD;
	}

	const CvBuildInfo& kBuild = GC.getBuildInfo(eBuild);
	eEdge = (DirectionTypes)kBuild.getRiverEdge();
	if (eEdge == NO_DIRECTION)
	{
		return NO_BUILD;
	}

	pOtherPlot = plotDirection(getX_INLINE(), getY_INLINE(), eEdge);
	if (pOtherPlot == NULL)
	{
		return NO_BUILD;
	}

	iOppositeEdge = (eEdge + NUM_DIRECTION_TYPES / 2) % NUM_DIRECTION_TYPES;

	for (iI = 0; iI < GC.getNumBuildInfos(); iI++)
	{
		const CvBuildInfo& kLoopBuild = GC.getBuildInfo((BuildTypes)iI);
		if (kLoopBuild.getRiverEdge() == iOppositeEdge && kLoopBuild.getRiverFeature() == kBuild.getRiverFeature() && kLoopBuild.getMaxPlotRiverEdges() == kBuild.getMaxPlotRiverEdges() && kLoopBuild.getTime() == kBuild.getTime() && kLoopBuild.getTechPrereq() == kBuild.getTechPrereq())
		{
			*ppOtherPlot = pOtherPlot;
			return (BuildTypes)iI;
		}
	}

	return NO_BUILD;
}

// RiverEdge (added by Trait Workshop): the progress of eBuild is kept on the other plot of its edge (south and east edges)
bool CvPlot::isRiverEdgeStoredOnOtherPlot(BuildTypes eBuild) const
{
	CvPlot* pOtherPlot;

	if (eBuild == NO_BUILD)
	{
		return false;
	}

	int iEdge = GC.getBuildInfo(eBuild).getRiverEdge();
	if (iEdge != DIRECTION_SOUTH && iEdge != DIRECTION_EAST)
	{
		return false;
	}

	return (getRiverEdgeOtherBuild(eBuild, &pOtherPlot) != NO_BUILD);
}

// RiverEdge (added by Trait Workshop): corner 0 or 1 of the edge eEdge of this plot, as the plot with the corner at its southeast
CvPlot* CvPlot::getRiverEdgeCorner(DirectionTypes eEdge, int iIndex) const
{
	CvPlot* pCorner1;
	CvPlot* pCorner2;
	CardinalDirectionTypes eFlow1;
	CardinalDirectionTypes eFlow2;

	getRiverEdgeCorners(this, eEdge, &pCorner1, &eFlow1, &pCorner2, &eFlow2);
	return ((iIndex == 0) ? pCorner1 : pCorner2);
}

// RiverEdge (added by Trait Workshop): a river edge or a lake touches the southeast corner of this plot (a new river edge may start there)
bool CvPlot::isRiverCorner() const
{
	return (getRiverCornerValue(this) > 0);
}

// A ship sailing up a river (bRiverNavigation, added by Trait Workshop) may come to this land plot by a river from the adjacent
// pFromPlot: from the sea (the mouth of the river), or from a land plot along the river (as the trade network,
// isRiverConnection) or across it
bool CvPlot::isRiverPassage(const CvPlot* pFromPlot) const
{
	if (pFromPlot == NULL || !isRiver())
	{
		return false;
	}

	if (pFromPlot->isWater())
	{
		return true;
	}

	DirectionTypes eDirection = directionXY(pFromPlot, this);
	return (pFromPlot->isRiverConnection(eDirection) || pFromPlot->isRiverCrossing(eDirection));
}

// RiverEdge of the builds (added by Trait Workshop): the value of digging the edge of eBuild from pPlot, for the two plots of the
// edge that belong to a city of the owner (twice for a plot being worked), in yield points weighted food 3, production 2,
// commerce 1: RiverFeature where it would come (as CvPlot::digRiver), fresh water for a farm (a flat plot without
// irrigation yet), the river yields of a plot without a river and the fresh water health of a city plot. 0 unless a feature
// or fresh water would come: the build takes long, the river commerce alone is not worth it
static int getDigRiverValue(const CvPlot* pPlot, BuildTypes eBuild, PlayerTypes ePlayer)
{
	static const int aiYieldWeight[NUM_YIELD_TYPES] = {3, 2, 1};
	const CvPlot* apPlots[2];
	FeatureTypes eFeature;
	TeamTypes eTeam;
	bool bMain;
	int iValue;
	int iPlotValue;
	int iI, iJ;

	apPlots[0] = pPlot;
	apPlots[1] = plotDirection(pPlot->getX_INLINE(), pPlot->getY_INLINE(), (DirectionTypes)GC.getBuildInfo(eBuild).getRiverEdge());
	if (apPlots[1] == NULL)
	{
		return 0;
	}

	eFeature = (FeatureTypes)GC.getBuildInfo(eBuild).getRiverFeature();
	eTeam = GET_PLAYER(ePlayer).getTeam();
	bMain = false;
	iValue = 0;

	for (iI = 0; iI < 2; iI++)
	{
		const CvPlot* pLoopPlot = apPlots[iI];
		if (pLoopPlot->getOwnerINLINE() != ePlayer || pLoopPlot->getWorkingCity() == NULL)
		{
			continue;
		}

		iPlotValue = 0;

		if (eFeature != NO_FEATURE && pLoopPlot->getFeatureType() == NO_FEATURE && pLoopPlot->getTeam() == eTeam && pLoopPlot->canHaveFeature(eFeature, true))
		{
			for (iJ = 0; iJ < NUM_YIELD_TYPES; iJ++)
			{
				iPlotValue += aiYieldWeight[iJ] * GC.getFeatureInfo(eFeature).getYieldChange(iJ);
			}
			bMain = true;
		}

		if (!pLoopPlot->isRiver())
		{
			for (iJ = 0; iJ < NUM_YIELD_TYPES; iJ++)
			{
				iPlotValue += aiYieldWeight[iJ] * GC.getTerrainInfo(pLoopPlot->getTerrainType()).getRiverYieldChange(iJ);
			}

			if (pLoopPlot->isCity())
			{
				if (!pLoopPlot->isFreshWater())
				{
					iPlotValue += 6;
					bMain = true;
				}
			}
			else if (pLoopPlot->isFlatlands() && !pLoopPlot->isIrrigationAvailable())
			{
				iPlotValue += aiYieldWeight[YIELD_FOOD];
				bMain = true;
			}
		}

		if (pLoopPlot->isBeingWorked())
		{
			iPlotValue *= 2;
		}

		iValue += iPlotValue;
	}

	return (bMain ? iValue : 0);
}

// RiverEdge of the builds (added by Trait Workshop): the best value (getDigRiverValue) of an edge that digging eBuild from pPlot
// would open: an edge at a corner of it that no river edge or lake touches yet. So the AI also digs an edge without a value
// of its own (around a lake the plots already have fresh water) toward plots that gain from the next edge
static int getDigRiverOpenedValue(const CvPlot* pPlot, BuildTypes eBuild, PlayerTypes ePlayer, const std::vector<BuildTypes>& aeBuilds)
{
	const CvPlot* apEdgePlots[4];
	DirectionTypes aeEdges[4];
	const CvPlot* pDugPlot;
	CvPlot* pCorner;
	DirectionTypes eEdge;
	DirectionTypes eDugEdge;
	TeamTypes eTeam;
	int iBestValue;
	int iI, iJ;
	unsigned int uiK;

	eTeam = GET_PLAYER(ePlayer).getTeam();
	eEdge = (DirectionTypes)GC.getBuildInfo(eBuild).getRiverEdge();

	// The dug edge as the south or east edge of a plot, as the edges at a corner below
	pDugPlot = pPlot;
	eDugEdge = eEdge;
	if (eEdge == DIRECTION_NORTH || eEdge == DIRECTION_WEST)
	{
		pDugPlot = plotDirection(pPlot->getX_INLINE(), pPlot->getY_INLINE(), eEdge);
		eDugEdge = (eEdge == DIRECTION_NORTH) ? DIRECTION_SOUTH : DIRECTION_EAST;
	}

	iBestValue = 0;

	for (iI = 0; iI < 2; iI++)
	{
		pCorner = pPlot->getRiverEdgeCorner(eEdge, iI);
		if (pCorner == NULL || pCorner->isRiverCorner())
		{
			continue;
		}

		// The four edges at the corner (the southeast corner of pCorner): the south and east edges of pCorner, the south edge
		// of the plot to its east and the east edge of the plot to its south
		apEdgePlots[0] = pCorner;
		aeEdges[0] = DIRECTION_SOUTH;
		apEdgePlots[1] = pCorner;
		aeEdges[1] = DIRECTION_EAST;
		apEdgePlots[2] = plotDirection(pCorner->getX_INLINE(), pCorner->getY_INLINE(), DIRECTION_EAST);
		aeEdges[2] = DIRECTION_SOUTH;
		apEdgePlots[3] = plotDirection(pCorner->getX_INLINE(), pCorner->getY_INLINE(), DIRECTION_SOUTH);
		aeEdges[3] = DIRECTION_EAST;

		for (iJ = 0; iJ < 4; iJ++)
		{
			if (apEdgePlots[iJ] == NULL || (apEdgePlots[iJ] == pDugPlot && aeEdges[iJ] == eDugEdge))
			{
				continue;
			}

			for (uiK = 0; uiK < aeBuilds.size(); uiK++)
			{
				if (GC.getBuildInfo(aeBuilds[uiK]).getRiverEdge() == aeEdges[iJ] && apEdgePlots[iJ]->canDigRiver(aeBuilds[uiK], eTeam, true))
				{
					iBestValue = std::max(iBestValue, getDigRiverValue(apEdgePlots[iJ], aeBuilds[uiK], ePlayer));
					break;
				}
			}
		}
	}

	return iBestValue;
}

// Returns true if a mission was pushed...
// RiverEdge of the builds (added by Trait Workshop): the worker digs the river edge of the highest value (getDigRiverValue, and
// half the value of the best edge it would open, getDigRiverOpenedValue) in the
// cities of its owner, divided by the path turns, unless another unit goes to build on either plot of the edge
bool CvUnitAI::AI_digRiverTerritory()
{
	PROFILE_FUNC();

	std::vector<BuildTypes> aeBuilds;
	CvPlot* pLoopPlot;
	CvPlot* pBestPlot;
	CvPlot* pOtherPlot;
	BuildTypes eBestBuild;
	int iBestValue;
	int iValue;
	int iPathTurns;
	int iI;
	unsigned int uiJ;

	for (iI = 0; iI < GC.getNumBuildInfos(); iI++)
	{
		const CvBuildInfo& kBuild = GC.getBuildInfo((BuildTypes)iI);
		if (kBuild.getRiverEdge() != NO_DIRECTION && m_pUnitInfo->getBuilds(iI) && (kBuild.getTechPrereq() == NO_TECH || GET_TEAM(getTeam()).isHasTech((TechTypes)kBuild.getTechPrereq())) && GET_PLAYER(getOwnerINLINE()).hasPrereqOrTrait(kBuild.getPrereqOrTraitsVector()))
		{
			aeBuilds.push_back((BuildTypes)iI);
		}
	}

	if (aeBuilds.empty())
	{
		return false;
	}

	CvPlayerAI& kOwner = GET_PLAYER(getOwnerINLINE());
	iBestValue = 0;
	pBestPlot = NULL;
	eBestBuild = NO_BUILD;

	for (iI = 0; iI < GC.getMapINLINE().numPlotsINLINE(); iI++)
	{
		pLoopPlot = GC.getMapINLINE().plotByIndexINLINE(iI);

		if (pLoopPlot->getOwnerINLINE() != getOwnerINLINE() || pLoopPlot->getWorkingCity() == NULL || !AI_plotValid(pLoopPlot))
		{
			continue;
		}

		for (uiJ = 0; uiJ < aeBuilds.size(); uiJ++)
		{
			if (!canBuild(pLoopPlot, aeBuilds[uiJ]))
			{
				continue;
			}

			iValue = getDigRiverValue(pLoopPlot, aeBuilds[uiJ], getOwnerINLINE()) + getDigRiverOpenedValue(pLoopPlot, aeBuilds[uiJ], getOwnerINLINE(), aeBuilds) / 2;
			if (iValue <= 0)
			{
				continue;
			}

			if (pLoopPlot->isVisibleEnemyUnit(this) || kOwner.AI_plotTargetMissionAIs(pLoopPlot, MISSIONAI_BUILD, getGroup()) > 0)
			{
				continue;
			}

			if (pLoopPlot->getRiverEdgeOtherBuild(aeBuilds[uiJ], &pOtherPlot) != NO_BUILD && kOwner.AI_plotTargetMissionAIs(pOtherPlot, MISSIONAI_BUILD, getGroup()) > 0)
			{
				continue;
			}

			if (generatePath(pLoopPlot, 0, true, &iPathTurns))
			{
				iValue *= 1000;
				iValue /= (iPathTurns + 1);

				if (iValue > iBestValue)
				{
					iBestValue = iValue;
					pBestPlot = pLoopPlot;
					eBestBuild = aeBuilds[uiJ];
				}
			}
		}
	}

	if (pBestPlot != NULL)
	{
		getGroup()->pushMission(MISSION_ROUTE_TO, pBestPlot->getX_INLINE(), pBestPlot->getY_INLINE(), 0, false, false, MISSIONAI_BUILD, pBestPlot);
		getGroup()->pushMission(MISSION_BUILD, eBestBuild, -1, 0, (getGroup()->getLengthMissionQueue() > 0), false, MISSIONAI_BUILD, pBestPlot);
		return true;
	}

	return false;
}
