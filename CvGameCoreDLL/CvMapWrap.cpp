// CvMapWrap.cpp (added by Trait Workshop)
//
// MapWrap of the traits: an edge of the map is connected while a living player has a trait with it
// (CvMap::updateTraitWrap, CvMap::setWrap), with what changes at that edge (the cities and their culture), and the ice
// that melts with bMeltIce and comes back (CvMap::setIceMelted, rescueIceTrappedUnits). Python can connect the edges and
// melt the ice too (CvMap::setExtraWrap). With bUnitsWrapX and bUnitsWrapY only the units, the city plots, the culture and the trade
// network of the player cross the edges, and the map stays as it is (CvMap::updateUnitsWrap).

#include "CvGameCoreDLL.h"
#include <algorithm>
#include "CvMap.h"
#include "CvCity.h"
#include "CvPlotGroup.h"
#include "CvGlobals.h"
#include "CvGameAI.h"
#include "CvPlayerAI.h"
#include "CvRandom.h"
#include "CvGameCoreUtils.h"
#include "CvFractal.h"
#include "CvPlot.h"
#include "CvMapGenerator.h"
#include "FAStarNode.h"
#include "CvInitCore.h"
#include "CvInfos.h"
#include "FProfiler.h"
#include "CyArgsList.h"
#include "CvDLLEngineIFaceBase.h"
#include "CvDLLInterfaceIFaceBase.h"
#include "CvDLLIniParserIFaceBase.h"
#include "CvDLLFAStarIFaceBase.h"
#include "CvDLLPythonIFaceBase.h"
#include "CvGame.h"
#include "CvTeamAI.h"
#include "CvArtFileMgr.h"
#include "CvDiploParameters.h"
#include "CvReplayMessage.h"
#include "CvPopupInfo.h"
#include "CvReplayInfo.h"
#include "CvGameTextMgr.h"
#include <set>
#include "CvEventReporter.h"
#include "CvMessageControl.h"

static void rescueIceTrappedUnits(const std::vector<int>& aiFrozenPlots);
static void rebuildLandscape();

// Whether a living player has a trait with MapWrap/bNoWrapX (east and west) or, with bNorthSouth, bNoWrapY (added by Trait Workshop)
static bool isNoWrapTraitAlive(bool bNorthSouth)
{
	int iI;

	for (iI = 0; iI < MAX_CIV_PLAYERS; iI++)
	{
		const CvPlayer& kPlayer = GET_PLAYER((PlayerTypes)iI);

		if (kPlayer.isAlive() && kPlayer.hasTraitFlag(bNorthSouth ? &CvTraitInfo::isNoWrapY : &CvTraitInfo::isNoWrapX))
		{
			return true;
		}
	}

	return false;
}

// MapWrap of the traits during the game (added by Trait Workshop): an edge of the map is connected while a living player has a
// trait with bWrapX (east and west) or bWrapY (north and south), on top of the wrapping the map was made with (the map
// script and the traits the players started with, which stay: m_bBaseWrapX, m_bBaseWrapY). Called when a player gains or
// loses such a trait (CvPlayer::changeFreeTraitCount), when a player with such a trait dies or revives (CvPlayer::setAlive)
// and at the start of the game (CvGame::setFinalInitialized). The ice of the map melts while such a trait with bMeltIce
// connects an edge the map was not made with (setIceMelted). The edges and the ice of Python (setExtraWrap) count too:
// its ice melts whatever the edges are
void CvMap::updateTraitWrap()
{
	std::vector<int> aiFrozenPlots;
	CvWString szBuffer;
	bool bNewWrapX;
	bool bNewWrapY;
	bool bMeltIce;
	bool bIceChanged;
	int iI;

	if (numPlotsINLINE() == 0)
	{
		return;
	}

	// MapWrap/bNoWrapX, bNoWrapY (added by Trait Workshop): the map loses its own wrapping for good, also after the holder dies.
	// The traits and Python can still connect the edges on top of it, as on any map that does not wrap
	if (isNoWrapTraitAlive(false))
	{
		m_bBaseWrapX = false;
	}
	if (isNoWrapTraitAlive(true))
	{
		m_bBaseWrapY = false;
	}

	bNewWrapX = m_bBaseWrapX || m_bExtraWrapX;
	bNewWrapY = m_bBaseWrapY || m_bExtraWrapY;
	bMeltIce = m_bExtraMeltIce;

	for (iI = 0; iI < MAX_CIV_PLAYERS; iI++)
	{
		const CvPlayer& kPlayer = GET_PLAYER((PlayerTypes)iI);

		if (kPlayer.isAlive())
		{
			if (kPlayer.hasTraitFlag(&CvTraitInfo::isWrapX))
			{
				bNewWrapX = true;
			}
			if (kPlayer.hasTraitFlag(&CvTraitInfo::isWrapY))
			{
				bNewWrapY = true;
			}
			if ((!m_bBaseWrapX && kPlayer.hasTraitFlag(&CvTraitInfo::isMeltIceX)) || (!m_bBaseWrapY && kPlayer.hasTraitFlag(&CvTraitInfo::isMeltIceY)))
			{
				bMeltIce = true;
			}
		}
	}

	// The ice melts before the edges are connected, with the edges its art was drawn with: once the landscape was rebuilt for
	// the new edges (setWrap), the engine left the art of the ice of the row next to the south edge on the screen when the
	// north and south edges were connected. The ice comes back after the edges are disconnected, so that it shuts in the
	// units as the edges now are
	if (bMeltIce)
	{
		bIceChanged = setIceMelted(true, aiFrozenPlots);
		setWrap(bNewWrapX, bNewWrapY);
	}
	else
	{
		setWrap(bNewWrapX, bNewWrapY);
		bIceChanged = setIceMelted(false, aiFrozenPlots);
	}

	if (bIceChanged)
	{
		if (GC.getGameINLINE().isFinalInitialized())
		{
			szBuffer = gDLL->getText(bMeltIce ? "TXT_KEY_MAP_ICE_MELTED" : "TXT_KEY_MAP_ICE_FROZEN");

			for (iI = 0; iI < MAX_PLAYERS; iI++)
			{
				if (GET_PLAYER((PlayerTypes)iI).isAlive() && GET_PLAYER((PlayerTypes)iI).isHuman())
				{
					gDLL->getInterfaceIFace()->addMessage(((PlayerTypes)iI), false, GC.getEVENT_MESSAGE_TIME(), szBuffer, NULL, MESSAGE_TYPE_MAJOR_EVENT, NULL, (ColorTypes)GC.getInfoTypeForString("COLOR_HIGHLIGHT_TEXT"));
				}
			}
		}

		if (!bMeltIce)
		{
			rescueIceTrappedUnits(aiFrozenPlots);	// after the message about the ice
		}
	}

	updateUnitsWrap();
}

// The edges and the ice of Python (added by Trait Workshop, CyMap.setExtraWrap): bWrapX connects the east and the west edge,
// bWrapY the north and the south edge, on top of the map and the traits (false does not disconnect an edge that they connect),
// and bMeltIce melts all the ice of the map (false brings it back unless a trait melts it). Saved
void CvMap::setExtraWrap(bool bWrapX, bool bWrapY, bool bMeltIce)
{
	if (m_bExtraWrapX == bWrapX && m_bExtraWrapY == bWrapY && m_bExtraMeltIce == bMeltIce)
	{
		return;
	}

	m_bExtraWrapX = bWrapX;
	m_bExtraWrapY = bWrapY;
	m_bExtraMeltIce = bMeltIce;
	updateTraitWrap();
}

bool CvMap::isExtraWrapX() const
{
	return m_bExtraWrapX;
}

bool CvMap::isExtraWrapY() const
{
	return m_bExtraWrapY;
}

bool CvMap::isExtraMeltIce() const
{
	return m_bExtraMeltIce;
}


// Whether a city reaches an edge of the map whose wrapping changes (CvMap::setWrap): its plots up to iReach plots away (its
// city plots: getPlotRadius, its culture range: getCultureRange)
static bool isCityAtChangingEdge(const CvCity* pCity, int iReach, bool bChangeX, bool bChangeY)
{
	CvMap& kMap = GC.getMapINLINE();

	if (bChangeX && ((pCity->getX_INLINE() < iReach) || (pCity->getX_INLINE() >= kMap.getGridWidthINLINE() - iReach)))
	{
		return true;
	}

	if (bChangeY && ((pCity->getY_INLINE() < iReach) || (pCity->getY_INLINE() >= kMap.getGridHeightINLINE() - iReach)))
	{
		return true;
	}

	return false;
}

// The plots of the culture range of the city with the current wrapping, with their range indexes and the owner, as
// CvCity::changeCultureRangeCitiesAround counts them (CvMap::setWrap)
static void addCultureRangePlots(const CvCity* pCity, std::vector<CvPlot*>& apPlots, std::vector<int>& aiRanges, std::vector<PlayerTypes>& aeOwners)
{
	CvPlot* pLoopPlot;
	int iRange;
	int iCultureRange;
	int iDX, iDY;

	iRange = pCity->getCultureRange();

	for (iDX = -iRange; iDX <= iRange; iDX++)
	{
		for (iDY = -iRange; iDY <= iRange; iDY++)
		{
			iCultureRange = pCity->cultureDistance(iDX, iDY);

			if (iCultureRange <= iRange)
			{
				pLoopPlot = GC.getMapINLINE().plotXYForUnits(pCity->getOwnerINLINE(), pCity->getX_INLINE(), pCity->getY_INLINE(), iDX, iDY);

				if (pLoopPlot != NULL)
				{
					apPlots.push_back(pLoopPlot);
					aiRanges.push_back(std::min(iCultureRange, GC.getNumCultureLevelInfos() - 1));
					aeOwners.push_back(pCity->getOwnerINLINE());
				}
			}
		}
	}
}

// Connects or disconnects the edges of the map during the game (added by Trait Workshop, for MapWrap of the traits). As in
// CvTeam::changeExtraWaterSeeFromCount, the sight is taken away before the change and given again after it. The cities
// whose city plots reach a changing edge leave their plots and count their city plots again (CvCity::beginMapWrapChange,
// endMapWrapChange). The cities whose culture range reaches a changing edge count it again: the plots of the new range
// first, then the plots of the old range are taken away, as a city move does, so the plots in both keep their owner. That
// is done after the sight is back, because a plot that changes its owner moves the sight of its owner. The plots across a
// removed connection lose their owner at once; the plots across a new one have no culture yet and are owned when the city
// spreads its culture there (CvCity::doPlotCulture, when its culture grows at the end of the turn). The path finders,
// the areas and the mountain ranges are made again, the trade routes and the maintenance follow, and the landscape is
// rebuilt
void CvMap::setWrap(bool bNewWrapX, bool bNewWrapY)
{
	std::vector<CvCity*> apEdgeCities;
	std::vector<CvCity*> apCultureCities;
	std::vector<CvPlot*> apOldCulturePlots;	// the culture ranges of apCultureCities before the change
	std::vector<int> aiOldCultureRanges;
	std::vector<PlayerTypes> aeOldCultureOwners;
	CvWString szBuffer;
	CvCity* pLoopCity;
	bool bChangeX;
	bool bChangeY;
	int iI, iLoop;

	bChangeX = (bNewWrapX != isWrapXINLINE());
	bChangeY = (bNewWrapY != isWrapYINLINE());

	if (!bChangeX && !bChangeY)
	{
		return;
	}

	updateSight(false);

	for (iI = 0; iI < MAX_PLAYERS; iI++)
	{
		if (GET_PLAYER((PlayerTypes)iI).isAlive())
		{
			for (pLoopCity = GET_PLAYER((PlayerTypes)iI).firstCity(&iLoop); pLoopCity != NULL; pLoopCity = GET_PLAYER((PlayerTypes)iI).nextCity(&iLoop))
			{
				if (isCityAtChangingEdge(pLoopCity, pLoopCity->getPlotRadius(), bChangeX, bChangeY))
				{
					pLoopCity->beginMapWrapChange();
					apEdgeCities.push_back(pLoopCity);
				}

				if (isCityAtChangingEdge(pLoopCity, pLoopCity->getCultureRange(), bChangeX, bChangeY))
				{
					addCultureRangePlots(pLoopCity, apOldCulturePlots, aiOldCultureRanges, aeOldCultureOwners);
					apCultureCities.push_back(pLoopCity);
				}
			}
		}
	}

	m_bWrapX = bNewWrapX;
	m_bWrapY = bNewWrapY;

	setup();	// the path finders are given the wrapping
	recalculateAreas();
	setPeakRangesDirty();

	updateSight(true);	// and the plot groups

	for (iI = 0; iI < (int)apCultureCities.size(); iI++)
	{
		apCultureCities[iI]->changeCultureRangeCitiesAround(apCultureCities[iI]->plot(), 1);
	}

	for (iI = 0; iI < (int)apOldCulturePlots.size(); iI++)
	{
		apOldCulturePlots[iI]->changeCultureRangeCities(aeOldCultureOwners[iI], aiOldCultureRanges[iI], -1, false);
	}

	updateWorkingCity();

	for (iI = 0; iI < (int)apEdgeCities.size(); iI++)
	{
		apEdgeCities[iI]->endMapWrapChange();
	}

	if (!apCultureCities.empty())
	{
		GC.getGameINLINE().updatePlotGroups();	// the owners the culture ranges changed
	}
	updateIrrigated();
	updateYield();

	for (iI = 0; iI < MAX_PLAYERS; iI++)
	{
		if (GET_PLAYER((PlayerTypes)iI).isAlive())
		{
			GET_PLAYER((PlayerTypes)iI).updateMaintenance();	// the distance to the palace
			GET_PLAYER((PlayerTypes)iI).updateNearbyCityCommerce();	// NearbyCityCommerce of the traits
			GET_PLAYER((PlayerTypes)iI).updateCommerce();	// the modifiers of the buildings of the areas
		}
	}

	GC.getGameINLINE().updateTradeRoutes();

	rebuildLandscape();

	if (GC.getGameINLINE().isFinalInitialized())
	{
		for (iI = 0; iI < MAX_PLAYERS; iI++)
		{
			if (GET_PLAYER((PlayerTypes)iI).isAlive() && GET_PLAYER((PlayerTypes)iI).isHuman())
			{
				if (bChangeX && (isWrapXINLINE() || GC.getGameINLINE().getElapsedGameTurns() > 0))	// a cut at the start: addNoWrapMessages
				{
					szBuffer = gDLL->getText(isWrapXINLINE() ? "TXT_KEY_MAP_WRAP_X_ON" : "TXT_KEY_MAP_WRAP_X_OFF");
					gDLL->getInterfaceIFace()->addMessage(((PlayerTypes)iI), false, GC.getEVENT_MESSAGE_TIME(), szBuffer, NULL, MESSAGE_TYPE_MAJOR_EVENT, NULL, (ColorTypes)GC.getInfoTypeForString("COLOR_HIGHLIGHT_TEXT"));
				}
				if (bChangeY && (isWrapYINLINE() || GC.getGameINLINE().getElapsedGameTurns() > 0))	// a cut at the start: addNoWrapMessages
				{
					szBuffer = gDLL->getText(isWrapYINLINE() ? "TXT_KEY_MAP_WRAP_Y_ON" : "TXT_KEY_MAP_WRAP_Y_OFF");
					gDLL->getInterfaceIFace()->addMessage(((PlayerTypes)iI), false, GC.getEVENT_MESSAGE_TIME(), szBuffer, NULL, MESSAGE_TYPE_MAJOR_EVENT, NULL, (ColorTypes)GC.getInfoTypeForString("COLOR_HIGHLIGHT_TEXT"));
				}
			}
		}
	}
}

// The landscape after an edge was connected or disconnected on the screen: as CvMap::setAllPlotTypes (the World Builder)
static void rebuildLandscape()
{
	if (GC.IsGraphicsInitialized())
	{
		gDLL->getEngineIFace()->RebuildAllPlots();
		GC.getMapINLINE().updateMinimapColor();
		gDLL->getEngineIFace()->SetDirty(MinimapTexture_DIRTY_BIT, true);
		gDLL->getEngineIFace()->SetDirty(GlobeTexture_DIRTY_BIT, true);
		gDLL->getEngineIFace()->SetDirty(CultureBorders_DIRTY_BIT, true);
		gDLL->getInterfaceIFace()->setDirty(ColoredPlots_DIRTY_BIT, true);
	}
}


// Units across the edges (MapWrap/bUnitsWrapX, bUnitsWrapY of the traits). The map stays disconnected (m_bWrapX, m_bWrapY), so the
// areas and the distances end at the edge for everyone, the player with the trait too. These cross it for that player: the
// paths of the units (the path finders of the units are given connected edges in CvMap::setup, and pathValid stops the units
// of the other players there), the attacks (CvSelectionGroup::groupAttack, groupAmphibMove), the sight of the units
// (CvPlot::changeAdjacentSight), the city plots and the culture of the cities (plotCityForUnits, plotXYForUnits), the trade
// network (CvPlot::updatePlotGroup, plotGroupValid) and the screen of the active player (CvMap::isWrapX, isWrapY, plot, which
// only the exe uses)

bool CvMap::isUnitsWrapX(PlayerTypes ePlayer) const
{
	return (ePlayer != NO_PLAYER && m_abUnitsWrapX[ePlayer]);
}

bool CvMap::isUnitsWrapY(PlayerTypes ePlayer) const
{
	return (ePlayer != NO_PLAYER && m_abUnitsWrapY[ePlayer]);
}

bool CvMap::isAnyUnitsWrapX() const
{
	return m_bAnyUnitsWrapX;
}

bool CvMap::isAnyUnitsWrapY() const
{
	return m_bAnyUnitsWrapY;
}

void CvMap::updateAnyUnitsWrap()
{
	int iI;

	m_bAnyUnitsWrapX = false;
	m_bAnyUnitsWrapY = false;

	for (iI = 0; iI < MAX_PLAYERS; iI++)
	{
		if (m_abUnitsWrapX[iI])
		{
			m_bAnyUnitsWrapX = true;
		}
		if (m_abUnitsWrapY[iI])
		{
			m_bAnyUnitsWrapY = true;
		}
	}
}

// The players whose units cross the edges, from the traits of the living players. Called by updateTraitWrap. The sight is taken
// away before the change and given again after it, and the cities of these players whose city plots or culture range reach an
// edge count them again, as in setWrap
void CvMap::updateUnitsWrap()
{
	bool abNewWrapX[MAX_PLAYERS];
	bool abNewWrapY[MAX_PLAYERS];
	std::vector<CvCity*> apEdgeCities;
	std::vector<CvCity*> apCultureCities;
	std::vector<CvPlot*> apOldCulturePlots;	// the culture ranges of apCultureCities before the change
	std::vector<int> aiOldCultureRanges;
	std::vector<PlayerTypes> aeOldCultureOwners;
	CvCity* pLoopCity;
	bool bOldViewX = isWrapX();
	bool bOldViewY = isWrapY();
	bool bChanged = false;
	bool bChangeX;
	bool bChangeY;
	int iI, iLoop;

	for (iI = 0; iI < MAX_PLAYERS; iI++)
	{
		const CvPlayer& kPlayer = GET_PLAYER((PlayerTypes)iI);

		abNewWrapX[iI] = (kPlayer.isAlive() && kPlayer.hasTraitFlag(&CvTraitInfo::isUnitsWrapX));
		abNewWrapY[iI] = (kPlayer.isAlive() && kPlayer.hasTraitFlag(&CvTraitInfo::isUnitsWrapY));
		if (abNewWrapX[iI] != m_abUnitsWrapX[iI] || abNewWrapY[iI] != m_abUnitsWrapY[iI])
		{
			bChanged = true;
		}
	}

	if (!bChanged)
	{
		return;
	}

	updateSight(false);

	for (iI = 0; iI < MAX_PLAYERS; iI++)
	{
		bChangeX = (!isWrapXINLINE() && abNewWrapX[iI] != m_abUnitsWrapX[iI]);
		bChangeY = (!isWrapYINLINE() && abNewWrapY[iI] != m_abUnitsWrapY[iI]);

		if (bChangeX || bChangeY)
		{
			for (pLoopCity = GET_PLAYER((PlayerTypes)iI).firstCity(&iLoop); pLoopCity != NULL; pLoopCity = GET_PLAYER((PlayerTypes)iI).nextCity(&iLoop))
			{
				if (isCityAtChangingEdge(pLoopCity, pLoopCity->getPlotRadius(), bChangeX, bChangeY))
				{
					pLoopCity->beginMapWrapChange();
					apEdgeCities.push_back(pLoopCity);
				}

				if (isCityAtChangingEdge(pLoopCity, pLoopCity->getCultureRange(), bChangeX, bChangeY))
				{
					addCultureRangePlots(pLoopCity, apOldCulturePlots, aiOldCultureRanges, aeOldCultureOwners);
					apCultureCities.push_back(pLoopCity);
				}
			}
		}
	}

	for (iI = 0; iI < MAX_PLAYERS; iI++)
	{
		m_abUnitsWrapX[iI] = abNewWrapX[iI];
		m_abUnitsWrapY[iI] = abNewWrapY[iI];
	}
	updateAnyUnitsWrap();
	setup();	// the path finders

	updateSight(true);	// and the plot groups

	for (iI = 0; iI < (int)apCultureCities.size(); iI++)
	{
		apCultureCities[iI]->changeCultureRangeCitiesAround(apCultureCities[iI]->plot(), 1);
	}

	for (iI = 0; iI < (int)apOldCulturePlots.size(); iI++)
	{
		apOldCulturePlots[iI]->changeCultureRangeCities(aeOldCultureOwners[iI], aiOldCultureRanges[iI], -1, false);
	}

	updateWorkingCity();

	for (iI = 0; iI < (int)apEdgeCities.size(); iI++)
	{
		apEdgeCities[iI]->endMapWrapChange();
	}

	for (iI = 0; iI < MAX_PLAYERS; iI++)
	{
		if (GET_PLAYER((PlayerTypes)iI).isAlive())
		{
			GET_PLAYER((PlayerTypes)iI).updateMaintenance();	// across the edges (getUnitsPlotDistance)
		}
	}

	for (iI = 0; iI < numPlotsINLINE(); iI++)
	{
		plotByIndexINLINE(iI)->updatePotentialCityWork();
	}

	if (!apCultureCities.empty())
	{
		GC.getGameINLINE().updatePlotGroups();	// the owners the culture ranges changed
	}

	if (isWrapX() != bOldViewX || isWrapY() != bOldViewY)
	{
		rebuildLandscape();
	}
}

// CvGame::setActivePlayer: the screen of the new active player connects other edges than the one of the old
void CvMap::updateViewWrap(PlayerTypes eOldActivePlayer)
{
	PlayerTypes eActivePlayer = GC.getGameINLINE().getActivePlayer();

	if ((!isWrapXINLINE() && isUnitsWrapX(eActivePlayer) != isUnitsWrapX(eOldActivePlayer)) ||
		(!isWrapYINLINE() && isUnitsWrapY(eActivePlayer) != isUnitsWrapY(eOldActivePlayer)))
	{
		rebuildLandscape();
	}
}

// Whether two plots are next to each other only across an edge of the map that is not connected, and across which edges
static bool isEdgeStep(const CvPlot* pFromPlot, const CvPlot* pToPlot, bool& bEdgeX, bool& bEdgeY)
{
	CvMap& kMap = GC.getMapINLINE();
	int iDX = abs(pFromPlot->getX_INLINE() - pToPlot->getX_INLINE());
	int iDY = abs(pFromPlot->getY_INLINE() - pToPlot->getY_INLINE());

	bEdgeX = (!kMap.isWrapXINLINE() && iDX > 1 && iDX == kMap.getGridWidthINLINE() - 1);
	bEdgeY = (!kMap.isWrapYINLINE() && iDY > 1 && iDY == kMap.getGridHeightINLINE() - 1);

	if (!bEdgeX && !bEdgeY)
	{
		return false;
	}

	return ((bEdgeX || xDistance(pFromPlot->getX_INLINE(), pToPlot->getX_INLINE()) <= 1) && (bEdgeY || yDistance(pFromPlot->getY_INLINE(), pToPlot->getY_INLINE()) <= 1));
}

// A step across an edge that the units of ePlayer can take, where stepDistance is not 1
bool CvMap::isUnitsEdgeStep(PlayerTypes ePlayer, const CvPlot* pFromPlot, const CvPlot* pToPlot) const
{
	bool bEdgeX;
	bool bEdgeY;

	if (!isUnitsWrapX(ePlayer) && !isUnitsWrapY(ePlayer))
	{
		return false;
	}

	return (isEdgeStep(pFromPlot, pToPlot, bEdgeX, bEdgeY) && (!bEdgeX || isUnitsWrapX(ePlayer)) && (!bEdgeY || isUnitsWrapY(ePlayer)));
}

// pathValid: a step across an edge that the units of ePlayer cannot take. The path finder has the edges connected once any
// player crosses them
bool CvMap::isEdgeStepBlocked(PlayerTypes ePlayer, const CvPlot* pFromPlot, const CvPlot* pToPlot) const
{
	bool bEdgeX;
	bool bEdgeY;

	if (!m_bAnyUnitsWrapX && !m_bAnyUnitsWrapY)
	{
		return false;
	}

	return (isEdgeStep(pFromPlot, pToPlot, bEdgeX, bEdgeY) && ((bEdgeX && !isUnitsWrapX(ePlayer)) || (bEdgeY && !isUnitsWrapY(ePlayer))));
}

// A step across an edge that is not connected on the screen of the active player: the unit is set down there, or it would slide
// across the whole map. Only for the graphics
bool CvMap::isEdgeStepOffView(const CvPlot* pFromPlot, const CvPlot* pToPlot) const
{
	return (pFromPlot != NULL && pToPlot != NULL && isEdgeStepBlocked(GC.getGameINLINE().getActivePlayer(), pFromPlot, pToPlot));
}

// estimateDirection: the difference of two plots that are next to each other across an edge that units cross
void CvMap::adjustEdgeStep(int& iDX, int& iDY) const
{
	bool bEdgeX = (m_bAnyUnitsWrapX && !isWrapXINLINE() && abs(iDX) > 1 && abs(iDX) == getGridWidthINLINE() - 1);
	bool bEdgeY = (m_bAnyUnitsWrapY && !isWrapYINLINE() && abs(iDY) > 1 && abs(iDY) == getGridHeightINLINE() - 1);

	if ((bEdgeX || bEdgeY) && (bEdgeX || abs(iDX) <= 1) && (bEdgeY || abs(iDY) <= 1))
	{
		if (bEdgeX)
		{
			iDX = ((iDX > 0) ? -1 : 1);
		}
		if (bEdgeY)
		{
			iDY = ((iDY > 0) ? -1 : 1);
		}
	}
}

// pathHeuristic: stepDistance across the edges that any units cross. The path finder does not say whose path it is; for the
// others it is lower than it could be, which does not change the length of the path
int CvMap::getUnitsStepDistance(int iFromX, int iFromY, int iToX, int iToY) const
{
	return std::max(coordDistance(iFromX, iToX, getGridWidthINLINE(), isWrapXINLINE() || m_bAnyUnitsWrapX), coordDistance(iFromY, iToY, getGridHeightINLINE(), isWrapYINLINE() || m_bAnyUnitsWrapY));
}

// plotForUnitsINLINE, off the map
CvPlot* CvMap::plotAcrossEdge(PlayerTypes ePlayer, int iX, int iY) const
{
	int iMapX;
	int iMapY;

	if (iX == INVALID_PLOT_COORD || iY == INVALID_PLOT_COORD)
	{
		return NULL;
	}

	iMapX = coordRange(iX, getGridWidthINLINE(), isWrapXINLINE() || isUnitsWrapX(ePlayer));
	iMapY = coordRange(iY, getGridHeightINLINE(), isWrapYINLINE() || isUnitsWrapY(ePlayer));

	return (isPlotINLINE(iMapX, iMapY) ? &(m_pMapPlots[plotNumINLINE(iMapX, iMapY)]) : NULL);
}


// The city plots and the culture across the edges (added by Trait Workshop; see CvMap.h)
bool CvMap::isUnitsWrap(PlayerTypes ePlayer) const
{
	return (isUnitsWrapX(ePlayer) || isUnitsWrapY(ePlayer));
}

CvPlot* CvMap::plotXYForUnits(PlayerTypes ePlayer, int iX, int iY, int iDX, int iDY) const
{
	return plotForUnitsINLINE(ePlayer, iX + iDX, iY + iDY);
}

CvPlot* CvMap::plotCityForUnits(PlayerTypes ePlayer, int iX, int iY, int iIndex) const
{
	return plotForUnitsINLINE(ePlayer, iX + GC.getCityPlotX()[iIndex], iY + GC.getCityPlotY()[iIndex]);
}

CvPlot* CvMap::plotCityForAnyUnits(int iX, int iY, int iIndex) const
{
	int iPlotX = iX + GC.getCityPlotX()[iIndex];
	int iPlotY = iY + GC.getCityPlotY()[iIndex];
	CvPlot* pPlot = plotINLINE(iPlotX, iPlotY);

	if (pPlot == NULL && (m_bAnyUnitsWrapX || m_bAnyUnitsWrapY))
	{
		pPlot = plotINLINE(coordRange(iPlotX, getGridWidthINLINE(), isWrapXINLINE() || m_bAnyUnitsWrapX), coordRange(iPlotY, getGridHeightINLINE(), isWrapYINLINE() || m_bAnyUnitsWrapY));
	}

	return pPlot;
}

// plotCityXY: the shorter way from a city to a plot across the edges its owner crosses
void CvMap::wrapUnitsDifference(PlayerTypes ePlayer, int& iDX, int& iDY) const
{
	if (!isWrapXINLINE() && isUnitsWrapX(ePlayer))
	{
		iDX = wrapCoordDifference(iDX, getGridWidthINLINE(), true);
	}
	if (!isWrapYINLINE() && isUnitsWrapY(ePlayer))
	{
		iDY = wrapCoordDifference(iDY, getGridHeightINLINE(), true);
	}
}

// plotDistance for the distance maintenance: across the edges the units of ePlayer cross (added by Trait Workshop)
int CvMap::getUnitsPlotDistance(PlayerTypes ePlayer, int iX1, int iY1, int iX2, int iY2) const
{
	int iDX = coordDistance(iX1, iX2, getGridWidthINLINE(), isWrapXINLINE() || isUnitsWrapX(ePlayer));
	int iDY = coordDistance(iY1, iY2, getGridHeightINLINE(), isWrapYINLINE() || isUnitsWrapY(ePlayer));

	return (std::max(iDX, iDY) + (std::min(iDX, iDY) / 2));
}

// MapWrap/bNoWrapX, bNoWrapY (added by Trait Workshop): at the start of the game (CvGame::update, before the first turn), tells
// the human players whose units do not cross the edges that the map does not wrap, and which leader and trait have cut it. The
// same way as for a game option that a trait turns on (notifyGameOption of CvHookGameOptions.py): the event log and a popup with OK
void CvMap::addNoWrapMessages() const
{
	CvWString szBuffer;
	CvPopupInfo* pInfo;
	bool bX;
	bool bY;
	bool bTraitX;
	bool bTraitY;
	int iI;
	int iJ;
	int iK;

	bX = !isWrapXINLINE();	// the edges that no trait has been named for yet
	bY = !isWrapYINLINE();

	for (iI = 0; iI < MAX_CIV_PLAYERS; iI++)
	{
		const CvPlayer& kHolder = GET_PLAYER((PlayerTypes)iI);

		if (!kHolder.isAlive())
		{
			continue;
		}

		const std::vector<TraitTypes>& aeTraits = kHolder.getHeldTraits();

		for (iJ = 0; iJ < (int)aeTraits.size(); iJ++)
		{
			const CvTraitInfo& kTrait = GC.getTraitInfo(aeTraits[iJ]);

			bTraitX = (bX && kTrait.isNoWrapX());
			bTraitY = (bY && kTrait.isNoWrapY());
			if (!bTraitX && !bTraitY)
			{
				continue;
			}

			szBuffer = gDLL->getText((bTraitX && bTraitY) ? "TXT_KEY_MAP_NOT_CONNECTED" : (bTraitX ? "TXT_KEY_MAP_NOT_CONNECTED_X" : "TXT_KEY_MAP_NOT_CONNECTED_Y"), GC.getLeaderHeadInfo(kHolder.getLeaderType()).getTextKeyWide(), kTrait.getTextKeyWide());

			for (iK = 0; iK < MAX_PLAYERS; iK++)
			{
				if (GET_PLAYER((PlayerTypes)iK).isAlive() && GET_PLAYER((PlayerTypes)iK).isHuman() && !isUnitsWrap((PlayerTypes)iK))
				{
					gDLL->getInterfaceIFace()->addMessage(((PlayerTypes)iK), true, GC.getEVENT_MESSAGE_TIME(), szBuffer, NULL, MESSAGE_TYPE_MAJOR_EVENT, NULL, (ColorTypes)GC.getInfoTypeForString("COLOR_GREEN"));

					pInfo = new CvPopupInfo(BUTTONPOPUP_TEXT);
					if (NULL != pInfo)
					{
						pInfo->setText(szBuffer);
						gDLL->getInterfaceIFace()->addPopup(pInfo, (PlayerTypes)iK);
					}
				}
			}

			bX = (bX && !bTraitX);
			bY = (bY && !bTraitY);
		}
	}
}

// For findAreasAcrossEdges: adds the area of one of the two plots when the area of the other is in aiAreas
static bool joinAreasAcrossEdge(const CvPlot* pPlotA, const CvPlot* pPlotB, std::vector<int>& aiAreas)
{
	bool bHasA;
	bool bHasB;

	if (pPlotA == NULL || pPlotB == NULL || pPlotA->isWater() != pPlotB->isWater())	// as areaValid
	{
		return false;
	}

	bHasA = (std::find(aiAreas.begin(), aiAreas.end(), pPlotA->getArea()) != aiAreas.end());
	bHasB = (std::find(aiAreas.begin(), aiAreas.end(), pPlotB->getArea()) != aiAreas.end());

	if (bHasA == bHasB)
	{
		return false;
	}

	aiAreas.push_back(bHasA ? pPlotB->getArea() : pPlotA->getArea());
	return true;
}

// iArea and the areas that touch it across the edges ePlayer crosses, directly or through other areas: on a connected map they
// would be one area
void CvMap::findAreasAcrossEdges(PlayerTypes ePlayer, int iArea, std::vector<int>& aiAreas) const
{
	bool bEdgeX = (!isWrapXINLINE() && isUnitsWrapX(ePlayer));
	bool bEdgeY = (!isWrapYINLINE() && isUnitsWrapY(ePlayer));
	bool bChanged;
	int iStep;
	int iI;

	aiAreas.clear();
	aiAreas.push_back(iArea);

	if (!bEdgeX && !bEdgeY)
	{
		return;
	}

	do
	{
		bChanged = false;

		for (iStep = -1; iStep <= 1; iStep++)
		{
			if (bEdgeX)
			{
				for (iI = 0; iI < getGridHeightINLINE(); iI++)
				{
					if (joinAreasAcrossEdge(plotINLINE(0, iI), plotForUnitsINLINE(ePlayer, -1, iI + iStep), aiAreas))
					{
						bChanged = true;
					}
				}
			}
			if (bEdgeY)
			{
				for (iI = 0; iI < getGridWidthINLINE(); iI++)
				{
					if (joinAreasAcrossEdge(plotINLINE(iI, 0), plotForUnitsINLINE(ePlayer, iI + iStep, -1), aiAreas))
					{
						bChanged = true;
					}
				}
			}
		}
	} while (bChanged);
}

bool CvMap::isAreaAcrossEdges(PlayerTypes ePlayer, int iFromArea, int iToArea) const
{
	std::vector<int> aiAreas;

	if (!isUnitsWrap(ePlayer))
	{
		return false;
	}

	findAreasAcrossEdges(ePlayer, iFromArea, aiAreas);

	return (std::find(aiAreas.begin(), aiAreas.end(), iToArea) != aiAreas.end());
}

// isPotentialCityWorkForArea across the edges ePlayer crosses, for the culture of its cities there: a land plot of the area of
// the city, or of an area joined to it across the edges, is within iRadius of this plot
bool CvPlot::isPotentialCityWorkAcrossEdges(PlayerTypes ePlayer, int iArea, int iRadius) const
{
	CvMap& kMap = GC.getMapINLINE();
	std::vector<int> aiAreas;
	CvPlot* pLoopPlot;
	int iI;

	if (!kMap.isUnitsWrap(ePlayer))
	{
		return false;
	}

	kMap.findAreasAcrossEdges(ePlayer, iArea, aiAreas);

	for (iI = 0; iI < calculateNumCityPlots(iRadius); iI++)
	{
		pLoopPlot = kMap.plotCityForUnits(ePlayer, getX_INLINE(), getY_INLINE(), iI);

		if (pLoopPlot != NULL && (!pLoopPlot->isWater() || GC.getDefineINT("WATER_POTENTIAL_CITY_WORK_FOR_AREA")))
		{
			if (std::find(aiAreas.begin(), aiAreas.end(), pLoopPlot->getArea()) != aiAreas.end())
			{
				return true;
			}
		}
	}

	return false;
}


// The ice of MapWrap/bMeltIce (CvMap::setIceMelted): the impassable features on water (FEATURE_ICE in BtS)
static bool isMeltableIce(const CvPlot* pPlot)
{
	return (pPlot->isWater() && pPlot->getFeatureType() != NO_FEATURE && GC.getFeatureInfo(pPlot->getFeatureType()).isImpassable());
}

// Water a ship can enter (rescueIceTrappedUnits): not the ice
static bool isOpenWater(const CvPlot* pPlot)
{
	return (pPlot->isWater() && !pPlot->isImpassable());
}

// The sea units the ice that came back shuts in (CvMap::updateTraitWrap, after setIceMelted): a unit on a plot that froze,
// or in a part of the sea the ice cut off from the largest part of its area (the open sea), moves to the nearest plot of
// that largest part it can be in, with the conditions of CvUnit::jumpToNearestValidPlot (its cargo goes with it). The parts
// are the plots of open water joined through the eight directions; only the areas with a plot that froze are looked at. A
// unit that can cross impassable plots stays, and so does a unit with nowhere to go
static void rescueIceTrappedUnits(const std::vector<int>& aiFrozenPlots)
{
	CvMap& kMap = GC.getMapINLINE();
	std::vector<int> aiPart(kMap.numPlotsINLINE(), -1);	// the part of each plot of open water in the areas looked at
	std::vector<int> aiPartSize;
	std::vector<int> aiPartArea;	// the ID of the area of each part
	std::vector<int> aiAreas;	// the IDs of the areas with a plot that froze
	std::vector<int> aiMainParts;	// the largest part of each of them, -1 if it has no open water
	std::vector<int> aiStack;
	std::vector<CvUnit*> apTrappedUnits;
	std::vector<int> aiTrappedMainParts;	// the part each of them moves to
	CvWString szBuffer;
	CvPlot* pLoopPlot;
	CvPlot* pPartPlot;
	CvPlot* pAdjacentPlot;
	CvPlot* pBestPlot;
	CvUnit* pLoopUnit;
	std::vector<int>::iterator it;
	int iPart;
	int iMainPart;
	int iIndex;
	int iValue;
	int iBestValue;
	int iI, iJ, iLoop;

	for (iI = 0; iI < (int)aiFrozenPlots.size(); iI++)
	{
		pLoopPlot = kMap.plotByIndexINLINE(aiFrozenPlots[iI]);

		if (std::find(aiAreas.begin(), aiAreas.end(), pLoopPlot->getArea()) == aiAreas.end())
		{
			aiAreas.push_back(pLoopPlot->getArea());
		}
	}

	if (aiAreas.empty())
	{
		return;
	}

	for (iI = 0; iI < kMap.numPlotsINLINE(); iI++)
	{
		pLoopPlot = kMap.plotByIndexINLINE(iI);

		if (aiPart[iI] == -1 && isOpenWater(pLoopPlot) && std::find(aiAreas.begin(), aiAreas.end(), pLoopPlot->getArea()) != aiAreas.end())
		{
			iPart = (int)aiPartSize.size();
			aiPartSize.push_back(0);
			aiPartArea.push_back(pLoopPlot->getArea());
			aiPart[iI] = iPart;
			aiStack.push_back(iI);

			while (!aiStack.empty())
			{
				pPartPlot = kMap.plotByIndexINLINE(aiStack.back());
				aiStack.pop_back();
				aiPartSize[iPart]++;

				for (iJ = 0; iJ < NUM_DIRECTION_TYPES; iJ++)
				{
					pAdjacentPlot = plotDirection(pPartPlot->getX_INLINE(), pPartPlot->getY_INLINE(), (DirectionTypes)iJ);

					if (pAdjacentPlot != NULL && isOpenWater(pAdjacentPlot))
					{
						iIndex = kMap.plotNumINLINE(pAdjacentPlot->getX_INLINE(), pAdjacentPlot->getY_INLINE());

						if (aiPart[iIndex] == -1)
						{
							aiPart[iIndex] = iPart;
							aiStack.push_back(iIndex);
						}
					}
				}
			}
		}
	}

	for (iI = 0; iI < (int)aiAreas.size(); iI++)
	{
		iMainPart = -1;

		for (iJ = 0; iJ < (int)aiPartSize.size(); iJ++)
		{
			if (aiPartArea[iJ] == aiAreas[iI] && (iMainPart == -1 || aiPartSize[iJ] > aiPartSize[iMainPart]))
			{
				iMainPart = iJ;
			}
		}

		aiMainParts.push_back(iMainPart);
	}

	// The units are moved after they are all found
	for (iI = 0; iI < MAX_PLAYERS; iI++)
	{
		if (GET_PLAYER((PlayerTypes)iI).isAlive())
		{
			for (pLoopUnit = GET_PLAYER((PlayerTypes)iI).firstUnit(&iLoop); pLoopUnit != NULL; pLoopUnit = GET_PLAYER((PlayerTypes)iI).nextUnit(&iLoop))
			{
				pLoopPlot = pLoopUnit->plot();

				if (pLoopPlot != NULL && pLoopPlot->isWater() && pLoopUnit->getDomainType() == DOMAIN_SEA && !pLoopUnit->isCargo() && !pLoopUnit->canMoveImpassable())
				{
					it = std::find(aiAreas.begin(), aiAreas.end(), pLoopPlot->getArea());

					if (it != aiAreas.end())
					{
						iMainPart = aiMainParts[it - aiAreas.begin()];

						if (iMainPart != -1 && aiPart[kMap.plotNumINLINE(pLoopPlot->getX_INLINE(), pLoopPlot->getY_INLINE())] != iMainPart)
						{
							apTrappedUnits.push_back(pLoopUnit);
							aiTrappedMainParts.push_back(iMainPart);
						}
					}
				}
			}
		}
	}

	for (iI = 0; iI < (int)apTrappedUnits.size(); iI++)
	{
		pLoopUnit = apTrappedUnits[iI];
		pBestPlot = NULL;
		iBestValue = MAX_INT;

		for (iJ = 0; iJ < kMap.numPlotsINLINE(); iJ++)
		{
			if (aiPart[iJ] == aiTrappedMainParts[iI])
			{
				pLoopPlot = kMap.plotByIndexINLINE(iJ);

				if (pLoopPlot->isValidDomainForLocation(*pLoopUnit) && pLoopUnit->canMoveInto(pLoopPlot))
				{
					if (pLoopUnit->canEnterArea(pLoopPlot->getTeam(), pLoopPlot->area()) && !pLoopUnit->isEnemy(pLoopPlot->getTeam(), pLoopPlot))
					{
						if (pLoopPlot->isRevealed(pLoopUnit->getTeam(), false))
						{
							iValue = plotDistance(pLoopUnit->getX_INLINE(), pLoopUnit->getY_INLINE(), pLoopPlot->getX_INLINE(), pLoopPlot->getY_INLINE());

							if (iValue < iBestValue)
							{
								iBestValue = iValue;
								pBestPlot = pLoopPlot;
							}
						}
					}
				}
			}
		}

		if (pBestPlot != NULL)
		{
			pLoopUnit->setXY(pBestPlot->getX_INLINE(), pBestPlot->getY_INLINE());

			if (GET_PLAYER(pLoopUnit->getOwnerINLINE()).isHuman())
			{
				szBuffer = gDLL->getText("TXT_KEY_MAP_ICE_UNIT_MOVED", pLoopUnit->getNameKey());
				gDLL->getInterfaceIFace()->addMessage(pLoopUnit->getOwnerINLINE(), false, GC.getEVENT_MESSAGE_TIME(), szBuffer, NULL, MESSAGE_TYPE_INFO, pLoopUnit->getButton(), (ColorTypes)GC.getInfoTypeForString("COLOR_WHITE"), pLoopUnit->getX_INLINE(), pLoopUnit->getY_INLINE(), true, true);
			}
		}
	}
}

// MapWrap/bMeltIce of the traits (added by Trait Workshop): melts all the ice of the map (isMeltableIce), remembering where it was,
// or brings it back there (not where a bonus, an improvement or another feature is now; aiFrozenPlots gets the plots it
// came back to). The ice cuts the trade network (isTradeNetworkImpassable), so the plot groups are made again; it does not
// change the areas. Returns whether a plot changed. Called by updateTraitWrap, which tells the players and moves the sea
// units the ice that came back shuts in (rescueIceTrappedUnits)
bool CvMap::setIceMelted(bool bNewValue, std::vector<int>& aiFrozenPlots)
{
	CvPlot* pLoopPlot;
	FeatureTypes eFeature;
	int iChanged;
	int iI;

	if (bNewValue == m_bIceMelted)
	{
		return false;
	}

	m_bIceMelted = bNewValue;
	iChanged = 0;

	if (bNewValue)
	{
		for (iI = 0; iI < numPlotsINLINE(); iI++)
		{
			pLoopPlot = plotByIndexINLINE(iI);

			if (isMeltableIce(pLoopPlot))
			{
				m_aiMeltedIcePlots.push_back(iI);
				m_aiMeltedIceFeatures.push_back(pLoopPlot->getFeatureType());
				m_aiMeltedIceVarieties.push_back(pLoopPlot->getFeatureVariety());
				pLoopPlot->setFeatureType(NO_FEATURE);
				iChanged++;
			}
		}
	}
	else
	{
		for (iI = 0; iI < (int)m_aiMeltedIcePlots.size(); iI++)
		{
			pLoopPlot = plotByIndexINLINE(m_aiMeltedIcePlots[iI]);
			eFeature = (FeatureTypes)m_aiMeltedIceFeatures[iI];

			if (pLoopPlot != NULL && eFeature > NO_FEATURE && eFeature < GC.getNumFeatureInfos())
			{
				if (pLoopPlot->getBonusType() == NO_BONUS && pLoopPlot->getImprovementType() == NO_IMPROVEMENT && pLoopPlot->canHaveFeature(eFeature))
				{
					pLoopPlot->setFeatureType(eFeature, m_aiMeltedIceVarieties[iI]);
					aiFrozenPlots.push_back(m_aiMeltedIcePlots[iI]);
				}
			}
		}

		m_aiMeltedIcePlots.clear();
		m_aiMeltedIceFeatures.clear();
		m_aiMeltedIceVarieties.clear();
		iChanged = (int)aiFrozenPlots.size();
	}

	if (iChanged == 0)
	{
		return false;
	}

	GC.getGameINLINE().updatePlotGroups();

	if (GC.IsGraphicsInitialized())
	{
		updateMinimapColor();
		gDLL->getEngineIFace()->SetDirty(MinimapTexture_DIRTY_BIT, true);
		gDLL->getEngineIFace()->SetDirty(GlobeTexture_DIRTY_BIT, true);
	}

	return true;
}

// Whether a civilization or leader in the game starts with a trait that connects the edges of the map (added by Trait Workshop):
// MapWrap/bWrapX (east and west) or, with bNorthSouth, MapWrap/bWrapY (north and south), or with bNoWrap the trait that cuts
// them (bNoWrapX, bNoWrapY). Used by CvMap::reset, so like
// isTraitListInGame it asks the slots: the map is made before the players are. Only the traits the players start with count
// (isStartingTrait); the traits given during the game connect the edges later (CvMap::updateTraitWrap). A slot whose
// civilization or leader is not chosen yet does not count
bool CvGame::isMapWrapInGame(bool bNorthSouth, bool bNoWrap) const
{
	int iI, iJ;

	for (iI = 0; iI < MAX_CIV_PLAYERS; iI++)
	{
		SlotStatus eStatus = GC.getInitCore().getSlotStatus((PlayerTypes)iI);

		if (eStatus == SS_TAKEN || eStatus == SS_COMPUTER)
		{
			CivilizationTypes eCiv = GC.getInitCore().getCiv((PlayerTypes)iI);
			LeaderHeadTypes eLeader = GC.getInitCore().getLeader((PlayerTypes)iI);

			if (eCiv == NO_CIVILIZATION || eLeader == NO_LEADER)
			{
				continue;
			}

			for (iJ = 0; iJ < GC.getNumTraitInfos(); iJ++)
			{
				const CvTraitInfo& kTrait = GC.getTraitInfo((TraitTypes)iJ);

				if (bNorthSouth ? (bNoWrap ? kTrait.isNoWrapY() : kTrait.isWrapY()) : (bNoWrap ? kTrait.isNoWrapX() : kTrait.isWrapX()))
				{
					if (isStartingTrait(eCiv, eLeader, (TraitTypes)iJ))
					{
						return true;
					}
				}
			}
		}
	}

	return false;
}

// MapWrap of the traits (added by Trait Workshop): a player who starts with the trait connects the edges of the map, on top of
// the map script. Only for a new map (not a scenario or a saved game, which keep their own wrapping)
// (called by reset, for a new map)
void CvMap::applyTraitMapWrap()
{
	if (GC.getNumTraitInfos() > 0)
	{
		// bNoWrapX, bNoWrapY first, so that the map script makes a map that does not wrap; bWrapX, bWrapY connect on top of it
		if (GC.getGameINLINE().isMapWrapInGame(false, true))
		{
			m_bWrapX = false;
		}
		if (GC.getGameINLINE().isMapWrapInGame(true, true))
		{
			m_bWrapY = false;
		}
		if (GC.getGameINLINE().isMapWrapInGame(false))
		{
			m_bWrapX = true;
		}
		if (GC.getGameINLINE().isMapWrapInGame(true))
		{
			m_bWrapY = true;
		}
	}
}
