// CvCityTags.cpp (added by Trait Workshop)
//
// The other functions of CvCity added by Trait Workshop, moved out of CvCity.cpp: the city radius, the effects of the
// traits in a city (CityEffects and their conditions, the specialist effects, the yields, happiness and health of the
// traits), the prereqs of the buildings and the yields that change with unhappiness, bonuses or other buildings, the
// bonus effects, the culture range and the multiple production of the game option.
//
// At the end: the larger parts of the mod in doTurn, processBonus, processBuilding, goodHealth, badHealth and popOrder.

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
#include "CvRandom.h"
#include "CvArtFileMgr.h"
#include "CvPopupInfo.h"
#include "CyCity.h"
#include "CyArgsList.h"
#include "FProfiler.h"
#include "FVariableSystem.h"
#include "CvGameTextMgr.h"
#include "CvDLLEngineIFaceBase.h"
#include "CvDLLPythonIFaceBase.h"
#include "CvDLLEntityIFaceBase.h"
#include "CvDLLInterfaceIFaceBase.h"
#include "CvEventReporter.h"

// bNoCorporationCompetition of the traits of the owner (added by Trait Workshop): whether the two corporations, which use the same
// resource, push each other out of this city (CvGame::isCompetingCorporation is the rule of BtS, without a city)
bool CvCity::isCompetingCorporation(CorporationTypes eCorporation1, CorporationTypes eCorporation2) const
{
	return !GET_PLAYER(getOwnerINLINE()).isNoCorporationCompetition() && GC.getGameINLINE().isCompetingCorporation(eCorporation1, eCorporation2);
}

// FeatureYieldChanges of the buildings of the city (added by Trait Workshop): the yield that the plots with eFeature get while the city
// works them (CvPlot::getBuildingFeatureYieldChange). The buildings with the tag are few, so they are looked up once and the city is
// asked for them each time. processBuilding brings the plots up to date when such a building comes, goes or becomes obsolete
int CvCity::getFeaturePlotYield(FeatureTypes eFeature, YieldTypes eYield) const
{
	static bool s_bLoaded = false;
	static std::vector<int> s_aiBuildings;
	int iYield = 0;
	int iI;

	if (!s_bLoaded)
	{
		for (iI = 0; iI < GC.getNumBuildingInfos(); iI++)
		{
			if (GC.getBuildingInfo((BuildingTypes)iI).isFeatureYieldChange())
			{
				s_aiBuildings.push_back(iI);
			}
		}
		s_bLoaded = true;
	}

	for (iI = 0; iI < (int)s_aiBuildings.size(); iI++)
	{
		int iCount = getNumActiveBuilding((BuildingTypes)s_aiBuildings[iI]);

		if (iCount > 0)
		{
			iYield += GC.getBuildingInfo((BuildingTypes)s_aiBuildings[iI]).getFeatureYieldChange(eFeature, eYield) * iCount;
		}
	}

	return iYield;
}

// City screen camera: the exe zooms into a city with the define CAMERA_CITY_ZOOM_IN_DISTANCE. A city that can work
// a plot of its third or fourth ring (radius 3 or 4 and the plot inside its borders) gets
// CAMERA_CITY_ZOOM_IN_DISTANCE_RADIUS_3 or _RADIUS_4 for its outermost such ring, so that the outer rows are not
// hidden under the interface. Called when a city is selected; only the camera of
// this machine changes, so the game state stays the same in multiplayer.
void CvCity::updateCityScreenCamera() const
{
	float fDistance = GC.getDefineFLOAT("CAMERA_CITY_ZOOM_IN_DISTANCE_DEFAULT");
	CvPlot* pLoopPlot;
	int iRing;
	int iI;

	if (fDistance <= 0.0f)
	{
		return;
	}

	// From the outermost plot inward: the first plot this city can work decides the ring
	for (iI = getNumCityPlots() - 1; iI >= calculateNumCityPlots(CITY_PLOTS_DEFAULT_RADIUS); iI--)
	{
		pLoopPlot = getCityIndexPlot(iI);

		if ((pLoopPlot != NULL) && (pLoopPlot->getWorkingCity() == this))
		{
			iRing = CITY_PLOTS_DEFAULT_RADIUS + 1;
			while (calculateNumCityPlots(iRing) <= iI)
			{
				iRing++;
			}
			fDistance = std::max(fDistance, GC.getDefineFLOAT(CvString::format("CAMERA_CITY_ZOOM_IN_DISTANCE_RADIUS_%d", iRing).c_str()));
			break;
		}
	}

	GC.getDefinesVarSystem()->SetValue("CAMERA_CITY_ZOOM_IN_DISTANCE", fDistance);
}

int CvCity::getPlotRadius() const
{
	return m_iPlotRadius;
}

int CvCity::getNumCityPlots() const
{
	return calculateNumCityPlots(getPlotRadius());
}

// Changes the radius of an existing city. Citizens leave the plots that drop out first, then the city radius counts
// of the plots change as in CvPlot::setPlotCity, and the plots choose their working city again.
void CvCity::setPlotRadius(int iNewValue)
{
	CvPlot* pLoopPlot;
	int iOldNumPlots;
	int iNewNumPlots;
	int iChange;
	int iI;

	iNewValue = range(iNewValue, 1, CITY_PLOTS_MAX_RADIUS);

	if (iNewValue == getPlotRadius())
	{
		return;
	}

	iOldNumPlots = getNumCityPlots();
	iNewNumPlots = calculateNumCityPlots(iNewValue);
	iChange = ((iNewNumPlots > iOldNumPlots) ? 1 : -1);

	for (iI = iNewNumPlots; iI < iOldNumPlots; iI++)
	{
		if (isWorkingPlot(iI))
		{
			setWorkingPlot(iI, false);
		}
	}

	for (iI = std::min(iOldNumPlots, iNewNumPlots); iI < std::max(iOldNumPlots, iNewNumPlots); iI++)
	{
		pLoopPlot = GC.getMapINLINE().plotCityForUnits(getOwnerINLINE(), getX_INLINE(), getY_INLINE(), iI);	// changed by Trait Workshop: MapWrap/bOwnerWrapX

		if (pLoopPlot != NULL)
		{
			pLoopPlot->changeCityRadiusCount(iChange);
			pLoopPlot->changePlayerCityRadiusCount(getOwnerINLINE(), iChange);
		}
	}

	m_iPlotRadius = iNewValue;

	for (iI = 0; iI < std::max(iOldNumPlots, iNewNumPlots); iI++)
	{
		pLoopPlot = GC.getMapINLINE().plotCityForUnits(getOwnerINLINE(), getX_INLINE(), getY_INLINE(), iI);	// changed by Trait Workshop: MapWrap/bOwnerWrapX

		if (pLoopPlot != NULL)
		{
			pLoopPlot->updateWorkingCity();
		}
	}

	updateFeatureHealth();
	updateFeatureHappiness();
	AI_updateBestBuild();
	AI_setAssignWorkDirty(true);
	setLayoutDirty(true);
}

// The radius this city would have with the culture level: the radius from the traits of its owner, or more with the
// iPlotRadius of a building in the city (not obsolete). Traits and buildings with a CityRadiusCultureLevel or
// PlotRadiusCultureLevel count only from that culture level
int CvCity::calculatePlotRadius(CultureLevelTypes eCultureLevel) const
{
	int iRadius = GET_PLAYER(getOwnerINLINE()).getCityRadius(eCultureLevel);
	int iCultureLevel;
	int iI;

	for (iI = 0; iI < GC.getNumBuildingInfos(); iI++)
	{
		if (GC.getBuildingInfo((BuildingTypes)iI).getPlotRadius() > iRadius)
		{
			if (getNumActiveBuilding((BuildingTypes)iI) > 0)
			{
				iCultureLevel = GC.getBuildingInfo((BuildingTypes)iI).getPlotRadiusCultureLevel();

				if (iCultureLevel == NO_CULTURELEVEL || eCultureLevel >= iCultureLevel)
				{
					iRadius = GC.getBuildingInfo((BuildingTypes)iI).getPlotRadius();
				}
			}
		}
	}

	return iRadius;
}

void CvCity::updatePlotRadius()
{
	setPlotRadius(calculatePlotRadius(getCultureLevel()));
}

// The city prerequisites of a unit (added by Trait Workshop), the same as for the buildings. The terrains, features and resources
// of the city radius, which a city can do little about, are checked before bTestVisible, so the unit is not listed. The
// population is only checked when the unit is started, as for the buildings.
bool CvCity::hasCityPrereqs(UnitTypes eUnit, bool bContinue, bool bTestVisible) const
{
	CvUnitInfo& kUnit = GC.getUnitInfo(eUnit);

	if (!hasPrereqOrTerrains(kUnit.getPrereqOrTerrainsVector()) || !hasPrereqOrFeatures(kUnit.getPrereqOrFeaturesVector()) ||
		!hasPrereqRawVicinityBonuses(kUnit.getPrereqRawVicinityBonusesVector()))
	{
		return false;
	}

	if (!bTestVisible)
	{
		if (!hasPrereqOrImprovements(kUnit.getPrereqOrImprovementsVector()) || !hasPrereqVicinityBonuses(kUnit.getPrereqVicinityBonusesVector()))
		{
			return false;
		}

		if (getCultureLevel() < kUnit.getPrereqCultureLevel())
		{
			return false;
		}

		if (!bContinue && (getPopulation() < kUnit.getPrereqPopulation()))
		{
			return false;
		}
	}

	return true;
}

// The plots of the city radius in the territory of the owner, not the city plot, of the terrain and/or the feature (added by
// Trait Workshop; NO_TERRAIN or NO_FEATURE: any). TERRAIN_HILL counts hills (with their terrain too), TERRAIN_PEAK counts peaks
// (not the terrain under them). For CityPlotBuildingProductionModifiers of the traits
int CvCity::countCityPlots(TerrainTypes eTerrain, FeatureTypes eFeature) const
{
	TerrainTypes eHillTerrain = getHillTerrain();
	TerrainTypes ePeakTerrain = getPeakTerrain();
	int iCount = 0;
	int iI;

	if (eTerrain == NO_TERRAIN && eFeature == NO_FEATURE)
	{
		return 0;
	}

	for (iI = 0; iI < getNumCityPlots(); iI++)
	{
		CvPlot* pLoopPlot = getCityIndexPlot(iI);
		if (pLoopPlot == NULL || pLoopPlot == plot() || pLoopPlot->getOwnerINLINE() != getOwnerINLINE())
		{
			continue;
		}

		if (eTerrain != NO_TERRAIN)
		{
			bool bTerrain;
			if (eTerrain == ePeakTerrain)
			{
				bTerrain = pLoopPlot->isPeak();
			}
			else if (eTerrain == eHillTerrain)
			{
				bTerrain = pLoopPlot->isHills();
			}
			else
			{
				bTerrain = (!pLoopPlot->isPeak() && pLoopPlot->getTerrainType() == eTerrain);
			}

			if (!bTerrain)
			{
				continue;
			}
		}

		if (eFeature != NO_FEATURE && pLoopPlot->getFeatureType() != eFeature)
		{
			continue;
		}

		iCount++;
	}

	return iCount;
}

// CityPlotBuildingProductionModifiers of the traits of the owner (added by Trait Workshop): for each item whose target is the
// building (its building class, its special building, any religious building with bReligiousBuildings, any world wonder
// with bWorldWonders), the % times the plots counted by countCityPlots
int CvCity::getCityPlotBuildingProductionModifier(BuildingTypes eBuilding) const
{
	CvPlayer& kOwner = GET_PLAYER(getOwnerINLINE());
	int iModifier = 0;
	int iTrait;
	int iI;

	if (eBuilding == NO_BUILDING)
	{
		return 0;
	}

	CvBuildingInfo& kBuilding = GC.getBuildingInfo(eBuilding);

	const std::vector<TraitTypes>& aeTraits = kOwner.getHeldTraits();
	for (iTrait = 0; iTrait < (int)aeTraits.size(); iTrait++)
	{
		CvTraitInfo& kTrait = GC.getTraitInfo(aeTraits[iTrait]);
		if (kTrait.getNumCityPlotBuildingProductionModifiers() == 0)
		{
			continue;
		}

		for (iI = 0; iI < kTrait.getNumCityPlotBuildingProductionModifiers(); iI++)
		{
			bool bTarget = ((kTrait.getCityPlotBuildingProductionBuildingClass(iI) != NO_BUILDINGCLASS && kTrait.getCityPlotBuildingProductionBuildingClass(iI) == kBuilding.getBuildingClassType())
				|| (kTrait.getCityPlotBuildingProductionSpecialBuilding(iI) != NO_SPECIALBUILDING && kTrait.getCityPlotBuildingProductionSpecialBuilding(iI) == kBuilding.getSpecialBuildingType())
				|| (kTrait.isCityPlotBuildingProductionReligious(iI) && kBuilding.getReligionType() != NO_RELIGION)
				|| (kTrait.isCityPlotBuildingProductionWorldWonders(iI) && isWorldWonderClass((BuildingClassTypes)kBuilding.getBuildingClassType())));

			if (bTarget)
			{
				iModifier += kTrait.getCityPlotBuildingProductionModifier(iI) * countCityPlots((TerrainTypes)kTrait.getCityPlotBuildingProductionTerrain(iI), (FeatureTypes)kTrait.getCityPlotBuildingProductionFeature(iI));
			}
		}
	}

	return iModifier;
}

// iWonderGreatPeopleTurns and iWonderProductionCulturePercent of the traits of the owner (added by Trait Workshop): a world wonder
// completed by production (popOrder; not a conquered one, not a holy shrine or headquarters, which are not produced)
void CvCity::doWonderCompletedTraits(BuildingTypes eBuilding, int iProductionNeeded)
{
	CvPlayer& kOwner = GET_PLAYER(getOwnerINLINE());
	CvBuildingInfo& kBuilding = GC.getBuildingInfo(eBuilding);
	CvWString szBuffer;

	if (!isWorldWonderClass((BuildingClassTypes)kBuilding.getBuildingClassType()))
	{
		return;
	}

	// The great people points of the wonder times the turns, scaled by iGreatPeoplePercent of the game speed, without the
	// modifiers; to the city and to the great person type of the wonder
	int iTurns = kOwner.getWonderGreatPeopleTurns();
	if (iTurns > 0 && kBuilding.getGreatPeopleRateChange() > 0 && kBuilding.getGreatPeopleUnitClass() != NO_UNITCLASS)
	{
		int iPoints = (kBuilding.getGreatPeopleRateChange() * iTurns * GC.getGameSpeedInfo(GC.getGameINLINE().getGameSpeedType()).getGreatPeoplePercent()) / 100;
		if (iPoints > 0)
		{
			changeGreatPeopleProgress(iPoints);
			UnitTypes eGreatPerson = (UnitTypes)GC.getCivilizationInfo(getCivilizationType()).getCivilizationUnits(kBuilding.getGreatPeopleUnitClass());
			if (eGreatPerson != NO_UNIT)
			{
				changeGreatPeopleUnitProgress(eGreatPerson, iPoints);
			}
			// The unit of this civilization: the base game has no text for the key of the unit class of the great merchant
			szBuffer = gDLL->getText("TXT_KEY_MISC_WONDER_GREAT_PEOPLE", kBuilding.getTextKeyWide(), iPoints, getNameKey(), (eGreatPerson != NO_UNIT) ? GC.getUnitInfo(eGreatPerson).getTextKeyWide() : GC.getUnitClassInfo((UnitClassTypes)kBuilding.getGreatPeopleUnitClass()).getTextKeyWide());
			gDLL->getInterfaceIFace()->addMessage(getOwnerINLINE(), false, GC.getEVENT_MESSAGE_TIME(), szBuffer, NULL, MESSAGE_TYPE_INFO, kBuilding.getButton(), (ColorTypes)GC.getInfoTypeForString("COLOR_GREEN"), getX_INLINE(), getY_INLINE());
		}
	}

	// A % of the production cost as culture of the owner in the city
	int iPercent = kOwner.getWonderProductionCulturePercent();
	if (iPercent > 0 && iProductionNeeded > 0)
	{
		int iCulture = (iProductionNeeded * iPercent) / 100;
		if (iCulture > 0)
		{
			changeCulture(getOwnerINLINE(), iCulture, true, true);
			szBuffer = gDLL->getText("TXT_KEY_MISC_WONDER_CULTURE", kBuilding.getTextKeyWide(), iCulture, getNameKey());
			gDLL->getInterfaceIFace()->addMessage(getOwnerINLINE(), false, GC.getEVENT_MESSAGE_TIME(), szBuffer, NULL, MESSAGE_TYPE_INFO, kBuilding.getButton(), (ColorTypes)GC.getInfoTypeForString("COLOR_GREEN"), getX_INLINE(), getY_INLINE());
		}
	}
}

// iCapitalBuildingProductionModifier of the traits of the owner, for a building the capital has, in the other cities
// (added by Trait Workshop)
int CvCity::getCapitalBuildingProductionModifier(BuildingTypes eBuilding) const
{
	CvCity* pCapital = GET_PLAYER(getOwnerINLINE()).getCapitalCity();

	if (pCapital == NULL || pCapital == this || pCapital->getNumBuilding(eBuilding) == 0)
	{
		return 0;
	}

	return GET_PLAYER(getOwnerINLINE()).getCapitalBuildingProductionModifier();
}

// BuildingProductionModifiers of the CityEffects of the traits of the owner (added by Trait Workshop): % for the class of the
// building, in a city that meets the CityCondition of the item (a former capital of another player with bFormerCapital)
int CvCity::getCityEffectBuildingProductionModifier(BuildingTypes eBuilding) const
{
	if (eBuilding == NO_BUILDING)
	{
		return 0;
	}

	return GET_PLAYER(getOwnerINLINE()).sumCityEffectValues(this, &CityEffect::getBuildingProductionModifier, GC.getBuildingInfo(eBuilding).getBuildingClassType());
}

// CONSCRIPT_MIN_CULTURE_PERCENT with Conscription/iMinCulturePercentChange of the traits, from 0 to 100 (added by Trait Workshop)
int CvCity::conscriptMinCulturePercent() const
{
	return range(GC.getDefineINT("CONSCRIPT_MIN_CULTURE_PERCENT") + GET_PLAYER(getOwnerINLINE()).sumTraitValues(&CvTraitInfo::getConscriptMinCulturePercentChange), 0, 100);
}

// CONSCRIPT_POP_ANGER with Conscription/iPopAngerChange of the traits, at least 0 (added by Trait Workshop)
int CvCity::conscriptPopAnger() const
{
	return std::max(0, GC.getDefineINT("CONSCRIPT_POP_ANGER") + GET_PLAYER(getOwnerINLINE()).sumTraitValues(&CvTraitInfo::getConscriptPopAngerChange));
}

// City effects of the specialists (added by Trait Workshop): the values with the same names as the building tags are added
// like a building's (CvCity::processBuilding). FeatureHappinessChanges, ExtraSpecialistCommerces and bNoAnarchyDisorder
// are counted from the specialists of the city when needed (getSpecialistCount + getFreeSpecialistCount), so they only
// need an update here
void CvCity::processSpecialistCityEffects(SpecialistTypes eSpecialist, int iChange)
{
	const CvSpecialistInfo& kSpecialist = GC.getSpecialistInfo(eSpecialist);
	int iI;

	for (iI = 0; iI < NUM_YIELD_TYPES; iI++)
	{
		if (kSpecialist.getYieldModifier(iI) != 0)
		{
			changeYieldRateModifier((YieldTypes)iI, kSpecialist.getYieldModifier(iI) * iChange);
		}
	}

	for (iI = 0; iI < NUM_COMMERCE_TYPES; iI++)
	{
		if (kSpecialist.getCommerceModifier(iI) != 0)
		{
			changeCommerceRateModifier((CommerceTypes)iI, kSpecialist.getCommerceModifier(iI) * iChange);
		}
	}

	// FreeSpecialistCounts: like a building's (not great people, see getAddedFreeSpecialistCount)
	for (iI = 0; iI < GC.getNumSpecialistInfos(); iI++)
	{
		if (kSpecialist.getFreeSpecialistCount(iI) != 0)
		{
			changeFreeSpecialistCount((SpecialistTypes)iI, kSpecialist.getFreeSpecialistCount(iI) * iChange);
		}
	}

	changeMaintenanceModifier(kSpecialist.getMaintenanceModifier() * iChange);
	changeEspionageDefenseModifier(kSpecialist.getEspionageDefense() * iChange);
	changeGreatPeopleRateModifier(kSpecialist.getGreatPeopleRateModifier() * iChange);
	changeBuildingDefense(kSpecialist.getDefense() * iChange);
	changeBuildingBombardDefense(kSpecialist.getBombardDefense() * iChange);

	if (kSpecialist.isNoUnhappiness())
	{
		changeNoUnhappinessCount(iChange);
	}

	if (kSpecialist.isAnyFeatureHappiness())
	{
		updateFeatureHappiness();
	}

	// ExtraSpecialistCommerces of any specialist of the city changes with the number of specialists
	if (kSpecialist.isAnyExtraSpecialistCommerce() || isAnyExtraSpecialistCommerce())
	{
		updateCommerce();
	}

	if (kSpecialist.isNoAnarchyDisorder() && GET_PLAYER(getOwnerINLINE()).isAnarchy())
	{
		updateCommerce();
		AI_setAssignWorkDirty(true);
	}

	if (kSpecialist.getGreatPeopleRateModifier() != 0 || kSpecialist.isNoAnarchyDisorder())
	{
		setInfoDirty(true);
	}
}

// A specialist of the city (assigned or free) has the flag (added by Trait Workshop)
bool CvCity::hasSpecialistFlag(bool (CvSpecialistInfo::*pfFlag)() const) const
{
	int iI;

	for (iI = 0; iI < GC.getNumSpecialistInfos(); iI++)
	{
		if ((GC.getSpecialistInfo((SpecialistTypes)iI).*pfFlag)())
		{
			if (getSpecialistCount((SpecialistTypes)iI) + getFreeSpecialistCount((SpecialistTypes)iI) > 0)
			{
				return true;
			}
		}
	}

	return false;
}

// bNoAnarchyDisorder of a specialist of the city (added by Trait Workshop)
bool CvCity::isNoAnarchyDisorder() const
{
	return hasSpecialistFlag(&CvSpecialistInfo::isNoAnarchyDisorder);
}

// ExtraSpecialistCommerces of a specialist of the city (added by Trait Workshop)
bool CvCity::isAnyExtraSpecialistCommerce() const
{
	return hasSpecialistFlag(&CvSpecialistInfo::isAnyExtraSpecialistCommerce);
}

// The conditions of a CityCondition about the place (added by Trait Workshop), for a city of ePlayer on pPlot. The conditions are
// checked here and in isCityConditionMet only
static bool isCityPlotConditionMet(const CityCondition& kCondition, const CvPlot* pPlot, PlayerTypes ePlayer)
{
	if (pPlot == NULL)
	{
		return kCondition.isEmpty();
	}
	// The sea, as the harbors (a lake smaller than MIN_WATER_SIZE_FOR_OCEAN is not enough)
	if (kCondition.bCoastal && !pPlot->isCoastalLand(GC.getMIN_WATER_SIZE_FOR_OCEAN()))
	{
		return false;
	}
	if (kCondition.bFreshWater && !pPlot->isFreshWater())
	{
		return false;
	}
	if (kCondition.bRiver && !pPlot->isRiver())
	{
		return false;
	}
	if (kCondition.bHills && !pPlot->isHills())
	{
		return false;
	}
	if (kCondition.bOverseas && !pPlot->isOverseas(ePlayer))
	{
		return false;
	}

	return true;
}

// CityCondition of the CityEffects and the CityFoundedUnits of the traits (added by Trait Workshop): true if the city meets every
// condition that is set
bool CvCity::isCityConditionMet(const CityCondition& kCondition) const
{
	if (kCondition.bCapital && !isCapital())
	{
		return false;
	}
	if (kCondition.bFormerCapital && !isFormerForeignCapital())
	{
		return false;
	}
	if (kCondition.bConquered && !isConqueredForeignCity())
	{
		return false;
	}
	if (getPopulation() < kCondition.iMinPopulation)
	{
		return false;
	}
	if (kCondition.iMaxPopulation > 0 && getPopulation() > kCondition.iMaxPopulation)
	{
		return false;
	}
	if (getReligionCount() < kCondition.iMinReligions)
	{
		return false;
	}
	if (kCondition.bStateReligion)
	{
		ReligionTypes eStateReligion = GET_PLAYER(getOwnerINLINE()).getStateReligion();

		if (eStateReligion == NO_RELIGION || !isHasReligion(eStateReligion))
		{
			return false;
		}
	}

	return isCityPlotConditionMet(kCondition, plot(), getOwnerINLINE());
}

// The same for a city ePlayer would found on pPlot (added by Trait Workshop; CvPlayerAI::AI_nearbyCityFoundValue): it is not the
// capital, comes from no other player and has no religion yet. iMinPopulation is left out, as the city grows, and so is
// iMaxPopulation, as it begins small
bool CvCity::isNewCityConditionMet(const CityCondition& kCondition, const CvPlot* pPlot, PlayerTypes ePlayer)
{
	if (kCondition.bCapital || kCondition.bFormerCapital || kCondition.bConquered || kCondition.bStateReligion || kCondition.iMinReligions > 0)
	{
		return false;
	}

	return isCityPlotConditionMet(kCondition, pPlot, ePlayer);
}

// CityEffects of the traits of the owner (added by Trait Workshop): counts the values the game keeps again (the flat yields and
// TerrainYieldPercents in the base yield rates, the commerce rates, the yield ranks, the trade routes); the rest is counted when
// used. Called where a CityCondition may change: the population, the religions, the state religion, the capital, the owner and
// the plot of the city, a river dug next to it. The start of the turn does the rest (e.g. an oasis that appears next to the
// city). bTradeRoutes: false when the caller updates the trade routes of all the cities
void CvCity::updateCityEffects(bool bTradeRoutes)
{
	updateFreshWaterEffect();	// first, as the other effects may need it (CityCondition/bFreshWater)
	updateCityEffectValues(bTradeRoutes);
}

// The part of updateCityEffects without the fresh water (added by Trait Workshop), for the cities whose fresh water has changed
void CvCity::updateCityEffectValues(bool bTradeRoutes)
{
	const CvPlayer& kOwner = GET_PLAYER(getOwnerINLINE());

	if (getPopulation() > 0 && (kOwner.hasTraitFlag(&CvTraitInfo::isAnyCityEffect) || kOwner.hasTraitFlag(&CvTraitInfo::isAnyYieldPercentPerReligion)))
	{
		updateDynamicBuildingYields();
		updateCommerce();

		if (bTradeRoutes && kOwner.hasTraitFlag(&CvTraitInfo::isAnyCityTradeRoutes))
		{
			updateTradeRoutes();
		}

		AI_setAssignWorkDirty(true);	// iHappiness, iHealth and iFreeSpecialist: how many citizens work

		setInfoDirty(true);
	}
}

// bFreshWater of the CityEffects of the traits of the owner (added by Trait Workshop): the city plot has fresh water. bAround:
// bAddsFreshWater, the plots around it as well. For CvPlot::isFreshWater
bool CvCity::isFreshWaterCity(bool bAround) const
{
	return (m_iFreshWaterEffect >= (bAround ? 2 : 1));
}

// Counts the fresh water of the CityEffects again (added by Trait Workshop). The city keeps what the plots count, so the
// irrigation, the yields and the health follow each change. An item whose condition needs fresh water gives none
// (CvTraitInfo::readCityEffects), so the fresh water of a city never depends on that of another. bRemove: the city leaves its plot
void CvCity::updateFreshWaterEffect(bool bRemove)
{
	const CvPlayer& kOwner = GET_PLAYER(getOwnerINLINE());
	int iOldEffect = m_iFreshWaterEffect;

	m_iFreshWaterEffect = 0;

	if (!bRemove && getPopulation() > 0)
	{
		if (kOwner.sumCityEffectValues(this, &CityEffect::getAddsFreshWater) > 0)
		{
			m_iFreshWaterEffect = 2;
		}
		else if (kOwner.sumCityEffectValues(this, &CityEffect::getFreshWater) > 0)
		{
			m_iFreshWaterEffect = 1;
		}
	}

	if (m_iFreshWaterEffect != iOldEffect)
	{
		plot()->updateFreshWater((std::max(iOldEffect, m_iFreshWaterEffect) > 1) ? 1 : 0);
	}
}

// iHappiness and iHealth of the specialists (added by Trait Workshop): for each specialist, assigned or free (settled great
// people and the free specialists of buildings). The good ones are positive, the bad ones negative, as the bonuses.
// Computed when asked, so nothing is saved
static int getSpecialistTotal(const CvCity* pCity, int (CvSpecialistInfo::*pfValue)() const, bool bGood)
{
	int iTotal = 0;
	int iValue;
	int iCount;
	int iI;

	for (iI = 0; iI < GC.getNumSpecialistInfos(); iI++)
	{
		iValue = (GC.getSpecialistInfo((SpecialistTypes)iI).*pfValue)();
		if ((bGood && iValue > 0) || (!bGood && iValue < 0))
		{
			iCount = pCity->getSpecialistCount((SpecialistTypes)iI) + pCity->getFreeSpecialistCount((SpecialistTypes)iI);
			iTotal += iValue * iCount;
		}
	}

	return iTotal;
}

// iHappinessPerReligion and CommercePerReligion of the traits of the owner (added by Trait Workshop): for each religion in the city
int CvCity::getTraitReligionHappiness() const
{
	int iPerReligion = GET_PLAYER(getOwnerINLINE()).getHappinessPerReligion();
	return ((iPerReligion != 0) ? (iPerReligion * getReligionCount()) : 0);
}

int CvCity::getTraitReligionCommerce(CommerceTypes eIndex) const
{
	int iPerReligion = GET_PLAYER(getOwnerINLINE()).getCommercePerReligion(eIndex);
	return ((iPerReligion != 0) ? (iPerReligion * getReligionCount()) : 0);
}

int CvCity::getSpecialistGoodHappiness() const
{
	return getSpecialistTotal(this, &CvSpecialistInfo::getHappiness, true);
}

int CvCity::getSpecialistBadHappiness() const
{
	return getSpecialistTotal(this, &CvSpecialistInfo::getHappiness, false);
}

int CvCity::getSpecialistGoodHealth() const
{
	return getSpecialistTotal(this, &CvSpecialistInfo::getHealth, true);
}

int CvCity::getSpecialistBadHealth() const
{
	return getSpecialistTotal(this, &CvSpecialistInfo::getHealth, false);
}

// iStateReligionHealth of the traits of the owner, when the city has the state religion (added by Trait Workshop)
int CvCity::getStateReligionTraitHealth() const
{
	ReligionTypes eStateReligion = GET_PLAYER(getOwnerINLINE()).getStateReligion();

	if (eStateReligion == NO_RELIGION || !isHasReligion(eStateReligion))
	{
		return 0;
	}

	return GET_PLAYER(getOwnerINLINE()).getTraitStateReligionHealth();
}

// CommerceHealths of the traits of the owner (added by Trait Workshop): health per 100% of each commerce rate, as
// CommerceHappinesses for the happiness
int CvCity::getTraitCommerceHealth() const
{
	const CvPlayer& kOwner = GET_PLAYER(getOwnerINLINE());
	int iHealth = 0;
	int iI;

	for (iI = 0; iI < NUM_COMMERCE_TYPES; iI++)
	{
		iHealth += (kOwner.getTraitCommerceHealth((CommerceTypes)iI) * kOwner.getCommercePercent((CommerceTypes)iI)) / 100;
	}

	return iHealth;
}

// iHealthPerReligion of the traits of the owner (added by Trait Workshop): for each religion in the city
int CvCity::getTraitReligionHealth() const
{
	int iPerReligion = GET_PLAYER(getOwnerINLINE()).getHealthPerReligion();
	return ((iPerReligion != 0) ? (iPerReligion * getReligionCount()) : 0);
}

// The sum of BonusHappinessChanges (BonusHealthChanges) of the traits of the owner over the bonuses the city has (added by
// Trait Workshop). bGood: the bonuses whose value is positive, else the negative ones, as the buildings in processBonus.
// With iBonusStackLimit of the traits, the copies after the first also count with their whole value (pfCityValue: the
// bonus, the buildings and the traits), up to the limit. Not the bonuses with bModifierPerBonus: processBonus already
// counts every copy of them
static int getTraitBonusTotal(const CvCity* pCity, int (CvPlayer::*pfValue)(BonusTypes) const, int (CvCity::*pfCityValue)(BonusTypes) const, bool bGood)
{
	const CvPlayer& kOwner = GET_PLAYER(pCity->getOwnerINLINE());
	bool bAnyTraitValue = kOwner.isAnyTraitBonusHappinessOrHealth();
	int iStackLimit = kOwner.getBonusStackLimit();
	int iTotal = 0;
	int iValue;
	int iCopies;
	int iI;

	if (!bAnyTraitValue && iStackLimit == 0)
	{
		return 0;
	}

	for (iI = 0; iI < GC.getNumBonusInfos(); iI++)
	{
		if (pCity->hasBonus((BonusTypes)iI))
		{
			iValue = (bAnyTraitValue ? (kOwner.*pfValue)((BonusTypes)iI) : 0);

			if (iStackLimit != 0 && !GC.getBonusInfo((BonusTypes)iI).isModifierPerBonus())
			{
				iCopies = pCity->getNumBonuses((BonusTypes)iI);
				if (iStackLimit > 0)
				{
					iCopies = std::min(iCopies, iStackLimit);
				}

				if (iCopies > 1)
				{
					iValue += (iCopies - 1) * (pCity->*pfCityValue)((BonusTypes)iI);
				}
			}

			if ((bGood && iValue > 0) || (!bGood && iValue < 0))
			{
				iTotal += iValue;
			}
		}
	}

	return iTotal;
}

int CvCity::getTraitBonusHappiness(bool bGood) const
{
	return getTraitBonusTotal(this, &CvPlayer::getTraitBonusHappiness, &CvCity::getBonusHappiness, bGood);
}

int CvCity::getTraitBonusHealth(bool bGood) const
{
	return getTraitBonusTotal(this, &CvPlayer::getTraitBonusHealth, &CvCity::getBonusHealth, bGood);
}

// YieldChanges, YieldPerReligion, WorldWonderYieldChanges and GlobalWorldWonderYieldChanges of the traits of the owner, and
// TerrainYieldPercents, YieldChanges and PopulationYieldPercents of their CityEffects (added by Trait Workshop). A part of
// calculateDynamicBuildingYield, so updateDynamicBuildingYields adds it to the base yield rate
int CvCity::getTraitYield(YieldTypes eIndex) const
{
	const CvPlayer& kOwner = GET_PLAYER(getOwnerINLINE());
	int iYield;

	iYield = kOwner.getTraitYieldChange(eIndex);
	iYield += kOwner.getYieldPerReligion(eIndex) * getReligionCount();
	iYield += kOwner.getTraitWorldWonderYield(eIndex) * getNumWorldWonders();
	iYield += kOwner.getTraitGlobalWorldWonderYield(eIndex) * kOwner.getNumWorldWonders();
	iYield += getTraitCityTerrainYield(eIndex);
	iYield += getCityEffectYield(eIndex);
	iYield += getPopulationYield(eIndex);
	iYield += getMasterTradeYield(eIndex);	// MultipleMasters of the traits
	iYield += getCapitalBuildingYield(eIndex);	// CapitalBuildingEffects of the traits

	return iYield;
}

// TerrainYieldPercents of the CityEffects of the traits of the owner (added by Trait Workshop): in a city that meets the
// CityCondition of the item, the sum of the values (1/100) of the terrains of the plots of its city radius the owner owns,
// rounded down. The city plot counts too. A part of the dynamic yield: updated at the start of the turn, when the traits
// change and when the capital moves (CvPlayer::setCapitalCity)
int CvCity::getTraitCityTerrainYield(YieldTypes eIndex) const
{
	const CvPlayer& kOwner = GET_PLAYER(getOwnerINLINE());
	CvPlot* pLoopPlot;
	int iTimes100 = 0;
	int iI;

	if (!kOwner.hasTraitFlag(&CvTraitInfo::isAnyCityTerrainYieldPercent))
	{
		return 0;
	}

	for (iI = 0; iI < getNumCityPlots(); iI++)
	{
		pLoopPlot = getCityIndexPlot(iI);
		if (pLoopPlot != NULL && pLoopPlot->getOwnerINLINE() == getOwnerINLINE() && pLoopPlot->getTerrainType() != NO_TERRAIN)
		{
			iTimes100 += kOwner.sumCityEffectValues(this, &CityEffect::getTerrainYieldPercent, pLoopPlot->getTerrainType(), eIndex);
		}
	}

	return iTimes100 / 100;
}

// iHappiness, iHealth, iFreeSpecialist and iTradeRoutes of the CityEffects of the traits of the owner (added by Trait Workshop): the
// sum over the items whose CityCondition the city meets. Counted when used
int CvCity::getCityEffectHappiness() const
{
	return GET_PLAYER(getOwnerINLINE()).sumCityEffectValues(this, &CityEffect::getHappiness);
}

int CvCity::getCityEffectHealth() const
{
	return GET_PLAYER(getOwnerINLINE()).sumCityEffectValues(this, &CityEffect::getHealth);
}

int CvCity::getCityEffectFreeSpecialist() const
{
	return GET_PLAYER(getOwnerINLINE()).sumCityEffectValues(this, &CityEffect::getFreeSpecialist);
}

int CvCity::getCityEffectTradeRoutes() const
{
	return GET_PLAYER(getOwnerINLINE()).sumCityEffectValues(this, &CityEffect::getTradeRoutes);
}

// iFreeCitizen of the CityEffects of the traits of the owner (added by Trait Workshop): citizens beyond the population, who work the
// plots of FreeCitizenPlots. As they are no population, they eat no food and cause no anger or unhealthiness. The city does not keep
// who works where: of the worked plots that the free citizens can work, as many as there are free citizens are theirs
// (getWorkingFreeCitizens), and visiblePopulation does not count those against the population. So nothing is saved, and the numbers
// follow the improvements, the traits and the conditions at once. The population can work these plots, too, beyond that number
int CvCity::getFreeCitizens() const
{
	return ((getPopulation() > 0) ? std::max(0, GET_PLAYER(getOwnerINLINE()).sumCityEffectValues(this, &CityEffect::getFreeCitizen)) : 0);
}

// The free citizens can work the plot (added by Trait Workshop): it is one of FreeCitizenPlots of an item that gives the city free
// citizens; without FreeCitizenPlots, any plot. An improvement that replaces one of the list (ReplacedImprovement) counts as that one
bool CvCity::isFreeCitizenPlot(const CvPlot* pPlot) const
{
	const std::vector<TraitTypes>& aeTraits = GET_PLAYER(getOwnerINLINE()).getHeldTraits();
	bool bValid;
	int iI, iJ, iK;

	for (iI = 0; iI < (int)aeTraits.size(); iI++)
	{
		const CvTraitInfo& kTrait = GC.getTraitInfo(aeTraits[iI]);

		for (iJ = 0; iJ < kTrait.getNumCityEffects(); iJ++)
		{
			const CityEffect& kEffect = kTrait.getCityEffect(iJ);

			if (kEffect.iFreeCitizen > 0)
			{
				bValid = (!kEffect.bFreeCitizenUnimproved && kEffect.aiFreeCitizenImprovements.empty());

				if (kEffect.bFreeCitizenUnimproved && pPlot->getImprovementType() == NO_IMPROVEMENT)
				{
					bValid = true;
				}

				for (iK = 0; iK < (int)kEffect.aiFreeCitizenImprovements.size() && !bValid; iK++)
				{
					bValid = pPlot->isImprovementOrReplacing((ImprovementTypes)kEffect.aiFreeCitizenImprovements[iK]);
				}

				if (bValid && isCityConditionMet(kEffect.kCondition))
				{
					return true;
				}
			}
		}
	}

	return false;
}

// The plots the city works that the free citizens can work, without the city plot (added by Trait Workshop)
int CvCity::countWorkedFreeCitizenPlots() const
{
	CvPlot* pLoopPlot;
	int iCount = 0;
	int iI;

	for (iI = 0; iI < getNumCityPlots(); iI++)
	{
		if (iI != CITY_HOME_PLOT && isWorkingPlot(iI))
		{
			pLoopPlot = getCityIndexPlot(iI);

			if (pLoopPlot != NULL && isFreeCitizenPlot(pLoopPlot))
			{
				iCount++;
			}
		}
	}

	return iCount;
}

// The free citizens at work (added by Trait Workshop)
int CvCity::getWorkingFreeCitizens() const
{
	int iFreeCitizens = getFreeCitizens();

	return ((iFreeCitizens > 0) ? std::min(iFreeCitizens, countWorkedFreeCitizenPlots()) : 0);
}

// The free citizens without a plot (added by Trait Workshop)
int CvCity::extraFreeCitizens() const
{
	return (getFreeCitizens() - getWorkingFreeCitizens());
}

// A free citizen without a plot can go to pPlot (added by Trait Workshop)
bool CvCity::isFreeCitizenAvailable(const CvPlot* pPlot) const
{
	return (extraFreeCitizens() > 0 && isFreeCitizenPlot(pPlot));
}

// pPlot, which the city works, is the plot of a free citizen (added by Trait Workshop): when the city stops working it, nobody of the
// population has a hand free. Not while the population works such plots, too
bool CvCity::isFreeCitizenWorking(const CvPlot* pPlot) const
{
	int iFreeCitizens = getFreeCitizens();

	return (iFreeCitizens > 0 && isFreeCitizenPlot(pPlot) && countWorkedFreeCitizenPlots() <= iFreeCitizens);
}

// Everybody of the population has a place, only free citizens have none (added by Trait Workshop; CvCityAI::AI_addBestCitizen)
bool CvCity::isOnlyFreeCitizenLeft() const
{
	return (extraFreeCitizens() > 0 && extraPopulation() <= 0);
}

// The player clicks on pNewPlot, and nobody of the population can go there (added by Trait Workshop; alterWorkingPlot): takes the free
// citizen with the lowest yields off the plot. False if the free citizens cannot work pNewPlot
bool CvCity::removeFreeCitizen(const CvPlot* pNewPlot)
{
	CvPlot* pLoopPlot;
	int iValue;
	int iBestValue = MAX_INT;
	int iBestPlot = -1;
	int iI, iJ;

	if (getFreeCitizens() == 0 || !isFreeCitizenPlot(pNewPlot))
	{
		return false;
	}

	for (iI = 0; iI < getNumCityPlots(); iI++)
	{
		if (iI != CITY_HOME_PLOT && isWorkingPlot(iI))
		{
			pLoopPlot = getCityIndexPlot(iI);

			if (pLoopPlot != NULL && isFreeCitizenPlot(pLoopPlot))
			{
				iValue = 0;
				for (iJ = 0; iJ < NUM_YIELD_TYPES; iJ++)
				{
					iValue += pLoopPlot->getYield((YieldTypes)iJ);
				}

				if (iValue < iBestValue)
				{
					iBestValue = iValue;
					iBestPlot = iI;
				}
			}
		}
	}

	if (iBestPlot == -1)
	{
		return false;
	}

	setWorkingPlot(iBestPlot, false);

	return true;
}

// YieldChanges / CommerceChanges of the CityEffects (added by Trait Workshop): flat yield and commerce of the city. The yield is a
// part of getTraitYield, the commerce of getBaseCommerceRateTimes100
int CvCity::getCityEffectYield(YieldTypes eIndex) const
{
	return GET_PLAYER(getOwnerINLINE()).sumCityEffectValues(this, &CityEffect::getYieldChange, eIndex);
}

int CvCity::getCityEffectCommerce(CommerceTypes eIndex) const
{
	return GET_PLAYER(getOwnerINLINE()).sumCityEffectValues(this, &CityEffect::getCommerceChange, eIndex);
}

// PopulationYieldPercents / PopulationCommercePercents of the CityEffects (added by Trait Workshop): the values (1/100) for each
// population of the city, angry citizens too. The yield is added up and rounded down; the commerce keeps its fraction, as the
// game counts it in 1/100
int CvCity::getPopulationYield(YieldTypes eIndex) const
{
	return (GET_PLAYER(getOwnerINLINE()).sumCityEffectValues(this, &CityEffect::getPopulationYieldPercent, eIndex) * getPopulation()) / 100;
}

int CvCity::getPopulationCommerceTimes100(CommerceTypes eIndex) const
{
	return GET_PLAYER(getOwnerINLINE()).sumCityEffectValues(this, &CityEffect::getPopulationCommercePercent, eIndex) * getPopulation();
}

// YieldModifiers / CommerceModifiers of the CityEffects of the traits of the owner (added by Trait Workshop): % in a city that
// meets the CityCondition of the item (only eTrait unless NO_TRAIT). Counted when used: the yield ranks cache the yield
// (CvPlayer::setCapitalCity and updateTraitDependents invalidate them), and updateCommerce stores the commerce.
// With the YieldModifiers and CommerceModifiers of TimeZones in the capital (CvTimeZones.cpp), and for the yields with
// Religion/YieldPercents (updateCityEffectValues follows the religions)
int CvCity::getCityEffectYieldModifier(YieldTypes eIndex) const
{
	const CvPlayer& kOwner = GET_PLAYER(getOwnerINLINE());

	return kOwner.sumCityEffectValues(this, &CityEffect::getYieldModifier, eIndex) + (isCapital() ? kOwner.getTimeZoneYieldModifier(eIndex) : 0)
		+ kOwner.getYieldPercentPerReligion(eIndex) * getReligionCount();
}

int CvCity::getCityEffectCommerceModifier(CommerceTypes eIndex, TraitTypes eTrait) const
{
	const CvPlayer& kOwner = GET_PLAYER(getOwnerINLINE());

	return kOwner.sumCityEffectValues(this, &CityEffect::getCommerceModifier, eIndex, eTrait) + (isCapital() ? kOwner.getTimeZoneCommerceModifier(eIndex, eTrait) : 0);
}

// The commerce of the city from the tags of the mod, for getBaseCommerceRateTimes100 (added by Trait Workshop): SpecialistCommerceChanges,
// the angry and the unhealthy, the world wonders, NearbyCityCommerce, the CityEffects and CapitalBuildingEffects
int CvCity::getTraitCommerceTimes100(CommerceTypes eIndex) const
{
	return 100 * (getSpecialistTypeExtraCommerce(eIndex) + getAngryCommerce(eIndex) + getUnhealthyCommerce(eIndex) + getTraitWorldWonderCommerce(eIndex)
		+ getNearbyCityCommerce(eIndex) + getCityEffectCommerce(eIndex) + getCapitalBuildingCommerce(eIndex)) + getPopulationCommerceTimes100(eIndex);
}

// The % of the traits, for getTotalCommerceRateModifier (added by Trait Workshop): Religion/CommercePercents for each religion in the city,
// and the CityEffects with TimeZones
int CvCity::getTraitCommerceRateModifier(CommerceTypes eIndex) const
{
	return GET_PLAYER(getOwnerINLINE()).getCommercePercentPerReligion(eIndex) * getReligionCount() + getCityEffectCommerceModifier(eIndex);
}

// SpecialistGreatPeoplePoints of the traits of the owner (added by Trait Workshop): iChange specialists (settled great people too)
// joined or left the city. The points are stored with those of BtS, so everything about the great people counts them
void CvCity::processTraitGreatPeoplePoints(SpecialistTypes eSpecialist, int iChange)
{
	const std::vector<TraitTypes>& aeTraits = GET_PLAYER(getOwnerINLINE()).getHeldTraits();
	int iI, iJ;

	for (iI = 0; iI < (int)aeTraits.size(); iI++)
	{
		const CvTraitInfo& kTrait = GC.getTraitInfo(aeTraits[iI]);
		for (iJ = 0; iJ < kTrait.getNumSpecialistGreatPeoplePoints(); iJ++)
		{
			if (kTrait.getSpecialistGreatPeoplePoint(iJ).iSpecialist == eSpecialist)
			{
				changeTraitGreatPeoplePoints(kTrait.getSpecialistGreatPeoplePoint(iJ), iChange);
			}
		}
	}
}

// The points of iChange specialists for one item, as processSpecialist does for the points of the specialist itself
void CvCity::changeTraitGreatPeoplePoints(const SpecialistGreatPeoplePoint& kPoint, int iChange)
{
	UnitTypes eGreatPeopleUnit = (UnitTypes)GET_PLAYER(getOwnerINLINE()).getCivilizationUnit(kPoint.iUnitClass);

	if (iChange != 0 && eGreatPeopleUnit != NO_UNIT)
	{
		changeGreatPeopleUnitRate(eGreatPeopleUnit, kPoint.iPoints * iChange);
		changeBaseGreatPeopleRate(kPoint.iPoints * iChange);
	}
}

// The plots of the city with the improvement, or with one that replaces it (ReplacedImprovement) (added by Trait Workshop)
int CvCity::countImprovementPlots(ImprovementTypes eImprovement) const
{
	CvPlot* pLoopPlot;
	int iCount = 0;
	int iI;

	for (iI = 0; iI < getNumCityPlots(); iI++)
	{
		pLoopPlot = getCityIndexPlot(iI);
		if (pLoopPlot != NULL && pLoopPlot->getWorkingCity() == this && pLoopPlot->isImprovementOrReplacing(eImprovement))
		{
			iCount++;
		}
	}

	return iCount;
}

// ImprovementSpecialistThresholds of the traits of the owner (added by Trait Workshop): a free specialist for every so many plots of
// the city with the improvement, worked or not. Every item of every trait counts by itself. A part of totalFreeSpecialists
int CvCity::getTraitImprovementSpecialists() const
{
	const std::vector<TraitTypes>& aeTraits = GET_PLAYER(getOwnerINLINE()).getHeldTraits();
	int iCount = 0;
	int iThreshold;
	int iI, iJ;

	for (iI = 0; iI < (int)aeTraits.size(); iI++)
	{
		const CvTraitInfo& kTrait = GC.getTraitInfo(aeTraits[iI]);
		if (kTrait.isAnyImprovementSpecialistThreshold())
		{
			for (iJ = 0; iJ < GC.getNumImprovementInfos(); iJ++)
			{
				iThreshold = kTrait.getImprovementSpecialistThreshold(iJ);
				if (iThreshold > 0)
				{
					iCount += countImprovementPlots((ImprovementTypes)iJ) / iThreshold;
				}
			}
		}
	}

	return iCount;
}

// GreatPeopleClassRateModifiers of the traits of the owner (added by Trait Workshop): the points of a great person unit with the %
// of its unit class. They are added to the progress of the unit (the chance of that great person) and to the total rate
int CvCity::getGreatPeopleUnitRateWithTraits(UnitTypes eIndex) const
{
	int iRate = getGreatPeopleUnitRate(eIndex);

	if (iRate != 0 && GET_PLAYER(getOwnerINLINE()).isAnyGreatPeopleClassRateModifier())
	{
		int iModifier = GET_PLAYER(getOwnerINLINE()).getGreatPeopleClassRateModifier((UnitClassTypes)GC.getUnitInfo(eIndex).getUnitClassType());
		iRate = std::max(0, (iRate * (100 + iModifier)) / 100);
	}

	return iRate;
}

// The points GreatPeopleClassRateModifiers add to the base great people rate (added by Trait Workshop)
int CvCity::getTraitGreatPeopleRateExtra() const
{
	int iExtra = 0;
	int iI;

	if (!GET_PLAYER(getOwnerINLINE()).isAnyGreatPeopleClassRateModifier())
	{
		return 0;
	}

	for (iI = 0; iI < GC.getNumUnitInfos(); iI++)
	{
		if (getGreatPeopleUnitRate((UnitTypes)iI) != 0)
		{
			iExtra += getGreatPeopleUnitRateWithTraits((UnitTypes)iI) - getGreatPeopleUnitRate((UnitTypes)iI);
		}
	}

	return iExtra;
}

// Yields from the world wonder changes of the buildings (WorldWonderYieldChanges: per world wonder in this city,
// GlobalWorldWonderYieldChanges: per world wonder of the owner; added by Trait Workshop). All the world wonders count (also
// obsolete ones); the buildings with the changes count while they are not obsolete.
int CvCity::calculateDynamicBuildingYield(YieldTypes eIndex) const
{
	int iYield = 0;
	int iI;

	for (iI = 0; iI < GC.getNumBuildingInfos(); iI++)
	{
		iYield += getDynamicBuildingYieldByBuilding(eIndex, (BuildingTypes)iI);
	}

	// The flat yields of the traits (added by Trait Workshop): they change with the religions and the world wonders as well
	iYield += getTraitYield(eIndex);

	return iYield;
}

// The part of calculateDynamicBuildingYield from one type of building (added by Trait Workshop)
int CvCity::getDynamicBuildingYieldByBuilding(YieldTypes eIndex, BuildingTypes eBuilding) const
{
	CvBuildingInfo& kBuilding = GC.getBuildingInfo(eBuilding);
	int iYield = 0;

	if (getNumActiveBuilding(eBuilding) > 0)
	{
		if (kBuilding.getWorldWonderYieldChange(eIndex) != 0 || kBuilding.getGlobalWorldWonderYieldChange(eIndex) != 0)
		{
			iYield += (kBuilding.getWorldWonderYieldChange(eIndex) * getNumWorldWonders() + kBuilding.getGlobalWorldWonderYieldChange(eIndex) * GET_PLAYER(getOwnerINLINE()).getNumWorldWonders()) * getNumActiveBuilding(eBuilding);
		}

		if (kBuilding.getNumBuildingChanges() > 0)
		{
			iYield += getBuildingChangeTotal(eBuilding, BUILDINGCHANGE_EFFECT_YIELD, eIndex) * getNumActiveBuilding(eBuilding);
		}

		iYield += getBuildingEraYield(eBuilding, eIndex) * getNumActiveBuilding(eBuilding);	// BuildingEraChanges of the traits
	}

	return iYield;
}

// The part of the base yield rate from the world wonder and tech changes of buildings (added by Trait Workshop)
int CvCity::getDynamicBuildingYield(YieldTypes eIndex) const
{
	return m_aiDynamicBuildingYield[eIndex];
}

int CvCity::getAngryYield(YieldTypes eIndex) const
{
	return m_aiAngryYield[eIndex];
}

int CvCity::getUnhealthyYield(YieldTypes eIndex) const
{
	return m_aiUnhealthyYield[eIndex];
}

int CvCity::getAngryCommerce(CommerceTypes eIndex) const
{
	return m_aiAngryCommerce[eIndex];
}

int CvCity::getUnhealthyCommerce(CommerceTypes eIndex) const
{
	return m_aiUnhealthyCommerce[eIndex];
}

// The part of the anger and unhealthiness changes from one type of building (added by Trait Workshop)
int CvCity::getMiseryYieldByBuilding(YieldTypes eIndex, BuildingTypes eBuilding) const
{
	const CvBuildingInfo& kBuilding = GC.getBuildingInfo(eBuilding);

	return getNumActiveBuilding(eBuilding) * ((angryPopulation() * kBuilding.getAngryYieldChange(eIndex)) + (std::max(0, -healthRate()) * kBuilding.getUnhealthyYieldChange(eIndex)));
}

int CvCity::getMiseryCommerceByBuilding(CommerceTypes eIndex, BuildingTypes eBuilding) const
{
	const CvBuildingInfo& kBuilding = GC.getBuildingInfo(eBuilding);

	return getNumActiveBuilding(eBuilding) * ((angryPopulation() * kBuilding.getAngryCommerceChange(eIndex)) + (std::max(0, -healthRate()) * kBuilding.getUnhealthyCommerceChange(eIndex)));
}

// Adds one set of the changes per angry citizen or per unhealthiness (added by Trait Workshop)
static void addMiseryChanges(int* aiYield, int* aiCommerce, int iCount, const int* piYield, const int* piCommerce)
{
	int iI;

	for (iI = 0; iI < NUM_YIELD_TYPES; iI++)
	{
		aiYield[iI] += iCount * piYield[iI];
	}

	for (iI = 0; iI < NUM_COMMERCE_TYPES; iI++)
	{
		aiCommerce[iI] += iCount * piCommerce[iI];
	}
}

// AngryYieldChanges, AngryCommerceChanges, UnhealthyYieldChanges and UnhealthyCommerceChanges of the buildings of this city
// and of the traits and civics of the owner (added by Trait Workshop). At the start of each turn of the city and, for human players,
// in AI_updateAssignWork(): anger and unhealthiness change in too many places to follow them one by one, but nearly all of
// those places make the work of the city dirty
void CvCity::updateMiseryChanges()
{
	const CvPlayer& kOwner = GET_PLAYER(getOwnerINLINE());
	int aiAngryYield[NUM_YIELD_TYPES];
	int aiUnhealthyYield[NUM_YIELD_TYPES];
	int aiAngryCommerce[NUM_COMMERCE_TYPES];
	int aiUnhealthyCommerce[NUM_COMMERCE_TYPES];
	int iAngry = angryPopulation();
	int iUnhealthy = std::max(0, -healthRate());
	// HappyYieldPercents and the like of the traits (added by Trait Workshop): per extra happiness and health, in 1/100. A city has
	// either angry citizens or extra happiness (either unhealthiness or extra health), so the same members keep both parts
	int iHappy = std::max(0, happyLevel() - unhappyLevel());
	int iHealthy = std::max(0, goodHealth() - badHealth());
	int iNum;
	int iI;

	for (iI = 0; iI < NUM_YIELD_TYPES; iI++)
	{
		aiAngryYield[iI] = 0;
		aiUnhealthyYield[iI] = 0;
	}

	for (iI = 0; iI < NUM_COMMERCE_TYPES; iI++)
	{
		aiAngryCommerce[iI] = 0;
		aiUnhealthyCommerce[iI] = 0;
	}

	if (iHappy > 0 || iHealthy > 0)
	{
		int aiHappyYieldPercent[NUM_YIELD_TYPES];
		int aiHealthyYieldPercent[NUM_YIELD_TYPES];
		int aiHappyCommercePercent[NUM_COMMERCE_TYPES];
		int aiHealthyCommercePercent[NUM_COMMERCE_TYPES];

		for (iI = 0; iI < NUM_YIELD_TYPES; iI++)
		{
			aiHappyYieldPercent[iI] = 0;
			aiHealthyYieldPercent[iI] = 0;
		}

		for (iI = 0; iI < NUM_COMMERCE_TYPES; iI++)
		{
			aiHappyCommercePercent[iI] = 0;
			aiHealthyCommercePercent[iI] = 0;
		}

		const std::vector<TraitTypes>& aeTraits = kOwner.getHeldTraits();
		for (iI = 0; iI < (int)aeTraits.size(); iI++)
		{
			const CvTraitInfo& kTrait = GC.getTraitInfo(aeTraits[iI]);
			addMiseryChanges(aiHappyYieldPercent, aiHappyCommercePercent, 1, kTrait.getHappyYieldPercentArray(), kTrait.getHappyCommercePercentArray());
			addMiseryChanges(aiHealthyYieldPercent, aiHealthyCommercePercent, 1, kTrait.getHealthyYieldPercentArray(), kTrait.getHealthyCommercePercentArray());
		}

		// The percents are added up first, then rounded down
		for (iI = 0; iI < NUM_YIELD_TYPES; iI++)
		{
			aiAngryYield[iI] += (iHappy * aiHappyYieldPercent[iI]) / 100;
			aiUnhealthyYield[iI] += (iHealthy * aiHealthyYieldPercent[iI]) / 100;
		}

		for (iI = 0; iI < NUM_COMMERCE_TYPES; iI++)
		{
			aiAngryCommerce[iI] += (iHappy * aiHappyCommercePercent[iI]) / 100;
			aiUnhealthyCommerce[iI] += (iHealthy * aiHealthyCommercePercent[iI]) / 100;
		}
	}

	if (iAngry > 0 || iUnhealthy > 0)
	{
		for (iI = 0; iI < GC.getNumBuildingInfos(); iI++)
		{
			iNum = getNumActiveBuilding((BuildingTypes)iI);
			if (iNum > 0)
			{
				const CvBuildingInfo& kBuilding = GC.getBuildingInfo((BuildingTypes)iI);
				addMiseryChanges(aiAngryYield, aiAngryCommerce, iAngry * iNum, kBuilding.getAngryYieldChangeArray(), kBuilding.getAngryCommerceChangeArray());
				addMiseryChanges(aiUnhealthyYield, aiUnhealthyCommerce, iUnhealthy * iNum, kBuilding.getUnhealthyYieldChangeArray(), kBuilding.getUnhealthyCommerceChangeArray());
			}
		}

		const std::vector<TraitTypes>& aeTraits = kOwner.getHeldTraits();
		for (iI = 0; iI < (int)aeTraits.size(); iI++)
		{
			const CvTraitInfo& kTrait = GC.getTraitInfo(aeTraits[iI]);
			addMiseryChanges(aiAngryYield, aiAngryCommerce, iAngry, kTrait.getAngryYieldChangeArray(), kTrait.getAngryCommerceChangeArray());
			addMiseryChanges(aiUnhealthyYield, aiUnhealthyCommerce, iUnhealthy, kTrait.getUnhealthyYieldChangeArray(), kTrait.getUnhealthyCommerceChangeArray());
		}

		for (iI = 0; iI < GC.getNumCivicInfos(); iI++)
		{
			if (kOwner.isCivic((CivicTypes)iI))
			{
				const CvCivicInfo& kCivic = GC.getCivicInfo((CivicTypes)iI);
				addMiseryChanges(aiAngryYield, aiAngryCommerce, iAngry, kCivic.getAngryYieldChangeArray(), kCivic.getAngryCommerceChangeArray());
				addMiseryChanges(aiUnhealthyYield, aiUnhealthyCommerce, iUnhealthy, kCivic.getUnhealthyYieldChangeArray(), kCivic.getUnhealthyCommerceChangeArray());
			}
		}
	}

	for (iI = 0; iI < NUM_YIELD_TYPES; iI++)
	{
		if (aiAngryYield[iI] != m_aiAngryYield[iI] || aiUnhealthyYield[iI] != m_aiUnhealthyYield[iI])
		{
			changeBaseYieldRate((YieldTypes)iI, aiAngryYield[iI] + aiUnhealthyYield[iI] - m_aiAngryYield[iI] - m_aiUnhealthyYield[iI]);
			m_aiAngryYield[iI] = aiAngryYield[iI];
			m_aiUnhealthyYield[iI] = aiUnhealthyYield[iI];
		}
	}

	for (iI = 0; iI < NUM_COMMERCE_TYPES; iI++)
	{
		if (aiAngryCommerce[iI] != m_aiAngryCommerce[iI] || aiUnhealthyCommerce[iI] != m_aiUnhealthyCommerce[iI])
		{
			m_aiAngryCommerce[iI] = aiAngryCommerce[iI];
			m_aiUnhealthyCommerce[iI] = aiUnhealthyCommerce[iI];
			updateCommerce((CommerceTypes)iI);
		}
	}
}

// Changes the base yield rate by the difference of calculateDynamicBuildingYield (added by Trait Workshop)
void CvCity::updateDynamicBuildingYields()
{
	int iNewYield;
	int iI;

	for (iI = 0; iI < NUM_YIELD_TYPES; iI++)
	{
		iNewYield = calculateDynamicBuildingYield((YieldTypes)iI);
		if (iNewYield != m_aiDynamicBuildingYield[iI])
		{
			changeBaseYieldRate((YieldTypes)iI, iNewYield - m_aiDynamicBuildingYield[iI]);
			m_aiDynamicBuildingYield[iI] = iNewYield;
		}
	}
}

// Whether the owner has what a building change depends on (added by Trait Workshop)
bool CvCity::isBuildingChangeActive(int iSourceType, int iSource) const
{
	switch (iSourceType)
	{
	case BUILDINGCHANGE_SOURCE_TECH:
		return GET_TEAM(getTeam()).isHasTech((TechTypes)iSource);
	case BUILDINGCHANGE_SOURCE_BONUS:
		return hasBonus((BonusTypes)iSource);
	case BUILDINGCHANGE_SOURCE_VICINITY_BONUS:
		return hasVicinityBonus((BonusTypes)iSource);
	}

	return false;
}

// The sum of the changes of one eBuilding that apply now (added by Trait Workshop). iIndex: the commerce, yield or specialist.
int CvCity::getBuildingChangeTotal(BuildingTypes eBuilding, int iEffect, int iIndex) const
{
	CvBuildingInfo& kBuilding = GC.getBuildingInfo(eBuilding);
	int iTotal = 0;
	int iI;

	for (iI = 0; iI < kBuilding.getNumBuildingChanges(); iI++)
	{
		const BuildingChange& kChange = kBuilding.getBuildingChange(iI);

		if (kChange.iEffect == iEffect && kChange.iIndex == iIndex)
		{
			if (isBuildingChangeActive(kChange.iSourceType, kChange.iSource))
			{
				iTotal += kChange.iChange;
			}
		}
	}

	return iTotal;
}

// Recalculates after the city gained or lost eBonus, if one of its buildings depends on it (added by Trait Workshop). Not part of
// processBonus: changeNoBonusCount calls that before the resource is really lost. VicinityBonusYieldChanges do not depend on
// the access to the resource, they are updated at the start of the turn.
void CvCity::updateBuildingChangesForBonus(BonusTypes eBonus)
{
	int iI, iJ;

	for (iI = 0; iI < GC.getNumBuildingInfos(); iI++)
	{
		CvBuildingInfo& kBuilding = GC.getBuildingInfo((BuildingTypes)iI);

		if (kBuilding.getNumBuildingChanges() > 0 && getNumBuilding((BuildingTypes)iI) > 0)
		{
			for (iJ = 0; iJ < kBuilding.getNumBuildingChanges(); iJ++)
			{
				const BuildingChange& kChange = kBuilding.getBuildingChange(iJ);

				if (kChange.iSourceType == BUILDINGCHANGE_SOURCE_BONUS && kChange.iSource == eBonus)
				{
					updateBuildingCommerce();
					updateDynamicBuildingYields();
					return;
				}
			}
		}
	}
}

// iHappinessPercentPerPopulation / iHealthPercentPerPopulation of one building (added by Trait Workshop)
int CvCity::getBuildingPopulationHappiness(BuildingTypes eBuilding) const
{
	return GC.getBuildingInfo(eBuilding).getHappinessPercentPerPopulation() * getPopulation() / 100;
}

int CvCity::getBuildingPopulationHealth(BuildingTypes eBuilding) const
{
	return GC.getBuildingInfo(eBuilding).getHealthPercentPerPopulation() * getPopulation() / 100;
}

// Changes the specialist slots by the difference of the building changes (added by Trait Workshop)
void CvCity::updateBuildingChangeSpecialists()
{
	int iNewCount;
	int iI, iJ;

	for (iI = 0; iI < GC.getNumSpecialistInfos(); iI++)
	{
		iNewCount = 0;

		for (iJ = 0; iJ < GC.getNumBuildingInfos(); iJ++)
		{
			if (GC.getBuildingInfo((BuildingTypes)iJ).getNumBuildingChanges() > 0 && getNumActiveBuilding((BuildingTypes)iJ) > 0)
			{
				iNewCount += getBuildingChangeTotal((BuildingTypes)iJ, BUILDINGCHANGE_EFFECT_SPECIALIST, iI) * getNumActiveBuilding((BuildingTypes)iJ);
			}
		}

		if (iNewCount != m_paiBuildingChangeSpecialist[iI])
		{
			changeMaxSpecialistCount((SpecialistTypes)iI, iNewCount - m_paiBuildingChangeSpecialist[iI]);
			m_paiBuildingChangeSpecialist[iI] = iNewCount;
		}
	}
}

// FeatureHappinessChanges of the specialists of the city, assigned or free (added by Trait Workshop)
int CvCity::getSpecialistFeatureHappiness(FeatureTypes eFeature) const
{
	int iHappy = 0;
	int iCount;
	int iI;

	for (iI = 0; iI < GC.getNumSpecialistInfos(); iI++)
	{
		if (GC.getSpecialistInfo((SpecialistTypes)iI).isAnyFeatureHappiness())
		{
			iCount = getSpecialistCount((SpecialistTypes)iI) + getFreeSpecialistCount((SpecialistTypes)iI);
			iHappy += iCount * GC.getSpecialistInfo((SpecialistTypes)iI).getFeatureHappinessChange(eFeature);
		}
	}

	return iHappy;
}

// Production from replacing improvements (added by Trait Workshop; CvHookUtils.py gainImprovementProduction, e.g. a farm
// replaced by a workshop): like the production from chopping, added to the next production with the production
// modifiers (getProductionDifference), kept while the city runs a process, and shown in its own line of the production
// help (CvGameTextMgr::setProductionHelp)
int CvCity::getImprovementProduction() const
{
	return m_iImprovementProduction;
}

void CvCity::changeImprovementProduction(int iChange)
{
	m_iImprovementProduction = std::max(0, m_iImprovementProduction + iChange);
}

// iWeLoveTheKingChance of the traits of the owner (added by Trait Workshop): the roll of a city able to celebrate (doTurn), before
// the roll of BtS (population / WE_LOVE_THE_KING_RAND). 100 always celebrates and uses no random number
bool CvCity::isTraitWeLoveTheKing() const
{
	int iChance = GET_PLAYER(getOwnerINLINE()).getWeLoveTheKingChance();

	if (iChance >= 100)
	{
		return true;
	}

	return (iChance > 0 && GC.getGameINLINE().getSorenRandNum(100, "Trait We Love The King") < iChance);
}

// The last player whose capital this city was (added by Trait Workshop): set by CvPlayer::setCapitalCity and carried over by
// CvPlayer::acquireCity. Saves made before it existed know only the capitals moved after loading
PlayerTypes CvCity::getFormerCapitalOwner() const
{
	return m_eFormerCapitalOwner;
}

void CvCity::setFormerCapitalOwner(PlayerTypes eNewValue)
{
	m_eFormerCapitalOwner = eNewValue;
}

// A city that was the capital of a player other than the owner (CityCondition/bFormerCapital of the CityEffects of the
// traits, added by Trait Workshop). The capital the owner itself left does not count
bool CvCity::isFormerForeignCapital() const
{
	return (m_eFormerCapitalOwner != NO_PLAYER && m_eFormerCapitalOwner != getOwnerINLINE());
}

// Whether the owner took the city by conquest, not by trade, gift or culture (Liberation of the traits, added by Trait Workshop).
// Set by CvPlayer::acquireCity; a liberated city goes to the new owner by trade, so liberating it again gives nothing
bool CvCity::isAcquiredByConquest() const
{
	return m_bAcquiredByConquest;
}

void CvCity::setAcquiredByConquest(bool bNewValue)
{
	m_bAcquiredByConquest = bNewValue;
}

// A city the owner conquered and another player founded (CityCondition/bConquered of the traits, added by Trait Workshop). A city
// the owner founded, lost and took back does not count
bool CvCity::isConqueredForeignCity() const
{
	return (isAcquiredByConquest() && getOriginalOwner() != getOwnerINLINE());
}

int CvCity::getCultureRange() const
{
	return m_iCultureRange;
}

// Moved out of setCultureLevel by Trait Workshop, for iCultureRangeChange of the traits: the borders reach as far as the culture
// level plus that change, but a city with culture always keeps the plots next to it. The plots count the cities by the
// range only to know if there are any, so ranges beyond the last culture level can share its index
void CvCity::updateCultureRange(bool bUpdatePlotGroups)
{
	CvPlot* pLoopPlot;
	int iOldRange = m_iCultureRange;
	int iNewRange = getCultureLevel();
	int iCultureRange;
	int iDX, iDY;

	if (iNewRange != NO_CULTURELEVEL)
	{
		// A wider range counts a city without culture yet (just founded) as the first level, so the borders grow at once
		if (GET_PLAYER(getOwnerINLINE()).getCultureRangeChange() > 0)
		{
			iNewRange = std::max(1, iNewRange);
		}
		iNewRange = std::max(std::min(1, iNewRange), iNewRange + GET_PLAYER(getOwnerINLINE()).getCultureRangeChange());
		iNewRange += getExtraCultureLevel();	// ExtraCultureLevels of the traits
	}

	if (iNewRange == iOldRange)
	{
		return;
	}

	m_iCultureRange = iNewRange;

	for (iDX = -iOldRange; iDX <= iOldRange; iDX++)
	{
		for (iDY = -iOldRange; iDY <= iOldRange; iDY++)
		{
			iCultureRange = cultureDistance(iDX, iDY);

			if (iCultureRange > iNewRange && iCultureRange <= iOldRange)
			{
				pLoopPlot = GC.getMapINLINE().plotXYForUnits(getOwnerINLINE(), getX_INLINE(), getY_INLINE(), iDX, iDY);	// changed by Trait Workshop: MapWrap/bOwnerWrapX

				if (pLoopPlot != NULL)
				{
					pLoopPlot->changeCultureRangeCities(getOwnerINLINE(), std::min(iCultureRange, GC.getNumCultureLevelInfos() - 1), -1, bUpdatePlotGroups);
				}
			}
		}
	}

	for (iDX = -iNewRange; iDX <= iNewRange; iDX++)
	{
		for (iDY = -iNewRange; iDY <= iNewRange; iDY++)
		{
			iCultureRange = cultureDistance(iDX, iDY);

			if (iCultureRange > iOldRange && iCultureRange <= iNewRange)
			{
				pLoopPlot = GC.getMapINLINE().plotXYForUnits(getOwnerINLINE(), getX_INLINE(), getY_INLINE(), iDX, iDY);	// changed by Trait Workshop: MapWrap/bOwnerWrapX

				if (pLoopPlot != NULL)
				{
					pLoopPlot->changeCultureRangeCities(getOwnerINLINE(), std::min(iCultureRange, GC.getNumCultureLevelInfos() - 1), 1, bUpdatePlotGroups);
				}
			}
		}
	}

	GC.getMapINLINE().updateFollowedBorders();	// Borders/Follow of the traits: they go on from the culture range
}

// iCultureRangeChange of the traits (added by Trait Workshop): the plots in the wider borders get the free culture of the
// adjacent plots, so they belong to the city from its founding rather than from the next turn
// (called by init, after the plots next to the city get their culture)
void CvCity::initWiderBorderCulture(bool bBumpUnits)
{
	if (GET_PLAYER(getOwnerINLINE()).getCultureRangeChange() > 0)
	{
		int iDX, iDY;
		int iDistance;
		CvPlot* pLoopPlot;

		for (iDX = -getCultureRange(); iDX <= getCultureRange(); iDX++)
		{
			for (iDY = -getCultureRange(); iDY <= getCultureRange(); iDY++)
			{
				iDistance = cultureDistance(iDX, iDY);
				if (iDistance > 1 && iDistance <= getCultureRange())
				{
					pLoopPlot = GC.getMapINLINE().plotXYForUnits(getOwnerINLINE(), getX_INLINE(), getY_INLINE(), iDX, iDY);	// changed by Trait Workshop: MapWrap/bOwnerWrapX
					if (pLoopPlot != NULL && (pLoopPlot->isPotentialCityWorkForArea(area(), getPlotRadius()) || pLoopPlot->isPotentialCityWorkAcrossEdges(getOwnerINLINE(), area()->getID(), getPlotRadius())))	// changed by Trait Workshop: MapWrap/bOwnerWrapX
					{
						if (pLoopPlot->getCulture(getOwnerINLINE()) < GC.getDefineINT("FREE_CITY_ADJACENT_CULTURE"))
						{
							pLoopPlot->setCulture(getOwnerINLINE(), GC.getDefineINT("FREE_CITY_ADJACENT_CULTURE"), bBumpUnits, false);
						}
						pLoopPlot->updateCulture(bBumpUnits, false);
					}
				}
			}
		}
	}
}

// The culture level of the culture of the owner, 0 in occupation (moved out of updateCultureLevel by Trait Workshop, for the
// radius of a new city)
CultureLevelTypes CvCity::calculateCultureLevel() const
{
	CultureLevelTypes eCultureLevel = ((CultureLevelTypes)0);

	if (!isOccupation())
	{
		for (int iI = (GC.getNumCultureLevelInfos() - 1); iI > 0; iI--)
		{
			if (getCultureTimes100(getOwnerINLINE()) >= 100 * GC.getGameINLINE().getCultureThreshold((CultureLevelTypes)iI))
			{
				eCultureLevel = ((CultureLevelTypes)iI);
				break;
			}
		}
	}

	return eCultureLevel;
}

// A long trade route (added by Trait Workshop, for iDistantTradeRouteModifier of the traits): the two cities are at least
// REGION_DISTANT_PERCENT of the largest distance of the map apart, the measure of CvPlot::isDistant
bool CvCity::isDistantTradeRoute(const CvCity* pOtherCity) const
{
	if (pOtherCity == NULL)
	{
		return false;
	}

	return (plotDistance(getX_INLINE(), getY_INLINE(), pOtherCity->getX_INLINE(), pOtherCity->getY_INLINE()) * 100 >= GC.getMapINLINE().maxPlotDistance() * GC.getDefineINT("REGION_DISTANT_PERCENT"));
}

// WorldWonderCommerceChanges and GlobalWorldWonderCommerceChanges of the traits of the owner (added by Trait Workshop): for each
// world wonder of the city, and for each world wonder of the owner. Recalculated by CvPlayer::updateWorldWonderEffects when
// the numbers change, and by CvPlayer::updateTraitDependents when the traits change
int CvCity::getTraitWorldWonderCommerce(CommerceTypes eIndex) const
{
	CvPlayer& kOwner = GET_PLAYER(getOwnerINLINE());
	int iCommerce = 0;

	int iPerCityWonder = kOwner.getTraitWorldWonderCommerce(eIndex);
	if (iPerCityWonder != 0)
	{
		iCommerce += iPerCityWonder * getNumWorldWonders();
	}

	int iPerOwnedWonder = kOwner.getTraitGlobalWorldWonderCommerce(eIndex);
	if (iPerOwnedWonder != 0)
	{
		iCommerce += iPerOwnedWonder * kOwner.getNumWorldWonders();
	}

	return iCommerce;
}

// NearbyCityCommerce of the traits of the owner (added by Trait Workshop): for each other city of the owner nearby
// (CvPlayer::getNearbyCityCommerce)
int CvCity::getNearbyCityCommerce(CommerceTypes eIndex) const
{
	return GET_PLAYER(getOwnerINLINE()).getNearbyCityCommerce(this, eIndex);
}

// SpecialistCommerceChanges of the traits of the owner (added by Trait Workshop): for each specialist type, the specialists and
// settled great people of the type times what the owner adds to one of them
int CvCity::getSpecialistTypeExtraCommerce(CommerceTypes eIndex) const
{
	CvPlayer& kOwner = GET_PLAYER(getOwnerINLINE());
	int iCommerce = 0;
	int iCityExtra = 0;
	int iTotalCount = 0;
	int iCount;
	int iI;

	for (iI = 0; iI < GC.getNumSpecialistInfos(); iI++)
	{
		iCount = getSpecialistCount((SpecialistTypes)iI) + getFreeSpecialistCount((SpecialistTypes)iI);
		if (iCount <= 0)
		{
			continue;
		}

		int iExtra = kOwner.getSpecialistTypeExtraCommerce((SpecialistTypes)iI, eIndex);

		if (iExtra != 0)
		{
			iCommerce += iCount * iExtra;
		}

		// ExtraSpecialistCommerces of the specialists (added by Trait Workshop): for each specialist of the city
		iCityExtra += iCount * GC.getSpecialistInfo((SpecialistTypes)iI).getExtraSpecialistCommerce(eIndex);
		iTotalCount += iCount;
	}

	iCommerce += iCityExtra * iTotalCount;

	return iCommerce;
}

// BonusCountYields of the traits (added by Trait Workshop)
int CvCity::getBonusCountYield(YieldTypes eIndex) const
{
	FAssertMsg(eIndex >= 0, "eIndex expected to be >= 0");
	FAssertMsg(eIndex < NUM_YIELD_TYPES, "eIndex expected to be < NUM_YIELD_TYPES");
	return m_aiBonusCountYield[eIndex];
}

// As the corporations, the base yields grow with the number of copies of each bonus the city has (getNumBonuses: connected,
// imported, absorbed by the transform of an improvement). The traits give 1/100 per copy; the total of a yield is rounded up
void CvCity::updateBonusCountYields()
{
	const CvPlayer& kOwner = GET_PLAYER(getOwnerINLINE());
	bool bAny;
	int iTotal;
	int iNewYield;
	int iOldYield;
	int iI, iJ;

	bAny = kOwner.hasTraitFlag(&CvTraitInfo::isAnyBonusCountYield);

	for (iI = 0; iI < NUM_YIELD_TYPES; iI++)
	{
		iTotal = 0;
		if (bAny)
		{
			for (iJ = 0; iJ < GC.getNumBonusInfos(); iJ++)
			{
				if (getNumBonuses((BonusTypes)iJ) > 0)
				{
					iTotal += kOwner.getBonusCountYield((BonusTypes)iJ, (YieldTypes)iI) * getNumBonuses((BonusTypes)iJ);
				}
			}
		}

		iNewYield = ((iTotal >= 0) ? ((iTotal + 99) / 100) : -((99 - iTotal) / 100));
		iOldYield = m_aiBonusCountYield[iI];

		if (iNewYield != iOldYield)
		{
			m_aiBonusCountYield[iI] = iNewYield;
			changeBaseYieldRate((YieldTypes)iI, (iNewYield - iOldYield));
		}
	}
}

// Transform of the improvements (added by Trait Workshop): bonuses the city absorbed from transformed improvements. They count as free
// bonuses of the city (so they move with RelocateDirection) and CvPlayer::acquireCity gives them to the new owner.
int CvCity::getAbsorbedBonus(BonusTypes eIndex) const
{
	FAssertMsg(eIndex >= 0, "eIndex expected to be >= 0");
	FAssertMsg(eIndex < GC.getNumBonusInfos(), "eIndex expected to be < GC.getNumBonusInfos()");
	return m_paiAbsorbedBonus[eIndex];
}

void CvCity::changeAbsorbedBonus(BonusTypes eIndex, int iChange)
{
	FAssertMsg(eIndex >= 0, "eIndex expected to be >= 0");
	FAssertMsg(eIndex < GC.getNumBonusInfos(), "eIndex expected to be < GC.getNumBonusInfos()");

	if (iChange != 0)
	{
		m_paiAbsorbedBonus[eIndex] += iChange;
		FAssert(getAbsorbedBonus(eIndex) >= 0);
		changeFreeBonus(eIndex, iChange);
	}
}

// How many times the effects of the bonus count in the city (added by Trait Workshop): 0 without it, the number of copies the
// city has with bModifierPerBonus (FFH2), else 1
int CvCity::getBonusEffectCount(BonusTypes eIndex) const
{
	if (!hasBonus(eIndex))
	{
		return 0;
	}

	return (GC.getBonusInfo(eIndex).isModifierPerBonus() ? getNumBonuses(eIndex) : 1);
}

// The commerce and great people modifiers the bonuses give the city (added by Trait Workshop), for the city help: the city keeps
// them in its total modifiers
int CvCity::getBonusCommerceRateModifier(CommerceTypes eIndex) const
{
	int iModifier = 0;
	int iI;

	for (iI = 0; iI < GC.getNumBonusInfos(); iI++)
	{
		if (GC.getBonusInfo((BonusTypes)iI).getCommerceModifier(eIndex) != 0)
		{
			iModifier += GC.getBonusInfo((BonusTypes)iI).getCommerceModifier(eIndex) * getBonusEffectCount((BonusTypes)iI);
		}
	}

	return iModifier;
}

int CvCity::getBonusGreatPeopleRateModifier() const
{
	int iModifier = 0;
	int iI;

	for (iI = 0; iI < GC.getNumBonusInfos(); iI++)
	{
		if (GC.getBonusInfo((BonusTypes)iI).getGreatPeopleRateModifier() != 0)
		{
			iModifier += GC.getBonusInfo((BonusTypes)iI).getGreatPeopleRateModifier() * getBonusEffectCount((BonusTypes)iI);
		}
	}

	return iModifier;
}

// The effects that count once whatever the number of copies (added by Trait Workshop): FreePromotion of FFH2. iChange is 1 when the
// city gets the bonus, -1 when it loses it
void CvCity::processBonusPresence(BonusTypes eBonus, int iChange)
{
	if (GC.getBonusInfo(eBonus).getFreePromotion() != NO_PROMOTION)
	{
		changeFreePromotionCount((PromotionTypes)GC.getBonusInfo(eBonus).getFreePromotion(), iChange);
	}
}

// The city has the building of the class: the one of the owner, or one of the uniques beside it (bStackUniques of the traits)
bool CvCity::hasBuildingOfClass(BuildingClassTypes eBuildingClass) const
{
	CvPlayer& kOwner = GET_PLAYER(getOwnerINLINE());
	BuildingTypes eLoopBuilding = (BuildingTypes)kOwner.getCivilizationBuilding(eBuildingClass);
	int iI;

	if (eLoopBuilding != NO_BUILDING && getNumBuilding(eLoopBuilding) > 0)
	{
		return true;
	}

	for (iI = GC.getNumBuildingClassInfos(); iI < kOwner.getNumConstructableBuildings(); iI++)
	{
		eLoopBuilding = (BuildingTypes)kOwner.getConstructableBuilding(iI);

		if (eLoopBuilding != NO_BUILDING && GC.getBuildingInfo(eLoopBuilding).getBuildingClassType() == eBuildingClass && getNumBuilding(eLoopBuilding) > 0)
		{
			return true;
		}
	}

	return false;
}

// Another building of the class of eBuilding stands in the city: processBuilding counts the class once. It looks only at the
// buildings, so it gives the same answer when they come and when they go
bool CvCity::hasOtherBuildingOfClass(BuildingTypes eBuilding) const
{
	int iBuildingClass = GC.getBuildingInfo(eBuilding).getBuildingClassType();
	int iI;

	for (iI = 0; iI < GC.getNumBuildingInfos(); iI++)
	{
		if (iI != eBuilding && GC.getBuildingInfo((BuildingTypes)iI).getBuildingClassType() == iBuildingClass && getNumBuilding((BuildingTypes)iI) > 0)
		{
			return true;
		}
	}

	return false;
}

// BuildingEffects/iAirlift of the traits of the owner: the slots of this city. A city that does not meet Airlift/CityCondition has none
int CvCity::getTraitAirlift() const
{
	const std::vector<TraitTypes>& aeTraits = GET_PLAYER(getOwnerINLINE()).getHeldTraits();
	int iAirlift = 0;
	int iI;

	for (iI = 0; iI < (int)aeTraits.size(); iI++)
	{
		CvTraitInfo& kTrait = GC.getTraitInfo(aeTraits[iI]);

		if (kTrait.getAirlift() != 0 && isCityConditionMet(kTrait.getAirliftCityCondition()))
		{
			iAirlift += kTrait.getAirlift();
		}
	}

	return iAirlift;
}

// BuildingEffects/Airlift, the limits of iAirlift, for CvUnit::canAirliftAt: iRange (the distance of the air units), CityCondition (both
// cities) and bNoOcean (both cities in one region, land joined by shallow water; OceanTech ends it). An airport in this city lifts to
// any city, and with several traits one that allows it is enough
bool CvCity::canTraitAirliftTo(const CvCity* pTargetCity) const
{
	const std::vector<TraitTypes>& aeTraits = GET_PLAYER(getOwnerINLINE()).getHeldTraits();
	bool bLimited = false;
	int iI;

	if (m_iMaxAirlift > 0)
	{
		return true;
	}

	for (iI = 0; iI < (int)aeTraits.size(); iI++)
	{
		CvTraitInfo& kTrait = GC.getTraitInfo(aeTraits[iI]);

		if (kTrait.getAirlift() <= 0)
		{
			continue;
		}

		bLimited = true;

		if (!isCityConditionMet(kTrait.getAirliftCityCondition()) || !pTargetCity->isCityConditionMet(kTrait.getAirliftCityCondition()))
		{
			continue;
		}

		if (kTrait.getAirliftRange() > 0 &&
			plotDistance(getX_INLINE(), getY_INLINE(), pTargetCity->getX_INLINE(), pTargetCity->getY_INLINE()) > kTrait.getAirliftRange())
		{
			continue;
		}

		if (kTrait.isAirliftNoOcean() && plot()->getRegion() != pTargetCity->plot()->getRegion())
		{
			if (kTrait.getAirliftOceanTech() == NO_TECH || !GET_TEAM(getTeam()).isHasTech((TechTypes)kTrait.getAirliftOceanTech()))
			{
				continue;
			}
		}

		return true;
	}

	return !bLimited;
}

// PrereqOrBuildingClasses of the building: this city has one of the classes. Obsolete buildings count, as for
// BuildingClassNeededs. A class this civilization has no building for is ignored, also as for BuildingClassNeededs, so a
// list with no usable class needs nothing.
bool CvCity::hasPrereqOrBuildingClasses(BuildingTypes eBuilding) const
{
	CvBuildingInfo& kBuilding = GC.getBuildingInfo(eBuilding);
	bool bRequires = false;
	int iI;

	for (iI = 0; iI < kBuilding.getNumPrereqOrBuildingClasses(); iI++)
	{
		BuildingTypes ePrereqBuilding = (BuildingTypes)GET_PLAYER(getOwnerINLINE()).getCivilizationBuilding(kBuilding.getPrereqOrBuildingClass(iI));

		if (ePrereqBuilding != NO_BUILDING)
		{
			if (hasBuildingOfClass((BuildingClassTypes)kBuilding.getPrereqOrBuildingClass(iI)))
			{
				return true;
			}

			bRequires = true;
		}
	}

	return !bRequires;
}

// PrereqNotInCityBuildingClasses of the building: this city has none of the classes
bool CvCity::hasPrereqNotInCityBuildingClasses(BuildingTypes eBuilding) const
{
	CvBuildingInfo& kBuilding = GC.getBuildingInfo(eBuilding);
	int iI;

	for (iI = 0; iI < kBuilding.getNumPrereqNotInCityBuildingClasses(); iI++)
	{
		BuildingTypes eLoopBuilding = (BuildingTypes)GET_PLAYER(getOwnerINLINE()).getCivilizationBuilding(kBuilding.getPrereqNotInCityBuildingClass(iI));

		if (eLoopBuilding != NO_BUILDING)
		{
			if (hasBuildingOfClass((BuildingClassTypes)kBuilding.getPrereqNotInCityBuildingClass(iI)))
			{
				return false;
			}
		}
	}

	return true;
}

// PrereqOrTerrains of a building or a unit: a plot of this team in the city radius has one of the terrains. TERRAIN_HILL and
// TERRAIN_PEAK stand for hill and peak plots, as for the trait TerrainYieldChanges. A hill plot has both its terrain and
// TERRAIN_HILL, a peak plot only TERRAIN_PEAK.
bool CvCity::hasPrereqOrTerrains(const std::vector<int>& aiTerrains) const
{
	CvPlot* pLoopPlot;
	TerrainTypes eHillTerrain;
	TerrainTypes ePeakTerrain;
	int iI;
	int iJ;

	if ((int)aiTerrains.size() == 0)
	{
		return true;
	}

	eHillTerrain = getHillTerrain();
	ePeakTerrain = getPeakTerrain();

	for (iI = 0; iI < getNumCityPlots(); iI++)
	{
		pLoopPlot = getCityIndexPlot(iI);

		if ((pLoopPlot != NULL) && (pLoopPlot->getTeam() == getTeam()))
		{
			for (iJ = 0; iJ < (int)aiTerrains.size(); iJ++)
			{
				TerrainTypes eTerrain = (TerrainTypes)aiTerrains[iJ];

				if (pLoopPlot->isPeak())
				{
					if (eTerrain == ePeakTerrain)
					{
						return true;
					}
				}
				else if ((pLoopPlot->getTerrainType() == eTerrain) || ((eTerrain == eHillTerrain) && pLoopPlot->isHills()))
				{
					return true;
				}
			}
		}
	}

	return false;
}

// PrereqOrFeatures of a building or a unit: a plot of this team in the city radius has one of the features
bool CvCity::hasPrereqOrFeatures(const std::vector<int>& aiFeatures) const
{
	CvPlot* pLoopPlot;
	int iI;
	int iJ;

	if ((int)aiFeatures.size() == 0)
	{
		return true;
	}

	for (iI = 0; iI < getNumCityPlots(); iI++)
	{
		pLoopPlot = getCityIndexPlot(iI);

		if ((pLoopPlot != NULL) && (pLoopPlot->getTeam() == getTeam()))
		{
			for (iJ = 0; iJ < (int)aiFeatures.size(); iJ++)
			{
				if (pLoopPlot->getFeatureType() == aiFeatures[iJ])
				{
					return true;
				}
			}
		}
	}

	return false;
}

// PrereqOrImprovements of a building or a unit: a plot of this team in the city radius has one of the improvements
bool CvCity::hasPrereqOrImprovements(const std::vector<int>& aiImprovements) const
{
	CvPlot* pLoopPlot;
	int iI;
	int iJ;

	if ((int)aiImprovements.size() == 0)
	{
		return true;
	}

	for (iI = 0; iI < getNumCityPlots(); iI++)
	{
		pLoopPlot = getCityIndexPlot(iI);

		if ((pLoopPlot != NULL) && (pLoopPlot->getTeam() == getTeam()))
		{
			for (iJ = 0; iJ < (int)aiImprovements.size(); iJ++)
			{
				if (pLoopPlot->isImprovementOrReplacing((ImprovementTypes)aiImprovements[iJ]))
				{
					return true;
				}
			}
		}
	}

	return false;
}

// PrereqRawVicinityBonuses of a building or a unit: a plot of this team in the city radius has one of the resources, improved or
// not. Only resources this team can see count, so the building list does not give away hidden resources.
bool CvCity::hasPrereqRawVicinityBonuses(const std::vector<int>& aiBonuses) const
{
	CvPlot* pLoopPlot;
	int iI;
	int iJ;

	if ((int)aiBonuses.size() == 0)
	{
		return true;
	}

	for (iI = 0; iI < getNumCityPlots(); iI++)
	{
		pLoopPlot = getCityIndexPlot(iI);

		if ((pLoopPlot != NULL) && (pLoopPlot->getTeam() == getTeam()))
		{
			for (iJ = 0; iJ < (int)aiBonuses.size(); iJ++)
			{
				if (pLoopPlot->getBonusType(getTeam()) == aiBonuses[iJ])
				{
					return true;
				}
			}
		}
	}

	return false;
}

// PrereqVicinityBonuses of a building or a unit: one of the resources is developed in the city radius
bool CvCity::hasPrereqVicinityBonuses(const std::vector<int>& aiBonuses) const
{
	int iI;

	if ((int)aiBonuses.size() == 0)
	{
		return true;
	}

	for (iI = 0; iI < (int)aiBonuses.size(); iI++)
	{
		if (hasVicinityBonus((BonusTypes)aiBonuses[iI]))
		{
			return true;
		}
	}

	return false;
}

// A plot of this team in the city radius has the resource developed (added by Trait Workshop). Those are the tech and improvement
// conditions of CvPlot::updatePlotGroupBonus, without the connection to a trade network.
bool CvCity::hasVicinityBonus(BonusTypes eBonus) const
{
	CvPlot* pLoopPlot;
	int iI;

	if (!GET_TEAM(getTeam()).isHasTech((TechTypes)(GC.getBonusInfo(eBonus).getTechCityTrade())))
	{
		return false;
	}

	for (iI = 0; iI < getNumCityPlots(); iI++)
	{
		pLoopPlot = getCityIndexPlot(iI);

		if ((pLoopPlot != NULL) && (pLoopPlot->getTeam() == getTeam()))
		{
			if (pLoopPlot->getNonObsoleteBonusType(getTeam()) == eBonus)
			{
				if (pLoopPlot->isCity(true, getTeam()) ||
					((pLoopPlot->getImprovementType() != NO_IMPROVEMENT) && GC.getImprovementInfo(pLoopPlot->getImprovementType()).isImprovementBonusTrade(eBonus)))
				{
					return true;
				}
			}
		}
	}

	return false;
}

// PrereqAndSettledSpecialists of the building: enough great people of every listed type settled in this city
// (getAddedFreeSpecialistCount). Added by Trait Workshop
bool CvCity::hasPrereqAndSettledSpecialists(BuildingTypes eBuilding) const
{
	CvBuildingInfo& kBuilding = GC.getBuildingInfo(eBuilding);
	int iI;

	for (iI = 0; iI < kBuilding.getNumPrereqAndSettledSpecialists(); iI++)
	{
		if (getAddedFreeSpecialistCount((SpecialistTypes)kBuilding.getPrereqAndSettledSpecialistType(iI)) < kBuilding.getPrereqAndSettledSpecialistNum(iI))
		{
			return false;
		}
	}

	return true;
}

// PrereqOrSettledSpecialists of the building: an empty list needs nothing, otherwise enough great people of one of the
// types settled in this city (getAddedFreeSpecialistCount: not the free specialists of buildings). Added by Trait Workshop
bool CvCity::hasPrereqOrSettledSpecialists(BuildingTypes eBuilding) const
{
	CvBuildingInfo& kBuilding = GC.getBuildingInfo(eBuilding);
	int iI;

	if (kBuilding.getNumPrereqOrSettledSpecialists() == 0)
	{
		return true;
	}

	for (iI = 0; iI < kBuilding.getNumPrereqOrSettledSpecialists(); iI++)
	{
		if (getAddedFreeSpecialistCount((SpecialistTypes)kBuilding.getPrereqOrSettledSpecialistType(iI)) >= kBuilding.getPrereqOrSettledSpecialistNum(iI))
		{
			return true;
		}
	}

	return false;
}

// FoodProduction of the traits and the civics (added by Trait Workshop): the surplus food goes into the building or the project, too, as BtS
// does with the settlers: 1 production for each food, without the production modifiers (getProductionDifference), and the city does not
// grow meanwhile (foodDifference)
bool CvCity::isFoodProduction(BuildingTypes eBuilding) const
{
	return GET_PLAYER(getOwnerINLINE()).isFoodProductionBuilding(eBuilding);
}

bool CvCity::isFoodProduction(ProjectTypes /*eProject*/) const
{
	return GET_PLAYER(getOwnerINLINE()).isFoodProductionProjects();
}

// BuildingEraChanges of the traits (added by Trait Workshop): the eras that the owner has entered since the building was built. The
// year it was built stays when the city changes hands (CvPlayer::acquireCity). A free building has none
int CvCity::getNumErasSinceBuilt(BuildingTypes eBuilding) const
{
	int iYear = getBuildingOriginalTime(eBuilding);

	return ((iYear == MIN_INT) ? 0 : GET_PLAYER(getOwnerINLINE()).countErasSince(iYear));
}

// What the traits of the owner add to the commerce of one building of the city, for getBuildingCommerceByBuilding
int CvCity::getBuildingEraCommerce(BuildingTypes eBuilding, CommerceTypes eCommerce) const
{
	int iChange = GET_PLAYER(getOwnerINLINE()).sumTraitValues(&CvTraitInfo::getBuildingEraCommerceChange, GC.getBuildingInfo(eBuilding).getBuildingClassType(), eCommerce);

	return ((iChange == 0) ? 0 : iChange * getNumErasSinceBuilt(eBuilding));
}

// The same for the yields, for getDynamicBuildingYieldByBuilding
int CvCity::getBuildingEraYield(BuildingTypes eBuilding, YieldTypes eYield) const
{
	int iChange = GET_PLAYER(getOwnerINLINE()).sumTraitValues(&CvTraitInfo::getBuildingEraYieldChange, GC.getBuildingInfo(eBuilding).getBuildingClassType(), eYield);

	return ((iChange == 0) ? 0 : iChange * getNumErasSinceBuilt(eBuilding));
}

// The dynamic yields depend on the building (added by Trait Workshop): its tech changes, or BuildingEraChanges of the traits. For
// processBuilding
bool CvCity::isDynamicYieldBuilding(BuildingTypes eBuilding) const
{
	return (GC.getBuildingInfo(eBuilding).getNumBuildingChanges() > 0 || GET_PLAYER(getOwnerINLINE()).hasTraitFlag(&CvTraitInfo::isAnyBuildingEraYieldChange));
}

// GAMEOPTION_MULTIPLE_PRODUCTION (added by Trait Workshop, with the rules of the Multiple Production mod of denev): the overflow of
// the item finished this turn also finishes the next items of the queue. Not wonders and projects, to keep them from being
// prebuilt, and not the items that use food, which would stop the growth of the city, unless the first item was one of them
void CvCity::doMultipleProduction(bool bWasFoodProduction)
{
	int iOverflowProduction;

	while (getOverflowProduction() > 0)
	{
		if (!isHuman() || isProductionAutomated())
		{
			if (!isProduction() || isProductionProcess() || AI_isChooseProductionDirty())
			{
				AI_chooseProduction();
			}
		}

		if (!isProduction() || isProductionProcess() || isProductionProject())
		{
			return;
		}

		if (isProductionBuilding() && isLimitedWonderClass((BuildingClassTypes)(GC.getBuildingInfo(getProductionBuilding()).getBuildingClassType())))
		{
			return;
		}

		if (isFoodProduction() && !bWasFoodProduction)
		{
			return;
		}

		iOverflowProduction = (getOverflowProduction() * getBaseYieldRateModifier(YIELD_PRODUCTION, getProductionModifier())) / 100;

		if (getProduction() + iOverflowProduction < getProductionNeeded())
		{
			return;
		}

		changeProduction(iOverflowProduction);
		setOverflowProduction(0);
		popOrder(0, true, true);
	}
}

// The gold from the production that cannot be carried over, with the calculation of the Unofficial Patch: the production
// modifiers of the item itself do not make gold (BtS took it after the limit, so that it came to little). With
// GAMEOPTION_MULTIPLE_PRODUCTION it also says so (added by Trait Workshop)
int CvCity::doOverflowGold(int iLostProduction, int iItemProductionModifier, int iGoldPercent)
{
	int iGoldProduction;
	int iGold;

	iGoldProduction = iLostProduction * getBaseYieldRateModifier(YIELD_PRODUCTION);
	iGoldProduction /= std::max(1, getBaseYieldRateModifier(YIELD_PRODUCTION, iItemProductionModifier));
	iGold = (iGoldProduction * iGoldPercent) / 100;

	if (iGold > 0 && GC.getGameINLINE().isOption(GAMEOPTION_MULTIPLE_PRODUCTION))
	{
		CvWString szBuffer = gDLL->getText("TXT_KEY_MISC_LOST_PROD_CONVERTED", getNameKey(), iLostProduction, iGold);
		gDLL->getInterfaceIFace()->addMessage(getOwnerINLINE(), false, GC.getEVENT_MESSAGE_TIME(), szBuffer, NULL, MESSAGE_TYPE_MINOR_EVENT);
	}

	return iGold;
}

// Text, Help and Button of BuildingEffects/Airlift (added by Trait Workshop): the trait whose name and button the airlift of this
// city shows, NO_TRAIT for the normal airlift (a city with an airport) or none
TraitTypes CvCity::getAirliftTrait() const
{
	const std::vector<TraitTypes>& aeTraits = GET_PLAYER(getOwnerINLINE()).getHeldTraits();
	int iI;

	if (m_iMaxAirlift > 0)
	{
		return NO_TRAIT;
	}

	for (iI = 0; iI < (int)aeTraits.size(); iI++)
	{
		CvTraitInfo& kTrait = GC.getTraitInfo(aeTraits[iI]);

		if (kTrait.getAirlift() > 0 && isCityConditionMet(kTrait.getAirliftCityCondition())
			&& (kTrait.getAirliftText()[0] != '\0' || kTrait.getAirliftHelp()[0] != '\0' || kTrait.getAirliftButton()[0] != '\0'))
		{
			return aeTraits[iI];
		}
	}

	return NO_TRAIT;
}

// The part of doTurn for the tags added by Trait Workshop, before the growth and the production of the turn
void CvCity::doTurnTraitWorkshop()
{
	int iI;

	updatePlotRadius();
	updateCultureRange(true);

	updateAqueduct();	// LongAqueduct of the traits (added by Trait Workshop): the land may have changed

	// VicinityBonusYieldChanges of buildings (added by Trait Workshop): the plots of the city radius may have changed
	updateDynamicBuildingYields();

	// CityEffects of the traits (added by Trait Workshop): a CityCondition may have changed without a refresh of its own. Not the
	// trade routes: CvPlayer::doTurn updates them after the cities
	updateCityEffects(false);

	// AngryYieldChanges and the like (added by Trait Workshop): before the growth and the production of this turn
	updateMiseryChanges();

	updateSiege();	// Siege of the traits (added by Trait Workshop): before the growth

	// OnBeginTurn of the buildings (added by Trait Workshop): once for each building the city has (not obsolete), before the
	// growth and the production of this turn
	for (iI = 0; iI < GC.getNumBuildingInfos(); iI++)
	{
		if (GC.getBuildingInfo((BuildingTypes)iI).getEvents().has(BUILDING_EVENT_BEGIN_TURN) && getNumActiveBuilding((BuildingTypes)iI) > 0)
		{
			doBuildingEvent((BuildingTypes)iI, BUILDING_EVENT_BEGIN_TURN);
		}
	}
}

// The part of processBonus for the city effects of FFH2 (added by Trait Workshop)
void CvCity::processBonusTraitWorkshop(BonusTypes eBonus, int iChange)
{
	int iI;

	CvBonusInfo& kBonus = GC.getBonusInfo(eBonus);

	if (kBonus.getGreatPeopleRateModifier() != 0)
	{
		changeGreatPeopleRateModifier(kBonus.getGreatPeopleRateModifier() * iChange);
	}

	if (kBonus.getMaintenanceModifier() != 0)
	{
		changeMaintenanceModifier(kBonus.getMaintenanceModifier() * iChange);
	}

	// With the yield modifiers of the buildings for bonuses (BonusYieldModifiers), so the city help shows them as from resources
	for (iI = 0; iI < NUM_YIELD_TYPES; iI++)
	{
		if (kBonus.getYieldModifier(iI) != 0)
		{
			changeBonusYieldRateModifier(((YieldTypes)iI), (kBonus.getYieldModifier(iI) * iChange));
		}
	}

	for (iI = 0; iI < NUM_COMMERCE_TYPES; iI++)
	{
		if (kBonus.getCommerceModifier(iI) != 0)
		{
			changeCommerceRateModifier(((CommerceTypes)iI), (kBonus.getCommerceModifier(iI) * iChange));
		}
	}
}

// Tech changes of the building (added by Trait Workshop): the building count and obsolescence are already updated here
void CvCity::updateBuildingEffects(BuildingTypes eBuilding)
{
	if (isDynamicYieldBuilding(eBuilding))
	{
		updateDynamicBuildingYields();
		updateBuildingChangeSpecialists();
	}

	// World wonder changes of the building (added by Trait Workshop): the building count and obsolescence are already updated
	// here. The world wonder count is updated after this (changeNumWorldWonders updates again).
	if (GC.getBuildingInfo(eBuilding).isAnyWorldWonderChange())
	{
		GET_PLAYER(getOwnerINLINE()).updateWorldWonderEffects();
	}

	// LongAqueduct of the traits (added by Trait Workshop): the building count and obsolescence are already updated here
	if (getAqueductSource() != NULL || GET_PLAYER(getOwnerINLINE()).hasTraitFlag(&CvTraitInfo::isLongAqueductBuildingClass, GC.getBuildingInfo(eBuilding).getBuildingClassType()))
	{
		updateAqueduct();
	}

	// Building iPlotRadius (added by Trait Workshop): the building count and obsolescence are already updated here
	if (GC.getBuildingInfo(eBuilding).getPlotRadius() > 0)
	{
		updatePlotRadius();
	}
}

// The good health of the specialists and the traits (added by Trait Workshop), a part of goodHealth
int CvCity::getTraitWorkshopGoodHealth() const
{
	int iTotalHealth = 0;
	int iHealth;

	iHealth = getSpecialistGoodHealth();
	if (iHealth > 0)
	{
		iTotalHealth += iHealth;
	}

	// iStateReligionHealth of the traits (added by Trait Workshop)
	iHealth = getStateReligionTraitHealth();
	if (iHealth > 0)
	{
		iTotalHealth += iHealth;
	}

	// iHealthPerReligion and BonusHealthChanges of the traits (added by Trait Workshop)
	iHealth = getTraitReligionHealth();
	if (iHealth > 0)
	{
		iTotalHealth += iHealth;
	}
	iTotalHealth += getTraitBonusHealth(true);
	iTotalHealth += std::max(0, getTraitCommerceHealth());	// CommerceHealths of the traits (added by Trait Workshop)
	iTotalHealth += std::max(0, getCityEffectHealth());	// iHealth of the CityEffects of the traits (added by Trait Workshop)
	iTotalHealth += std::max(0, getMasterAndCapitalHealth());	// MultipleMasters and CapitalBuildingEffects of the traits (added by Trait Workshop)
	iTotalHealth += std::max(0, getAqueductHealth());	// LongAqueduct/iHealthPerPlot of the traits (added by Trait Workshop)

	return iTotalHealth;
}

// The bad health of the traits (added by Trait Workshop, 0 or less), a part of badHealth
int CvCity::getTraitBadHealth() const
{
	int iTotalHealth = 0;
	int iHealth;

	iHealth = getStateReligionTraitHealth();
	if (iHealth < 0)
	{
		iTotalHealth += iHealth;
	}

	// iHealthPerReligion and BonusHealthChanges of the traits (added by Trait Workshop)
	iHealth = getTraitReligionHealth();
	if (iHealth < 0)
	{
		iTotalHealth += iHealth;
	}
	iTotalHealth += getTraitBonusHealth(false);
	iTotalHealth += std::min(0, getTraitCommerceHealth());	// CommerceHealths of the traits (added by Trait Workshop)
	iTotalHealth += std::min(0, getCityEffectHealth());	// iHealth of the CityEffects of the traits (added by Trait Workshop)
	iTotalHealth += std::min(0, getAqueductHealth());	// LongAqueduct/iHealthPerPlot of the traits (added by Trait Workshop)

	return iTotalHealth;
}

// iExperience of Hurrys of the traits (added by Trait Workshop): the first such unit completed after the hurry
void CvCity::applyHurryExperience(CvUnit* pUnit, UnitTypes eTrainUnit)
{
	if (eTrainUnit == m_eHurriedUnit && m_eHurriedUnitHurry != NO_HURRY)
	{
		int iHurryExperience = GET_PLAYER(getOwnerINLINE()).getTraitHurryExperience(m_eHurriedUnitHurry, eTrainUnit);
		if (iHurryExperience > 0 && pUnit->canAcquirePromotionAny())
		{
			pUnit->changeExperience(iHurryExperience);
			pUnit->testPromotionReady();
		}
		m_eHurriedUnit = NO_UNIT;
		m_eHurriedUnitHurry = NO_HURRY;
	}
}

// The traits and the hooks of a building completed by production (added by Trait Workshop)
void CvCity::doBuildingBuiltTraits(BuildingTypes eConstructBuilding, int iProductionNeeded)
{
	GET_PLAYER(getOwnerINLINE()).updateConditionalTraits();	// PrereqBuildingClass of ConditionalFreeTraits (added by Trait Workshop)

	// iWonderGreatPeopleTurns and iWonderProductionCulturePercent of the traits (added by Trait Workshop)
	doWonderCompletedTraits(eConstructBuilding, iProductionNeeded);

	// OnBuilt of the building (added by Trait Workshop): completed by production, not the free buildings
	if (GC.getBuildingInfo(eConstructBuilding).getEvents().has(BUILDING_EVENT_BUILT))
	{
		doBuildingEvent(eConstructBuilding, BUILDING_EVENT_BUILT);
	}
	// PyOnBuildingBuilt of the traits of the owner (added by Trait Workshop): the same buildings as PyOnBuilt
	GET_PLAYER(getOwnerINLINE()).doTraitPythonHook(TRAIT_PYHOOK_BUILDING_BUILT, CvTraitHookArgs().addCity(this).addInt(eConstructBuilding));

	// PyOnOtherWonderBuilt of the traits of the other players (added by Trait Workshop): the same buildings as PyOnBuildingBuilt,
	// the wonders (world, team and national)
	if (isLimitedWonderClass((BuildingClassTypes)GC.getBuildingInfo(eConstructBuilding).getBuildingClassType()))
	{
		int iHookPlayer;
		for (iHookPlayer = 0; iHookPlayer < MAX_PLAYERS; iHookPlayer++)
		{
			if (iHookPlayer != getOwnerINLINE() && GET_PLAYER((PlayerTypes)iHookPlayer).isAlive())
			{
				GET_PLAYER((PlayerTypes)iHookPlayer).doTraitPythonHook(TRAIT_PYHOOK_OTHER_WONDER_BUILT, CvTraitHookArgs().addCity(this).addInt(eConstructBuilding).addInt(getOwnerINLINE()));
			}
		}
	}
}
