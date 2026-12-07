// CvCityRelocate.cpp (added by this mod)
//
// RelocateDirection of the projects: the city that completes the project moves one plot that way. The same CvCity
// object changes its plot, so it keeps everything (population, stored food, great people points, culture, buildings,
// settled great people, production, the city ID): CvCity::kill and CvCity::init are not used, so there are no ruins,
// no city lost event, no new name and no palace moved to another city. What depends on the plot is moved: the city
// plot radius counts, the culture range, the plot groups, the sight, the worked plots, the units in the city and the
// 3D city. The new plot is prepared as for founding a city (free culture, features and improvement removed, route).

#include "CvGameCoreDLL.h"
#include "CvGlobals.h"
#include "CvCity.h"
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

// The plot one step in the direction, or NULL (the edge of a map that does not wrap)
CvPlot* CvCity::getRelocatePlot(DirectionTypes eDirection) const
{
	if (eDirection < 0 || eDirection >= NUM_DIRECTION_TYPES)
	{
		return NULL;
	}

	return plotDirection(getX_INLINE(), getY_INLINE(), eDirection);
}

// The city can move one plot in the direction: a land plot of the same area where the owner could found a city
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

	// The same land, so the counts of the area stay as they are
	if (pNewPlot->area() != area())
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
				pLoopPlot = plotXY(pCenter->getX_INLINE(), pCenter->getY_INLINE(), iDX, iDY);

				if (pLoopPlot != NULL)
				{
					pLoopPlot->changeCultureRangeCities(getOwnerINLINE(), std::min(iCultureRange, GC.getNumCultureLevelInfos() - 1), iChange, false);
				}
			}
		}
	}
}

// Moves the city one plot in the direction. False (nothing done) if it cannot move there (canRelocate)
bool CvCity::relocate(DirectionTypes eDirection)
{
	CLLNode<IDInfo>* pUnitNode;
	CLinkList<IDInfo> oldUnits;
	CvPlot* pOldPlot;
	CvPlot* pNewPlot;
	CvPlot* pLoopPlot;
	CvUnit* pLoopUnit;
	int iI;

	if (!canRelocate(eDirection))
	{
		return false;
	}

	pOldPlot = plot();
	pNewPlot = getRelocatePlot(eDirection);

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

	m_iX = pNewPlot->getX_INLINE();
	m_iY = pNewPlot->getY_INLINE();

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
		pLoopPlot = plotDirection(getX_INLINE(), getY_INLINE(), ((DirectionTypes)iI));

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

	// The units of the team in the city move with it, in their groups (their cargo with them). The others, and the ships
	// when the new plot is not on the coast, are moved by verifyUnitValidPlot if they cannot stay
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
			if (pNewPlot->isValidDomainForLocation(*pLoopUnit))
			{
				pLoopUnit->setXY(pNewPlot->getX_INLINE(), pNewPlot->getY_INLINE(), true, true, false);
			}
		}
	}

	GC.getMapINLINE().verifyUnitValidPlot();

	GC.getMapINLINE().updateWorkingCity();
	GC.getGameINLINE().updatePlotGroups();

	updateFreshWaterHealth();
	updateFeatureHealth();
	updateFeatureHappiness();
	updatePowerHealth();
	updateDynamicBuildingYields();	// YieldChanges of the traits (added by this mod)
	updateEspionageVisibility(true);

	GET_PLAYER(getOwnerINLINE()).updateMaintenance();
	GET_PLAYER(getOwnerINLINE()).updateNearbyCityCommerce();	// NearbyCityCommerce of the traits (added by this mod)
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

	return true;
}
