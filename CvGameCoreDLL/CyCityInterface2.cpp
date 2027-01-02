#include "CvGameCoreDLL.h"
#include "CyCity.h"

//
// published python interface for CyCity (added by Trait Workshop: CyCityInterface1.cpp is at the limit of the debug information
// of MSVC 7.1)
//

void CyCityPythonInterface2(python::class_<CyCity>& x)
{
	OutputDebugString("Python Extension Module - CyCityPythonInterface2\n");

	x
		.def("getCultureRange", &CyCity::getCultureRange, "int () - how far the borders reach, with iCultureRangeChange of the traits (added by Trait Workshop)")
		.def("getExtraCultureLevel", &CyCity::getExtraCultureLevel, "int () - the steps of ExtraCultureLevels of the traits that the city has reached (added by Trait Workshop)")
		.def("getCultureLevelName", &CyCity::getCultureLevelName, "wstring () - the culture level, with those steps (added by Trait Workshop)")
		.def("getCultureIncomeTimes100", &CyCity::getCultureIncomeTimes100, "int () - the culture a turn, with that from trade routes to the capital (iTradeRouteCultureToCapitalPercent of the traits, added by Trait Workshop)")
		.def("getAirliftTrait", &CyCity::getAirliftTrait, "int () - the trait that renames the airlift of the city, -1 if none (added by Trait Workshop)")
		.def("getMiseryYieldByBuilding", &CyCity::getMiseryYieldByBuilding, "int (int /*YieldTypes*/ eIndex, int /*BuildingTypes*/ iBuilding) - the changes per angry citizen and per unhealthiness of the building (added by Trait Workshop)")
		.def("getMiseryCommerceByBuilding", &CyCity::getMiseryCommerceByBuilding, "int (int /*CommerceTypes*/ eIndex, int /*BuildingTypes*/ iBuilding) - the changes per angry citizen and per unhealthiness of the building (added by Trait Workshop)")
		.def("canUnsettleGreatPerson", &CyCity::canUnsettleGreatPerson, "bool (int /*SpecialistTypes*/ eSpecialist) - a settled great person can become a unit (bUnsettleGreatPeople of the traits, added by Trait Workshop)")
		.def("isNoAnarchyDisorder", &CyCity::isNoAnarchyDisorder, "bool () - a specialist of the city keeps it working during the anarchy (bNoAnarchyDisorder, added by Trait Workshop)")
		.def("unsettleGreatPerson", &CyCity::unsettleGreatPerson, "bool (int /*SpecialistTypes*/ eSpecialist) - the settled great person becomes a unit in the city; call it on every computer (added by Trait Workshop)")
		.def("getTotalGreatPeopleUnitProgress", &CyCity::getTotalGreatPeopleUnitProgress, "int () - the great people points stored for each great person unit, added up (added by Trait Workshop)")
		.def("getGreatPeopleHurryPoints", &CyCity::getGreatPeopleHurryPoints, "int () - the great people points missing until the next great person (GreatPeopleHurry of the traits, added by Trait Workshop)")
		.def("getGreatPeopleHurryCost", &CyCity::getGreatPeopleHurryCost, "int () - the gold to buy the missing great people points (GreatPeopleHurry of the traits, added by Trait Workshop)")
		.def("canHurryGreatPeople", &CyCity::canHurryGreatPeople, "bool () - the owner can buy the great person of the city now (GreatPeopleHurry of the traits, added by Trait Workshop)")
		.def("hurryGreatPeople", &CyCity::hurryGreatPeople, "bool () - the owner buys the missing points and the great person is born; call it on every computer (GreatPeopleHurry of the traits, added by Trait Workshop)")
		.def("getGreatPeoplePoolProgress", &CyCity::getGreatPeoplePoolProgress, "int () - the great people points in the bar that the points of the city go to, the bar of the capital with iGreatPeopleToCapitalPercent of the traits (added by Trait Workshop)")
		.def("getGreatPeopleBarRate", &CyCity::getGreatPeopleBarRate, "int () - the great people points that the bar of the city gets each turn: 0 when they go to the capital, the capital with those of the other cities (added by Trait Workshop)")
		.def("getImprovementProduction", &CyCity::getImprovementProduction, "int () - production from replacing improvements, spent with the next production like chopping (added by Trait Workshop)")
		.def("changeImprovementProduction", &CyCity::changeImprovementProduction, "void (int iChange) - adds production from replacing improvements (shown in its own line of the production help; added by Trait Workshop)")
		.def("countCityPlots", &CyCity::countCityPlots, "int (int eTerrain, int eFeature) - plots of the city radius in our territory, not the city plot, of the terrain and/or feature (-1: any; TERRAIN_HILL for hills, TERRAIN_PEAK for peaks; added by Trait Workshop)")
		.def("getCityEffectBuildingProductionModifier", &CyCity::getCityEffectBuildingProductionModifier, "int (int eBuilding) - production % of the building from BuildingProductionModifiers of the CityEffects of the traits (added by Trait Workshop)")
		.def("getFeaturePlotYield", &CyCity::getFeaturePlotYield, "int (int eFeature, int eYield) - the yield that FeatureYieldChanges of the buildings add to the plots with the feature that the city works (added by Trait Workshop)")
		.def("getFormerCapitalOwner", &CyCity::getFormerCapitalOwner, "int () - the last player whose capital this city was, -1 if none (added by Trait Workshop)")
		.def("isFormerForeignCapital", &CyCity::isFormerForeignCapital, "bool () - this city was the capital of a player other than the owner (added by Trait Workshop)")
		.def("isAcquiredByConquest", &CyCity::isAcquiredByConquest, "bool () - the owner took this city by conquest (added by Trait Workshop)")
		.def("isCededBy", &CyCity::isCededBy, "bool (int (PlayerTypes) ePlayer) - the player gave this city away and has not had it since (added by Trait Workshop)")
		.def("getCityPlotBuildingProductionModifier", &CyCity::getCityPlotBuildingProductionModifier, "int (int eBuilding) - production % of the building from CityPlotBuildingProductionModifiers of the traits (added by Trait Workshop)")
		.def("canRelocate", &CyCity::canRelocate, "bool (int /*DirectionTypes*/ eDirection) - the city can move one plot that way (RelocateDirection of the projects, added by Trait Workshop)")
		.def("relocate", &CyCity::relocate, "bool (int /*DirectionTypes*/ eDirection) - the city moves one plot that way, keeping all its data; false if it cannot; call it on every computer (added by Trait Workshop)")
		.def("getAbsorbedBonus", &CyCity::getAbsorbedBonus, "int (int /*BonusTypes*/ eIndex) - bonuses the city absorbed from transformed improvements (Transform of the improvements; also counted in getFreeBonus; added by Trait Workshop)")
		.def("getAqueductLength", &CyCity::getAqueductLength, "int () - plots from the city to the source of its long aqueduct, 0 if it has none (Water/LongAqueduct of the traits, added by Trait Workshop)")
		.def("isFreshWaterCity", &CyCity::isFreshWaterCity, "bool (bool bAround) - the city gives its plot (bAround: and the plots next to it) fresh water (bFreshWater and bAddsFreshWater of the CityEffects of the traits, added by Trait Workshop)")
		.def("getFreeCitizens", &CyCity::getFreeCitizens, "int () - the citizens beyond the population (iFreeCitizen of the CityEffects of the traits, added by Trait Workshop)")
		.def("getWorkingFreeCitizens", &CyCity::getWorkingFreeCitizens, "int () - the free citizens that work a plot (iFreeCitizen of the CityEffects of the traits, added by Trait Workshop)")
		.def("isFreeCitizenPlot", &CyCity::isFreeCitizenPlot, "bool (CyPlot* pPlot) - the free citizens of the city can work the plot (FreeCitizenPlots of the CityEffects of the traits, added by Trait Workshop)")
		.def("isBuildingFoodProduction", &CyCity::isBuildingFoodProduction, "bool (int /*BuildingTypes*/ iBuilding) - the city builds it with the surplus food, too (FoodProduction of the traits and the civics, added by Trait Workshop)")
		.def("isProjectFoodProduction", &CyCity::isProjectFoodProduction, "bool (int /*ProjectTypes*/ iProject) - the city creates it with the surplus food, too (FoodProduction of the traits and the civics, added by Trait Workshop)")
		.def("getNumErasSinceBuilt", &CyCity::getNumErasSinceBuilt, "int (int /*BuildingTypes*/ iBuilding) - the eras that the owner has entered since the building was built (added by Trait Workshop)")
		.def("getSharedFood", &CyCity::getSharedFood, "int () - the food that the city gets from the other cities (FoodSharing of the traits), below 0 for what it gives. foodDifference(True) has it (added by Trait Workshop)")
		.def("getBesieger", &CyCity::getBesieger, "int (PlayerTypes) () - the player that besieges the city by Siege of its traits, -1 for none (added by Trait Workshop)")
		.def("getPresenceMilitaryProductionModifier", &CyCity::getPresenceMilitaryProductionModifier, "int () - % to the military units from the units in the city (Presences of the promotions, added by Trait Workshop)")
		.def("getNextExtraTrainedUnits", &CyCity::getNextExtraTrainedUnits, "int (int eUnit) - ExtraTrainedUnits of the traits and the buildings: the units that come with the next trained unit of the type (added by Trait Workshop)")
		.def("getExtraTrainedUnitsPercent", &CyCity::getExtraTrainedUnitsPercent, "int (int eUnit) - how many for 100 trained units")
		.def("getSiegeTurns", &CyCity::getSiegeTurns, "int () - the turns with an empty store in the siege (added by Trait Workshop)")
		.def("getSiegeTurnsLeft", &CyCity::getSiegeTurnsLeft, "int () - the turns with an empty store until the city surrenders, -1 for never (added by Trait Workshop)")
		.def("getSiegeGap", &CyCity::getSiegeGap, "int () - the most open plots side by side around the city, for its enemies (added by Trait Workshop)")
		.def("getProductionTargetID", &CyCity::getProductionTargetID, "int () - the ID of the city that receives the production of this city (ProductionTransfer of the process it runs), or -1 (added by Trait Workshop)")
		.def("getReceivedProduction", &CyCity::getReceivedProduction, "int () - the production that the other cities send to this city each turn (added by Trait Workshop)")
		.def("getRevoltTestProbability", &CyCity::getRevoltTestProbability, "int (int ePlayer) - percent chance of the revolt test against the culture of ePlayer, with the traits (added by Trait Workshop)")
		;
}
