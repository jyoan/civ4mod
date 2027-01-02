#pragma once

#ifndef CIV4_MAP_H
#define CIV4_MAP_H

//
//	FILE:	 CvMap.h
//	AUTHOR:  Soren Johnson
//	PURPOSE: Game map class
//-----------------------------------------------------------------------------
//	Copyright (c) 2004 Firaxis Games, Inc. All rights reserved.
//-----------------------------------------------------------------------------
//


#include "CvArea.h"
#include "CvPlot.h"


class FAStar;
class CvPlotGroup;


inline int coordRange(int iCoord, int iRange, bool bWrap)
{
	if (bWrap)
	{
		if (iRange != 0)
		{
			if (iCoord < 0 )
			{
				return (iRange + (iCoord % iRange));
			}
			else if (iCoord >= iRange)
			{
				return (iCoord % iRange);
			}
		}
	}

	return iCoord;
}


//
// holds initialization info
//
struct CvMapInitData
{
	int m_iGridW;						// in game plots
	int m_iGridH;						// in game plots
	int m_iTopLatitude;
	int m_iBottomLatitude;

	bool m_bWrapX;
	bool m_bWrapY;

	CvMapInitData(int iGridW=0, int iGridH=0, int iTopLatitude=90, int iBottomLatitude=-90, bool bWrapX=false, bool bWrapY=false) :
		m_iGridH(iGridH),m_iGridW(iGridW),m_iTopLatitude(iTopLatitude),m_iBottomLatitude(iBottomLatitude),m_bWrapY(bWrapY),m_bWrapX(bWrapX)
	{ }
};


//
// CvMap
//
class CvSelectionGroup;
class CvMap
{

	friend class CyMap;

public:

	DllExport CvMap();
	DllExport virtual ~CvMap();

	DllExport void init(CvMapInitData* pInitData=NULL);
	DllExport void setupGraphical();
	DllExport void reset(CvMapInitData* pInitData);

protected:

	void uninit();
	void setup();

public:

	DllExport void erasePlots();																			// Exposed to Python
	void setRevealedPlots(TeamTypes eTeam, bool bNewValue, bool bTerrainOnly = false);		// Exposed to Python
	void setAllPlotTypes(PlotTypes ePlotType);												// Exposed to Python

	void doTurn();																			

	DllExport void updateFlagSymbols();

	DllExport void updateFog();
	DllExport void updateVisibility();																// Exposed to Python
	DllExport void updateSymbolVisibility();
	void updateSymbols();
	DllExport void updateMinimapColor();															// Exposed to Python
	void updateSight(bool bIncrement);
	void updateIrrigated();
	DllExport void updateCenterUnit();
	void updateWorkingCity();
	void updateMinOriginalStartDist(CvArea* pArea);										// Exposed to Python
	void updateYield();

	void verifyUnitValidPlot();

	void combinePlotGroups(PlayerTypes ePlayer, CvPlotGroup* pPlotGroup1, CvPlotGroup* pPlotGroup2);	

	CvPlot* syncRandPlot(int iFlags = 0, int iArea = -1, int iMinUnitDistance = -1, int iTimeout = 100);// Exposed to Python 

	DllExport CvCity* findCity(int iX, int iY, PlayerTypes eOwner = NO_PLAYER, TeamTypes eTeam = NO_TEAM, bool bSameArea = true, bool bCoastalOnly = false, TeamTypes eTeamAtWarWith = NO_TEAM, DirectionTypes eDirection = NO_DIRECTION, CvCity* pSkipCity = NULL);	// Exposed to Python
	DllExport CvSelectionGroup* findSelectionGroup(int iX, int iY, PlayerTypes eOwner = NO_PLAYER, bool bReadyToSelect = false, bool bWorkers = false);				// Exposed to Python

	CvArea* findBiggestArea(bool bWater);																						// Exposed to Python

	int getMapFractalFlags();																												// Exposed to Python
	bool findWater(CvPlot* pPlot, int iRange, bool bFreshWater);										// Exposed to Python

	DllExport bool isPlot(int iX, int iY) const;																		// Exposed to Python
#ifdef _USRDLL
	inline int isPlotINLINE(int iX, int iY) const
	{
		return ((iX >= 0) && (iX < getGridWidthINLINE()) && (iY >= 0) && (iY < getGridHeightINLINE()));
	}
#endif
	DllExport int numPlots() const; 																								// Exposed to Python
#ifdef _USRDLL
	inline int numPlotsINLINE() const
	{
		return getGridWidthINLINE() * getGridHeightINLINE();
	}
#endif
	DllExport int plotNum(int iX, int iY) const;																		// Exposed to Python
#ifdef _USRDLL
	inline int plotNumINLINE(int iX, int iY) const
	{
		return ((iY * getGridWidthINLINE()) + iX);
	}
#endif
	int plotX(int iIndex) const;																										// Exposed to Python
	int plotY(int iIndex) const;																										// Exposed to Python

	DllExport int pointXToPlotX(float fX);
	DllExport float plotXToPointX(int iX);

	DllExport int pointYToPlotY(float fY);
	DllExport float plotYToPointY(int iY);

	float getWidthCoords();
	float getHeightCoords();

	int maxPlotDistance();																								// Exposed to Python
	int maxStepDistance();																								// Exposed to Python

	DllExport int getGridWidth() const;																		// Exposed to Python
#ifdef _USRDLL
	inline int getGridWidthINLINE() const
	{
		return m_iGridWidth;
	}
#endif
	DllExport int getGridHeight() const;																	// Exposed to Python
#ifdef _USRDLL
	inline int getGridHeightINLINE() const
	{
		return m_iGridHeight;
	}
#endif
	DllExport int getLandPlots();																					// Exposed to Python
	void changeLandPlots(int iChange);

	DllExport int getOwnedPlots();																				// Exposed to Python
	void changeOwnedPlots(int iChange);

	int getTopLatitude();																									// Exposed to Python
	int getBottomLatitude();																							// Exposed to Python

	int getNextRiverID();																									// Exposed to Python
	void incrementNextRiverID();																					// Exposed to Python

	DllExport bool isWrapX();																							// Exposed to Python
#ifdef _USRDLL
	inline bool isWrapXINLINE() const
	{
		return m_bWrapX;
	}
#endif
	DllExport bool isWrapY();																							// Exposed to Python
#ifdef _USRDLL
	inline bool isWrapYINLINE() const
	{
		return m_bWrapY;
	}
#endif
	DllExport bool isWrap();
#ifdef _USRDLL
	inline bool isWrapINLINE() const
	{
		return m_bWrapX || m_bWrapY;
	}
#endif
	void updateTraitWrap();	// MapWrap of the traits (added by Trait Workshop): the edges follow the traits of the living players
	void applyTraitMapWrap();	// MapWrap of the traits (added by Trait Workshop): the edges of a new map from the traits the players start with
	void setWrap(bool bNewWrapX, bool bNewWrapY);	// added by Trait Workshop: connects or disconnects the edges during the game
	bool setIceMelted(bool bNewValue, std::vector<int>& aiFrozenPlots);	// MapWrap/bMeltIce of the traits (added by Trait Workshop): melts the ice or brings it back
	void setExtraWrap(bool bWrapX, bool bWrapY, bool bMeltIce);	// Exposed to Python (added by Trait Workshop): the edges and the ice of Python
	bool isExtraWrapX() const;	// Exposed to Python (added by Trait Workshop)
	bool isExtraWrapY() const;	// Exposed to Python (added by Trait Workshop)
	bool isExtraMeltIce() const;	// Exposed to Python (added by Trait Workshop)
	void setYieldIconTurn(float fTurn);	// Exposed to Python (added by Trait Workshop, CvPlotTags.cpp): the yield icons for a camera turned so
	float getYieldIconTurn() const;	// Exposed to Python (added by Trait Workshop)

	// MapWrap/bOwnerWrapX, bOwnerWrapY of the traits (added by Trait Workshop, CvMapWrap.cpp): the units of a player cross an edge of the
	// map that is not connected. isWrapX, isWrapY, isWrap, plot and pointToPlot are for the exe: they follow the active
	// player, whose screen shows the edges its units cross connected. The code of the DLL uses the INLINE functions
	bool isUnitsWrapX(PlayerTypes ePlayer) const;
	bool isUnitsWrapY(PlayerTypes ePlayer) const;
	bool isAnyUnitsWrapX() const;
	bool isAnyUnitsWrapY() const;
	void updateUnitsWrap();
	void updateViewWrap(PlayerTypes eOldActivePlayer);
	bool isUnitsEdgeStep(PlayerTypes ePlayer, const CvPlot* pFromPlot, const CvPlot* pToPlot) const;
	bool isEdgeStepBlocked(PlayerTypes ePlayer, const CvPlot* pFromPlot, const CvPlot* pToPlot) const;
	bool isEdgeStepOffView(const CvPlot* pFromPlot, const CvPlot* pToPlot) const;
	void adjustEdgeStep(int& iDX, int& iDY) const;
	int getUnitsStepDistance(int iFromX, int iFromY, int iToX, int iToY) const;
	CvPlot* plotAcrossEdge(PlayerTypes ePlayer, int iX, int iY) const;
	// The city plots and the culture of a player with bOwnerWrapX, bOwnerWrapY cross the edges too (added by Trait Workshop). From a city
	// to its plots: plotCityForUnits and plotXYForUnits with the player. From a plot to the cities around it: plotCityForAnyUnits (across
	// the edges of any player), then CvCity::getCityPlotIndex of the city says whether the plot is one of its city plots
	bool isUnitsWrap(PlayerTypes ePlayer) const;
	CvPlot* plotXYForUnits(PlayerTypes ePlayer, int iX, int iY, int iDX, int iDY) const;
	CvPlot* plotCityForUnits(PlayerTypes ePlayer, int iX, int iY, int iIndex) const;
	CvPlot* plotCityForAnyUnits(int iX, int iY, int iIndex) const;
	void wrapUnitsDifference(PlayerTypes ePlayer, int& iDX, int& iDY) const;
	bool isAreaAcrossEdges(PlayerTypes ePlayer, int iFromArea, int iToArea) const;
	void findAreasAcrossEdges(PlayerTypes ePlayer, int iArea, std::vector<int>& aiAreas) const;
	// plotDistance across the edges the units of ePlayer cross, for the distance maintenance (added by Trait Workshop)
	int getUnitsPlotDistance(PlayerTypes ePlayer, int iX1, int iY1, int iX2, int iY2) const;
	void addNoWrapMessages() const;	// MapWrap/bNoWrapX, bNoWrapY of the traits: at the start of the game (added by Trait Workshop)
#ifdef _USRDLL
	// The plot at iX, iY for the units of ePlayer (NO_PLAYER: plotINLINE)
	inline CvPlot* plotForUnitsINLINE(PlayerTypes ePlayer, int iX, int iY) const
	{
		CvPlot* pPlot = plotINLINE(iX, iY);
		return ((pPlot == NULL && ePlayer != NO_PLAYER && (m_abUnitsWrapX[ePlayer] || m_abUnitsWrapY[ePlayer])) ? plotAcrossEdge(ePlayer, iX, iY) : pPlot);
	}
#endif
	DllExport WorldSizeTypes getWorldSize();															// Exposed to Python
	DllExport ClimateTypes getClimate();																	// Exposed to Python
	DllExport SeaLevelTypes getSeaLevel();																// Exposed to Python

	DllExport int getNumCustomMapOptions();
	DllExport CustomMapOptionTypes getCustomMapOption(int iOption);				// Exposed to Python

	int getNumBonuses(BonusTypes eIndex);																	// Exposed to Python
	void changeNumBonuses(BonusTypes eIndex, int iChange);

	int getNumBonusesOnLand(BonusTypes eIndex);														// Exposed to Python
	void changeNumBonusesOnLand(BonusTypes eIndex, int iChange);

	DllExport CvPlot* plotByIndex(int iIndex) const;											// Exposed to Python
#ifdef _USRDLL
	inline CvPlot* plotByIndexINLINE(int iIndex) const
	{
		return (((iIndex >= 0) && (iIndex < (getGridWidthINLINE() * getGridHeightINLINE()))) ? &(m_pMapPlots[iIndex]) : NULL);
	}
#endif
	DllExport CvPlot* plot(int iX, int iY) const;													// Exposed to Python
#ifdef _USRDLL
	__forceinline CvPlot* plotINLINE(int iX, int iY) const
	{
		if ((iX == INVALID_PLOT_COORD) || (iY == INVALID_PLOT_COORD))
		{
			return NULL;
		}
		int iMapX = coordRange(iX, getGridWidthINLINE(), isWrapXINLINE());
		int iMapY = coordRange(iY, getGridHeightINLINE(), isWrapYINLINE());
		return ((isPlotINLINE(iMapX, iMapY)) ? &(m_pMapPlots[plotNumINLINE(iMapX, iMapY)]) : NULL);
	}
	__forceinline CvPlot* plotSorenINLINE(int iX, int iY) const
	{
		if ((iX == INVALID_PLOT_COORD) || (iY == INVALID_PLOT_COORD))
		{
			return NULL;
		}
		return &(m_pMapPlots[plotNumINLINE(iX, iY)]);
	}
#endif
	DllExport CvPlot* pointToPlot(float fX, float fY);

	int getIndexAfterLastArea();														// Exposed to Python
	DllExport int getNumAreas();														// Exposed to Python
	DllExport int getNumLandAreas();
	CvArea* getArea(int iID);																// Exposed to Python
	CvArea* addArea();
	void deleteArea(int iID);
	// iteration
	CvArea* firstArea(int *pIterIdx, bool bRev=false);								// Exposed to Python
	CvArea* nextArea(int *pIterIdx, bool bRev=false);									// Exposed to Python

	void recalculateAreas();																		// Exposed to Python

	// Regions (added by Trait Workshop): land joined by shallow water, bounded by deep water. See calculateRegions
	void calculateRegions();
	int getNumRegions() const;																		// Exposed to Python
	int getPlotRegion(int iPlotIndex) const;
	bool isRegionNewWorld(int iRegion) const;														// Exposed to Python

	// Mountain ranges for the tunnels (bTunnel of the improvements, added by Trait Workshop). See calculatePeakRanges
	int getPlotPeakRange(int iPlotIndex) const;
	int getPeakRangeTunnels(int iRange) const;
	void setPeakRangesDirty();

	void doOccupation();	// added by Trait Workshop: Borders/Occupation of the traits, once a turn (CvOccupation.cpp)
	void updateFollowedBorders();	// added by Trait Workshop: Borders/ExtendAlong of the traits (CvBorderFollow.cpp)

	void resetPathDistance();																		// Exposed to Python
	int calculatePathDistance(CvPlot *pSource, CvPlot *pDest);	// Exposed to Python

	// Serialization:
	DllExport virtual void read(FDataStreamBase* pStream);
	DllExport virtual void write(FDataStreamBase* pStream);

	// added by Trait Workshop: the initialization of the data of the mod (CvSaveBlocks.cpp)
	void resetTraitWorkshop();
	// added by Trait Workshop: the data of the mod at the end of the save (CvSaveBlocks.cpp), and the saves of BtS and of
	// Trait Workshop before 3.0 (CvSaveLegacy.cpp)
	void readTraitWorkshop(FDataStreamBase* pStream);
	void writeTraitWorkshop(FDataStreamBase* pStream);
	void readLegacy(FDataStreamBase* pStream, uint uiFlag);

	void rebuild(int iGridW, int iGridH, int iTopLatitude, int iBottomLatitude, bool bWrapX, bool bWrapY, WorldSizeTypes eWorldSize, ClimateTypes eClimate, SeaLevelTypes eSeaLevel, int iNumCustomMapOptions, CustomMapOptionTypes * eCustomMapOptions);		// Exposed to Python

protected:

	int m_iGridWidth;
	int m_iGridHeight;
	int m_iLandPlots;
	int m_iOwnedPlots;
	int m_iTopLatitude;
	int m_iBottomLatitude;
	int m_iNextRiverID;

	bool m_bWrapX;
	bool m_bWrapY;

	int* m_paiNumBonus;
	int* m_paiNumBonusOnLand;

	CvPlot* m_pMapPlots;

	FFreeListTrashArray<CvArea> m_areas;

	// Regions (added by Trait Workshop). At the end of the class, so the members the exe may read keep their offsets
	bool m_bRegionsCalculated;
	std::vector<int> m_aiPlotRegion;	// region of each plot, -1 for deep water and impassable water
	std::vector<bool> m_abRegionNewWorld;	// one entry per region

	// Mountain ranges (added by Trait Workshop), not saved: computed again from the map when needed
	bool m_bPeakRangesCalculated;
	std::vector<int> m_aiPlotPeakRange;	// range of each plot, -1 for plots that are no peaks
	std::vector<int> m_aiPeakRangeTunnels;	// tunnel entrances of each range

	bool m_bUpdatingFollowedBorders;	// added by Trait Workshop: inside updateFollowedBorders

	// MapWrap of the traits (added by Trait Workshop): the wrapping the map was made with (the map script and the traits the
	// players started with). The traits gained during the game connect more edges on top of it (updateTraitWrap)
	bool m_bBaseWrapX;
	bool m_bBaseWrapY;

	// The edges and the ice of Python (added by Trait Workshop, CyMap.setExtraWrap): connected and melted on top of the map and
	// the traits (updateTraitWrap)
	bool m_bExtraWrapX;
	bool m_bExtraWrapY;
	bool m_bExtraMeltIce;

	// MapWrap/bMeltIce of the traits (added by Trait Workshop): whether the ice is melted, and the plots it melted from with its
	// feature and variety, to bring it back (one entry per plot in each vector)
	bool m_bIceMelted;
	std::vector<int> m_aiMeltedIcePlots;
	std::vector<int> m_aiMeltedIceFeatures;
	std::vector<int> m_aiMeltedIceVarieties;

	// MapWrap/bOwnerWrapX, bOwnerWrapY of the traits (added by Trait Workshop): the players whose units cross the edges. Saved, not asked
	// from the traits, because the sight of the units on the map was counted with them. m_bAny...: whether there is any
	bool m_abUnitsWrapX[MAX_PLAYERS];
	bool m_abUnitsWrapY[MAX_PLAYERS];
	bool m_bAnyUnitsWrapX;
	bool m_bAnyUnitsWrapY;

	void calculateAreas();
	void ensureRegions() const;
	void calculatePeakRanges();
	void ensurePeakRanges() const;
	void updateAnyUnitsWrap();

};

#endif
