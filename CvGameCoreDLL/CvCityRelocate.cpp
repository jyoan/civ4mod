// CvCityRelocate.cpp (added by Trait Workshop)
//
// RelocateDirection of the projects: the city that completes the project moves one plot that way, or, with
// RelocateWaterRanges of the traits, across water to the first land that way. The same CvCity
// object changes its plot, so it keeps everything (population, stored food, great people points, culture, buildings,
// settled great people, production, the city ID): CvCity::kill and CvCity::init are not used, so there are no ruins,
// no city lost event, no new name and no palace moved to another city. What depends on the plot is moved: the city
// plot radius counts, the culture range, the plot groups, the sight, the worked plots, the units in the city and the
// 3D city. The new plot is prepared as for founding a city (free culture, features and improvement removed, route).
// The AI (CvCityAI::AI_chooseRelocateProject, at the end of this file) keeps a city where it has bonuses to take, and
// else wanders, toward the bonuses it knows.

#include "CvGameCoreDLL.h"
#include <algorithm>
#include <functional>
#include "CvGlobals.h"
#include "CvCity.h"
#include "CvCityAI.h"
#include "CvArea.h"
#include "CvGameAI.h"
#include "CvMap.h"
#include "CvPlot.h"
#include "CvTeamAI.h"
#include "CvGameCoreUtils.h"
#include "CvPlayerAI.h"
#include "CvUnit.h"
#include "CvInfos.h"
#include "CyArgsList.h"

// interfaces used
#include "CvDLLPythonIFaceBase.h"
#include "CvDLLEntityIFaceBase.h"
#include "CvDLLInterfaceIFaceBase.h"
#include "CvDLLEngineIFaceBase.h"

// The plot the city would move to in the direction: the adjacent plot or, when that is water, the first land plot in that
// straight line past at most CvPlayer::getRelocateWaterPlots() water plots (RelocateWaterRanges of the traits). NULL at
// the edge of a map that does not wrap, or when the water is too wide
CvPlot* CvCity::getRelocatePlot(DirectionTypes eDirection) const
{
	CvPlot* pPlot;
	int iMaxWater;
	int iWater;

	if (eDirection < 0 || eDirection >= NUM_DIRECTION_TYPES)
	{
		return NULL;
	}

	pPlot = plotDirection(getX_INLINE(), getY_INLINE(), eDirection);

	if (pPlot != NULL && pPlot->isWater())
	{
		iMaxWater = GET_PLAYER(getOwnerINLINE()).getRelocateWaterPlots();

		for (iWater = 1; pPlot != NULL && pPlot->isWater(); iWater++)
		{
			if (iWater > iMaxWater)
			{
				return NULL;
			}

			pPlot = plotDirection(pPlot->getX_INLINE(), pPlot->getY_INLINE(), eDirection);
		}
	}

	return pPlot;
}

// The city can move in the direction: a land plot (getRelocatePlot) the team knows, where the owner could found a city
// (terrain, feature, landmark, foreign territory, the distance to the other cities with iMinCityRangeChange of the
// traits), with this city not counted for the distance and without the limits on the number of cities (the number does
// not change), and without visible enemy units
bool CvCity::canRelocate(DirectionTypes eDirection) const
{
	CvPlot* pNewPlot = getRelocatePlot(eDirection);

	if (pNewPlot == NULL)
	{
		return false;
	}

	// Never onto water, even where cities can be founded on water (canFoundCitiesOnWater)
	if (pNewPlot->isWater())
	{
		return false;
	}

	// Across water the land may be unexplored: the button would tell what is there
	if (!pNewPlot->isRevealed(getTeam(), false))
	{
		return false;
	}

	if (pNewPlot->isVisibleEnemyUnit(getOwnerINLINE()))
	{
		return false;
	}

	return GET_PLAYER(getOwnerINLINE()).canFoundPlot(pNewPlot->getX_INLINE(), pNewPlot->getY_INLINE(), false, this);
}

// The name of the direction for the messages and the help (TXT_KEY_RELOCATE_DIRECTION_*)
const wchar* CvCity::getRelocateDirectionTextKey(DirectionTypes eDirection)
{
	switch (eDirection)
	{
	case DIRECTION_NORTH: return L"TXT_KEY_RELOCATE_DIRECTION_NORTH";
	case DIRECTION_NORTHEAST: return L"TXT_KEY_RELOCATE_DIRECTION_NORTHEAST";
	case DIRECTION_EAST: return L"TXT_KEY_RELOCATE_DIRECTION_EAST";
	case DIRECTION_SOUTHEAST: return L"TXT_KEY_RELOCATE_DIRECTION_SOUTHEAST";
	case DIRECTION_SOUTH: return L"TXT_KEY_RELOCATE_DIRECTION_SOUTH";
	case DIRECTION_SOUTHWEST: return L"TXT_KEY_RELOCATE_DIRECTION_SOUTHWEST";
	case DIRECTION_WEST: return L"TXT_KEY_RELOCATE_DIRECTION_WEST";
	case DIRECTION_NORTHWEST: return L"TXT_KEY_RELOCATE_DIRECTION_NORTHWEST";
	default: break;
	}

	return L"";
}

// The plots in the culture range of the city counted (iChange 1) or no longer counted (-1) around pCenter, as
// updateCultureRange does around the city plot
void CvCity::changeCultureRangeCitiesAround(const CvPlot* pCenter, int iChange)
{
	CvPlot* pLoopPlot;
	int iCultureRange;
	int iDX, iDY;

	for (iDX = -m_iCultureRange; iDX <= m_iCultureRange; iDX++)
	{
		for (iDY = -m_iCultureRange; iDY <= m_iCultureRange; iDY++)
		{
			iCultureRange = cultureDistance(iDX, iDY);

			if (iCultureRange <= m_iCultureRange)
			{
				pLoopPlot = GC.getMapINLINE().plotXYForUnits(getOwnerINLINE(), pCenter->getX_INLINE(), pCenter->getY_INLINE(), iDX, iDY);	// changed by Trait Workshop: MapWrap/bOwnerWrapX

				if (pLoopPlot != NULL)
				{
					pLoopPlot->changeCultureRangeCities(getOwnerINLINE(), std::min(iCultureRange, GC.getNumCultureLevelInfos() - 1), iChange, false);
				}
			}
		}
	}
}

// The destination of the move the city is building (RelocateDirection of the project), on the map and on the city screen:
// the plot filled and its city radius outlined. Called by CvGame::updateColoredPlots for the selected cities of the active
// player
void CvCity::showRelocateColoredPlots() const
{
	DirectionTypes eDirection;
	ProjectTypes eProject;
	CvPlot* pNewPlot;
	CvPlot* pLoopPlot;
	int iI;

	eProject = getProductionProject();
	if (eProject == NO_PROJECT)
	{
		return;
	}

	eDirection = (DirectionTypes)GC.getProjectInfo(eProject).getRelocateDirection();
	if (eDirection == NO_DIRECTION || !canRelocate(eDirection))
	{
		return;
	}

	pNewPlot = getRelocatePlot(eDirection);

	NiColorA color(0.1f, 1.0f, 0.2f, 0.6f);
	gDLL->getEngineIFace()->addColoredPlot(pNewPlot->getX_INLINE(), pNewPlot->getY_INLINE(), color, PLOT_STYLE_BOX_FILL, PLOT_LANDSCAPE_LAYER_BASE);

	color.a = 1.0f;
	for (iI = 0; iI < getNumCityPlots(); iI++)
	{
		pLoopPlot = GC.getMapINLINE().plotCityForUnits(getOwnerINLINE(), pNewPlot->getX_INLINE(), pNewPlot->getY_INLINE(), iI);	// changed by Trait Workshop: MapWrap/bOwnerWrapX

		if (pLoopPlot != NULL)
		{
			gDLL->getEngineIFace()->fillAreaBorderPlot(pLoopPlot->getX_INLINE(), pLoopPlot->getY_INLINE(), color, AREA_BORDER_LAYER_CITY_RADIUS);
		}
	}
}

// The values of the city in the counts of pArea: added (iChange 1) or taken away (-1). For CvPlot::processArea and for a
// city that moves to another area (relocate)
void CvCity::changeAreaCounts(CvArea* pArea, int iChange)
{
	int iI, iJ;

	// XXX make sure all of this (esp. the changePower()) syncs up...
	pArea->changePower(getOwnerINLINE(), (getPopulationPower(getPopulation()) * iChange));

	pArea->changeCitiesPerPlayer(getOwnerINLINE(), iChange);
	pArea->changePopulationPerPlayer(getOwnerINLINE(), (getPopulation() * iChange));

	for (iI = 0; iI < GC.getNumBuildingInfos(); ++iI)
	{
		if (getNumActiveBuilding((BuildingTypes)iI) > 0)
		{
			pArea->changePower(getOwnerINLINE(), (GC.getBuildingInfo((BuildingTypes)iI).getPowerValue() * iChange * getNumActiveBuilding((BuildingTypes)iI)));

			if (GC.getBuildingInfo((BuildingTypes) iI).getAreaHealth() > 0)
			{
				pArea->changeBuildingGoodHealth(getOwnerINLINE(), (GC.getBuildingInfo((BuildingTypes)iI).getAreaHealth() * iChange * getNumActiveBuilding((BuildingTypes)iI)));
			}
			else
			{
				pArea->changeBuildingBadHealth(getOwnerINLINE(), (GC.getBuildingInfo((BuildingTypes)iI).getAreaHealth() * iChange * getNumActiveBuilding((BuildingTypes)iI)));
			}
			pArea->changeBuildingHappiness(getOwnerINLINE(), (GC.getBuildingInfo((BuildingTypes)iI).getAreaHappiness() * iChange * getNumActiveBuilding((BuildingTypes)iI)));
			pArea->changeFreeSpecialist(getOwnerINLINE(), (GC.getBuildingInfo((BuildingTypes)iI).getAreaFreeSpecialist() * iChange * getNumActiveBuilding((BuildingTypes)iI)));

			pArea->changeCleanPowerCount(getTeam(), ((GC.getBuildingInfo((BuildingTypes)iI).isAreaCleanPower()) ? iChange * getNumActiveBuilding((BuildingTypes)iI) : 0));

			pArea->changeBorderObstacleCount(getTeam(), ((GC.getBuildingInfo((BuildingTypes)iI).isAreaBorderObstacle()) ? iChange * getNumActiveBuilding((BuildingTypes)iI) : 0));

			for (iJ = 0; iJ < NUM_YIELD_TYPES; iJ++)
			{
				pArea->changeYieldRateModifier(getOwnerINLINE(), ((YieldTypes)iJ), (GC.getBuildingInfo((BuildingTypes)iI).getAreaYieldModifier(iJ) * iChange * getNumActiveBuilding((BuildingTypes)iI)));
			}
		}
	}

	for (iI = 0; iI < NUM_UNITAI_TYPES; ++iI)
	{
		pArea->changeNumTrainAIUnits(getOwnerINLINE(), ((UnitAITypes)iI), (getNumTrainUnitAI((UnitAITypes)iI) * iChange));
	}

	for (iI = 0; iI < MAX_PLAYERS; ++iI)
	{
		if (pArea->getTargetCity((PlayerTypes)iI) == this)
		{
			pArea->setTargetCity(((PlayerTypes)iI), NULL);
		}
	}
}

// The city plots counted (iChange 1) or no longer counted (-1) around the city, as CvPlot::setPlotCity does
static void changeCityPlotRadiusCounts(const CvCity* pCity, int iChange)
{
	CvPlot* pLoopPlot;
	int iI;

	for (iI = 0; iI < pCity->getNumCityPlots(); iI++)
	{
		pLoopPlot = pCity->getCityIndexPlot(iI);

		if (pLoopPlot != NULL)
		{
			pLoopPlot->changeCityRadiusCount(iChange);
			pLoopPlot->changePlayerCityRadiusCount(pCity->getOwnerINLINE(), iChange);
		}
	}
}

// MapWrap of the traits (added by Trait Workshop): before an edge of the map that the city plots reach is connected or
// disconnected (CvMap::setWrap), the citizens leave their plots and the city plots are no longer counted, as before a
// move (relocate). The plots across the edge are other plots after the change
void CvCity::beginMapWrapChange()
{
	CvPlot* pLoopPlot;
	int iI;

	for (iI = 0; iI < getNumCityPlots(); iI++)
	{
		pLoopPlot = getCityIndexPlot(iI);

		if (pLoopPlot != NULL)
		{
			if (pLoopPlot->getWorkingCityOverride() == this)
			{
				pLoopPlot->setWorkingCityOverride(NULL);
			}
		}
	}

	for (iI = 0; iI < getNumCityPlots(); iI++)
	{
		if (isWorkingPlot(iI))
		{
			setWorkingPlot(iI, false);
		}
	}

	updateAqueduct(true);	// LongAqueduct of the traits: found again in endMapWrapChange
	updateFreshWaterEffect(true);	// CityEffects/bAddsFreshWater of the traits: again with updateCityEffects

	changeCityPlotRadiusCounts(this, -1);
}

// After the change (CvMap::setWrap, after CvMap::updateWorkingCity): the city plots are counted again and the citizens go
// back to work, as after a move (relocate). The sight comes back with CvMap::updateSight
void CvCity::endMapWrapChange()
{
	changeCityPlotRadiusCounts(this, 1);

	updateAqueduct();	// LongAqueduct of the traits
	updateFreshWaterHealth();
	updateFeatureHealth();
	updateFeatureHappiness();
	updatePowerHealth();
	updateDynamicBuildingYields();	// YieldChanges of the traits
	updateCityEffects();	// CityCondition of the traits: the conditions about the plot

	AI_updateBestBuild();
	AI_assignWorkingPlots();
}

// Moves the city in the direction. False (nothing done) if it cannot move there (canRelocate)
bool CvCity::relocate(DirectionTypes eDirection)
{
	CLLNode<IDInfo>* pUnitNode;
	CLinkList<IDInfo> oldUnits;
	CvWString szBuffer;
	CvPlot* pOldPlot;
	CvPlot* pNewPlot;
	CvPlot* pLoopPlot;
	CvUnit* pLoopUnit;
	CvArea* pOldArea;
	bool bNewArea;
	TeamTypes eLoopTeam;
	int iI;

	if (!canRelocate(eDirection))
	{
		return false;
	}

	pOldPlot = plot();
	pNewPlot = getRelocatePlot(eDirection);
	pOldArea = area();
	bNewArea = (pNewPlot->area() != pOldArea);	// across water

	if (isCitySelected())
	{
		gDLL->getInterfaceIFace()->clearSelectedCities();
	}

	// The citizens leave their plots; AI_assignWorkingPlots puts them to work around the new plot below
	for (iI = 0; iI < getNumCityPlots(); iI++)
	{
		pLoopPlot = getCityIndexPlot(iI);

		if (pLoopPlot != NULL)
		{
			if (pLoopPlot->getWorkingCityOverride() == this)
			{
				pLoopPlot->setWorkingCityOverride(NULL);
			}
		}
	}

	for (iI = 0; iI < getNumCityPlots(); iI++)
	{
		if (isWorkingPlot(iI))
		{
			setWorkingPlot(iI, false);
		}
	}

	updateAqueduct(true);	// LongAqueduct of the traits: found again below
	updateFreshWaterEffect(true);	// CityEffects/bFreshWater of the traits: again with updateCityEffects below

	// The culture range is counted around the new plot before it is taken away around the old one, so the plots in both
	// ranges keep their owner
	changeCultureRangeCitiesAround(pNewPlot, 1);

	// The old plot: no ruins (unlike CvCity::kill). The sight of the city (vassals, espionage) goes with it
	pOldPlot->updateSight(false, false);
	pOldPlot->setPlotCity(NULL);
	pOldPlot->updateSight(true, false);

	// The units leaving the old plot no longer count for the military happiness (it is no longer a city plot); the units
	// moved to the new plot below count again
	changeMilitaryHappinessUnits(-getMilitaryHappinessUnits());

	// Floodplains come back, as in CvCity::kill (UNOFFICIAL_PATCH)
	if (pOldPlot->getBonusType() == NO_BONUS)
	{
		for (iI = 0; iI < GC.getNumFeatureInfos(); iI++)
		{
			if (GC.getFeatureInfo((FeatureTypes)iI).isRequiresRiver())
			{
				if (pOldPlot->canHaveFeature((FeatureTypes)iI))
				{
					if (GC.getFeatureInfo((FeatureTypes)iI).getAppearanceProbability() == 10000)
					{
						pOldPlot->setFeatureType((FeatureTypes)iI);
						break;
					}
				}
			}
		}
	}

	// The counts of the areas follow the city (before the plot of the city changes)
	if (bNewArea)
	{
		changeAreaCounts(pOldArea, -1);
	}

	m_iX = pNewPlot->getX_INLINE();
	m_iY = pNewPlot->getY_INLINE();

	if (bNewArea)
	{
		changeAreaCounts(area(), 1);
	}

	// The new plot, as in CvCity::init
	if (pNewPlot->getCulture(getOwnerINLINE()) < GC.getDefineINT("FREE_CITY_CULTURE"))
	{
		pNewPlot->setCulture(getOwnerINLINE(), GC.getDefineINT("FREE_CITY_CULTURE"), true, false);
	}
	pNewPlot->setOwner(getOwnerINLINE(), true, false);

	pNewPlot->updateSight(false, false);
	pNewPlot->setPlotCity(this);
	pNewPlot->updateSight(true, false);

	for (iI = 0; iI < NUM_DIRECTION_TYPES; iI++)
	{
		pLoopPlot = GC.getMapINLINE().plotXYForUnits(getOwnerINLINE(), getX_INLINE(), getY_INLINE(), GC.getPlotDirectionX()[iI], GC.getPlotDirectionY()[iI]);	// changed by Trait Workshop: MapWrap/bOwnerWrapX

		if (pLoopPlot != NULL)
		{
			if (pLoopPlot->getCulture(getOwnerINLINE()) < GC.getDefineINT("FREE_CITY_ADJACENT_CULTURE"))
			{
				pLoopPlot->setCulture(getOwnerINLINE(), GC.getDefineINT("FREE_CITY_ADJACENT_CULTURE"), true, false);
			}
			pLoopPlot->updateCulture(true, false);
		}
	}

	changeCultureRangeCitiesAround(pOldPlot, -1);

	pOldPlot->updateCulture(true, false);

	for (iI = 0; iI < NUM_DIRECTION_TYPES; iI++)
	{
		pLoopPlot = plotDirection(pOldPlot->getX_INLINE(), pOldPlot->getY_INLINE(), ((DirectionTypes)iI));

		if (pLoopPlot != NULL)
		{
			pLoopPlot->updateCulture(true, false);
		}
	}

	GC.getMapINLINE().updateFollowedBorders();	// Borders/Follow of the traits: from the new plot

	CyArgsList argsList;
	argsList.add(getX_INLINE());
	argsList.add(getY_INLINE());
	long lResult = 0;
	gDLL->getPythonIFace()->callFunction(PYGameModule, "citiesDestroyFeatures", argsList.makeFunctionArgs(), &lResult);

	if (lResult == 1)
	{
		if (pNewPlot->getFeatureType() != NO_FEATURE)
		{
			pNewPlot->setFeatureType(NO_FEATURE);
		}
	}

	GET_PLAYER(getOwnerINLINE()).removeOutpostsNear(pNewPlot->getX_INLINE(), pNewPlot->getY_INLINE());	// Outpost of the improvements
	pNewPlot->setImprovementType(NO_IMPROVEMENT);
	pNewPlot->updateCityRoute(false);

	for (iI = 0; iI < MAX_TEAMS; iI++)
	{
		if (GET_TEAM((TeamTypes)iI).isAlive())
		{
			if (pNewPlot->isVisible(((TeamTypes)iI), false))
			{
				setRevealed(((TeamTypes)iI), true);
			}
		}
	}

	changeMilitaryHappinessUnits(pNewPlot->plotCount(PUF_isMilitaryHappiness));

	// The units of the team in the city move with it, in their groups (their cargo with them). The others, and the ships that
	// could not be built at the new plot (no water, or less than their iMinAreaSize), are moved by verifyUnitValidPlot if they
	// cannot stay. isValidDomainForLocation takes every city for a port, but from one without such water no ship gets out again
	pUnitNode = pOldPlot->headUnitNode();

	while (pUnitNode != NULL)
	{
		oldUnits.insertAtEnd(pUnitNode->m_data);
		pUnitNode = pOldPlot->nextUnitNode(pUnitNode);
	}

	pUnitNode = oldUnits.head();

	while (pUnitNode != NULL)
	{
		pLoopUnit = ::getUnit(pUnitNode->m_data);
		pUnitNode = oldUnits.next(pUnitNode);

		if (pLoopUnit != NULL && pLoopUnit->atPlot(pOldPlot) && !pLoopUnit->isCargo() && (pLoopUnit->getTeam() == getTeam()))
		{
			if (pNewPlot->isValidDomainForLocation(*pLoopUnit) && (pLoopUnit->getDomainType() != DOMAIN_SEA ||
				pNewPlot->isValidDomainForAction(*pLoopUnit) || pNewPlot->isCoastalLand(pLoopUnit->getUnitInfo().getMinAreaSize())))
			{
				pLoopUnit->setXY(pNewPlot->getX_INLINE(), pNewPlot->getY_INLINE(), true, true, false);
			}
		}
	}

	GC.getMapINLINE().verifyUnitValidPlot();

	GC.getMapINLINE().updateWorkingCity();
	GC.getGameINLINE().updatePlotGroups();

	updateAqueduct();	// LongAqueduct of the traits
	updateFreshWaterHealth();
	updateFeatureHealth();
	updateFeatureHappiness();
	updatePowerHealth();
	updateDynamicBuildingYields();	// YieldChanges of the traits (added by Trait Workshop)
	updateCityEffects();	// CityCondition of the traits: the conditions about the plot
	updateEspionageVisibility(true);
	if (bNewArea)
	{
		updateCommerce();	// the modifiers of the buildings of the area
	}

	GET_PLAYER(getOwnerINLINE()).updateMaintenance();
	GET_PLAYER(getOwnerINLINE()).updateNearbyCityCommerce();	// NearbyCityCommerce of the traits (added by Trait Workshop)
	GET_PLAYER(getOwnerINLINE()).updateTimeZones();	// TimeZones of the traits
	GC.getGameINLINE().updateTradeRoutes();

	AI_updateBestBuild();
	AI_assignWorkingPlots();
	GC.getGameINLINE().AI_makeAssignWorkDirty();

	// The 3D city: a new entity at the new plot, as for a new city (the constructor and setupGraphical)
	CvDLLEntity::removeEntity();
	CvDLLEntity::destroyEntity();
	CvDLLEntity::createCityEntity(this);
	setupGraphical();

	if (getOwnerINLINE() == GC.getGameINLINE().getActivePlayer())
	{
		gDLL->getInterfaceIFace()->setDirty(SelectionButtons_DIRTY_BIT, true);
	}

	// The other players who see the old or the new plot are told (the owner gets the message of the project in
	// CvCity::popOrder)
	for (iI = 0; iI < MAX_CIV_PLAYERS; iI++)
	{
		if (GET_PLAYER((PlayerTypes)iI).isAlive() && (iI != getOwnerINLINE()))
		{
			eLoopTeam = GET_PLAYER((PlayerTypes)iI).getTeam();

			if (pOldPlot->isVisible(eLoopTeam, false) || pNewPlot->isVisible(eLoopTeam, false))
			{
				szBuffer = gDLL->getText("TXT_KEY_MISC_CITY_RELOCATED_OTHER", getNameKey(), GET_PLAYER(getOwnerINLINE()).getCivilizationAdjectiveKey(), getRelocateDirectionTextKey(eDirection));
				gDLL->getInterfaceIFace()->addMessage(((PlayerTypes)iI), false, GC.getEVENT_MESSAGE_TIME(), szBuffer, NULL, MESSAGE_TYPE_INFO, NULL, (ColorTypes)GC.getInfoTypeForString("COLOR_WHITE"), getX_INLINE(), getY_INLINE(), true, true);
			}
		}
	}

	return true;
}

// The AI of RelocateDirection: the value of the site around pCenter for this city. The best plots it would work (its
// population + 2, at least 3) count, with the plot the city stands on now counted as a plain plot (its nature yields)
// and the plots shared with another city of the owner at half; plots of other players and city plots do not count.
// The center plot counts with its yields without feature (a city removes it), fresh water, the coast, hills and a
// resource; on a new site an improvement destroyed there counts against it. The yields weigh food 3, production 2,
// commerce 1, as the AI of the river jobs
int CvCityAI::AI_relocateSiteValue(const CvPlot* pCenter) const
{
	static const int aiYieldWeight[NUM_YIELD_TYPES] = {3, 2, 1};
	std::vector<int> aiPlotValues;
	CvPlot* pLoopPlot;
	int iValue;
	int iTotal;
	int iCount;
	int iI, iJ;

	for (iI = 1; iI < getNumCityPlots(); iI++)
	{
		pLoopPlot = GC.getMapINLINE().plotCityForUnits(getOwnerINLINE(), pCenter->getX_INLINE(), pCenter->getY_INLINE(), iI);	// changed by Trait Workshop: MapWrap/bOwnerWrapX

		if (pLoopPlot == NULL)
		{
			continue;
		}

		if (pLoopPlot->isOwned() && (pLoopPlot->getOwnerINLINE() != getOwnerINLINE()))
		{
			continue;
		}

		if (pLoopPlot->isCity() && (pLoopPlot != plot()))
		{
			continue;
		}

		iValue = 0;
		for (iJ = 0; iJ < NUM_YIELD_TYPES; iJ++)
		{
			if (pLoopPlot == plot())
			{
				iValue += pLoopPlot->calculateNatureYield((YieldTypes)iJ, getTeam()) * aiYieldWeight[iJ];
			}
			else
			{
				iValue += pLoopPlot->getYield((YieldTypes)iJ) * aiYieldWeight[iJ];
			}
		}
		iValue *= 4;

		if (pLoopPlot->getBonusType(getTeam()) != NO_BONUS)
		{
			iValue += 8;
		}

		// Shared with another city of the owner (this city counts where its radius is now)
		iCount = pLoopPlot->getPlayerCityRadiusCount(getOwnerINLINE());
		if (getCityPlotIndex(pLoopPlot) != -1)
		{
			iCount--;
		}
		if (iCount > 0)
		{
			iValue /= 2;
		}

		aiPlotValues.push_back(iValue);
	}

	std::sort(aiPlotValues.begin(), aiPlotValues.end(), std::greater<int>());

	iTotal = 0;
	iCount = std::min((int)aiPlotValues.size(), std::max(3, getPopulation() + 2));
	for (iI = 0; iI < iCount; iI++)
	{
		iTotal += aiPlotValues[iI];
	}

	iValue = 0;
	for (iJ = 0; iJ < NUM_YIELD_TYPES; iJ++)
	{
		iValue += pCenter->calculateNatureYield((YieldTypes)iJ, getTeam(), true) * aiYieldWeight[iJ];
	}
	iTotal += iValue * 4;

	// Fresh water as a grassland worked (health, irrigation; the city may have its own, wherever it stands), the coast (harbor,
	// ships, sea trade) and hills (defense)
	if (pCenter->isFreshWater() || isFreshWaterCity(false))
	{
		iTotal += 24;
	}

	if (pCenter->isCoastalLand())
	{
		iTotal += 16;
	}

	if (pCenter->isHills())
	{
		iTotal += 12;
	}

	if (pCenter->getBonusType(getTeam()) != NO_BONUS)
	{
		iTotal += 8;
	}

	if ((pCenter != plot()) && (pCenter->getImprovementType() != NO_IMPROVEMENT))
	{
		iValue = 0;
		for (iJ = 0; iJ < NUM_YIELD_TYPES; iJ++)
		{
			iValue += std::max(0, pCenter->getYield((YieldTypes)iJ) - pCenter->calculateNatureYield((YieldTypes)iJ, getTeam())) * aiYieldWeight[iJ];
		}
		iTotal -= iValue * 4;
	}

	return iTotal;
}

// The AI of RelocateDirection: how much the bonus of the plot is worth moving for. 0: nothing to take (no bonus, the plot
// of another player or in the radius of another city of the owner, or no improvement the owner can build for it now, so the
// Transform of such an improvement could not absorb it either), 1: a bonus the owner already has, 3: one it lacks
int CvCityAI::AI_relocateBonusWeight(const CvPlot* pPlot) const
{
	BonusTypes eBonus;
	ImprovementTypes eImprovement;
	TechTypes eTech;
	int iCount;
	int iI;

	CvPlayerAI& kPlayer = GET_PLAYER(getOwnerINLINE());

	eBonus = pPlot->getNonObsoleteBonusType(getTeam());
	if (eBonus == NO_BONUS)
	{
		return 0;
	}

	if ((pPlot->isOwned() && (pPlot->getOwnerINLINE() != getOwnerINLINE())) || (pPlot->isCity() && (pPlot != plot())))
	{
		return 0;
	}

	iCount = pPlot->getPlayerCityRadiusCount(getOwnerINLINE());
	if (getCityPlotIndex(pPlot) != -1)
	{
		iCount--;
	}
	if (iCount > 0)
	{
		return 0;
	}

	eTech = (TechTypes)GC.getBonusInfo(eBonus).getTechCityTrade();
	if ((eTech != NO_TECH) && !GET_TEAM(getTeam()).isHasTech(eTech))
	{
		return 0;
	}

	for (iI = 0; iI < GC.getNumBuildInfos(); iI++)
	{
		eImprovement = (ImprovementTypes)GC.getBuildInfo((BuildTypes)iI).getImprovement();

		// Forts (bActsAsCity) trade every bonus but are not the improvement of the bonus
		if ((eImprovement == NO_IMPROVEMENT) || !GC.getImprovementInfo(eImprovement).isImprovementBonusTrade(eBonus) ||
			GC.getImprovementInfo(eImprovement).isActsAsCity() || (GC.getImprovementInfo(eImprovement).isWater() != pPlot->isWater()))
		{
			continue;
		}

		eTech = (TechTypes)GC.getBuildInfo((BuildTypes)iI).getTechPrereq();
		if ((eTech != NO_TECH) && !GET_TEAM(getTeam()).isHasTech(eTech))
		{
			continue;
		}

		if ((pPlot->getFeatureType() != NO_FEATURE) && !pPlot->isBuildKeepsFeature((BuildTypes)iI))
		{
			eTech = (TechTypes)GC.getBuildInfo((BuildTypes)iI).getFeatureTech(pPlot->getFeatureType());
			if ((eTech != NO_TECH) && !GET_TEAM(getTeam()).isHasTech(eTech))
			{
				continue;
			}
		}

		if (kPlayer.canBuildByTraits((BuildTypes)iI))
		{
			return ((kPlayer.getNumAvailableBonuses(eBonus) == 0) ? 3 : 1);
		}
	}

	return 0;
}

// The AI of RelocateDirection: the bonus weights (AI_relocateBonusWeight) of the known plots in the city radius around
// pCenter that the city could improve from there (land of its area, water next to it)
int CvCityAI::AI_relocateBonusValue(const CvPlot* pCenter) const
{
	CvPlot* pLoopPlot;
	int iValue;
	int iI;

	iValue = 0;

	for (iI = 1; iI < getNumCityPlots(); iI++)
	{
		pLoopPlot = GC.getMapINLINE().plotCityForUnits(getOwnerINLINE(), pCenter->getX_INLINE(), pCenter->getY_INLINE(), iI);	// changed by Trait Workshop: MapWrap/bOwnerWrapX

		if ((pLoopPlot == NULL) || !pLoopPlot->isRevealed(getTeam(), false))
		{
			continue;
		}

		if (pLoopPlot->isWater() ? !pCenter->isAdjacentToArea(pLoopPlot->area()) : (pLoopPlot->area() != pCenter->area()))
		{
			continue;
		}

		iValue += AI_relocateBonusWeight(pLoopPlot);
	}

	return iValue;
}

// The AI of RelocateDirection. The directions are those the city can take now, with no enemy near the new plot and at most
// 15 turns (scaled by the game speed) to create the project.
// While the city has bonuses to take around it (AI_relocateBonusValue), it stays, unless a neighbouring site keeps them
// and is better by 20 points (a fixed margin: the sites share most of their plots, so a percent of the whole value would
// ask too much).
// With nothing left, it moves at once to a neighbouring site with bonuses; else toward the known bonuses within 12 plots,
// the nearest and the ones it lacks first (2 times in 3); and with no bonus to head for, it takes a random step to a site
// not much worse (1 time in 2)
bool CvCityAI::AI_chooseRelocateProject()
{
	const int iSearchRange = 12;
	const int iBonusPoints = 24;	// of the weight 1: as a grassland worked (AI_relocateSiteValue)
	std::vector<ProjectTypes> aeProjects;
	std::vector<CvPlot*> apPlots;
	std::vector<int> aiSiteValues;
	std::vector<int> aiRandom;
	ProjectTypes eBestProject;
	DirectionTypes eDirection;
	CvPlot* pNewPlot;
	CvPlot* pLoopPlot;
	int iCurrentValue;
	int iCurrentBonus;
	int iBonus;
	int iBestValue;
	int iBestScore;
	int iScore;
	int iDistance;
	int iWeight;
	int iValue;
	int iMaxTurns;
	int iDX, iDY;
	int iI;

	eBestProject = NO_PROJECT;
	iMaxTurns = GC.getGameINLINE().AI_turnsPercent(15, GC.getGameSpeedInfo(GC.getGameINLINE().getGameSpeedType()).getCreatePercent());

	for (iI = 0; iI < GC.getNumProjectInfos(); iI++)
	{
		eDirection = (DirectionTypes)GC.getProjectInfo((ProjectTypes)iI).getRelocateDirection();

		if (eDirection == NO_DIRECTION)
		{
			continue;
		}

		if (!canCreate((ProjectTypes)iI))
		{
			continue;
		}

		// canCreate checks canRelocate, but the canCreate of Python may say yes before that
		pNewPlot = getRelocatePlot(eDirection);
		if (pNewPlot == NULL)
		{
			continue;
		}

		if (GET_PLAYER(getOwnerINLINE()).AI_getPlotDanger(pNewPlot, 2) > 0)
		{
			continue;
		}

		if (getProductionTurnsLeft((ProjectTypes)iI, 0) > iMaxTurns)
		{
			continue;
		}

		aeProjects.push_back((ProjectTypes)iI);
		apPlots.push_back(pNewPlot);
	}

	if (aeProjects.empty())
	{
		return false;
	}

	for (iI = 0; iI < (int)apPlots.size(); iI++)
	{
		aiSiteValues.push_back(AI_relocateSiteValue(apPlots[iI]));
	}

	iCurrentValue = std::max(0, AI_relocateSiteValue(plot()));
	iCurrentBonus = AI_relocateBonusValue(plot());

	// A neighbouring site with at least the bonuses of this one (some, when there is nothing here)
	iBestValue = ((iCurrentBonus > 0) ? (iCurrentValue + iCurrentBonus * iBonusPoints + 20) : MIN_INT);
	for (iI = 0; iI < (int)apPlots.size(); iI++)
	{
		iBonus = AI_relocateBonusValue(apPlots[iI]);

		if ((iBonus > 0) && (iBonus >= iCurrentBonus))
		{
			iValue = aiSiteValues[iI] + iBonus * iBonusPoints;

			if (iValue > iBestValue)
			{
				iBestValue = iValue;
				eBestProject = aeProjects[iI];
			}
		}
	}

	if ((eBestProject == NO_PROJECT) && (iCurrentBonus == 0))
	{
		// Toward the bonuses further away: the best target that a direction brings closer
		iBestScore = 0;
		for (iDX = -iSearchRange; iDX <= iSearchRange; iDX++)
		{
			for (iDY = -iSearchRange; iDY <= iSearchRange; iDY++)
			{
				pLoopPlot = GC.getMapINLINE().plotXYForUnits(getOwnerINLINE(), getX_INLINE(), getY_INLINE(), iDX, iDY);	// changed by Trait Workshop: MapWrap/bOwnerWrapX

				if ((pLoopPlot == NULL) || !pLoopPlot->isRevealed(getTeam(), false) || (getCityPlotIndex(pLoopPlot) != -1))
				{
					continue;
				}

				iWeight = AI_relocateBonusWeight(pLoopPlot);
				if (iWeight == 0)
				{
					continue;
				}

				// Land across water only for the cities that can cross it
				if (!pLoopPlot->isWater() && (pLoopPlot->area() != area()) && (GET_PLAYER(getOwnerINLINE()).getRelocateWaterPlots() == 0))
				{
					continue;
				}

				iDistance = plotDistance(getX_INLINE(), getY_INLINE(), pLoopPlot->getX_INLINE(), pLoopPlot->getY_INLINE());
				iScore = iWeight * 1000 / (iDistance + 2);

				if (iScore <= iBestScore)
				{
					continue;
				}

				// The best of the sites that are closer to it, not one that is too poor
				iBestValue = (iCurrentValue / 2) - 1;
				for (iI = 0; iI < (int)apPlots.size(); iI++)
				{
					if (aiSiteValues[iI] > iBestValue &&
						plotDistance(apPlots[iI]->getX_INLINE(), apPlots[iI]->getY_INLINE(), pLoopPlot->getX_INLINE(), pLoopPlot->getY_INLINE()) < iDistance)
					{
						iBestValue = aiSiteValues[iI];
						eBestProject = aeProjects[iI];
						iBestScore = iScore;
					}
				}
			}
		}

		if (eBestProject != NO_PROJECT)
		{
			if (GC.getGameINLINE().getSorenRandNum(3, "AI Relocate to Bonus") == 0)
			{
				eBestProject = NO_PROJECT;
			}
		}
		else if (GC.getGameINLINE().getSorenRandNum(2, "AI Relocate Wander") == 0)
		{
			for (iI = 0; iI < (int)apPlots.size(); iI++)
			{
				if (aiSiteValues[iI] >= (iCurrentValue * 3) / 4)
				{
					aiRandom.push_back(iI);
				}
			}

			if (!aiRandom.empty())
			{
				eBestProject = aeProjects[aiRandom[GC.getGameINLINE().getSorenRandNum((int)aiRandom.size(), "AI Relocate Direction")]];
			}
		}
	}

	if (eBestProject != NO_PROJECT)
	{
		pushOrder(ORDER_CREATE, eBestProject, -1, false, false, false);
		return true;
	}

	return false;
}
