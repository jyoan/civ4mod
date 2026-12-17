//
//	FILE:	 CvMap.cpp
//	AUTHOR:  Soren Johnson
//	PURPOSE: Game map class
//-----------------------------------------------------------------------------
//	Copyright (c) 2004 Firaxis Games, Inc. All rights reserved.
//-----------------------------------------------------------------------------
//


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
#include "CvGameCoreUtils.h"
#include "CvMap.h"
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
#include "CvDLLFAStarIFaceBase.h"
#include "CvDLLPythonIFaceBase.h"

// Public Functions...

CvMap::CvMap()
{
	CvMapInitData defaultMapData;

	m_paiNumBonus = NULL;
	m_paiNumBonusOnLand = NULL;

	m_pMapPlots = NULL;

	reset(&defaultMapData);
}


CvMap::~CvMap()
{
	uninit();
}

// FUNCTION: init()
// Initializes the map.
// Parameters:
//	pInitInfo					- Optional init structure (used for WB load)
// Returns:
//	nothing.
void CvMap::init(CvMapInitData* pInitInfo/*=NULL*/)
{
	int iX, iY;

	PROFILE("CvMap::init");
	gDLL->logMemState( CvString::format("CvMap::init begin - world size=%s, climate=%s, sealevel=%s, num custom options=%6", 
		GC.getWorldInfo(GC.getInitCore().getWorldSize()).getDescription(), 
		GC.getClimateInfo(GC.getInitCore().getClimate()).getDescription(), 
		GC.getSeaLevelInfo(GC.getInitCore().getSeaLevel()).getDescription(),
		GC.getInitCore().getNumCustomMapOptions()).c_str() );

	gDLL->getPythonIFace()->callFunction(gDLL->getPythonIFace()->getMapScriptModule(), "beforeInit");

	//--------------------------------
	// Init saved data
	reset(pInitInfo);

	//--------------------------------
	// Init containers
	m_areas.init();

	//--------------------------------
	// Init non-saved data
	setup();

	//--------------------------------
	// Init other game data
	gDLL->logMemState("CvMap before init plots");
	m_pMapPlots = new CvPlot[numPlotsINLINE()];
	for (iX = 0; iX < getGridWidthINLINE(); iX++)
	{
		gDLL->callUpdater();
		for (iY = 0; iY < getGridHeightINLINE(); iY++)
		{
			plotSorenINLINE(iX, iY)->init(iX, iY);
		}
	}
	calculateAreas();
	gDLL->logMemState("CvMap after init plots");
}


void CvMap::uninit()
{
	SAFE_DELETE_ARRAY(m_paiNumBonus);
	SAFE_DELETE_ARRAY(m_paiNumBonusOnLand);

	SAFE_DELETE_ARRAY(m_pMapPlots);

	m_areas.uninit();
}

// FUNCTION: reset()
// Initializes data members that are serialized.
void CvMap::reset(CvMapInitData* pInitInfo)
{
	int iI;

	//--------------------------------
	// Uninit class
	uninit();

	//
	// set grid size
	// initially set in terrain cell units
	//
	m_iGridWidth = (GC.getInitCore().getWorldSize() != NO_WORLDSIZE) ? GC.getWorldInfo(GC.getInitCore().getWorldSize()).getGridWidth (): 0;	//todotw:tcells wide
	m_iGridHeight = (GC.getInitCore().getWorldSize() != NO_WORLDSIZE) ? GC.getWorldInfo(GC.getInitCore().getWorldSize()).getGridHeight (): 0;

	// allow grid size override
	if (pInitInfo)
	{
		m_iGridWidth	= pInitInfo->m_iGridW;
		m_iGridHeight	= pInitInfo->m_iGridH;
	}
	else
	{
		// check map script for grid size override
		if (GC.getInitCore().getWorldSize() != NO_WORLDSIZE)
		{
			std::vector<int> out;
			CyArgsList argsList;
			argsList.add(GC.getInitCore().getWorldSize());
			bool ok = gDLL->getPythonIFace()->callFunction(gDLL->getPythonIFace()->getMapScriptModule(), "getGridSize", argsList.makeFunctionArgs(), &out);

			if (ok && !gDLL->getPythonIFace()->pythonUsingDefaultImpl() && out.size() == 2)
			{
				m_iGridWidth = out[0];
				m_iGridHeight = out[1];
				FAssertMsg(m_iGridWidth > 0 && m_iGridHeight > 0, "the width and height returned by python getGridSize() must be positive");
			}
		}

		// convert to plot dimensions
		if (GC.getNumLandscapeInfos() > 0)
		{
			m_iGridWidth *= GC.getLandscapeInfo(GC.getActiveLandscapeID()).getPlotsPerCellX();
			m_iGridHeight *= GC.getLandscapeInfo(GC.getActiveLandscapeID()).getPlotsPerCellY();
		}
	}

	m_iLandPlots = 0;
	m_iOwnedPlots = 0;

	if (pInitInfo)
	{
		m_iTopLatitude = pInitInfo->m_iTopLatitude;
		m_iBottomLatitude = pInitInfo->m_iBottomLatitude;
	}
	else
	{
		// Check map script for latitude override (map script beats ini file)

		long resultTop = -1, resultBottom = -1;
		bool okX = gDLL->getPythonIFace()->callFunction(gDLL->getPythonIFace()->getMapScriptModule(), "getTopLatitude", NULL, &resultTop);
		bool overrideX = !gDLL->getPythonIFace()->pythonUsingDefaultImpl();
		bool okY = gDLL->getPythonIFace()->callFunction(gDLL->getPythonIFace()->getMapScriptModule(), "getBottomLatitude", NULL, &resultBottom);
		bool overrideY = !gDLL->getPythonIFace()->pythonUsingDefaultImpl();

		if (okX && okY && overrideX && overrideY && resultTop != -1 && resultBottom != -1)
		{
			m_iTopLatitude = resultTop;
			m_iBottomLatitude = resultBottom;
		}
	}

	m_iTopLatitude = std::min(m_iTopLatitude, 90);
	m_iTopLatitude = std::max(m_iTopLatitude, -90);
	m_iBottomLatitude = std::min(m_iBottomLatitude, 90);
	m_iBottomLatitude = std::max(m_iBottomLatitude, -90);

	m_iNextRiverID = 0;

	// Regions (added by Trait Workshop)
	m_bRegionsCalculated = false;
	m_aiPlotRegion.clear();
	m_abRegionNewWorld.clear();

	// Mountain ranges (added by Trait Workshop)
	m_bPeakRangesCalculated = false;
	m_aiPlotPeakRange.clear();
	m_aiPeakRangeTunnels.clear();

	//
	// set wrapping
	//
	m_bWrapX = true;
	m_bWrapY = false;
	if (pInitInfo)
	{
		m_bWrapX = pInitInfo->m_bWrapX;
		m_bWrapY = pInitInfo->m_bWrapY;
	}
	else
	{
		// Check map script for wrap override (map script beats ini file)

		long resultX = -1, resultY = -1;
		bool okX = gDLL->getPythonIFace()->callFunction(gDLL->getPythonIFace()->getMapScriptModule(), "getWrapX", NULL, &resultX);
		bool overrideX = !gDLL->getPythonIFace()->pythonUsingDefaultImpl();
		bool okY = gDLL->getPythonIFace()->callFunction(gDLL->getPythonIFace()->getMapScriptModule(), "getWrapY", NULL, &resultY);
		bool overrideY = !gDLL->getPythonIFace()->pythonUsingDefaultImpl();

		if (okX && okY && overrideX && overrideY && resultX != -1 && resultY != -1)
		{
			m_bWrapX = (resultX != 0);
			m_bWrapY = (resultY != 0);
		}

		// MapWrap of the traits (added by Trait Workshop): a player who starts with the trait connects the edges of the map, on top of
		// the map script. Only for a new map (not a scenario or a saved game, which keep their own wrapping)
		if (GC.getNumTraitInfos() > 0)
		{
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

	// MapWrap of the traits (added by Trait Workshop): the wrapping the map is made with stays under the traits gained later
	m_bBaseWrapX = m_bWrapX;
	m_bBaseWrapY = m_bWrapY;

	// MapWrap/bMeltIce of the traits (added by Trait Workshop)
	m_bIceMelted = false;
	m_aiMeltedIcePlots.clear();
	m_aiMeltedIceFeatures.clear();
	m_aiMeltedIceVarieties.clear();

	if (GC.getNumBonusInfos())
	{
		FAssertMsg((0 < GC.getNumBonusInfos()), "GC.getNumBonusInfos() is not greater than zero but an array is being allocated in CvMap::reset");
		FAssertMsg(m_paiNumBonus==NULL, "mem leak m_paiNumBonus");
		m_paiNumBonus = new int[GC.getNumBonusInfos()];
		FAssertMsg(m_paiNumBonusOnLand==NULL, "mem leak m_paiNumBonusOnLand");
		m_paiNumBonusOnLand = new int[GC.getNumBonusInfos()];
		for (iI = 0; iI < GC.getNumBonusInfos(); iI++)
		{
			m_paiNumBonus[iI] = 0;
			m_paiNumBonusOnLand[iI] = 0;
		}
	}

	m_areas.removeAll();
}


// FUNCTION: setup()
// Initializes all data that is not serialized but needs to be initialized after loading.
void CvMap::setup()
{
	PROFILE("CvMap::setup");

	gDLL->getFAStarIFace()->Initialize(&GC.getPathFinder(), getGridWidthINLINE(), getGridHeightINLINE(), isWrapXINLINE(), isWrapYINLINE(), pathDestValid, pathHeuristic, pathCost, pathValid, pathAdd, NULL, NULL);
	gDLL->getFAStarIFace()->Initialize(&GC.getInterfacePathFinder(), getGridWidthINLINE(), getGridHeightINLINE(), isWrapXINLINE(), isWrapYINLINE(), pathDestValid, pathHeuristic, pathCost, pathValid, pathAdd, NULL, NULL);
	gDLL->getFAStarIFace()->Initialize(&GC.getStepFinder(), getGridWidthINLINE(), getGridHeightINLINE(), isWrapXINLINE(), isWrapYINLINE(), stepDestValid, stepHeuristic, stepCost, stepValid, stepAdd, NULL, NULL);
	gDLL->getFAStarIFace()->Initialize(&GC.getRouteFinder(), getGridWidthINLINE(), getGridHeightINLINE(), isWrapXINLINE(), isWrapYINLINE(), NULL, NULL, NULL, routeValid, NULL, NULL, NULL);
	gDLL->getFAStarIFace()->Initialize(&GC.getBorderFinder(), getGridWidthINLINE(), getGridHeightINLINE(), isWrapXINLINE(), isWrapYINLINE(), NULL, NULL, NULL, borderValid, NULL, NULL, NULL);
	gDLL->getFAStarIFace()->Initialize(&GC.getAreaFinder(), getGridWidthINLINE(), getGridHeightINLINE(), isWrapXINLINE(), isWrapYINLINE(), NULL, NULL, NULL, areaValid, NULL, joinArea, NULL);
	gDLL->getFAStarIFace()->Initialize(&GC.getPlotGroupFinder(), getGridWidthINLINE(), getGridHeightINLINE(), isWrapXINLINE(), isWrapYINLINE(), NULL, NULL, NULL, plotGroupValid, NULL, countPlotGroup, NULL);
}


//////////////////////////////////////
// graphical only setup
//////////////////////////////////////
void CvMap::setupGraphical()
{
	if (!GC.IsGraphicsInitialized())
		return;

	if (m_pMapPlots != NULL)
	{
		int iI;
		for (iI = 0; iI < numPlotsINLINE(); iI++)
		{
			gDLL->callUpdater();	// allow windows msgs to update
			plotByIndexINLINE(iI)->setupGraphical();
		}
	}
}


void CvMap::erasePlots()
{
	int iI;

	for (iI = 0; iI < numPlotsINLINE(); iI++)
	{
		plotByIndexINLINE(iI)->erase();
	}
}


void CvMap::setRevealedPlots(TeamTypes eTeam, bool bNewValue, bool bTerrainOnly)
{
	PROFILE_FUNC();

	int iI;

	for (iI = 0; iI < numPlotsINLINE(); iI++)
	{
		plotByIndexINLINE(iI)->setRevealed(eTeam, bNewValue, bTerrainOnly, NO_TEAM, false);
	}

	GC.getGameINLINE().updatePlotGroups();
}


void CvMap::setAllPlotTypes(PlotTypes ePlotType)
{
	//float startTime = (float) timeGetTime();

	for(int i=0;i<numPlotsINLINE();i++)
	{
		plotByIndexINLINE(i)->setPlotType(ePlotType, false, false);
	}

	recalculateAreas();

	//rebuild landscape
	gDLL->getEngineIFace()->RebuildAllPlots();

	//mark minimap as dirty
	gDLL->getEngineIFace()->SetDirty(MinimapTexture_DIRTY_BIT, true);
	gDLL->getEngineIFace()->SetDirty(GlobeTexture_DIRTY_BIT, true);
	
	//float endTime = (float) timeGetTime();
	//OutputDebugString(CvString::format("[Jason] setAllPlotTypes: %f\n", endTime - startTime).c_str());
}


// XXX generalize these funcs? (macro?)
void CvMap::doTurn()
{
	PROFILE("CvMap::doTurn()")

	int iI;

	for (iI = 0; iI < numPlotsINLINE(); iI++)
	{
		plotByIndexINLINE(iI)->doTurn();
	}
}


void CvMap::updateFlagSymbols()
{
	PROFILE_FUNC();

	CvPlot* pLoopPlot;
	int iI;

	for (iI = 0; iI < numPlotsINLINE(); iI++)
	{
		pLoopPlot = plotByIndexINLINE(iI);

		if (pLoopPlot->isFlagDirty())
		{
			pLoopPlot->updateFlagSymbol();
			pLoopPlot->setFlagDirty(false);
		}
	}
}


void CvMap::updateFog()
{
	int iI;

	for (iI = 0; iI < numPlotsINLINE(); iI++)
	{
		plotByIndexINLINE(iI)->updateFog();
	}
}


void CvMap::updateVisibility()
{
	int iI;

	for (iI = 0; iI < numPlotsINLINE(); iI++)
	{
		plotByIndexINLINE(iI)->updateVisibility();
	}
}


void CvMap::updateSymbolVisibility()
{
	int iI;

	for (iI = 0; iI < numPlotsINLINE(); iI++)
	{
		plotByIndexINLINE(iI)->updateSymbolVisibility();
	}
}


void CvMap::updateSymbols()
{
	int iI;

	for (iI = 0; iI < numPlotsINLINE(); iI++)
	{
		plotByIndexINLINE(iI)->updateSymbols();
	}
}


void CvMap::updateMinimapColor()
{
	int iI;

	for (iI = 0; iI < numPlotsINLINE(); iI++)
	{
		plotByIndexINLINE(iI)->updateMinimapColor();
	}
}


void CvMap::updateSight(bool bIncrement)
{
	for (int iI = 0; iI < numPlotsINLINE(); iI++)
	{
		plotByIndexINLINE(iI)->updateSight(bIncrement, false);
	}

	GC.getGameINLINE().updatePlotGroups();
}


void CvMap::updateIrrigated()
{
	int iI;

	for (iI = 0; iI < numPlotsINLINE(); iI++)
	{
		plotByIndexINLINE(iI)->updateIrrigated();
	}
}


void CvMap::updateCenterUnit()
{
	int iI;

	for (iI = 0; iI < numPlotsINLINE(); iI++)
	{
		plotByIndexINLINE(iI)->updateCenterUnit();
	}
}


void CvMap::updateWorkingCity()
{
	int iI;

	for (iI = 0; iI < numPlotsINLINE(); iI++)
	{
		plotByIndexINLINE(iI)->updateWorkingCity();
	}
}


void CvMap::updateMinOriginalStartDist(CvArea* pArea)
{
	PROFILE_FUNC();

	CvPlot* pStartingPlot;
	CvPlot* pLoopPlot;
	int iDist;
	int iI, iJ;

	for (iI = 0; iI < numPlotsINLINE(); iI++)
	{
		pLoopPlot = plotByIndexINLINE(iI);

		if (pLoopPlot->area() == pArea)
		{
			pLoopPlot->setMinOriginalStartDist(-1);
		}
	}

	for (iI = 0; iI < MAX_CIV_PLAYERS; iI++)
	{
		pStartingPlot = GET_PLAYER((PlayerTypes)iI).getStartingPlot();

		if (pStartingPlot != NULL)
		{
			if (pStartingPlot->area() == pArea)
			{
				for (iJ = 0; iJ < numPlotsINLINE(); iJ++)
				{
					pLoopPlot = plotByIndexINLINE(iJ);

					if (pLoopPlot->area() == pArea)
					{
						
						//iDist = GC.getMapINLINE().calculatePathDistance(pStartingPlot, pLoopPlot);
						iDist = stepDistance(pStartingPlot->getX_INLINE(), pStartingPlot->getY_INLINE(), pLoopPlot->getX_INLINE(), pLoopPlot->getY_INLINE());

						if (iDist != -1)
						{
						    //int iCrowDistance = plotDistance(pStartingPlot->getX_INLINE(), pStartingPlot->getY_INLINE(), pLoopPlot->getX_INLINE(), pLoopPlot->getY_INLINE());
						    //iDist = std::min(iDist,  iCrowDistance * 2);
							if ((pLoopPlot->getMinOriginalStartDist() == -1) || (iDist < pLoopPlot->getMinOriginalStartDist()))
							{
								pLoopPlot->setMinOriginalStartDist(iDist);
							}
						}
					}
				}
			}
		}
	}
}


void CvMap::updateYield()
{
	int iI;

	for (iI = 0; iI < numPlotsINLINE(); iI++)
	{
		plotByIndexINLINE(iI)->updateYield();
	}
}


void CvMap::verifyUnitValidPlot()
{
	for (int iI = 0; iI < numPlotsINLINE(); iI++)
	{
		plotByIndexINLINE(iI)->verifyUnitValidPlot();
	}
}


void CvMap::combinePlotGroups(PlayerTypes ePlayer, CvPlotGroup* pPlotGroup1, CvPlotGroup* pPlotGroup2)
{
	CLLNode<XYCoords>* pPlotNode;
	CvPlotGroup* pNewPlotGroup;
	CvPlotGroup* pOldPlotGroup;
	CvPlot* pPlot;

	FAssertMsg(pPlotGroup1 != NULL, "pPlotGroup is not assigned to a valid value");
	FAssertMsg(pPlotGroup2 != NULL, "pPlotGroup is not assigned to a valid value");

	if (pPlotGroup1 == pPlotGroup2)
	{
		return;
	}

	if (pPlotGroup1->getLengthPlots() > pPlotGroup2->getLengthPlots())
	{
		pNewPlotGroup = pPlotGroup1;
		pOldPlotGroup = pPlotGroup2;
	}
	else
	{
		pNewPlotGroup = pPlotGroup2;
		pOldPlotGroup = pPlotGroup1;
	}

	pPlotNode = pOldPlotGroup->headPlotsNode();
	while (pPlotNode != NULL)
	{
		pPlot = plotSorenINLINE(pPlotNode->m_data.iX, pPlotNode->m_data.iY);
		pNewPlotGroup->addPlot(pPlot);
		pPlotNode = pOldPlotGroup->deletePlotsNode(pPlotNode);
	}
}

CvPlot* CvMap::syncRandPlot(int iFlags, int iArea, int iMinUnitDistance, int iTimeout)
{
	CvPlot* pPlot;
	CvPlot* pTestPlot;
	CvPlot* pLoopPlot;
	bool bValid;
	int iCount;
	int iDX, iDY;

	pPlot = NULL;

	iCount = 0;

	while (iCount < iTimeout)
	{
		pTestPlot = plotSorenINLINE(GC.getGameINLINE().getSorenRandNum(getGridWidthINLINE(), "Rand Plot Width"), GC.getGameINLINE().getSorenRandNum(getGridHeightINLINE(), "Rand Plot Height"));

		FAssertMsg(pTestPlot != NULL, "TestPlot is not assigned a valid value");

		if ((iArea == -1) || (pTestPlot->getArea() == iArea))
		{
			bValid = true;

			if (bValid)
			{
				if (iMinUnitDistance != -1)
				{
					for (iDX = -(iMinUnitDistance); iDX <= iMinUnitDistance; iDX++)
					{
						for (iDY = -(iMinUnitDistance); iDY <= iMinUnitDistance; iDY++)
						{
							pLoopPlot	= plotXY(pTestPlot->getX_INLINE(), pTestPlot->getY_INLINE(), iDX, iDY);

							if (pLoopPlot != NULL)
							{
								// Barbarian/bSpawnInSight (added by Trait Workshop): the units of those teams do not keep barbarians away
								if ((iFlags & RANDPLOT_BARBARIAN_SPAWN) ? pLoopPlot->isSpawnBlockingUnit() : pLoopPlot->isUnit())
								{
									bValid = false;
								}
							}
						}
					}
				}
			}

			if (bValid)
			{
				if (iFlags & RANDPLOT_LAND)
				{
					if (pTestPlot->isWater())
					{
						bValid = false;
					}
				}
			}

			if (bValid)
			{
				if (iFlags & RANDPLOT_UNOWNED)
				{
					if (pTestPlot->isOwned())
					{
						bValid = false;
					}
				}
			}

			if (bValid)
			{
				if (iFlags & RANDPLOT_ADJACENT_UNOWNED)
				{
					if (pTestPlot->isAdjacentOwned())
					{
						bValid = false;
					}
				}
			}

			if (bValid)
			{
				if (iFlags & RANDPLOT_ADJACENT_LAND)
				{
					if (!(pTestPlot->isAdjacentToLand()))
					{
						bValid = false;
					}
				}
			}

			if (bValid)
			{
				if (iFlags & RANDPLOT_PASSIBLE)
				{
					if (pTestPlot->isImpassable())
					{
						bValid = false;
					}
				}
			}

			if (bValid)
			{
				if (iFlags & RANDPLOT_NOT_VISIBLE_TO_CIV)
				{
					if (pTestPlot->isVisibleToCivTeam())
					{
						bValid = false;
					}
				}
			}

			if (bValid)
			{
				if (iFlags & RANDPLOT_NOT_CITY)
				{
					if (pTestPlot->isCity())
					{
						bValid = false;
					}
				}
			}

			if (bValid)
			{
				// Barbarian/bSpawnInSight (added by Trait Workshop): in the sight of those teams too, but not on a unit nor in a city of
				// theirs or of the other civilizations
				if (iFlags & RANDPLOT_BARBARIAN_SPAWN)
				{
					if (pTestPlot->isUnit() || (pTestPlot->isCity() && pTestPlot->getPlotCity()->getOwnerINLINE() != BARBARIAN_PLAYER) || pTestPlot->isVisibleToSpawnBlockingTeam())
					{
						bValid = false;
					}
				}
			}

			if (bValid)
			{
				pPlot = pTestPlot;
				break;
			}
		}

		iCount++;
	}

	return pPlot;
}


CvCity* CvMap::findCity(int iX, int iY, PlayerTypes eOwner, TeamTypes eTeam, bool bSameArea, bool bCoastalOnly, TeamTypes eTeamAtWarWith, DirectionTypes eDirection, CvCity* pSkipCity)
{
	PROFILE_FUNC();

	CvCity* pLoopCity;
	CvCity* pBestCity;
	int iValue;
	int iBestValue;
	int iLoop;
	int iI;

	// XXX look for barbarian cities???

	iBestValue = MAX_INT;
	pBestCity = NULL;

	for (iI = 0; iI < MAX_PLAYERS; iI++)
	{
		if (GET_PLAYER((PlayerTypes)iI).isAlive())
		{
			if ((eOwner == NO_PLAYER) || (iI == eOwner))
			{
				if ((eTeam == NO_TEAM) || (GET_PLAYER((PlayerTypes)iI).getTeam() == eTeam))
				{
					for (pLoopCity = GET_PLAYER((PlayerTypes)iI).firstCity(&iLoop); pLoopCity != NULL; pLoopCity = GET_PLAYER((PlayerTypes)iI).nextCity(&iLoop))
					{
						if (!bSameArea || (pLoopCity->area() == plotINLINE(iX, iY)->area()) || (bCoastalOnly && (pLoopCity->waterArea() == plotINLINE(iX, iY)->area())))
						{
							if (!bCoastalOnly || pLoopCity->isCoastal(GC.getMIN_WATER_SIZE_FOR_OCEAN()))
							{
								if ((eTeamAtWarWith == NO_TEAM) || atWar(GET_PLAYER((PlayerTypes)iI).getTeam(), eTeamAtWarWith))
								{
									if ((eDirection == NO_DIRECTION) || (estimateDirection(dxWrap(pLoopCity->getX_INLINE() - iX), dyWrap(pLoopCity->getY_INLINE() - iY)) == eDirection))
									{
										if ((pSkipCity == NULL) || (pLoopCity != pSkipCity))
										{
											iValue = plotDistance(iX, iY, pLoopCity->getX_INLINE(), pLoopCity->getY_INLINE());

											if (iValue < iBestValue)
											{
												iBestValue = iValue;
												pBestCity = pLoopCity;
											}
										}
									}
								}
							}
						}
					}
				}
			}
		}
	}

	return pBestCity;
}


CvSelectionGroup* CvMap::findSelectionGroup(int iX, int iY, PlayerTypes eOwner, bool bReadyToSelect, bool bWorkers)
{
	CvSelectionGroup* pLoopSelectionGroup;
	CvSelectionGroup* pBestSelectionGroup;
	int iValue;
	int iBestValue;
	int iLoop;
	int iI;

	// XXX look for barbarian cities???

	iBestValue = MAX_INT;
	pBestSelectionGroup = NULL;

	for (iI = 0; iI < MAX_PLAYERS; iI++)
	{
		if (GET_PLAYER((PlayerTypes)iI).isAlive())
		{
			if ((eOwner == NO_PLAYER) || (iI == eOwner))
			{
				for(pLoopSelectionGroup = GET_PLAYER((PlayerTypes)iI).firstSelectionGroup(&iLoop); pLoopSelectionGroup != NULL; pLoopSelectionGroup = GET_PLAYER((PlayerTypes)iI).nextSelectionGroup(&iLoop))
				{
					if (!bReadyToSelect || pLoopSelectionGroup->readyToSelect())
					{
						if (!bWorkers || pLoopSelectionGroup->hasWorker())
						{
							iValue = plotDistance(iX, iY, pLoopSelectionGroup->getX(), pLoopSelectionGroup->getY());

							if (iValue < iBestValue)
							{
								iBestValue = iValue;
								pBestSelectionGroup = pLoopSelectionGroup;
							}
						}
					}
				}
			}
		}
	}

	return pBestSelectionGroup;
}


CvArea* CvMap::findBiggestArea(bool bWater)
{
	CvArea* pLoopArea;
	CvArea* pBestArea;
	int iValue;
	int iBestValue;
	int iLoop;

	iBestValue = 0;
	pBestArea = NULL;

	for(pLoopArea = firstArea(&iLoop); pLoopArea != NULL; pLoopArea = nextArea(&iLoop))
	{
		if (pLoopArea->isWater() == bWater)
		{
			iValue = pLoopArea->getNumTiles();

			if (iValue > iBestValue)
			{
				iBestValue = iValue;
				pBestArea = pLoopArea;
			}
		}
	}

	return pBestArea;
}


int CvMap::getMapFractalFlags()
{
	int wrapX = 0;
	if (isWrapXINLINE())
	{
		wrapX = (int)CvFractal::FRAC_WRAP_X;
	}

	int wrapY = 0;
	if (isWrapYINLINE())
	{
		wrapY = (int)CvFractal::FRAC_WRAP_Y;
	}

	return (wrapX | wrapY);
}


//"Check plots for wetlands or seaWater.  Returns true if found"
bool CvMap::findWater(CvPlot* pPlot, int iRange, bool bFreshWater)
{
	PROFILE("CvMap::findWater()");

	CvPlot* pLoopPlot;
	int iDX, iDY;

	for (iDX = -(iRange); iDX <= iRange; iDX++)
	{
		for (iDY = -(iRange); iDY <= iRange; iDY++)
		{
			pLoopPlot	= plotXY(pPlot->getX_INLINE(), pPlot->getY_INLINE(), iDX, iDY);

			if (pLoopPlot != NULL)
			{
				if (bFreshWater)
				{
					if (pLoopPlot->isFreshWater())
					{
						return true;
					}
				}
				else
				{
					if (pLoopPlot->isWater())
					{
						return true;
					}
				}
			}
		}
	}

	return false;
}


bool CvMap::isPlot(int iX, int iY) const
{
	return isPlotINLINE(iX, iY);
}


int CvMap::numPlots() const																											 
{
	return numPlotsINLINE();
}


int CvMap::plotNum(int iX, int iY) const
{
	return plotNumINLINE(iX, iY);
}


int CvMap::plotX(int iIndex) const
{
	return (iIndex % getGridWidthINLINE());
}


int CvMap::plotY(int iIndex) const
{
	return (iIndex / getGridWidthINLINE());
}


int CvMap::pointXToPlotX(float fX)
{
	float fWidth, fHeight;
	gDLL->getEngineIFace()->GetLandscapeGameDimensions(fWidth, fHeight);
	return (int)(((fX + (fWidth/2.0f)) / fWidth) * getGridWidthINLINE());
}


float CvMap::plotXToPointX(int iX)
{
	float fWidth, fHeight;
	gDLL->getEngineIFace()->GetLandscapeGameDimensions(fWidth, fHeight);
	return ((iX * fWidth) / ((float)getGridWidthINLINE())) - (fWidth / 2.0f) + (GC.getPLOT_SIZE() / 2.0f);
}


int CvMap::pointYToPlotY(float fY)
{
	float fWidth, fHeight;
	gDLL->getEngineIFace()->GetLandscapeGameDimensions(fWidth, fHeight);
	return (int)(((fY + (fHeight/2.0f)) / fHeight) * getGridHeightINLINE());
}


float CvMap::plotYToPointY(int iY)
{
	float fWidth, fHeight;
	gDLL->getEngineIFace()->GetLandscapeGameDimensions(fWidth, fHeight);
	return ((iY * fHeight) / ((float)getGridHeightINLINE())) - (fHeight / 2.0f) + (GC.getPLOT_SIZE() / 2.0f);
}


float CvMap::getWidthCoords()																	
{
	return (GC.getPLOT_SIZE() * ((float)getGridWidthINLINE()));
}


float CvMap::getHeightCoords()																	
{
	return (GC.getPLOT_SIZE() * ((float)getGridHeightINLINE()));
}


int CvMap::maxPlotDistance()
{
	return std::max(1, plotDistance(0, 0, ((isWrapXINLINE()) ? (getGridWidthINLINE() / 2) : (getGridWidthINLINE() - 1)), ((isWrapYINLINE()) ? (getGridHeightINLINE() / 2) : (getGridHeightINLINE() - 1))));
}


int CvMap::maxStepDistance()
{
	return std::max(1, stepDistance(0, 0, ((isWrapXINLINE()) ? (getGridWidthINLINE() / 2) : (getGridWidthINLINE() - 1)), ((isWrapYINLINE()) ? (getGridHeightINLINE() / 2) : (getGridHeightINLINE() - 1))));
}


int CvMap::getGridWidth() const
{
	return getGridWidthINLINE();
}


int CvMap::getGridHeight() const
{
	return getGridHeightINLINE();
}


int CvMap::getLandPlots()
{
	return m_iLandPlots;
}


void CvMap::changeLandPlots(int iChange)
{
	m_iLandPlots = (m_iLandPlots + iChange);
	FAssert(getLandPlots() >= 0);
}


int CvMap::getOwnedPlots()
{
	return m_iOwnedPlots;
}


void CvMap::changeOwnedPlots(int iChange)
{
	m_iOwnedPlots = (m_iOwnedPlots + iChange);
	FAssert(getOwnedPlots() >= 0);
}


int CvMap::getTopLatitude()
{
	return m_iTopLatitude;
}


int CvMap::getBottomLatitude()
{
	return m_iBottomLatitude;
}


int CvMap::getNextRiverID()
{
	return m_iNextRiverID;
}


void CvMap::incrementNextRiverID()
{
	m_iNextRiverID++;
}


bool CvMap::isWrapX()
{
	return isWrapXINLINE();
}


bool CvMap::isWrapY()
{
	return isWrapYINLINE();
}

bool CvMap::isWrap()
{
	return isWrapINLINE();
}

static void rescueIceTrappedUnits(const std::vector<int>& aiFrozenPlots);

// MapWrap of the traits during the game (added by Trait Workshop): an edge of the map is connected while a living player has a
// trait with bWrapX (east and west) or bWrapY (north and south), on top of the wrapping the map was made with (the map
// script and the traits the players started with, which stay: m_bBaseWrapX, m_bBaseWrapY). Called when a player gains or
// loses such a trait (CvPlayer::changeFreeTraitCount), when a player with such a trait dies or revives (CvPlayer::setAlive)
// and at the start of the game (CvGame::setFinalInitialized). The ice of the map melts while such a trait with bMeltIce
// connects an edge the map was not made with (setIceMelted)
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

	bNewWrapX = m_bBaseWrapX;
	bNewWrapY = m_bBaseWrapY;
	bMeltIce = false;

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
				pLoopPlot = plotXY(pCity->getX_INLINE(), pCity->getY_INLINE(), iDX, iDY);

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

	if (GC.IsGraphicsInitialized())
	{
		// As CvMap::setAllPlotTypes (the World Builder)
		gDLL->getEngineIFace()->RebuildAllPlots();
		updateMinimapColor();
		gDLL->getEngineIFace()->SetDirty(MinimapTexture_DIRTY_BIT, true);
		gDLL->getEngineIFace()->SetDirty(GlobeTexture_DIRTY_BIT, true);
		gDLL->getInterfaceIFace()->setDirty(ColoredPlots_DIRTY_BIT, true);
	}

	if (GC.getGameINLINE().isFinalInitialized())
	{
		for (iI = 0; iI < MAX_PLAYERS; iI++)
		{
			if (GET_PLAYER((PlayerTypes)iI).isAlive() && GET_PLAYER((PlayerTypes)iI).isHuman())
			{
				if (bChangeX)
				{
					szBuffer = gDLL->getText(isWrapXINLINE() ? "TXT_KEY_MAP_WRAP_X_ON" : "TXT_KEY_MAP_WRAP_X_OFF");
					gDLL->getInterfaceIFace()->addMessage(((PlayerTypes)iI), false, GC.getEVENT_MESSAGE_TIME(), szBuffer, NULL, MESSAGE_TYPE_MAJOR_EVENT, NULL, (ColorTypes)GC.getInfoTypeForString("COLOR_HIGHLIGHT_TEXT"));
				}
				if (bChangeY)
				{
					szBuffer = gDLL->getText(isWrapYINLINE() ? "TXT_KEY_MAP_WRAP_Y_ON" : "TXT_KEY_MAP_WRAP_Y_OFF");
					gDLL->getInterfaceIFace()->addMessage(((PlayerTypes)iI), false, GC.getEVENT_MESSAGE_TIME(), szBuffer, NULL, MESSAGE_TYPE_MAJOR_EVENT, NULL, (ColorTypes)GC.getInfoTypeForString("COLOR_HIGHLIGHT_TEXT"));
				}
			}
		}
	}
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

WorldSizeTypes CvMap::getWorldSize()
{
	return GC.getInitCore().getWorldSize();
}


ClimateTypes CvMap::getClimate()
{
	return GC.getInitCore().getClimate();
}


SeaLevelTypes CvMap::getSeaLevel()
{
	return GC.getInitCore().getSeaLevel();
}



int CvMap::getNumCustomMapOptions()
{
	return GC.getInitCore().getNumCustomMapOptions();
}


CustomMapOptionTypes CvMap::getCustomMapOption(int iOption)
{
	return GC.getInitCore().getCustomMapOption(iOption);
}


int CvMap::getNumBonuses(BonusTypes eIndex)													
{
	FAssertMsg(eIndex >= 0, "eIndex is expected to be non-negative (invalid Index)");
	FAssertMsg(eIndex < GC.getNumBonusInfos(), "eIndex is expected to be within maximum bounds (invalid Index)");
	return m_paiNumBonus[eIndex];
}


void CvMap::changeNumBonuses(BonusTypes eIndex, int iChange)									
{
	FAssertMsg(eIndex >= 0, "eIndex is expected to be non-negative (invalid Index)");
	FAssertMsg(eIndex < GC.getNumBonusInfos(), "eIndex is expected to be within maximum bounds (invalid Index)");
	m_paiNumBonus[eIndex] = (m_paiNumBonus[eIndex] + iChange);
	FAssert(getNumBonuses(eIndex) >= 0);
}


int CvMap::getNumBonusesOnLand(BonusTypes eIndex)													
{
	FAssertMsg(eIndex >= 0, "eIndex is expected to be non-negative (invalid Index)");
	FAssertMsg(eIndex < GC.getNumBonusInfos(), "eIndex is expected to be within maximum bounds (invalid Index)");
	return m_paiNumBonusOnLand[eIndex];
}


void CvMap::changeNumBonusesOnLand(BonusTypes eIndex, int iChange)									
{
	FAssertMsg(eIndex >= 0, "eIndex is expected to be non-negative (invalid Index)");
	FAssertMsg(eIndex < GC.getNumBonusInfos(), "eIndex is expected to be within maximum bounds (invalid Index)");
	m_paiNumBonusOnLand[eIndex] = (m_paiNumBonusOnLand[eIndex] + iChange);
	FAssert(getNumBonusesOnLand(eIndex) >= 0);
}


CvPlot* CvMap::plotByIndex(int iIndex) const
{
	return plotByIndexINLINE(iIndex);
}


CvPlot* CvMap::plot(int iX, int iY) const
{
	return plotINLINE(iX, iY);
}


CvPlot* CvMap::pointToPlot(float fX, float fY)													
{
	return plotINLINE(pointXToPlotX(fX), pointYToPlotY(fY));
}


int CvMap::getIndexAfterLastArea()																
{
	return m_areas.getIndexAfterLast();
}


int CvMap::getNumAreas()																		
{
	return m_areas.getCount();
}


int CvMap::getNumLandAreas()
{
	CvArea* pLoopArea;
	int iNumLandAreas;
	int iLoop;

	iNumLandAreas = 0;

	for(pLoopArea = GC.getMap().firstArea(&iLoop); pLoopArea != NULL; pLoopArea = GC.getMap().nextArea(&iLoop))
	{
		if (!(pLoopArea->isWater()))
		{
			iNumLandAreas++;
		}
	}

	return iNumLandAreas;
}


CvArea* CvMap::getArea(int iID)																
{
	return m_areas.getAt(iID);
}


CvArea* CvMap::addArea()
{
	return m_areas.add();
}


void CvMap::deleteArea(int iID)
{
	m_areas.removeAt(iID);
}


CvArea* CvMap::firstArea(int *pIterIdx, bool bRev)
{
	return !bRev ? m_areas.beginIter(pIterIdx) : m_areas.endIter(pIterIdx);
}


CvArea* CvMap::nextArea(int *pIterIdx, bool bRev)
{
	return !bRev ? m_areas.nextIter(pIterIdx) : m_areas.prevIter(pIterIdx);
}


void CvMap::recalculateAreas()
{
	PROFILE("CvMap::recalculateAreas");

	int iI;

	for (iI = 0; iI < numPlotsINLINE(); iI++)
	{
		plotByIndexINLINE(iI)->setArea(FFreeList::INVALID_INDEX);
	}

	m_areas.removeAll();

	calculateAreas();
}


// Regions (added by Trait Workshop). A region is land joined with the shallow water around it (coast and lakes), bounded by deep
// water (ocean, DEEP_WATER_TERRAIN) and impassable water (ice). The early ships cannot enter the ocean, so a region the
// player does not start in is a place the player cannot reach before the ocean-going ships. Islands joined by shallow
// water are one region. A region with fewer land plots than REGION_MIN_LAND_PLOTS joins the nearest large region (the
// fewest steps from its plots; on a tie the larger region, then the region found first). A region is New World when no
// player (other than the barbarians) has a starting plot in it.
// Computed once at the start of the game (CvGame::setInitialItems, after the starting plots are normalized) and saved,
// so later changes of the terrain do not move the regions. Saves made before Trait Workshop computed them are done on first use.
static bool isRegionPlot(const CvPlot* pPlot)
{
	if (!pPlot->isWater())
	{
		return true;
	}

	if (pPlot->getTerrainType() == ((TerrainTypes)(GC.getDefineINT("DEEP_WATER_TERRAIN"))))
	{
		return false;
	}

	if (pPlot->getTerrainType() != NO_TERRAIN && GC.getTerrainInfo(pPlot->getTerrainType()).isImpassable())
	{
		return false;
	}

	if (pPlot->getFeatureType() != NO_FEATURE && GC.getFeatureInfo(pPlot->getFeatureType()).isImpassable())
	{
		return false;
	}

	return true;
}

void CvMap::calculateRegions()
{
	PROFILE_FUNC();

	CvPlot* pPlot;
	CvPlot* pAdjacentPlot;
	int iNumPlots = numPlotsINLINE();
	int iNumRawRegions = 0;
	int iMinLandPlots = GC.getDefineINT("REGION_MIN_LAND_PLOTS");
	bool bAnyLarge = false;
	int iAdjacent;
	int iRegion;
	int iBest;
	int iBestDistance;
	int iI;
	int iJ;
	size_t iHead;

	if (iNumPlots <= 0)
	{
		return;
	}

	// The regions before joining the small ones, numbered in the order of their first plot
	std::vector<int> aiRawRegion(iNumPlots, -1);
	std::vector<int> aiRawLandPlots;
	std::vector<int> aiQueue;
	aiQueue.reserve(iNumPlots);

	for (iI = 0; iI < iNumPlots; iI++)
	{
		if (aiRawRegion[iI] != -1 || !isRegionPlot(plotByIndexINLINE(iI)))
		{
			continue;
		}

		aiRawRegion[iI] = iNumRawRegions;
		aiRawLandPlots.push_back(0);
		aiQueue.clear();
		aiQueue.push_back(iI);

		for (iHead = 0; iHead < aiQueue.size(); iHead++)
		{
			pPlot = plotByIndexINLINE(aiQueue[iHead]);
			if (!pPlot->isWater())
			{
				aiRawLandPlots[iNumRawRegions]++;
			}

			for (iJ = 0; iJ < NUM_DIRECTION_TYPES; iJ++)
			{
				pAdjacentPlot = plotDirection(pPlot->getX_INLINE(), pPlot->getY_INLINE(), ((DirectionTypes)iJ));
				if (pAdjacentPlot != NULL)
				{
					iAdjacent = plotNumINLINE(pAdjacentPlot->getX_INLINE(), pAdjacentPlot->getY_INLINE());
					if (aiRawRegion[iAdjacent] == -1 && isRegionPlot(pAdjacentPlot))
					{
						aiRawRegion[iAdjacent] = iNumRawRegions;
						aiQueue.push_back(iAdjacent);
					}
				}
			}
		}

		iNumRawRegions++;
	}

	// The large region each region joins (itself for the large ones)
	std::vector<int> aiTarget(iNumRawRegions);
	for (iI = 0; iI < iNumRawRegions; iI++)
	{
		aiTarget[iI] = iI;
		if (aiRawLandPlots[iI] >= iMinLandPlots)
		{
			bAnyLarge = true;
		}
	}

	if (bAnyLarge)
	{
		// Breadth-first search from all plots of the large regions over all plots. A plot reached in the same step from
		// two large regions belongs to the larger one (the queue keeps the steps in order, so a plot is settled before it
		// is expanded).
		std::vector<int> aiOwner(iNumPlots, -1);
		std::vector<int> aiDistance(iNumPlots, -1);
		aiQueue.clear();

		for (iI = 0; iI < iNumPlots; iI++)
		{
			iRegion = aiRawRegion[iI];
			if (iRegion != -1 && aiRawLandPlots[iRegion] >= iMinLandPlots)
			{
				aiOwner[iI] = iRegion;
				aiDistance[iI] = 0;
				aiQueue.push_back(iI);
			}
		}

		for (iHead = 0; iHead < aiQueue.size(); iHead++)
		{
			pPlot = plotByIndexINLINE(aiQueue[iHead]);
			iRegion = aiOwner[aiQueue[iHead]];

			for (iJ = 0; iJ < NUM_DIRECTION_TYPES; iJ++)
			{
				pAdjacentPlot = plotDirection(pPlot->getX_INLINE(), pPlot->getY_INLINE(), ((DirectionTypes)iJ));
				if (pAdjacentPlot != NULL)
				{
					iAdjacent = plotNumINLINE(pAdjacentPlot->getX_INLINE(), pAdjacentPlot->getY_INLINE());
					if (aiDistance[iAdjacent] == -1)
					{
						aiDistance[iAdjacent] = aiDistance[aiQueue[iHead]] + 1;
						aiOwner[iAdjacent] = iRegion;
						aiQueue.push_back(iAdjacent);
					}
					else if (aiDistance[iAdjacent] == aiDistance[aiQueue[iHead]] + 1 && aiOwner[iAdjacent] != iRegion)
					{
						if (aiRawLandPlots[iRegion] > aiRawLandPlots[aiOwner[iAdjacent]] ||
							(aiRawLandPlots[iRegion] == aiRawLandPlots[aiOwner[iAdjacent]] && iRegion < aiOwner[iAdjacent]))
						{
							aiOwner[iAdjacent] = iRegion;
						}
					}
				}
			}
		}

		// Each small region joins the large region nearest to its plots
		std::vector<int> aiBest(iNumRawRegions, -1);
		std::vector<int> aiBestDistance(iNumRawRegions, -1);
		for (iI = 0; iI < iNumPlots; iI++)
		{
			iRegion = aiRawRegion[iI];
			if (iRegion == -1 || aiRawLandPlots[iRegion] >= iMinLandPlots || aiOwner[iI] == -1)
			{
				continue;
			}

			iBest = aiBest[iRegion];
			iBestDistance = aiBestDistance[iRegion];
			if (iBest == -1 || aiDistance[iI] < iBestDistance ||
				(aiDistance[iI] == iBestDistance && (aiRawLandPlots[aiOwner[iI]] > aiRawLandPlots[iBest] ||
				(aiRawLandPlots[aiOwner[iI]] == aiRawLandPlots[iBest] && aiOwner[iI] < iBest))))
			{
				aiBest[iRegion] = aiOwner[iI];
				aiBestDistance[iRegion] = aiDistance[iI];
			}
		}

		for (iI = 0; iI < iNumRawRegions; iI++)
		{
			if (aiBest[iI] != -1)
			{
				aiTarget[iI] = aiBest[iI];
			}
		}
	}

	// Number the final regions in the order of their first plot
	std::vector<int> aiFinal(iNumRawRegions, -1);
	int iNumRegions = 0;
	m_aiPlotRegion.assign(iNumPlots, -1);
	for (iI = 0; iI < iNumPlots; iI++)
	{
		if (aiRawRegion[iI] != -1)
		{
			iRegion = aiTarget[aiRawRegion[iI]];
			if (aiFinal[iRegion] == -1)
			{
				aiFinal[iRegion] = iNumRegions;
				iNumRegions++;
			}
			m_aiPlotRegion[iI] = aiFinal[iRegion];
		}
	}

	// New World: no player started in it
	m_abRegionNewWorld.assign(iNumRegions, true);
	for (iI = 0; iI < MAX_PLAYERS; iI++)
	{
		CvPlayer& kPlayer = GET_PLAYER((PlayerTypes)iI);
		if (kPlayer.isAlive() && !kPlayer.isBarbarian())
		{
			pPlot = kPlayer.getStartingPlot();
			if (pPlot != NULL)
			{
				iRegion = m_aiPlotRegion[plotNumINLINE(pPlot->getX_INLINE(), pPlot->getY_INLINE())];
				if (iRegion != -1)
				{
					m_abRegionNewWorld[iRegion] = false;
				}
			}
		}
	}

	m_bRegionsCalculated = true;
}

// Saves made before Trait Workshop computed the regions compute them on first use (the map and the starting plots are saved, so
// every computer gets the same regions)
void CvMap::ensureRegions() const
{
	if (!m_bRegionsCalculated)
	{
		const_cast<CvMap*>(this)->calculateRegions();
	}
}

int CvMap::getNumRegions() const
{
	ensureRegions();
	return (int)m_abRegionNewWorld.size();
}

int CvMap::getPlotRegion(int iPlotIndex) const
{
	ensureRegions();
	if (iPlotIndex < 0 || iPlotIndex >= (int)m_aiPlotRegion.size())
	{
		return -1;
	}
	return m_aiPlotRegion[iPlotIndex];
}

bool CvMap::isRegionNewWorld(int iRegion) const
{
	ensureRegions();
	if (iRegion < 0 || iRegion >= (int)m_abRegionNewWorld.size())
	{
		return false;
	}
	return m_abRegionNewWorld[iRegion];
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


void CvMap::resetPathDistance()
{
	gDLL->getFAStarIFace()->ForceReset(&GC.getStepFinder());
}


int CvMap::calculatePathDistance(CvPlot *pSource, CvPlot *pDest)
{
	FAStarNode* pNode;

	if (pSource == NULL || pDest == NULL)
	{
		return -1;
	}

	if (gDLL->getFAStarIFace()->GeneratePath(&GC.getStepFinder(), pSource->getX_INLINE(), pSource->getY_INLINE(), pDest->getX_INLINE(), pDest->getY_INLINE(), false, 0, true))
	{
		pNode = gDLL->getFAStarIFace()->GetLastNode(&GC.getStepFinder());

		if (pNode != NULL)
		{
			return pNode->m_iData1;
		}
	}

	return -1; // no passable path exists
}

//
// read object from a stream
// used during load
//
void CvMap::read(FDataStreamBase* pStream)
{
	CvMapInitData defaultMapData;

	// Init data before load
	reset(&defaultMapData);

	uint uiFlag=0;
	pStream->Read(&uiFlag);	// flags for expansion

	pStream->Read(&m_iGridWidth);
	pStream->Read(&m_iGridHeight);
	pStream->Read(&m_iLandPlots);
	pStream->Read(&m_iOwnedPlots);
	pStream->Read(&m_iTopLatitude);
	pStream->Read(&m_iBottomLatitude);
	pStream->Read(&m_iNextRiverID);

	pStream->Read(&m_bWrapX);
	pStream->Read(&m_bWrapY);

	FAssertMsg((0 < GC.getNumBonusInfos()), "GC.getNumBonusInfos() is not greater than zero but an array is being allocated");
	pStream->Read(GC.getNumBonusInfos(), m_paiNumBonus);
	pStream->Read(GC.getNumBonusInfos(), m_paiNumBonusOnLand);

	if (numPlotsINLINE() > 0)
	{
		m_pMapPlots = new CvPlot[numPlotsINLINE()];
		int iI;
		for (iI = 0; iI < numPlotsINLINE(); iI++)
		{
			m_pMapPlots[iI].read(pStream);
		}
	}

	// call the read of the free list CvArea class allocations
	ReadStreamableFFreeListTrashArray(m_areas, pStream);

	// Regions (added by Trait Workshop). Saves without them compute them on first use
	if (uiFlag > 0)
	{
		int iNum;
		int iI;
		bool bNewWorld;

		pStream->Read(&m_bRegionsCalculated);
		if (m_bRegionsCalculated)
		{
			pStream->Read(&iNum);
			m_aiPlotRegion.resize(iNum);
			if (iNum > 0)
			{
				pStream->Read(iNum, &m_aiPlotRegion[0]);
			}
			pStream->Read(&iNum);
			m_abRegionNewWorld.resize(iNum);
			for (iI = 0; iI < iNum; iI++)
			{
				pStream->Read(&bNewWorld);
				m_abRegionNewWorld[iI] = bNewWorld;
			}
			if ((int)m_aiPlotRegion.size() != numPlotsINLINE())
			{
				m_bRegionsCalculated = false;
			}
		}
	}

	// MapWrap of the traits (added by Trait Workshop). Older saves: the wrapping they have
	if (uiFlag > 1)
	{
		pStream->Read(&m_bBaseWrapX);
		pStream->Read(&m_bBaseWrapY);
	}
	else
	{
		m_bBaseWrapX = m_bWrapX;
		m_bBaseWrapY = m_bWrapY;
	}

	// MapWrap/bMeltIce of the traits (added by Trait Workshop)
	if (uiFlag > 2)
	{
		int iNum;

		pStream->Read(&m_bIceMelted);
		pStream->Read(&iNum);
		m_aiMeltedIcePlots.resize(iNum);
		m_aiMeltedIceFeatures.resize(iNum);
		m_aiMeltedIceVarieties.resize(iNum);
		if (iNum > 0)
		{
			pStream->Read(iNum, &m_aiMeltedIcePlots[0]);
			pStream->Read(iNum, &m_aiMeltedIceFeatures[0]);
			pStream->Read(iNum, &m_aiMeltedIceVarieties[0]);
		}
	}

	setup();
}

// save object to a stream
// used during save
//
void CvMap::write(FDataStreamBase* pStream)
{
	uint uiFlag=3;	// 1: regions, 2: the wrapping the map was made with, 3: the melted ice (added by Trait Workshop)
	pStream->Write(uiFlag);		// flag for expansion

	pStream->Write(m_iGridWidth);
	pStream->Write(m_iGridHeight);
	pStream->Write(m_iLandPlots);
	pStream->Write(m_iOwnedPlots);
	pStream->Write(m_iTopLatitude);
	pStream->Write(m_iBottomLatitude);
	pStream->Write(m_iNextRiverID);

	pStream->Write(m_bWrapX);
	pStream->Write(m_bWrapY);

	FAssertMsg((0 < GC.getNumBonusInfos()), "GC.getNumBonusInfos() is not greater than zero but an array is being allocated");
	pStream->Write(GC.getNumBonusInfos(), m_paiNumBonus);
	pStream->Write(GC.getNumBonusInfos(), m_paiNumBonusOnLand);

	int iI;	
	for (iI = 0; iI < numPlotsINLINE(); iI++)
	{
		m_pMapPlots[iI].write(pStream);
	}

	// call the read of the free list CvArea class allocations
	WriteStreamableFFreeListTrashArray(m_areas, pStream);

	// Regions (added by Trait Workshop)
	pStream->Write(m_bRegionsCalculated);
	if (m_bRegionsCalculated)
	{
		pStream->Write((int)m_aiPlotRegion.size());
		if (!m_aiPlotRegion.empty())
		{
			pStream->Write((int)m_aiPlotRegion.size(), &m_aiPlotRegion[0]);
		}
		pStream->Write((int)m_abRegionNewWorld.size());
		for (iI = 0; iI < (int)m_abRegionNewWorld.size(); iI++)
		{
			pStream->Write((bool)m_abRegionNewWorld[iI]);
		}
	}

	// MapWrap of the traits (added by Trait Workshop)
	pStream->Write(m_bBaseWrapX);
	pStream->Write(m_bBaseWrapY);

	// MapWrap/bMeltIce of the traits (added by Trait Workshop)
	pStream->Write(m_bIceMelted);
	pStream->Write((int)m_aiMeltedIcePlots.size());
	if (!m_aiMeltedIcePlots.empty())
	{
		pStream->Write((int)m_aiMeltedIcePlots.size(), &m_aiMeltedIcePlots[0]);
		pStream->Write((int)m_aiMeltedIceFeatures.size(), &m_aiMeltedIceFeatures[0]);
		pStream->Write((int)m_aiMeltedIceVarieties.size(), &m_aiMeltedIceVarieties[0]);
	}
}


//
// used for loading WB maps
//
void CvMap::rebuild(int iGridW, int iGridH, int iTopLatitude, int iBottomLatitude, bool bWrapX, bool bWrapY, WorldSizeTypes eWorldSize, ClimateTypes eClimate, SeaLevelTypes eSeaLevel, int iNumCustomMapOptions, CustomMapOptionTypes * aeCustomMapOptions)
{
	CvMapInitData initData(iGridW, iGridH, iTopLatitude, iBottomLatitude, bWrapX, bWrapY);

	// Set init core data
	GC.getInitCore().setWorldSize(eWorldSize);
	GC.getInitCore().setClimate(eClimate);
	GC.getInitCore().setSeaLevel(eSeaLevel);
	GC.getInitCore().setCustomMapOptions(iNumCustomMapOptions, aeCustomMapOptions);

	// Init map
	init(&initData);
}


//////////////////////////////////////////////////////////////////////////
// Protected Functions...
//////////////////////////////////////////////////////////////////////////

void CvMap::calculateAreas()
{
	PROFILE("CvMap::calculateAreas");
	CvPlot* pLoopPlot;
	CvArea* pArea;
	int iArea;
	int iI;

	for (iI = 0; iI < numPlotsINLINE(); iI++)
	{
		pLoopPlot = plotByIndexINLINE(iI);
		gDLL->callUpdater();
		FAssertMsg(pLoopPlot != NULL, "LoopPlot is not assigned a valid value");

		if (pLoopPlot->getArea() == FFreeList::INVALID_INDEX)
		{
			pArea = addArea();
			pArea->init(pArea->getID(), pLoopPlot->isWater());

			iArea = pArea->getID();

			pLoopPlot->setArea(iArea);

			gDLL->getFAStarIFace()->GeneratePath(&GC.getAreaFinder(), pLoopPlot->getX_INLINE(), pLoopPlot->getY_INLINE(), -1, -1, pLoopPlot->isWater(), iArea);
		}
	}
}


// Private Functions...
