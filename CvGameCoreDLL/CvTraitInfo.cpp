//------------------------------------------------------------------------------------------------
//
//  FILE:    CvTraitInfo.cpp
//
//  PURPOSE: CvTraitInfo (the traits of CIV4TraitInfos.xml), moved out of CvInfos.cpp by Trait Workshop because of
//           its size. The XML helpers shared with the other infos are declared in CvInfosReadUtils.h
//
//------------------------------------------------------------------------------------------------
#include "CvGameCoreDLL.h"
#include "CvInfos.h"
#include "CvGlobals.h"
#include "CvArtFileMgr.h"
#include "CvXMLLoadUtility.h"
#include "CvDLLXMLIFaceBase.h"
#include "CvGameTextMgr.h"
#include "CvGameCoreUtils.h"
#include "CvInfosReadUtils.h"

//======================================================================================================
//					CvTraitInfo
//======================================================================================================

//------------------------------------------------------------------------------------------------------
//
//  FUNCTION:   CvTraitInfo()
//
//  PURPOSE :   Default constructor
//
//------------------------------------------------------------------------------------------------------
CvTraitInfo::CvTraitInfo() :
m_iHealth(0),													
m_iHappiness(0),													
m_iMaxAnarchy(-1),											
m_iUpkeepModifier(0),									
m_iLevelExperienceModifier(0),									
m_iGreatPeopleRateModifier(0),						
m_iGreatGeneralRateModifier(0),						
m_iDomesticGreatGeneralRateModifier(0),						
m_iMaxGlobalBuildingProductionModifier(0),	
m_iMaxTeamBuildingProductionModifier(0),		
m_iMaxPlayerBuildingProductionModifier(0),
m_iWorkerSpeedModifier(0),
m_iFreeExperience(0),
m_iMilitaryProductionModifier(0),
m_iImprovementUpgradeRateModifier(0),
m_iDistanceMaintenanceModifier(0),
m_iNumCitiesMaintenanceModifier(0),
m_iWarWearinessModifier(0),
m_iFreeSpecialist(0),
m_iTradeRoutes(0),
m_iExpInBorderModifier(0),
m_iCityRadiusChange(0),
m_iCityRadiusCultureLevel(NO_CULTURELEVEL),
m_iMaxCities(0),
m_iMaxCitiesPercent(0),
m_bOneCityChallenge(false),
m_iBonusStackLimit(0),
m_iSummonDuration(0),
m_iGoldenAgeModifier(0),
m_iGoldenAgeGreatPeopleRateModifier(0),
m_iCapitalBuildingProductionModifier(0),
m_iPillageGoldModifier(0),
m_iCityCaptureGoldModifier(0),
m_iUnitCostModifier(0),
m_iBuildingCostModifier(0),
m_bNoPillageInBorders(false),
m_iMinCityRangeChange(0),
m_bFoundInForeignTerritory(false),
m_bNoGlobalWarmingInBorders(false),
m_iReligionSpreadChange(0),
m_iCorporationSpreadChange(0),
m_iLandMovesChange(0),
m_iSeaMovesChange(0),
m_iGoldenAgeLandMovesChange(0),
m_iGoldenAgeSeaMovesChange(0),
m_iGoldenAgeUnitsChange(0),
m_iInflationModifier(0),
m_bInlandCanals(false),
m_bBarbarianAlly(false),
m_bBarbarianVision(false),
m_bBarbarianPermanentAlliance(false),
m_bBarbarianNoAIBonus(false),
m_bBarbarianNoCityFlip(false),
m_bBarbarianHeal(false),
m_bBarbarianHandOverCities(false),
m_bBarbarianCityView(false),
m_bBarbarianUnitsJoin(false),
m_iBarbarianGatherRange(0),
m_bBarbarianShareMilitaryTech(false),
m_bBarbarianTrade(false),
m_bBarbarianUseBonuses(false),
m_bBarbarianSpawnInSight(false),
m_iStartBiasCoastal(0),
m_iStartBiasRiver(0),
m_iStartBiasLake(0),
m_piStartBiasTerrains(NULL),
m_piStartBiasFeatures(NULL),
m_piStartBiasBonuses(NULL),
m_bSeaStart(false),
m_iSeaStartUnitClass(NO_UNITCLASS),
m_iSeaStartMinLandDistance(0),
m_iSeaStartMaxLandDistance(0),
m_bWrapX(false),
m_bWrapY(false),
m_bMeltIce(false),
m_bUnitsWrapX(false),
m_bUnitsWrapY(false),
m_bNoWrapX(false),
m_bNoWrapY(false),
m_bFoundingVassal(false),
m_iFoundingVassalCivilization(NO_CIVILIZATION),
m_iFoundingVassalLeader(NO_LEADER),
m_iFoundingVassalHandicap(NO_HANDICAP),
m_iFoundingVassalRange(0),
m_bFoundingVassalTechCostMember(false),
m_bFoundingVassalState(false),
m_bFoundingOverlord(false),
m_iFoundingOverlordCivilization(NO_CIVILIZATION),
m_iFoundingOverlordLeader(NO_LEADER),
m_iFoundingOverlordHandicap(NO_HANDICAP),
m_iFoundingOverlordMinAreaPlots(0),
m_iIndependencePeaceGoldenAgePercent(0),
m_iIndependenceCityGoldenAgePercent(0),
m_iIndependenceEliminateGoldenAgePercent(0),
m_iNumTimeZones(0),
m_iSeaZoneLand(0),
m_bFoundInOcean(false),
m_iIslandTerrain(NO_TERRAIN),
m_bIslandHills(false),
m_bNoInlandCities(false),
m_bPersonalUnion(false),
m_iPersonalUnionCivilization(NO_CIVILIZATION),
m_iPersonalUnionLeader(NO_LEADER),
m_iPersonalUnionRange(0),
m_iPersonalUnionMinRange(0),
m_bPersonalUnionPlayBoth(false),
m_bPersonalUnionShareGold(false),
m_bPersonalUnionShareBonuses(false),
m_bSplitEmpire(false),
m_bSplitSameArea(false),
m_bSplitColonyArea(false),
m_iSplitRange(0),
m_iSplitMinCities(0),
m_iSplitMaxColonies(-1),
m_bVassalLoyaltyAll(false),
m_bVassalNoIndependence(false),
m_iVassalLoyaltyAttitude(0),
m_bMultipleMasters(false),
m_iMaxMasters(-1),
m_iMastersTech(NO_TECH),
m_iMasterTradePercent(0),
m_bNoMasterUnhappiness(false),
m_iMasterHappiness(0),
m_iMasterHealth(0),
m_iMaxBonusMasters(-1),
m_bSubmissionBeforeWar(false),
m_iSubmissionPowerModifier(0),
m_bWonderReplica(false),
m_iWonderReplicaCostModifier(0),
m_bWonderReplicaDefeatedOnly(false),
m_iGreatPeoplePoolPercent(0),
m_iTechShare(0),
m_iTechShareAttitude(NO_ATTITUDE),
m_iTechShareMaxPerTurn(0),
m_iTributeDemandTurns(0),
m_iNonAggressionTurns(0),
m_bProvokeWar(false),
m_bHireWarIgnoreAttitude(false),
m_iHireWarPriceModifier(0),
m_iHireWarMaxCities(0),
m_iHireWarGarrison(0),
m_iHireWarTurns(0),
m_bHireWarTotal(false),
m_iMarriageTurns(0),
m_iMarriageAttitudeThreshold(NO_ATTITUDE),
m_iMarriageAttitudeChange(0),
m_iMarriageMinCities(0),
m_iMarriageMaxCities(0),
m_bMarriageExtinction(false),
m_iMarriageGarrison(0),
m_iPeaceTributeTurns(0),
m_iPeaceTributePayments(0),
m_iPeaceTributePopulation(0),
m_iPeaceTributeMinWarSuccess(0),
m_bJustWarDefense(false),
m_bJustWarRecovery(false),
m_bJustWarPunishment(false),
m_bJustWarNoWarWeariness(false),
m_bJustWarNoAttitudePenalty(false),
m_iGoldInterestPercent(0),
m_iGoldInterestMax(0),
m_iDebtTurns(0),
m_iPeaceAngerPerTurn(0),
m_iPeaceAngerDecayPerTurn(0),
m_iPeaceAngerMax(0),
m_iCultureRangeChange(0),
m_iCultureVictoryCities(0),
m_iCultureVictoryPercent(0),
m_iVictoryLandPercentChange(0),
m_iNewCityCultureLevel(NO_CULTURELEVEL),
m_iNewCityPopulation(0),
m_iOccupationTimeModifier(0),
m_iConquestCulturePercent(0),
m_iConquestBuildingSurviveModifier(0),
m_bNoConquestPopulationLoss(false),
m_bNoAutoRaze(false),
m_bConquestLearnUniqueUnits(false),
m_bConquestLearnUniqueBuildings(false),
m_bLearnFromVassals(false),
m_bStackUniques(false),
m_bConquestKnowledge(false),
m_bConquestTech(false),
m_bConquestTechFromBarbarians(false),
m_iConquestResearchPerPopulation(0),
m_iConquestResearchBuildingCostPercent(0),
m_iConquestResearchCulturePercent(0),
m_iDistantCityPlotHelp(0),
m_iCityFoundedTerrainRange(1),
m_iStateReligionHappiness(0),
m_iStateReligionHealth(0),
m_iStateReligionGreatPeopleRateModifier(0),
m_iStateReligionUnitProductionModifier(0),
m_iStateReligionBuildingProductionModifier(0),
m_iStateReligionFreeExperience(0),
m_iEnemyMoveCostInBorders(0),
m_iKnownTechCostModifier(0),
m_iKnownTechCostLimit(0),
m_iKnownTechCostUnknownModifier(0),
m_iIgnoreTechPrereqEras(0),
m_bConquestHeal(false),
m_bStackCityDefense(false),
m_bRevealWonderProduction(false),
m_bRevealWarPlans(false),
m_bRevealHiddenAttitude(false),
m_bLongCountCalendar(false),
m_bImprovementUpgradeUnworked(false),
m_bUnsettleGreatPeople(false),
m_bClaimLastReligion(false),
m_bIgnoreEvents(false),
m_bAvoidBadEvents(false),
m_iEventChanceChange(0),
m_bNoFirstEventDelay(false),
m_iEventChancePercent(0),
m_bBuyCities(false),
m_iDealCityValueModifier(0),
m_iDealGoldLimitModifier(0),
m_iDealGoldValueModifier(0),
m_bReexport(false),
m_bLendLease(false),
m_iLendLeaseResearchPercent(0),
m_iLendLeaseGoldPercent(0),
m_iLendLeaseAttitudeChange(0),
m_iLendLeaseAttitudeLimit(0),
m_bLendLeaseOpenBordersOnly(false),
m_bLendLeaseMilitaryOnly(false),
m_iGreatPeopleHurryGold(0),
m_iGreatPeopleHurryUnitClass(NO_UNITCLASS),
m_bNoCultureFlip(false),
m_bNoRevoltAndNoCultureFlip(false),
m_bInstantCultureFlip(false),
m_iCultureRevoltChance(0),
m_iNewWorldCityPopulation(0),
m_iOverseasCityPopulation(0),
m_iOverseasMaintenanceModifier(0),
m_iDistantTradeRouteModifier(0),
m_iEnemyAttritionInBorders(0),
m_iEnemyAttritionLimit(100),
m_bBorderWall(false),
m_iBorderWallGateEdges(0),
m_bOccupation(false),
m_iOccupationKeepTurns(0),
m_iOccupationUnheldTurns(0),
m_bOccupationRetakeOnEnter(false),
m_iFollowBorderRange(0),
m_iCommanderUnitClass(NO_UNITCLASS),
m_iCommanderMaxExperiencePerCombat(-1),
m_iCombatLevelPercent(0),
m_iMaxCombatLevel(-1),
m_bCombatLevelGreatGenerals(false),
m_bCombatLevelNoGreatGeneralUnit(false),
m_bCombatLevelAfterTactics(false),
m_bSiege(false),
m_iSiegeMaxGap(0),
m_iSiegeFoodPercent(0),
m_iSiegeSurrenderTurns(0),
m_iSiegeGarrisonDamage(0),
m_iSiegeGarrisonDamageLimit(0),
m_iAnarchyGoldenAgePercent(0),
m_iTechCostModifier(0),
m_iAttitudeChange(0),
m_iDenounceAttitudeChange(0),
m_iLiberationGreatGenerals(0),
m_iLiberationAttitudeChange(0),
m_iExcommunicationAttitude(NO_ATTITUDE),
m_iRouteMovementModifierInBorders(0),
m_iHappinessPerReligion(0),
m_paiCommercePerReligion(NULL),
m_paiCommercePercentPerReligion(NULL),
m_iExperiencePerReligion(0),
m_iGreatPeopleRatePerReligion(0),
m_pabSpecialBuildingNotRequired(NULL),
m_bNoCorporationCompetition(false),
m_bOtherReligionsToCapital(false),
m_bNoForeignCultureAnger(false),
m_bNoStateReligion(false),
m_bNaturalSpreadIntoOwnCities(false),
m_bNaturalSpreadStateReligion(false),
m_iNaturalSpreadMaxReligions(-1),
m_iNaturalSpreadChancePercent(0),
m_iWonderGreatPeopleTurns(0),
m_iWonderProductionCulturePercent(0),
m_paiWorldWonderCommerceChange(NULL),
m_paiGlobalWorldWonderCommerceChange(NULL),
m_iEnemyWarWearinessModifier(0),
m_bConquestStateReligion(false),
m_pabConquestReligionBuilding(NULL),
m_pabNoTechCivic(NULL),
m_pabNoAnarchyCivic(NULL),
m_iMaxNationalWondersPerCity(0),
m_iMaxNationalWondersPerCityForOCC(0),
m_bHumanCanBeVassal(false),
m_bBasicTrait(false),
m_bGainTraitOnCapitalCapture(false),
m_bGainTraitsOnElimination(false),
m_bRandomBasicTraits(false),
m_iRandomBasicTraitTurns(0),
m_iRandomBasicTraitCount(0),
m_bGainTraitsOnFriendly(false),
m_bGainTraitsOnFriendlyAll(false),
m_iMaxExperienceAfterUpgrade(0),
m_bUpgradeKeepMoves(false),
m_bUpgradeWithoutMoves(false),
m_iExpOutsideBordersChange(0),
m_iWeLoveTheKingChance(0),
m_paiHappyYieldPercent(NULL),
m_paiHappyCommercePercent(NULL),
m_paiHealthyYieldPercent(NULL),
m_paiHealthyCommercePercent(NULL),
m_pabRevealBonus(NULL),
m_pabLockedImprovement(NULL),
m_pabNoTechProcess(NULL),
m_bNoConscriptExperiencePenalty(false),
m_pabFreeTech(NULL),
m_paiYieldChange(NULL),
m_iHealthPerReligion(0),
m_paiYieldPerReligion(NULL),
m_paiWorldWonderYieldChange(NULL),
m_paiGlobalWorldWonderYieldChange(NULL),
m_paiSpecialistExtraYield(NULL),
m_iNonStateReligionHappiness(0),
m_pabTerrainTrade(NULL),
m_paiCommerceHappiness(NULL),
m_paiCommerceHealth(NULL),
m_iBaseFreeUnits(0),
m_iBaseFreeMilitaryUnits(0),
m_iFreeUnitsPopulationPercent(0),
m_iFreeMilitaryUnitsPopulationPercent(0),
m_iGoldPerUnit(0),
m_iGoldPerMilitaryUnit(0),
m_iNonMilitaryProductionModifier(0),
m_iUnitUpkeepModifier(0),
m_iUnitSupplyModifier(0),
m_iCorporationMaintenanceModifier(0),
m_iMaintenanceModifier(0),
m_iMaxConscript(0),
m_iConscriptPopulationModifier(0),
m_iConscriptMinCityPopulationChange(0),
m_iConscriptMinCulturePercentChange(0),
m_iConscriptPopAngerChange(0),
m_iConscriptAngerLengthPercent(0),
m_bMilitaryFoodProduction(false),
m_iHealRateChange(0),
m_iLargestCityHappiness(0),
m_iHappyPerMilitaryUnit(0),
m_iFoodKept(0),
m_iFoodSharingPercent(0),
m_iFoodSharingCappedPercent(0),
m_iFoodSharingDeliveryBonus(0),
m_bNoUnhealthyPopulation(false),
m_bBuildingOnlyHealthy(false),
m_iCoastalTradeRoutes(0),
m_iTradeRouteModifier(0),
m_iForeignTradeRouteModifier(0),
m_iTradeRouteCulturePercent(0),
m_iTradeRouteCultureToCapitalPercent(0),
m_bKeepTradeRoutesDuringWar(false),
m_bTransitTrade(false),
m_iTransitTradeRoutePercent(0),
m_iTransitTradeMaxGold(-1),
m_bTransitTradeSupplyBonuses(false),
m_iTransitTradeMaxBonuses(-1),
m_bIncomingTradeRoutesPreferred(false),
m_iIncomingTradeRoutePercent(0),
m_iIncomingTradeMaxGold(-1),
m_bActionProgressScreen(false),
m_iAllCityDefense(0),
m_iBombardDefense(0),
m_iEspionageDefense(0),
m_bStockEspionageBeforeContact(false),
m_bOverseasByLandmass(false),
m_bNewCityStateReligion(false),
m_paiExtraYieldThreshold(NULL),
m_paiYieldModifier(NULL),
m_paiSpecialistExtraCommerce(NULL),
m_paiUnitCombatFreeExperience(NULL),
m_paiUnitCombatProductionModifier(NULL),
m_paiUnitCombatUpgradeDiscount(NULL),
m_pabUpgradeAnywhereUnitCombat(NULL),
m_pabUpgradeAnywhereExcludeEnemy(NULL),
m_paiRiverPlotYieldChange(NULL),
m_paiRiverEdgeYieldPercent(NULL),
m_iLongAqueductRange(0),
m_iLongAqueductBuildingClass(NO_BUILDINGCLASS),
m_iLongAqueductHealthPerPlot(0),
m_bLongAqueductFreshWater(false),
m_paiLongAqueductPlotYieldChange(NULL),
m_paiLakePlotYieldChange(NULL),
m_paiLakePlotYieldChangePerEra(NULL),
m_paiAngryYieldChange(NULL),
m_paiAngryCommerceChange(NULL),
m_paiUnhealthyYieldChange(NULL),
m_paiUnhealthyCommerceChange(NULL),
m_paiTradeYieldModifier(NULL),
m_paiCommerceChange(NULL),
m_paiCommerceModifier(NULL),
m_pabFreePromotionUnitCombat(NULL),
m_pabFreePromotion(NULL),
m_pabMaintainFeatures(NULL),
m_paiFeatureRoute(NULL),
m_bIgnoreBuildingObsolescence(false),
m_pabNoObsoleteBuildingClass(NULL),
m_pabNoObsoleteSpecialBuilding(NULL),
m_bIgnoreBonusObsolescence(false),
m_pabNoObsoleteBonus(NULL),
m_iFeatureProductionModifier(0),
m_iAnarchyModifier(0),
m_iHurryAngerModifier(0),
m_iAirUnitCapacity(0),
m_iAirlift(0),
m_iAirliftRange(0),
m_bAirliftNoOcean(false),
m_iAirliftOceanTech(NO_TECH),
m_bAllowsNukes(false),
m_bNukeImmuneBuildings(false),
m_paiGlobalSeaPlotYieldChange(NULL),
m_iGlobalSpaceProductionModifier(0),
m_iLaunchDelayPercent(0),
m_iLaunchSuccessChange(0)
{
	int iI;

	for (iI = 0; iI < NUM_TRAIT_ABILITY_TYPES; iI++)
	{
		m_abAbility[iI] = false;
	}
	for (iI = 0; iI < NUM_TRAIT_CIVIC_RULE_TYPES; iI++)
	{
		m_abCivicRule[iI] = false;
	}
	for (iI = 0; iI < NUM_TRAIT_RULE_TYPES; iI++)
	{
		m_aiRuleChanges[iI] = 0;
	}
	for (iI = 0; iI < NUM_DOMAIN_TYPES; iI++)
	{
		m_aiDomainExtraMoves[iI] = 0;
	}
	for (iI = 0; iI < NUM_COMMERCE_TYPES; iI++)
	{
		m_abCommerceFlexible[iI] = false;
	}
}

//------------------------------------------------------------------------------------------------------
//
//  FUNCTION:   ~CvTraitInfo()
//
//  PURPOSE :   Default destructor
//
//------------------------------------------------------------------------------------------------------
CvTraitInfo::~CvTraitInfo()
{
	SAFE_DELETE_ARRAY(m_paiExtraYieldThreshold);
	SAFE_DELETE_ARRAY(m_paiTradeYieldModifier);
	SAFE_DELETE_ARRAY(m_paiCommerceChange);
	SAFE_DELETE_ARRAY(m_paiCommerceModifier);
	SAFE_DELETE_ARRAY(m_paiYieldModifier);
	SAFE_DELETE_ARRAY(m_paiGlobalSeaPlotYieldChange);
	SAFE_DELETE_ARRAY(m_paiSpecialistExtraCommerce);
	SAFE_DELETE_ARRAY(m_paiUnitCombatFreeExperience);
	SAFE_DELETE_ARRAY(m_paiUnitCombatProductionModifier);
	SAFE_DELETE_ARRAY(m_paiUnitCombatUpgradeDiscount);
	SAFE_DELETE_ARRAY(m_pabUpgradeAnywhereUnitCombat);
	SAFE_DELETE_ARRAY(m_pabUpgradeAnywhereExcludeEnemy);
	SAFE_DELETE_ARRAY(m_paiRiverPlotYieldChange);
	SAFE_DELETE_ARRAY(m_paiRiverEdgeYieldPercent);
	SAFE_DELETE_ARRAY(m_paiLongAqueductPlotYieldChange);
	SAFE_DELETE_ARRAY(m_paiLakePlotYieldChange);
	SAFE_DELETE_ARRAY(m_paiLakePlotYieldChangePerEra);
	SAFE_DELETE_ARRAY(m_paiAngryYieldChange);
	SAFE_DELETE_ARRAY(m_paiAngryCommerceChange);
	SAFE_DELETE_ARRAY(m_paiUnhealthyYieldChange);
	SAFE_DELETE_ARRAY(m_paiUnhealthyCommerceChange);
	SAFE_DELETE_ARRAY(m_pabFreePromotionUnitCombat);
	SAFE_DELETE_ARRAY(m_pabFreePromotion);
	SAFE_DELETE_ARRAY(m_pabMaintainFeatures);
	SAFE_DELETE_ARRAY(m_paiFeatureRoute);
	SAFE_DELETE_ARRAY(m_pabNoObsoleteBuildingClass);
	SAFE_DELETE_ARRAY(m_pabNoObsoleteSpecialBuilding);
	SAFE_DELETE_ARRAY(m_pabNoObsoleteBonus);
	SAFE_DELETE_ARRAY(m_piStartBiasTerrains);
	SAFE_DELETE_ARRAY(m_piStartBiasFeatures);
	SAFE_DELETE_ARRAY(m_piStartBiasBonuses);
	SAFE_DELETE_ARRAY(m_pabNoTechCivic);
	SAFE_DELETE_ARRAY(m_pabNoAnarchyCivic);
	SAFE_DELETE_ARRAY(m_pabConquestReligionBuilding);
	SAFE_DELETE_ARRAY(m_paiHappyYieldPercent);
	SAFE_DELETE_ARRAY(m_paiHappyCommercePercent);
	SAFE_DELETE_ARRAY(m_paiHealthyYieldPercent);
	SAFE_DELETE_ARRAY(m_paiHealthyCommercePercent);
	SAFE_DELETE_ARRAY(m_pabRevealBonus);
	SAFE_DELETE_ARRAY(m_pabLockedImprovement);
	SAFE_DELETE_ARRAY(m_pabNoTechProcess);
	SAFE_DELETE_ARRAY(m_pabFreeTech);
	SAFE_DELETE_ARRAY(m_paiYieldChange);
	SAFE_DELETE_ARRAY(m_paiCommerceHappiness);
	SAFE_DELETE_ARRAY(m_pabTerrainTrade);
	SAFE_DELETE_ARRAY(m_paiCommerceHealth);
	SAFE_DELETE_ARRAY(m_paiYieldPerReligion);
	SAFE_DELETE_ARRAY(m_paiWorldWonderYieldChange);
	SAFE_DELETE_ARRAY(m_paiGlobalWorldWonderYieldChange);
	SAFE_DELETE_ARRAY(m_paiSpecialistExtraYield);
	SAFE_DELETE_ARRAY(m_paiCommercePerReligion);
	SAFE_DELETE_ARRAY(m_paiCommercePercentPerReligion);
	SAFE_DELETE_ARRAY(m_pabSpecialBuildingNotRequired);
	SAFE_DELETE_ARRAY(m_paiWorldWonderCommerceChange);
	SAFE_DELETE_ARRAY(m_paiGlobalWorldWonderCommerceChange);
}

int CvTraitInfo::getHealth() const									
{
	return m_iHealth; 
}

int CvTraitInfo::getHappiness() const									
{
	return m_iHappiness; 
}

int CvTraitInfo::getMaxAnarchy() const							
{
	return m_iMaxAnarchy; 
}

int CvTraitInfo::getUpkeepModifier() const					
{
	return m_iUpkeepModifier; 
}

int CvTraitInfo::getLevelExperienceModifier() const					
{
	return m_iLevelExperienceModifier; 
}

int CvTraitInfo::getGreatPeopleRateModifier() const	
{
	return m_iGreatPeopleRateModifier; 
}

int CvTraitInfo::getGreatGeneralRateModifier() const	
{
	return m_iGreatGeneralRateModifier; 
}

int CvTraitInfo::getDomesticGreatGeneralRateModifier() const	
{
	return m_iDomesticGreatGeneralRateModifier; 
}

int CvTraitInfo::getMaxGlobalBuildingProductionModifier() const	
{
	return m_iMaxGlobalBuildingProductionModifier; 
}

int CvTraitInfo::getMaxTeamBuildingProductionModifier() const		
{
	return m_iMaxTeamBuildingProductionModifier; 
}

int CvTraitInfo::getMaxPlayerBuildingProductionModifier() const	
{
	return m_iMaxPlayerBuildingProductionModifier; 
}

int CvTraitInfo::getWorkerSpeedModifier() const
{
	return m_iWorkerSpeedModifier;
}

int CvTraitInfo::getFreeExperience() const
{
	return m_iFreeExperience;
}

int CvTraitInfo::getMilitaryProductionModifier() const
{
	return m_iMilitaryProductionModifier;
}

int CvTraitInfo::getImprovementUpgradeRateModifier() const
{
	return m_iImprovementUpgradeRateModifier;
}

int CvTraitInfo::getDistanceMaintenanceModifier() const
{
	return m_iDistanceMaintenanceModifier;
}

int CvTraitInfo::getNumCitiesMaintenanceModifier() const
{
	return m_iNumCitiesMaintenanceModifier;
}

int CvTraitInfo::getWarWearinessModifier() const
{
	return m_iWarWearinessModifier;
}

int CvTraitInfo::getFreeSpecialist() const
{
	return m_iFreeSpecialist;
}

int CvTraitInfo::getTradeRoutes() const
{
	return m_iTradeRoutes;
}

int CvTraitInfo::getExpInBorderModifier() const
{
	return m_iExpInBorderModifier;
}

int CvTraitInfo::getCityRadiusChange() const
{
	return m_iCityRadiusChange;
}

// The culture level a city needs for iCityRadiusChange (added by Trait Workshop; NO_CULTURELEVEL: any city)
int CvTraitInfo::getCityRadiusCultureLevel() const
{
	return m_iCityRadiusCultureLevel;
}

// The most cities the player can found (added by Trait Workshop). Both 0: no limit
int CvTraitInfo::getMaxCities() const
{
	return m_iMaxCities;
}

// Percent of iTargetNumCities of the map size (CIV4WorldInfo.xml), added to iMaxCities
int CvTraitInfo::getMaxCitiesPercent() const
{
	return m_iMaxCitiesPercent;
}

// The city limit of the trait on the map size: iMaxCities + iMaxCitiesPercent of iTargetNumCities, at least 1.
// -1: the trait has no limit. Without a map size (NO_WORLDSIZE), only iMaxCities.
int CvTraitInfo::getMaxCitiesLimit(WorldSizeTypes eWorldSize) const
{
	int iLimit;

	if (m_iMaxCities <= 0 && m_iMaxCitiesPercent <= 0)	// -1 as 0
	{
		return -1;
	}

	iLimit = std::max(0, m_iMaxCities);
	if (m_iMaxCitiesPercent != 0 && eWorldSize != NO_WORLDSIZE)
	{
		iLimit += (m_iMaxCitiesPercent * GC.getWorldInfo(eWorldSize).getTargetNumCities()) / 100;
	}

	return std::max(1, iLimit);
}

// bOneCityChallenge (added by Trait Workshop): the player plays the One-City Challenge, AI or human, whatever the game option
// (CvPlayer::isOneCityChallenge)
bool CvTraitInfo::isOneCityChallenge() const
{
	return m_bOneCityChallenge;
}

int CvTraitInfo::getSummonDuration() const
{
	return m_iSummonDuration;
}

// Golden age length % (the building tag of the same name; applied once in CvPlayer::init)
int CvTraitInfo::getGoldenAgeModifier() const
{
	return m_iGoldenAgeModifier;
}

// Great people rate % during golden ages
int CvTraitInfo::getGoldenAgeGreatPeopleRateModifier() const
{
	return m_iGoldenAgeGreatPeopleRateModifier;
}

// BonusCountYields (added by Trait Workshop): yields in every city for each copy of the bonus it has, in 1/100
int CvTraitInfo::getBonusCountYield(int iBonus, int iYield) const
{
	FAssertMsg(iBonus < GC.getNumBonusInfos(), "Index out of bounds");
	FAssertMsg(iYield < NUM_YIELD_TYPES, "Index out of bounds");

	if ((iBonus < 0) || (iBonus >= (int)m_aaiBonusCountYield.size()) || (iYield < 0) || (iYield >= NUM_YIELD_TYPES))
	{
		return 0;
	}

	return m_aaiBonusCountYield[iBonus][iYield];
}

bool CvTraitInfo::isAnyBonusCountYield() const
{
	return !m_aaiBonusCountYield.empty();
}

// RelocateWaterRanges (added by Trait Workshop): the water plots a moving city can cross with the tech
int CvTraitInfo::getRelocateWaterPlots(int iTech) const
{
	FAssertMsg(iTech < GC.getNumTechInfos(), "Index out of bounds");

	if ((iTech < 0) || (iTech >= (int)m_aiRelocateWaterPlots.size()))
	{
		return 0;
	}

	return m_aiRelocateWaterPlots[iTech];
}

// Yields of the plots with the bonus in the territory of the player (BonusYieldChanges)
int CvTraitInfo::getBonusYieldChange(int iBonus, int iYield) const
{
	FAssertMsg(iBonus < GC.getNumBonusInfos(), "Index out of bounds");
	FAssertMsg(iBonus > -1, "Index out of bounds");
	FAssertMsg(iYield < NUM_YIELD_TYPES, "Index out of bounds");
	FAssertMsg(iYield > -1, "Index out of bounds");
	if ((iBonus < 0) || (iBonus >= (int)m_aaiBonusYieldChange.size()) || (iYield < 0) || (iYield >= NUM_YIELD_TYPES))
	{
		return 0;
	}
	return m_aaiBonusYieldChange[iBonus][iYield];
}

// Production % of the buildings the capital has, in the other cities
int CvTraitInfo::getCapitalBuildingProductionModifier() const
{
	return m_iCapitalBuildingProductionModifier;
}

// Gold % from pillaging improvements
int CvTraitInfo::getPillageGoldModifier() const
{
	return m_iPillageGoldModifier;
}

// Conquest/iGoldModifier: gold % from conquering cities
int CvTraitInfo::getCityCaptureGoldModifier() const
{
	return m_iCityCaptureGoldModifier;
}

// Production cost % of all units (added by Trait Workshop, as in ex's CivGoldEmpires)
int CvTraitInfo::getUnitCostModifier() const
{
	return m_iUnitCostModifier;
}

// Production cost % of all buildings (added by Trait Workshop, as in ex's CivGoldEmpires)
int CvTraitInfo::getBuildingCostModifier() const
{
	return m_iBuildingCostModifier;
}

// The units of other teams cannot pillage in the territory of the player (added by Trait Workshop, as in ex's CivGoldEmpires)
// Added to MIN_CITY_RANGE for the cities of the player (added by Trait Workshop)
int CvTraitInfo::getMinCityRangeChange() const
{
	return m_iMinCityRangeChange;
}

// The player can found cities in the territory of other players (added by Trait Workshop)
bool CvTraitInfo::isFoundInForeignTerritory() const
{
	return m_bFoundInForeignTerritory;
}

// SeaCities (added by Trait Workshop): cities in the ocean, on an island of IslandTerrain (a hill with bIslandHills) that rises for them, and
// no new cities on land without a coast. See CvSeaCities.cpp
bool CvTraitInfo::isFoundInOcean() const
{
	return m_bFoundInOcean;
}

int CvTraitInfo::getIslandTerrain() const
{
	return m_iIslandTerrain;
}

bool CvTraitInfo::isIslandHills() const
{
	return m_bIslandHills;
}

bool CvTraitInfo::isNoInlandCities() const
{
	return m_bNoInlandCities;
}

// Global warming does nothing on the plots of the player (added by Trait Workshop)
bool CvTraitInfo::isNoGlobalWarmingInBorders() const
{
	return m_bNoGlobalWarmingInBorders;
}

// Added to the chance (%) of the missionaries and the executives of the player (added by Trait Workshop)
int CvTraitInfo::getReligionSpreadChange() const
{
	return m_iReligionSpreadChange;
}

int CvTraitInfo::getCorporationSpreadChange() const
{
	return m_iCorporationSpreadChange;
}

// iLandMovesChange / iSeaMovesChange (added by Trait Workshop): added to the moves of the land and sea units of the player
int CvTraitInfo::getLandMovesChange() const
{
	return m_iLandMovesChange;
}

int CvTraitInfo::getSeaMovesChange() const
{
	return m_iSeaMovesChange;
}

// Added to the moves of the land and sea units of the player during a golden age (added by Trait Workshop)
int CvTraitInfo::getGoldenAgeLandMovesChange() const
{
	return m_iGoldenAgeLandMovesChange;
}

int CvTraitInfo::getGoldenAgeSeaMovesChange() const
{
	return m_iGoldenAgeSeaMovesChange;
}

// iGoldenAgeUnitsChange (added by Trait Workshop): added to the great people needed for a golden age (at least 1,
// CvPlayer::unitsRequiredForGoldenAge)
int CvTraitInfo::getGoldenAgeUnitsChange() const
{
	return m_iGoldenAgeUnitsChange;
}

// GoldenAgeUnitClasses (added by Trait Workshop): the units of these classes can start a golden age like great people
// (CvUnit::isGoldenAge). Each unit type counts as another kind of great person
int CvTraitInfo::getNumGoldenAgeUnitClasses() const
{
	return (int)m_aiGoldenAgeUnitClasses.size();
}

int CvTraitInfo::getGoldenAgeUnitClass(int i) const
{
	return (i > -1 && i < getNumGoldenAgeUnitClasses()) ? m_aiGoldenAgeUnitClasses[i] : NO_UNITCLASS;
}

bool CvTraitInfo::isGoldenAgeUnitClass(int iUnitClass) const
{
	return (std::find(m_aiGoldenAgeUnitClasses.begin(), m_aiGoldenAgeUnitClasses.end(), iUnitClass) != m_aiGoldenAgeUnitClasses.end());
}

// iInflationModifier (added by Trait Workshop): % of the inflation rate of the player, like the event tag (-50: half,
// CvPlayer::calculateInflationRate)
int CvTraitInfo::getInflationModifier() const
{
	return m_iInflationModifier;
}

// The ships of the player enter forts and cities that do not touch water (added by Trait Workshop)
bool CvTraitInfo::isInlandCanals() const
{
	return m_bInlandCanals;
}

// StartBias of the trait (added by Trait Workshop), as the civilizations: iCoastal, iRiver, iLake, Latitudes, Terrains, Features, BonusBiases
int CvTraitInfo::getStartBiasCoastal() const
{
	return m_iStartBiasCoastal;
}

int CvTraitInfo::getStartBiasRiver() const
{
	return m_iStartBiasRiver;
}

int CvTraitInfo::getStartBiasLake() const
{
	return m_iStartBiasLake;
}

const std::vector<StartBiasLatitude>& CvTraitInfo::getStartBiasLatitudes() const
{
	return m_aStartBiasLatitudes;
}

int CvTraitInfo::getNumStartBiasLatitudes() const
{
	return (int)m_aStartBiasLatitudes.size();
}

int CvTraitInfo::getStartBiasLatitudeMin(int i) const
{
	return (i > -1 && i < getNumStartBiasLatitudes()) ? m_aStartBiasLatitudes[i].iMin : 0;
}

int CvTraitInfo::getStartBiasLatitudeMax(int i) const
{
	return (i > -1 && i < getNumStartBiasLatitudes()) ? m_aStartBiasLatitudes[i].iMax : 0;
}

int CvTraitInfo::getStartBiasLatitudePercent(int i) const
{
	return (i > -1 && i < getNumStartBiasLatitudes()) ? m_aStartBiasLatitudes[i].iPercent : 0;
}

int CvTraitInfo::getStartBiasTerrain(int i) const
{
	return (m_piStartBiasTerrains != NULL && i > -1 && i < GC.getNumTerrainInfos()) ? m_piStartBiasTerrains[i] : 0;
}

int CvTraitInfo::getStartBiasFeature(int i) const
{
	return (m_piStartBiasFeatures != NULL && i > -1 && i < GC.getNumFeatureInfos()) ? m_piStartBiasFeatures[i] : 0;
}

int CvTraitInfo::getStartBiasBonus(int i) const
{
	return (m_piStartBiasBonuses != NULL && i > -1 && i < GC.getNumBonusInfos()) ? m_piStartBiasBonuses[i] : 0;
}

// StartBias/SeaStart (added by Trait Workshop): the player starts at sea (CvPlayer::moveStartingPlotToSea) with its starting units on ships
// of the class ShipUnitClass (CvPlayer::loadSeaStartUnits)
bool CvTraitInfo::isSeaStart() const
{
	return m_bSeaStart;
}

// StartBias/SeaStart/ShipUnitClass: NO_UNITCLASS without SeaStart or for NONE (no ships)
int CvTraitInfo::getSeaStartUnitClass() const
{
	return m_iSeaStartUnitClass;
}

// StartBias/SeaStart/iMinLandDistance, iMaxLandDistance: the plots between the start in the ocean and the nearest land
int CvTraitInfo::getSeaStartMinLandDistance() const
{
	return m_iSeaStartMinLandDistance;
}

int CvTraitInfo::getSeaStartMaxLandDistance() const
{
	return m_iSeaStartMaxLandDistance;
}

// MapWrap/bWrapX, bWrapY (added by Trait Workshop): the map connects its east and west edges / its north and south edges when a player
// starts with the trait (CvGame::isMapWrapInGame, used by CvMap::reset), or while a living player has it after gaining it
// during the game (CvMap::updateTraitWrap)
bool CvTraitInfo::isWrapX() const
{
	return m_bWrapX;
}

bool CvTraitInfo::isWrapY() const
{
	return m_bWrapY;
}

// MapWrap/bMeltIce (added by Trait Workshop): while the trait connects an edge the map was not made with (bWrapX, bWrapY), the
// ice of the map melts; it comes back when no such trait of a living player connects one (CvMap::updateTraitWrap,
// setIceMelted)
bool CvTraitInfo::isMeltIce() const
{
	return m_bMeltIce;
}

bool CvTraitInfo::isMeltIceX() const
{
	return m_bMeltIce && m_bWrapX;
}

bool CvTraitInfo::isMeltIceY() const
{
	return m_bMeltIce && m_bWrapY;
}

// MapWrap/bOwnerWrapX, bOwnerWrapY (added by Trait Workshop): the units of the player cross the east and west edges / the north and
// south edges of the map, which stay disconnected for everything else and everyone else (CvMap::updateUnitsWrap)
bool CvTraitInfo::isUnitsWrapX() const
{
	return m_bUnitsWrapX;
}

bool CvTraitInfo::isUnitsWrapY() const
{
	return m_bUnitsWrapY;
}

// MapWrap/bNoWrapX, bNoWrapY (added by Trait Workshop): the east and west edges / the north and south edges of the map are not
// connected, for everyone, when a player starts with the trait (CvMap::reset) or has it later (CvMap::updateTraitWrap). The map
// does not wrap again when the player dies
bool CvTraitInfo::isNoWrapX() const
{
	return m_bNoWrapX;
}

bool CvTraitInfo::isNoWrapY() const
{
	return m_bNoWrapY;
}

bool CvTraitInfo::isAnyMapWrap() const
{
	return m_bWrapX || m_bWrapY || m_bUnitsWrapX || m_bUnitsWrapY || m_bNoWrapX || m_bNoWrapY;
}

// iDistantCityPlotHelp (added by Trait Workshop): the help of a plot, with a settler selected, tells whether a city there
// would be distant from the capital (CvHookUtils.isDistantCity with this distance)
int CvTraitInfo::getDistantCityPlotHelp() const
{
	return m_iDistantCityPlotHelp;
}

// CityFoundedTerrains (added by Trait Workshop): the terrain around a new city changes (CvPlayer::changeFoundedTerrains)
int CvTraitInfo::getCityFoundedTerrainRange() const
{
	return m_iCityFoundedTerrainRange;
}

int CvTraitInfo::getNumCityFoundedTerrains() const
{
	return (int)m_aiCityFoundedTerrainFrom.size();
}

int CvTraitInfo::getCityFoundedTerrainFrom(int i) const
{
	return (i > -1 && i < getNumCityFoundedTerrains()) ? m_aiCityFoundedTerrainFrom[i] : NO_TERRAIN;
}

int CvTraitInfo::getCityFoundedTerrainTo(int i) const
{
	return (i > -1 && i < getNumCityFoundedTerrains()) ? m_aiCityFoundedTerrainTo[i] : NO_TERRAIN;
}

bool CvTraitInfo::isAnyCityFoundedTerrain() const
{
	return !m_aiCityFoundedTerrainFrom.empty();
}

int CvTraitInfo::getCityFoundedTerrainChange(int iTerrain) const
{
	int iI;

	for (iI = 0; iI < getNumCityFoundedTerrains(); iI++)
	{
		if (m_aiCityFoundedTerrainFrom[iI] == iTerrain)
		{
			return m_aiCityFoundedTerrainTo[iI];
		}
	}

	return NO_TERRAIN;
}

// CityFoundedUnits (added by Trait Workshop): units the player gets in each city it founds
int CvTraitInfo::getNumCityFoundedUnits() const
{
	return (int)m_aiCityFoundedUnitClasses.size();
}

int CvTraitInfo::getCityFoundedUnitClass(int i) const
{
	return (i > -1 && i < getNumCityFoundedUnits()) ? m_aiCityFoundedUnitClasses[i] : NO_UNITCLASS;
}

int CvTraitInfo::getCityFoundedUnitNum(int i) const
{
	return (i > -1 && i < getNumCityFoundedUnits()) ? m_aiCityFoundedUnitNums[i] : 0;
}

// CityCondition of the item: the founded city must meet it
const CityCondition& CvTraitInfo::getCityFoundedUnitCondition(int i) const
{
	FAssertMsg(i < getNumCityFoundedUnits(), "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return m_aCityFoundedUnitConditions[i];
}

// FoundingVassal (added by Trait Workshop): when the player founds its first city, an AI civilization joins the game near it,
// with settlers and defenders, and joins the team of the player or becomes its vassal (CvPlayer::doFoundingVassal)
bool CvTraitInfo::isFoundingVassal() const
{
	return m_bFoundingVassal;
}

int CvTraitInfo::getFoundingVassalCivilization() const
{
	return m_iFoundingVassalCivilization;
}

int CvTraitInfo::getFoundingVassalLeader() const
{
	return m_iFoundingVassalLeader;
}

int CvTraitInfo::getFoundingVassalHandicap() const
{
	return m_iFoundingVassalHandicap;
}

// FoundingVassal/iRange: the AI starts within this distance of the first city
int CvTraitInfo::getFoundingVassalRange() const
{
	return m_iFoundingVassalRange;
}

// FoundingVassal/bTechCostMember (added by Trait Workshop): the joined AI counts as a member of the team for the research cost
// (TECH_COST_EXTRA_TEAM_MEMBER_MODIFIER, CvTeam::getResearchCost), as in any permanent alliance
bool CvTraitInfo::isFoundingVassalTechCostMember() const
{
	return m_bFoundingVassalTechCostMember;
}

// FoundingVassal/bVassalState (added by Trait Workshop): the AI becomes a vassal, a team of its own with the rules of a colony
// (CvPlayer::getParent), instead of a member of the team
bool CvTraitInfo::isFoundingVassalState() const
{
	return m_bFoundingVassalState;
}

// FoundingVassal/CivilizationTypes (added by Trait Workshop): the civilization is chosen at random among these (the ones no player
// uses) when CivilizationType is not set or is used
int CvTraitInfo::getNumFoundingVassalCivilizations() const
{
	return (int)m_aiFoundingVassalCivilizations.size();
}

int CvTraitInfo::getFoundingVassalCivilizations(int i) const
{
	FAssertMsg(i >= 0 && i < getNumFoundingVassalCivilizations(), "Index out of bounds");
	return m_aiFoundingVassalCivilizations[i];
}

const std::vector<int>& CvTraitInfo::getFoundingVassalCivilizationsVector() const
{
	return m_aiFoundingVassalCivilizations;
}

// FoundingOverlord (added by Trait Workshop): when the player founds its first city, an AI civilization joins the game far away
// and the player becomes its vassal (a vassal agreement). Leaving it means war, and winning that war of independence gives a
// golden age (CvPlayer::doFoundingOverlord, CvPlayer::endIndependenceWar)
bool CvTraitInfo::isFoundingOverlord() const
{
	return m_bFoundingOverlord;
}

int CvTraitInfo::getFoundingOverlordCivilization() const
{
	return m_iFoundingOverlordCivilization;
}

int CvTraitInfo::getFoundingOverlordLeader() const
{
	return m_iFoundingOverlordLeader;
}

int CvTraitInfo::getFoundingOverlordHandicap() const
{
	return m_iFoundingOverlordHandicap;
}

int CvTraitInfo::getNumFoundingOverlordCivilizations() const
{
	return (int)m_aiFoundingOverlordCivilizations.size();
}

int CvTraitInfo::getFoundingOverlordCivilizations(int i) const
{
	FAssertMsg(i >= 0 && i < getNumFoundingOverlordCivilizations(), "Index out of bounds");
	return m_aiFoundingOverlordCivilizations[i];
}

const std::vector<int>& CvTraitInfo::getFoundingOverlordCivilizationsVector() const
{
	return m_aiFoundingOverlordCivilizations;
}

// PersonalUnion (added by Trait Workshop): when the player founds its first city, a second civilization joins its team, iMinRange to
// iRange plots away, and the player rules both (CvPersonalUnion.cpp)
bool CvTraitInfo::isPersonalUnion() const
{
	return m_bPersonalUnion;
}

int CvTraitInfo::getPersonalUnionCivilization() const
{
	return m_iPersonalUnionCivilization;
}

int CvTraitInfo::getPersonalUnionLeader() const
{
	return m_iPersonalUnionLeader;
}

int CvTraitInfo::getPersonalUnionRange() const
{
	return m_iPersonalUnionRange;
}

int CvTraitInfo::getPersonalUnionMinRange() const
{
	return m_iPersonalUnionMinRange;
}

// PersonalUnion/bPlayBoth: a human also plays the turns of the second civilization, in a single player game
bool CvTraitInfo::isPersonalUnionPlayBoth() const
{
	return m_bPersonalUnionPlayBoth;
}

// PersonalUnion/bShareGold, bShareBonuses: while a trade network connects the two capitals
bool CvTraitInfo::isPersonalUnionShareGold() const
{
	return m_bPersonalUnionShareGold;
}

bool CvTraitInfo::isPersonalUnionShareBonuses() const
{
	return m_bPersonalUnionShareBonuses;
}

// SplitEmpire (added by Trait Workshop): the player can grant independence to a city it chooses, with its cities within iRange
// (bSameArea), and to several colonies on one landmass (bColonyArea). See CvSplitEmpire.cpp
bool CvTraitInfo::isSplitEmpire() const
{
	return m_bSplitEmpire;
}

bool CvTraitInfo::isSplitSameArea() const
{
	return m_bSplitSameArea;
}

bool CvTraitInfo::isSplitColonyArea() const
{
	return m_bSplitColonyArea;
}

int CvTraitInfo::getSplitRange() const
{
	return m_iSplitRange;
}

int CvTraitInfo::getSplitMinCities() const
{
	return m_iSplitMinCities;
}

int CvTraitInfo::getSplitMaxColonies() const
{
	return m_iSplitMaxColonies;
}

// SplitEmpire/CivilizationTypes (added by Trait Workshop): the civilizations that the first colonies of the player become. They
// need not be in the selection screen (CvPlayer::getSplitCivLeaders)
const std::vector<int>& CvTraitInfo::getSplitCivilizationsVector() const
{
	return m_aiSplitCivilizations;
}

int CvTraitInfo::getNumSplitCivilizations() const
{
	return (int)m_aiSplitCivilizations.size();
}

int CvTraitInfo::getSplitCivilization(int i) const
{
	return (i >= 0 && i < getNumSplitCivilizations()) ? m_aiSplitCivilizations[i] : -1;
}

// VassalLoyalty (added by Trait Workshop): the vassals of the player cannot leave by themselves (bNoIndependence) or like it
// better (iAttitude), all of them (bAllVassals) or its colonies. See CvSplitEmpire.cpp
bool CvTraitInfo::isVassalLoyaltyAll() const
{
	return m_bVassalLoyaltyAll;
}

bool CvTraitInfo::isVassalNoIndependence() const
{
	return m_bVassalNoIndependence;
}

int CvTraitInfo::getVassalLoyaltyAttitude() const
{
	return m_iVassalLoyaltyAttitude;
}

// MultipleMasters (added by Trait Workshop): the player can be the vassal of several teams at once, and gets something for each of them.
// See CvMultipleMasters.cpp
bool CvTraitInfo::isMultipleMasters() const
{
	return m_bMultipleMasters;
}

int CvTraitInfo::getMaxMasters() const
{
	return m_iMaxMasters;
}

int CvTraitInfo::getMastersTech() const
{
	return m_iMastersTech;
}

int CvTraitInfo::getMasterTradePercent() const
{
	return m_iMasterTradePercent;
}

bool CvTraitInfo::isNoMasterUnhappiness() const
{
	return m_bNoMasterUnhappiness;
}

int CvTraitInfo::getMasterHappiness() const
{
	return m_iMasterHappiness;
}

int CvTraitInfo::getMasterHealth() const
{
	return m_iMasterHealth;
}

int CvTraitInfo::getMaxBonusMasters() const
{
	return m_iMaxBonusMasters;
}

// CapitalBuildingEffects (added by Trait Workshop): the capital gets free specialists, happiness, health, yields and commerce for each building
// of a class in the other cities. See CvMultipleMasters.cpp
int CvTraitInfo::getNumCapitalBuildingEffects() const
{
	return (int)m_aCapitalBuildingEffects.size();
}

const CapitalBuildingEffect& CvTraitInfo::getCapitalBuildingEffect(int i) const
{
	FAssertMsg(i >= 0 && i < getNumCapitalBuildingEffects(), "Index out of bounds");
	return m_aCapitalBuildingEffects[i];
}

int CvTraitInfo::getCapitalBuildingEffectClass(int i) const
{
	return ((i >= 0 && i < getNumCapitalBuildingEffects()) ? m_aCapitalBuildingEffects[i].iBuildingClass : NO_BUILDINGCLASS);
}

int CvTraitInfo::getCapitalBuildingEffectSpecialist(int i) const
{
	return ((i >= 0 && i < getNumCapitalBuildingEffects()) ? m_aCapitalBuildingEffects[i].iFreeSpecialist : 0);
}

int CvTraitInfo::getCapitalBuildingEffectHappiness(int i) const
{
	return ((i >= 0 && i < getNumCapitalBuildingEffects()) ? m_aCapitalBuildingEffects[i].iHappiness : 0);
}

int CvTraitInfo::getCapitalBuildingEffectHealth(int i) const
{
	return ((i >= 0 && i < getNumCapitalBuildingEffects()) ? m_aCapitalBuildingEffects[i].iHealth : 0);
}

int CvTraitInfo::getCapitalBuildingEffectYield(int i, int iYield) const
{
	return ((i >= 0 && i < getNumCapitalBuildingEffects()) ? m_aCapitalBuildingEffects[i].getYieldChange(iYield) : 0);
}

int CvTraitInfo::getCapitalBuildingEffectCommerce(int i, int iCommerce) const
{
	return ((i >= 0 && i < getNumCapitalBuildingEffects()) ? m_aCapitalBuildingEffects[i].getCommerceChange(iCommerce) : 0);
}

bool CvTraitInfo::isAnyCapitalBuildingEffect() const
{
	return !m_aCapitalBuildingEffects.empty();
}

// Submission (added by Trait Workshop): the AI can capitulate to the player in peace (bBeforeWar), and counts the power of the
// player higher when it decides to capitulate or to become a vassal (iPowerModifier, %). See CvWarDiplomacy.cpp
bool CvTraitInfo::isSubmissionBeforeWar() const
{
	return m_bSubmissionBeforeWar;
}

int CvTraitInfo::getSubmissionPowerModifier() const
{
	return m_iSubmissionPowerModifier;
}

// WonderReplica (added by Trait Workshop): the player can build the world wonders of other civilizations once more, at a cost
// changed by iCostModifier %, or only those of civilizations it has defeated (bDefeatedOnly). See CvWonderReplica.cpp
bool CvTraitInfo::isWonderReplica() const
{
	return m_bWonderReplica;
}

int CvTraitInfo::getWonderReplicaCostModifier() const
{
	return m_iWonderReplicaCostModifier;
}

bool CvTraitInfo::isWonderReplicaDefeatedOnly() const
{
	return m_bWonderReplicaDefeatedOnly;
}

// iGreatPeopleToCapitalPercent (added by Trait Workshop): this share of the great people points of the other cities goes to the bar of
// the capital (CvCity::doGreatPeoplePool)
int CvTraitInfo::getGreatPeoplePoolPercent() const
{
	return m_iGreatPeoplePoolPercent;
}

// TechShare (added by Trait Workshop): as iTechShare of the projects (the Internet), every technology that iTeams known teams have
// (CvTeam::updateTechShare). With AttitudeThreshold only the teams with an AI leader that likes the player at least that much
// count, and with iMaxPerTurn only so many technologies come each turn (CvTeam::doTraitTechShare)
int CvTraitInfo::getTechShare() const
{
	return m_iTechShare;
}

int CvTraitInfo::getTechShareAttitude() const
{
	return m_iTechShareAttitude;
}

int CvTraitInfo::getTechShareMaxPerTurn() const
{
	return m_iTechShareMaxPerTurn;
}

bool CvTraitInfo::isTechShareTurn() const
{
	return (m_iTechShare > 0 && (m_iTechShareAttitude != NO_ATTITUDE || m_iTechShareMaxPerTurn > 0));
}

// FoundingOverlord: the golden age for winning the war of independence, in percent of the normal length. Peace while the war
// success of the player is higher (100 when not set), peace while it holds a city taken from the master in that war (200),
// the master destroyed without peace (300)
// FoundingOverlord/iMinAreaPlots: another continent for the master has at least this many plots
int CvTraitInfo::getFoundingOverlordMinAreaPlots() const
{
	return m_iFoundingOverlordMinAreaPlots;
}

int CvTraitInfo::getIndependencePeaceGoldenAgePercent() const
{
	return m_iIndependencePeaceGoldenAgePercent;
}

int CvTraitInfo::getIndependenceCityGoldenAgePercent() const
{
	return m_iIndependenceCityGoldenAgePercent;
}

int CvTraitInfo::getIndependenceEliminateGoldenAgePercent() const
{
	return m_iIndependenceEliminateGoldenAgePercent;
}

// iTributeDemandTurns (added by Trait Workshop): an AI master demands a resource from the player at most once in this many turns
// (scaled by the growth percent of the game speed, CvPlayer::isTributeDemandWaiting)
int CvTraitInfo::getTributeDemandTurns() const
{
	return m_iTributeDemandTurns;
}

// The team of the player is at peace with the barbarians (added by Trait Workshop, as FFH2)
bool CvTraitInfo::isBarbarianAlly() const
{
	return m_bBarbarianAlly;
}

bool CvTraitInfo::isBarbarianVision() const
{
	return m_bBarbarianVision;
}

// Barbarian/bPermanentAlliance (added by Trait Workshop): with bAlly, no war with the barbarians can be declared
bool CvTraitInfo::isBarbarianPermanentAlliance() const
{
	return m_bBarbarianPermanentAlliance;
}

// Barbarian/bNoAIBonus (added by Trait Workshop): the AI has no combat bonus against the barbarians (all AI players)
bool CvTraitInfo::isBarbarianNoAIBonus() const
{
	return m_bBarbarianNoAIBonus;
}

// Barbarian/bNoCityFlip (added by Trait Workshop): no culture makes a barbarian city revolt or flip
bool CvTraitInfo::isBarbarianNoCityFlip() const
{
	return m_bBarbarianNoCityFlip;
}

// Barbarian/bHeal (added by Trait Workshop): units heal in the barbarian lands and cities as in their own
bool CvTraitInfo::isBarbarianHeal() const
{
	return m_bBarbarianHeal;
}

// Barbarian/bHandOverCities (added by Trait Workshop): a captured city can be handed to the barbarians
bool CvTraitInfo::isBarbarianHandOverCities() const
{
	return m_bBarbarianHandOverCities;
}

// Barbarian/bCityView (added by Trait Workshop): the screens of the barbarian cities can be opened, read only
bool CvTraitInfo::isBarbarianCityView() const
{
	return m_bBarbarianCityView;
}

// Barbarian/bUnitsJoin (added by Trait Workshop): the barbarian units in the lands of the player join it
bool CvTraitInfo::isBarbarianUnitsJoin() const
{
	return m_bBarbarianUnitsJoin;
}

// Barbarian/iGatherRange (added by Trait Workshop): barbarians with nothing to raid walk to a city within this range
int CvTraitInfo::getBarbarianGatherRange() const
{
	return m_iBarbarianGatherRange;
}

// Barbarian/bShareMilitaryTech (added by Trait Workshop): the barbarians get the military techs of the team
bool CvTraitInfo::isBarbarianShareMilitaryTech() const
{
	return m_bBarbarianShareMilitaryTech;
}

// Barbarian/bTrade (added by Trait Workshop): trade routes with the barbarian cities
bool CvTraitInfo::isBarbarianTrade() const
{
	return m_bBarbarianTrade;
}

// Barbarian/bUseBonuses (added by Trait Workshop): the resources of the connected barbarian cities
bool CvTraitInfo::isBarbarianUseBonuses() const
{
	return m_bBarbarianUseBonuses;
}

// Barbarian/bSpawnInSight (added by Trait Workshop): barbarian units can appear in the sight of the team
bool CvTraitInfo::isBarbarianSpawnInSight() const
{
	return m_bBarbarianSpawnInSight;
}

// PassableTerrainsInBorders / PassableFeaturesInBorders (added by Trait Workshop): the units of the player enter these impassable
// plots in its territory without damage. TERRAIN_PEAK stands for peak plots
bool CvTraitInfo::isPassableTerrainInBorders(int iTerrain) const
{
	return (std::find(m_aiPassableTerrainsInBorders.begin(), m_aiPassableTerrainsInBorders.end(), iTerrain) != m_aiPassableTerrainsInBorders.end());
}

bool CvTraitInfo::isPassableFeatureInBorders(int iFeature) const
{
	return (std::find(m_aiPassableFeaturesInBorders.begin(), m_aiPassableFeaturesInBorders.end(), iFeature) != m_aiPassableFeaturesInBorders.end());
}

// FeatureHealChanges (added by Trait Workshop): heal % of the units of the player on the feature
int CvTraitInfo::getFeatureHealChange(int iFeature) const
{
	return ((iFeature > -1) && (iFeature < (int)m_aiFeatureHealChange.size())) ? m_aiFeatureHealChange[iFeature] : 0;
}

// LakePlotYieldChangesPerEra (added by Trait Workshop): times the current era of the player
int CvTraitInfo::getLakePlotYieldChangePerEra(int i) const
{
	FAssertMsg(i < NUM_YIELD_TYPES, "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return m_paiLakePlotYieldChangePerEra ? m_paiLakePlotYieldChangePerEra[i] : 0;
}

int* CvTraitInfo::getLakePlotYieldChangePerEraArray() const
{
	return m_paiLakePlotYieldChangePerEra;
}

bool CvTraitInfo::isNoPillageInBorders() const
{
	return m_bNoPillageInBorders;
}

// Gold every turn: this % of the treasury, at most GoldInterest/iMax (0: no limit; added by Trait Workshop, as in ex's
// CivGoldEmpires)
int CvTraitInfo::getGoldInterestPercent() const
{
	return m_iGoldInterestPercent;
}

int CvTraitInfo::getGoldInterestMax() const
{
	return m_iGoldInterestMax;
}

// iNonAggressionTurns (added by Trait Workshop): the player can make a non-aggression pact of this many turns in the trade screen
// (CvWarDiplomacy.cpp)
int CvTraitInfo::getNonAggressionTurns() const
{
	return m_iNonAggressionTurns;
}

// ProvokeWar (added by Trait Workshop): the player can make an AI declare war on it in the talk with its leader. The text keys of
// the option of the talk and of the message to everyone (%s1 the player, %s2 the AI), empty for the ones of the mod
bool CvTraitInfo::isProvokeWar() const
{
	return m_bProvokeWar;
}

const TCHAR* CvTraitInfo::getProvokeWarOptionText() const
{
	return m_szProvokeWarOptionText;
}

const TCHAR* CvTraitInfo::getProvokeWarMessageText() const
{
	return m_szProvokeWarMessageText;
}

// iDebtTurns (added by Trait Workshop): the treasury can go below 0, down to so many turns of the expenses (CvPlayer::getDebtLimit)
int CvTraitInfo::getDebtTurns() const
{
	return m_iDebtTurns;
}

// Anger from peace, in 1/10 % of the population like iCivicPercentAnger (added by Trait Workshop): see CvPlayer::doPeaceAnger()
int CvTraitInfo::getPeaceAngerPerTurn() const
{
	return m_iPeaceAngerPerTurn;
}

int CvTraitInfo::getPeaceAngerDecayPerTurn() const
{
	return m_iPeaceAngerDecayPerTurn;
}

int CvTraitInfo::getPeaceAngerMax() const
{
	return m_iPeaceAngerMax;
}

// The borders of all cities reach this much further than the culture level says (added by Trait Workshop)
int CvTraitInfo::getCultureRangeChange() const
{
	return m_iCultureRangeChange;
}

// CultureVictory (added by Trait Workshop): the cities and the culture in each, in % of that of the victory, that the player needs
// for the culture victory (CvCultureVictory.cpp). 0: as everyone
int CvTraitInfo::getCultureVictoryCities() const
{
	return m_iCultureVictoryCities;
}

int CvTraitInfo::getCultureVictoryPercent() const
{
	return m_iCultureVictoryPercent;
}

// iVictoryLandPercentChange (added by Trait Workshop): added to the land % of a domination victory (CvTeam::getVictoryLandPercent)
int CvTraitInfo::getVictoryLandPercentChange() const
{
	return m_iVictoryLandPercentChange;
}

// ExtraCultureLevels (added by Trait Workshop): the steps after the last culture level, each in % of its culture
int CvTraitInfo::getNumExtraCultureLevels() const
{
	return (int)m_aiExtraCultureLevelPercents.size();
}

int CvTraitInfo::getExtraCultureLevelPercent(int i) const
{
	FAssertMsg(i >= 0 && i < getNumExtraCultureLevels(), "Index out of bounds");
	return m_aiExtraCultureLevelPercents[i];
}

// The culture level new cities start with (NO_CULTURELEVEL: none)
int CvTraitInfo::getNewCityCultureLevel() const
{
	return m_iNewCityCultureLevel;
}

// Extra population of the cities the player founds (added by Trait Workshop)
int CvTraitInfo::getNewCityPopulation() const
{
	return m_iNewCityPopulation;
}

// The state religion spreads to the cities the player founds (added by Trait Workshop)
bool CvTraitInfo::isNewCityStateReligion() const
{
	return m_bNewCityStateReligion;
}

// Revolt time % of the cities the player conquers (added by Trait Workshop)
int CvTraitInfo::getOccupationTimeModifier() const
{
	return m_iOccupationTimeModifier;
}

// Conquest/iCulturePercent, iBuildingSurviveModifier, bNoPopulationLoss, bNoAutoRaze (added by Trait Workshop)
int CvTraitInfo::getConquestCulturePercent() const
{
	return m_iConquestCulturePercent;
}

int CvTraitInfo::getConquestBuildingSurviveModifier() const
{
	return m_iConquestBuildingSurviveModifier;
}

bool CvTraitInfo::isNoConquestPopulationLoss() const
{
	return m_bNoConquestPopulationLoss;
}

bool CvTraitInfo::isNoAutoRaze() const
{
	return m_bNoAutoRaze;
}

// Conquest/bLearnUniqueUnits and bLearnUniqueBuildings (added by Trait Workshop): see CvPlayer::learnConquestUniques
bool CvTraitInfo::isConquestLearnUniqueUnits() const
{
	return m_bConquestLearnUniqueUnits;
}

bool CvTraitInfo::isConquestLearnUniqueBuildings() const
{
	return m_bConquestLearnUniqueBuildings;
}

// Conquest/bLearnFromVassals (added by Trait Workshop): what bLearnUniqueUnits and bLearnUniqueBuildings teach, also from a
// civilization that becomes a vassal (CvTeam::teachVassalUniques)
bool CvTraitInfo::isLearnFromVassals() const
{
	return m_bLearnFromVassals;
}

// Conquest/bStackUniques (added by Trait Workshop): the learned uniques stand beside the unique of the player and the ones learned
// before (CvPlayer::getTrainableUnit, getConstructableBuilding)
bool CvTraitInfo::isStackUniques() const
{
	return m_bStackUniques;
}

// Conquest/Knowledge (added by Trait Workshop): a conquered city gives a technology of its old owner, or research, once per city
// (CvConquestKnowledge.cpp)
bool CvTraitInfo::isConquestKnowledge() const
{
	return m_bConquestKnowledge;
}

bool CvTraitInfo::isConquestTech() const
{
	return m_bConquestTech;
}

bool CvTraitInfo::isConquestTechFromBarbarians() const
{
	return m_bConquestTechFromBarbarians;
}

int CvTraitInfo::getConquestResearchPerPopulation() const
{
	return m_iConquestResearchPerPopulation;
}

int CvTraitInfo::getConquestResearchBuildingCostPercent() const
{
	return m_iConquestResearchBuildingCostPercent;
}

int CvTraitInfo::getConquestResearchCulturePercent() const
{
	return m_iConquestResearchCulturePercent;
}

// iStateReligionHappiness (added by Trait Workshop): as the civics, happiness of the cities with the state religion
int CvTraitInfo::getStateReligionHappiness() const
{
	return m_iStateReligionHappiness;
}

// iStateReligionHealth (added by Trait Workshop): health of the cities with the state religion
int CvTraitInfo::getStateReligionHealth() const
{
	return m_iStateReligionHealth;
}

// iStateReligionGreatPeopleRateModifier (added by Trait Workshop): as the civics, the great people rate of the cities with the state religion % (CvPlayer::processTrait)
int CvTraitInfo::getStateReligionGreatPeopleRateModifier() const
{
	return m_iStateReligionGreatPeopleRateModifier;
}

// iStateReligionUnitProductionModifier (added by Trait Workshop): as the civics, the production % of the units in the cities with the state religion (CvPlayer::processTrait)
int CvTraitInfo::getStateReligionUnitProductionModifier() const
{
	return m_iStateReligionUnitProductionModifier;
}

// iStateReligionBuildingProductionModifier (added by Trait Workshop): as the civics, the production % of the buildings in the cities with the state religion (CvPlayer::processTrait)
int CvTraitInfo::getStateReligionBuildingProductionModifier() const
{
	return m_iStateReligionBuildingProductionModifier;
}

// iStateReligionFreeExperience (added by Trait Workshop): as the civics, the experience of the units built in the cities with the state religion (CvPlayer::processTrait)
int CvTraitInfo::getStateReligionFreeExperience() const
{
	return m_iStateReligionFreeExperience;
}

// GreatPeopleClassRateModifiers (added by Trait Workshop): % of the great people points of a unit class (CvCity::getGreatPeopleUnitRateWithTraits)
int CvTraitInfo::getGreatPeopleClassRateModifier(int iUnitClass) const
{
	return (iUnitClass >= 0 && iUnitClass < (int)m_aiGreatPeopleClassRateModifier.size()) ? m_aiGreatPeopleClassRateModifier[iUnitClass] : 0;
}

bool CvTraitInfo::isAnyGreatPeopleClassRateModifier() const
{
	return !m_aiGreatPeopleClassRateModifier.empty();
}

// iEnemyMoveCostInBorders (added by Trait Workshop): extra moves of the land units at war in the territory (CvPlot::movementCost)
int CvTraitInfo::getEnemyMoveCostInBorders() const
{
	return m_iEnemyMoveCostInBorders;
}

// SpecialBuildingProductionModifiers (added by Trait Workshop): production % of the buildings of a special building type
int CvTraitInfo::getSpecialBuildingProductionModifier(int iSpecialBuilding) const
{
	return (iSpecialBuilding >= 0 && iSpecialBuilding < (int)m_aiSpecialBuildingProductionModifier.size()) ? m_aiSpecialBuildingProductionModifier[iSpecialBuilding] : 0;
}

// KnownTechCost/iModifier and KnownTechCost/iLimit (added by Trait Workshop): see CvTeam::getResearchCost
int CvTraitInfo::getKnownTechCostModifier() const
{
	return m_iKnownTechCostModifier;
}

int CvTraitInfo::getKnownTechCostLimit() const
{
	return m_iKnownTechCostLimit;
}

// KnownTechCost/iUnknownModifier (added by Trait Workshop): research cost % of a tech that no known civilization has. See CvTeam::getResearchCost
int CvTraitInfo::getKnownTechCostUnknownModifier() const
{
	return m_iKnownTechCostUnknownModifier;
}

// IgnoreTechPrereqs/iEras (added by Trait Workshop): the player can research a tech without its prereqs if the era of the tech is
// at most this many eras after the current era of the player (0: never). See CvPlayer::canIgnoreTechPrereqs
int CvTraitInfo::getIgnoreTechPrereqEras() const
{
	return m_iIgnoreTechPrereqEras;
}

// IgnoreTechPrereqs/Techs (added by Trait Workshop): the player can research these techs without their prereqs in any era, and get them
// in trades
bool CvTraitInfo::isIgnoreTechPrereq(int iTech) const
{
	return (std::find(m_aiIgnoreTechPrereqTechs.begin(), m_aiIgnoreTechPrereqTechs.end(), iTech) != m_aiIgnoreTechPrereqTechs.end());
}

const std::vector<int>& CvTraitInfo::getIgnoreTechPrereqTechs() const
{
	return m_aiIgnoreTechPrereqTechs;
}

// RivalTechCosts (added by Trait Workshop): research cost % of the tech for the other teams while the player with the trait does not
// have it. See CvTeam::getRivalTechCostModifier
int CvTraitInfo::getRivalTechCostModifier(int iTech) const
{
	return ((iTech >= 0 && iTech < (int)m_aiRivalTechCostModifier.size()) ? m_aiRivalTechCostModifier[iTech] : 0);
}

bool CvTraitInfo::isAnyRivalTechCostModifier() const
{
	return !m_aiRivalTechCostModifier.empty();
}

// Conquest/bHeal (added by Trait Workshop): the units that conquer a city are healed (CvUnit::setXY)
bool CvTraitInfo::isConquestHeal() const
{
	return m_bConquestHeal;
}

// bStackCityDefense (added by Trait Workshop): the culture defense and the building defense of the cities are added
// instead of using the larger one (CvCity::getTotalDefense)
bool CvTraitInfo::isStackCityDefense() const
{
	return m_bStackCityDefense;
}

// bRevealWonderProduction (added by Trait Workshop): the player sees the world wonders the other players are building
// (CvGameTextMgr::getRevealedPlansString)
bool CvTraitInfo::isRevealWonderProduction() const
{
	return m_bRevealWonderProduction;
}

// bRevealWarPlans (added by Trait Workshop): the player sees the war plans of the other players (CvGameTextMgr::getRevealedPlansString)
bool CvTraitInfo::isRevealWarPlans() const
{
	return m_bRevealWarPlans;
}

// bRevealHiddenAttitude (added by Trait Workshop): the player sees the parts of the attitude of the AI players that BtS does
// not show (CvPlayerAI::AI_getHiddenAttitude), also between two AI players
bool CvTraitInfo::isRevealHiddenAttitude() const
{
	return m_bRevealHiddenAttitude;
}

// bLongCountCalendar (added by Trait Workshop): the date at the top right of the screen of the player is in the Maya Long Count
// (CvGameTextMgr::setInterfaceTime)
bool CvTraitInfo::isLongCountCalendar() const
{
	return m_bLongCountCalendar;
}

// bImprovementUpgradeUnworked (added by Trait Workshop): the improvements in the borders of the player upgrade (cottage to hamlet
// and so on) also when no citizen works the plot (CvPlot::doTurn)
bool CvTraitInfo::isImprovementUpgradeUnworked() const
{
	return m_bImprovementUpgradeUnworked;
}

// bUnsettleGreatPeople (added by Trait Workshop): a great person settled in a city of the player can become a unit again by
// clicking its icon on the city screen (CvCity::unsettleGreatPerson)
bool CvTraitInfo::isUnsettleGreatPeople() const
{
	return m_bUnsettleGreatPeople;
}

// bClaimLastReligion (added by Trait Workshop): when another team founds the second to last religion, the player gets the tech of
// the last one and founds it (CvTeam::getLastReligionClaim, CvPlayer::claimLastReligion)
bool CvTraitInfo::isClaimLastReligion() const
{
	return m_bClaimLastReligion;
}

// UnsettleSpecialists (added by Trait Workshop): like bUnsettleGreatPeople, only for the great people settled as these specialists
// (CvPlayer::canUnsettleSpecialist)
bool CvTraitInfo::isUnsettleSpecialist(int iSpecialist) const
{
	return (std::find(m_aiUnsettleSpecialists.begin(), m_aiUnsettleSpecialists.end(), iSpecialist) != m_aiUnsettleSpecialists.end());
}

const std::vector<int>& CvTraitInfo::getUnsettleSpecialists() const
{
	return m_aiUnsettleSpecialists;
}

// StackPromotions (added by Trait Workshop): sets of promotions. The units of the player on the same plot as a unit of one of the
// classes of a set have its promotions while they stay together (CvPlayer::updateStackPromotions)
int CvTraitInfo::getNumStackPromotionSets() const
{
	return (int)m_aStackPromotionSets.size();
}

const StackPromotionSet& CvTraitInfo::getStackPromotionSet(int i) const
{
	FAssertMsg(i >= 0 && i < getNumStackPromotionSets(), "Index out of bounds");
	return m_aStackPromotionSets[i];
}

int CvTraitInfo::getStackPromotionSetNumUnitClasses(int i) const
{
	return (int)getStackPromotionSet(i).aiUnitClasses.size();
}

int CvTraitInfo::getStackPromotionSetUnitClass(int i, int j) const
{
	return getStackPromotionSet(i).aiUnitClasses[j];
}

// bStackUnitsToo of a set (added by Trait Workshop): the units of its classes get its promotions too while a target is with them
bool CvTraitInfo::isStackPromotionSetStackUnitsToo(int i) const
{
	return getStackPromotionSet(i).bStackUnitsToo;
}

bool CvTraitInfo::isStackPromotionSetHeldOnly(int i) const
{
	return getStackPromotionSet(i).bStackHeldOnly;
}

bool CvTraitInfo::isFreePromotionSetExistingUnits(int iSet) const
{
	return (iSet > -1 && iSet < (int)m_abFreePromotionSetExistingUnits.size()) ? m_abFreePromotionSetExistingUnits[iSet] : false;
}

// Commander (added by Trait Workshop, CvCommander.cpp)
bool CvTraitInfo::isCommander() const
{
	return (m_iCommanderUnitClass != NO_UNITCLASS);
}

int CvTraitInfo::getCommanderUnitClass() const
{
	return m_iCommanderUnitClass;
}

int CvTraitInfo::getCommanderMaxExperiencePerCombat() const
{
	return m_iCommanderMaxExperiencePerCombat;
}

int CvTraitInfo::getNumCommanderTactics() const
{
	return (int)m_aiCommanderTactics.size();
}

int CvTraitInfo::getCommanderTactic(int i) const
{
	FAssertMsg(i >= 0 && i < getNumCommanderTactics(), "Index out of bounds");
	return m_aiCommanderTactics[i];
}

int CvTraitInfo::getStackPromotionSetNumPromotions(int i) const
{
	return (int)getStackPromotionSet(i).aiPromotions.size();
}

int CvTraitInfo::getStackPromotionSetPromotion(int i, int j) const
{
	return getStackPromotionSet(i).aiPromotions[j];
}

int CvTraitInfo::getStackPromotionSetNumUnitCombats(int i) const
{
	return (int)getStackPromotionSet(i).aiUnitCombats.size();
}

int CvTraitInfo::getStackPromotionSetUnitCombat(int i, int j) const
{
	return getStackPromotionSet(i).aiUnitCombats[j];
}

// StackPromotions: unit classes and promotions are loaded before the traits
// A tag of 3.0 with a new name: the XML may still have the old one, and the new one wins (added by Trait Workshop)
template <class T>
static void readRenamedValue(CvXMLLoadUtility* pXML, T* pValue, const TCHAR* szName, const TCHAR* szOldName, T tDefault)
{
	T tOld;

	pXML->GetChildXmlValByName(&tOld, szOldName, tDefault);
	pXML->GetChildXmlValByName(pValue, szName, tOld);
}

static void readStackPromotions(CvXMLLoadUtility* pXML, std::vector<StackPromotionSet>& aSets)
{
	aSets.clear();

	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "StackPromotions"))
	{
		if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "StackPromotion"))
		{
			do
			{
				StackPromotionSet kSet;
				readTypeList(pXML, "StackUnitClasses", kSet.aiUnitClasses);
				readTypeList(pXML, "StackPromotionTypes", kSet.aiPromotions);
				readTypeList(pXML, "StackUnitCombats", kSet.aiUnitCombats);
				pXML->GetChildXmlValByName(&kSet.bStackUnitsToo, "bStackUnitsToo");
				pXML->GetChildXmlValByName(&kSet.bStackHeldOnly, "bStackHeldOnly");
				if (!kSet.aiUnitClasses.empty() && !kSet.aiPromotions.empty())
				{
					aSets.push_back(kSet);
				}
			}
			while (gDLL->getXMLIFace()->NextSibling(pXML->GetXML()));

			gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
		}

		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
}

// bIgnoreEvents (added by Trait Workshop): the popup of a random event of the player has one more choice that ignores the event
// (CvDLLButtonPopup::launchEventPopup, CvPlayer::ignoreEvent). The AI ignores the events whose best choice has a negative
// value for it (CvPlayer::trigger)
bool CvTraitInfo::isIgnoreEvents() const
{
	return m_bIgnoreEvents;
}

// Events/bAvoidBad (added by Trait Workshop): a new random event whose best choice has a negative value for the player (the value
// of the AI, as for bIgnore) is left out before the pick, so another event can come in its place. Not for the triggers that
// fire at once (iWeight -1: quests done, the next parts of the chains) or have bNoIgnore (CvPlayer::doEvents)
bool CvTraitInfo::isAvoidBadEvents() const
{
	return m_bAvoidBadEvents;
}

// iEventChanceChange (added by Trait Workshop): added to iEventChancePerTurn of the era (out of EVENT_PROBABILITY_ROLL_SIDES,
// 100) in the check for a new random event each turn (CvPlayer::doEvents)
int CvTraitInfo::getEventChanceChange() const
{
	return m_iEventChanceChange;
}

// bNoFirstEventDelay (added by Trait Workshop): new random events can come from the first turn, without waiting for
// FIRST_EVENT_DELAY_TURNS (20) turns (CvPlayer::doEvents)
bool CvTraitInfo::isNoFirstEventDelay() const
{
	return m_bNoFirstEventDelay;
}

// Events/iChancePercent (added by Trait Workshop): the chance of a new random event each turn (with iChanceChange) is multiplied
// by 100 + the sum of the traits % (200: three times). See CvPlayer::doEvents
int CvTraitInfo::getEventChancePercent() const
{
	return m_iEventChancePercent;
}

// Events/IgnoreButton (added by Trait Workshop): the text key of the choice of bIgnore in the popups of the random events, in place
// of TXT_KEY_POPUP_IGNORE_EVENT. Empty if none. See CvPlayer::getIgnoreEventButtonText
const TCHAR* CvTraitInfo::getIgnoreEventButton() const
{
	return m_szIgnoreEventButton;
}

// Events/IgnoreMessages (added by Trait Workshop): text keys; when the human player ignores an event, one of the messages of all
// its traits, picked at random, is shown in a popup. See CvPlayer::ignoreEvent
int CvTraitInfo::getNumIgnoreEventMessages() const
{
	return (int)m_aszIgnoreEventMessages.size();
}

const TCHAR* CvTraitInfo::getIgnoreEventMessage(int i) const
{
	FAssertMsg(i >= 0 && i < getNumIgnoreEventMessages(), "Index out of bounds");
	return m_aszIgnoreEventMessages[i];
}

// Deals/bBuyCities (added by Trait Workshop): the AI sells its cities other than the capital to the player in peace, too
// (CvPlayerAI::AI_cityTrade). Without it, the AI gives cities only in the deals of the end of a war
bool CvTraitInfo::isBuyCities() const
{
	return m_bBuyCities;
}

// Deals/iCityValueModifier (added by Trait Workshop): % to the value of the cities that the player receives in deals, that is the
// price that the AI asks for them (CvPlayerAI::AI_cityTradeVal). -50: half price
int CvTraitInfo::getDealCityValueModifier() const
{
	return m_iDealCityValueModifier;
}

// Deals/iGoldLimitModifier (added by Trait Workshop): % to the most gold (lump sum and per turn) that an AI gives to the player in a
// deal (CvPlayerAI::AI_maxGoldTrade, AI_maxGoldPerTurnTrade). The gold that the AI has and earns still caps it
int CvTraitInfo::getDealGoldLimitModifier() const
{
	return m_iDealGoldLimitModifier;
}

// Deals/iGoldValueModifier (added by Trait Workshop): % to the value that the AI puts on the gold (lump sum and per turn) that the
// player gives in deals (CvPlayerAI::AI_goldTradeValuePercent). 50: the AI asks for 2/3 of the gold
int CvTraitInfo::getDealGoldValueModifier() const
{
	return m_iDealGoldValueModifier;
}

// Deals/bReexport (added by Trait Workshop): the resources that the player gets from others in deals can go on to others again
// (CvPlayer::getNumTradeableBonuses). A lost import cancels the export (CvDeal::verify)
bool CvTraitInfo::isReexport() const
{
	return m_bReexport;
}

// HireWar (added by Trait Workshop): the wars that AIs declare for the player in deals (TRADE_WAR). See CvWarDiplomacy.cpp
// bIgnoreAttitude: the AI does not refuse because of its attitude toward the player or toward the target
bool CvTraitInfo::isHireWarIgnoreAttitude() const
{
	return m_bHireWarIgnoreAttitude;
}

// iPriceModifier: % to the price that the AI asks for the war
int CvTraitInfo::getHireWarPriceModifier() const
{
	return m_iHireWarPriceModifier;
}

// iMaxCities: how many of the cities that the hired AI takes from the target in this war go to the player. -1: all, 0: none
int CvTraitInfo::getHireWarMaxCities() const
{
	return m_iHireWarMaxCities;
}

// bCoastalOnly: only the cities on the sea go to the player
const CityCondition& CvTraitInfo::getHireWarCityCondition() const
{
	return m_kHireWarCityCondition;
}

// iGarrison: the units that a city begins with when it goes to the player
int CvTraitInfo::getHireWarGarrison() const
{
	return m_iHireWarGarrison;
}

// iTurns: the contract ends after so many turns (scaled by the game speed). 0: with the war
int CvTraitInfo::getHireWarTurns() const
{
	return m_iHireWarTurns;
}

// bTotalWar: the hired AI wages a total war, not the limited war of BtS
bool CvTraitInfo::isHireWarTotal() const
{
	return m_bHireWarTotal;
}

// Marriage (added by Trait Workshop): the player can marry into every other civilization once, in the trade screen (TRADE_MARRIAGE),
// and inherits cities. See CvMarriage.cpp
// iTurns: how long the marriage lasts (scaled by the game speed). 0: the trait has none
int CvTraitInfo::getMarriageTurns() const
{
	return m_iMarriageTurns;
}

// AttitudeThreshold: an AI marries the player only with this attitude or a better one. NO_ATTITUDE: any but furious
int CvTraitInfo::getMarriageAttitudeThreshold() const
{
	return m_iMarriageAttitudeThreshold;
}

// iAttitudeChange: added to the attitude of both sides during the marriage
int CvTraitInfo::getMarriageAttitudeChange() const
{
	return m_iMarriageAttitudeChange;
}

// iMinCities: the other side must have so many cities (at least 2), when they marry and when the city is inherited
int CvTraitInfo::getMarriageMinCities() const
{
	return m_iMarriageMinCities;
}

// iMaxCities: how many cities the player inherits when the marriage ends by itself. -1: all but the capital, 0: none
int CvTraitInfo::getMarriageMaxCities() const
{
	return m_iMarriageMaxCities;
}

// bExtinction: when somebody else conquers the capital of the other side (an AI), the player inherits all its cities
bool CvTraitInfo::isMarriageExtinction() const
{
	return m_bMarriageExtinction;
}

// iGarrison: the units that an inherited city begins with
int CvTraitInfo::getMarriageGarrison() const
{
	return m_iMarriageGarrison;
}

// PeaceTribute (added by Trait Workshop): the enemy pays a tribute in citizens after a war that the player had the better of. See
// CvTribute.cpp
// iTurns: the turns between two payments (scaled by the game speed)
int CvTraitInfo::getPeaceTributeTurns() const
{
	return m_iPeaceTributeTurns;
}

// iPayments: how often the enemy pays. 0: the trait has none
int CvTraitInfo::getPeaceTributePayments() const
{
	return m_iPeaceTributePayments;
}

// iPopulation: the citizens of each payment
int CvTraitInfo::getPeaceTributePopulation() const
{
	return m_iPeaceTributePopulation;
}

// iMinWarSuccess: how much more war success than the enemy the player needs
int CvTraitInfo::getPeaceTributeMinWarSuccess() const
{
	return m_iPeaceTributeMinWarSuccess;
}

// JustWar (added by Trait Workshop): the causes of a just war and its effects. See CvJustWar.cpp
bool CvTraitInfo::isJustWar() const
{
	return (m_bJustWarDefense || m_bJustWarRecovery || m_bJustWarPunishment);
}

// bDefense: the enemy declared the war on the player
bool CvTraitInfo::isJustWarDefense() const
{
	return m_bJustWarDefense;
}

// bRecovery: the enemy holds a city that was the player's and that it did not give away
bool CvTraitInfo::isJustWarRecovery() const
{
	return m_bJustWarRecovery;
}

// bPunishment: the enemy declared a war on somebody else, who had begun no war, and that war goes on
bool CvTraitInfo::isJustWarPunishment() const
{
	return m_bJustWarPunishment;
}

// bNoWarWeariness: no war weariness from an enemy with a cause against it
bool CvTraitInfo::isJustWarNoWarWeariness() const
{
	return m_bJustWarNoWarWeariness;
}

// bNoAttitudePenalty: the friends of an enemy with a cause against it do not mind that the player declares the war
bool CvTraitInfo::isJustWarNoAttitudePenalty() const
{
	return m_bJustWarNoAttitudePenalty;
}

// LendLease/bLendLease (added by Trait Workshop): the units of the player in its own cities get the action button Lend-Lease
// (COMMAND_LEND_LEASE): the selected units go to the capital of a civilization at peace and become its units
bool CvTraitInfo::isLendLease() const
{
	return m_bLendLease;
}

// LendLease/iResearchPercent (added by Trait Workshop): research for the player, % of the production cost of the units sent
int CvTraitInfo::getLendLeaseResearchPercent() const
{
	return m_iLendLeaseResearchPercent;
}

// LendLease/iGoldPercent (added by Trait Workshop): gold for the player, % of the production cost of the units sent
int CvTraitInfo::getLendLeaseGoldPercent() const
{
	return m_iLendLeaseGoldPercent;
}

// LendLease/iAttitudeChange (added by Trait Workshop): the trade attitude of the receiver towards the player goes up by this much
// each time units are sent (CvPlayerAI::AI_getTradeAttitude, shared with the deals)
int CvTraitInfo::getLendLeaseAttitudeChange() const
{
	return m_iLendLeaseAttitudeChange;
}

// LendLease/iAttitudeLimit (added by Trait Workshop): iAttitudeChange does not raise the trade attitude above this. 0: 4, the
// most of the trade attitude of BtS
int CvTraitInfo::getLendLeaseAttitudeLimit() const
{
	return m_iLendLeaseAttitudeLimit;
}

// LendLease/bOpenBordersOnly (added by Trait Workshop): units can be sent only to the civilizations with Open Borders; team mates
// and the vassals of the player need none (CvUnit::getLendLeaseDenial)
bool CvTraitInfo::isLendLeaseOpenBordersOnly() const
{
	return m_bLendLeaseOpenBordersOnly;
}

// LendLease/bMilitaryOnly (added by Trait Workshop): only the military units can be sent, the units with bMilitaryProduction
// (CvUnit::getLendLeaseDenial)
bool CvTraitInfo::isLendLeaseMilitaryOnly() const
{
	return m_bLendLeaseMilitaryOnly;
}

// GreatPeopleHurry/iGoldPerPoint (added by Trait Workshop): clicking the great people bar of a city of the player buys the
// missing great people points for this much gold per point, and the great person is born at once (CvCity::hurryGreatPeople).
// 0: no purchase
int CvTraitInfo::getGreatPeopleHurryGold() const
{
	return m_iGreatPeopleHurryGold;
}

// GreatPeopleHurry/UnitClassType (added by Trait Workshop): the great person the purchase gives (the unit of the class of the
// civilization). NO_UNITCLASS: the points go by the shares of the city, and the great person is chosen as in BtS
int CvTraitInfo::getGreatPeopleHurryUnitClass() const
{
	return m_iGreatPeopleHurryUnitClass;
}

// CultureFlip/bNoFlip (added by Trait Workshop): the cities of the player do not flip to another player by culture. The revolts still
// occur (occupation, damage to the defenders) (CvPlot::doCulture)
bool CvTraitInfo::isNoCultureFlip() const
{
	return m_bNoCultureFlip;
}

// CultureFlip/bNoRevoltAndNoFlip (added by Trait Workshop): no revolt by foreign culture occurs in the cities of the player, so they
// do not flip either (CvCity::getRevoltTestProbability)
bool CvTraitInfo::isNoRevoltAndNoCultureFlip() const
{
	return m_bNoRevoltAndNoCultureFlip;
}

// CultureFlip/bInstantFlip (added by Trait Workshop): foreign cities flip to the player at the first revolt by the culture of the
// player, without the warning revolts (NUM_WARNING_REVOLTS) (CvPlot::doCulture)
bool CvTraitInfo::isInstantCultureFlip() const
{
	return m_bInstantCultureFlip;
}

// CultureFlip/iRevoltChance (added by Trait Workshop): percent change of the chance of revolt in foreign cities by the culture of the
// player (CvCity::getRevoltTestProbability)
int CvTraitInfo::getCultureRevoltChance() const
{
	return m_iCultureRevoltChance;
}

// iNewWorldCityPopulation (added by Trait Workshop): population of the cities the player founds in the New World
int CvTraitInfo::getNewWorldCityPopulation() const
{
	return m_iNewWorldCityPopulation;
}

// iOverseasCityPopulation (added by Trait Workshop): population of the cities the player founds overseas
int CvTraitInfo::getOverseasCityPopulation() const
{
	return m_iOverseasCityPopulation;
}

// iOverseasMaintenanceModifier (added by Trait Workshop): maintenance % of the overseas cities
int CvTraitInfo::getOverseasMaintenanceModifier() const
{
	return m_iOverseasMaintenanceModifier;
}

// iDistantTradeRouteModifier (added by Trait Workshop): trade route yield % with cities far from the capital
int CvTraitInfo::getDistantTradeRouteModifier() const
{
	return m_iDistantTradeRouteModifier;
}

// EnemyAttrition/iPercent (added by Trait Workshop): damage (% of the max HP) at the start of each turn of the player to the units
// of the players at war with it in its territory (CvPlayer::doEnemyAttrition)
int CvTraitInfo::getEnemyAttritionInBorders() const
{
	return m_iEnemyAttritionInBorders;
}

// EnemyAttrition/iLimit (added by Trait Workshop): the attrition does not damage a unit beyond this % of its max HP (100, the
// default: it can kill)
int CvTraitInfo::getEnemyAttritionLimit() const
{
	return m_iEnemyAttritionLimit;
}

// Borders/Wall (added by Trait Workshop): walls on the land border of the player (CvPlayer::updateBorderWalls). iGateEdges: one edge in
// so many is a gate, 0 for none
bool CvTraitInfo::isBorderWall() const
{
	return m_bBorderWall;
}

int CvTraitInfo::getBorderWallGateEdges() const
{
	return m_iBorderWallGateEdges;
}

// Borders/Occupation (added by Trait Workshop): the land units of the player occupy the enemy land they stand on at the end of the
// turn (CvOccupation.cpp). iTurnsAfterPeace: it goes back so many turns after the peace, -1 never
bool CvTraitInfo::isOccupation() const
{
	return m_bOccupation;
}

int CvTraitInfo::getOccupationKeepTurns() const
{
	return m_iOccupationKeepTurns;
}

// iTurnsWithoutUnit: it goes back after so many turns without a unit of the player on it, 0 never
int CvTraitInfo::getOccupationUnheldTurns() const
{
	return m_iOccupationUnheldTurns;
}

// bRetakeOnEnter: an enemy unit that enters the plot takes it back at once
bool CvTraitInfo::isOccupationRetakeOnEnter() const
{
	return m_bOccupationRetakeOnEnter;
}

// Borders/ExtendAlong (added by Trait Workshop): the borders go on beyond the culture range along these features and routes
// (CvBorderFollow.cpp). iRange: so many plots, 0 as many as the culture range of the city
bool CvTraitInfo::isFollowBorders() const
{
	return (!m_aiFollowedBorderFeatures.empty() || !m_aiFollowedBorderRoutes.empty());
}

bool CvTraitInfo::isFollowedBorderFeature(int iFeature) const
{
	return (std::find(m_aiFollowedBorderFeatures.begin(), m_aiFollowedBorderFeatures.end(), iFeature) != m_aiFollowedBorderFeatures.end());
}

bool CvTraitInfo::isFollowedBorderRoute(int iRoute) const
{
	return (std::find(m_aiFollowedBorderRoutes.begin(), m_aiFollowedBorderRoutes.end(), iRoute) != m_aiFollowedBorderRoutes.end());
}

int CvTraitInfo::getFollowBorderRange() const
{
	return m_iFollowBorderRange;
}

// CombatLevel (added by Trait Workshop, CvCommander.cpp)
int CvTraitInfo::getCombatLevelPercent() const
{
	return m_iCombatLevelPercent;
}

int CvTraitInfo::getMaxCombatLevel() const
{
	return m_iMaxCombatLevel;
}

bool CvTraitInfo::isCombatLevelGreatGenerals() const
{
	return m_bCombatLevelGreatGenerals;
}

bool CvTraitInfo::isCombatLevelNoGreatGeneralUnit() const
{
	return m_bCombatLevelNoGreatGeneralUnit;
}

bool CvTraitInfo::isCombatLevelAfterTactics() const
{
	return m_bCombatLevelAfterTactics;
}

// Siege (added by Trait Workshop): the units of the player starve an enemy city out when they close the plots around it, but for gaps
// of iMaxOpenPlots plots (CvSiege.cpp). iFoodPercent % of the food still comes in; with an empty store the garrison loses iGarrisonDamage %
// of its health a turn, down to iGarrisonDamageLimit, and the city surrenders after iSurrenderTurns turns (0: never)
bool CvTraitInfo::isSiege() const
{
	return m_bSiege;
}

int CvTraitInfo::getSiegeMaxGap() const
{
	return m_iSiegeMaxGap;
}

int CvTraitInfo::getSiegeFoodPercent() const
{
	return m_iSiegeFoodPercent;
}

int CvTraitInfo::getSiegeSurrenderTurns() const
{
	return m_iSiegeSurrenderTurns;
}

int CvTraitInfo::getSiegeGarrisonDamage() const
{
	return m_iSiegeGarrisonDamage;
}

int CvTraitInfo::getSiegeGarrisonDamageLimit() const
{
	return m_iSiegeGarrisonDamageLimit;
}

// iAnarchyGoldenAgePercent (added by Trait Workshop): when the anarchy of a change of civics or religion ends, a golden age of
// this % of the turns spent in that anarchy (CvPlayer::changeAnarchyTurns)
int CvTraitInfo::getAnarchyGoldenAgePercent() const
{
	return m_iAnarchyGoldenAgePercent;
}

// iTechCostModifier (added by Trait Workshop): research cost % of the techs (the average of the members of the team,
// CvTeam::getResearchCost)
int CvTraitInfo::getTechCostModifier() const
{
	return m_iTechCostModifier;
}

// iAttitudeChange (added by Trait Workshop): attitude of the other players (the AI) toward the player
// (CvPlayerAI::AI_getAttitudeVal)
int CvTraitInfo::getAttitudeChange() const
{
	return m_iAttitudeChange;
}

// iDenounceAttitudeChange (added by Trait Workshop): while a team that declared the war on the player is at war with it, the
// attitude of the other players (the AI) toward the players of that team (CvPlayerAI::AI_getDenounceAttitude)
int CvTraitInfo::getDenounceAttitudeChange() const
{
	return m_iDenounceAttitudeChange;
}

// Liberation/iGreatGenerals (added by Trait Workshop): great generals (the unit of the class for the civilization) born in the
// capital of the player when it liberates a city it took by conquest (CvPlayer::doLiberationTraits)
int CvTraitInfo::getLiberationGreatGenerals() const
{
	return m_iLiberationGreatGenerals;
}

// Liberation/iAttitudeChange (added by Trait Workshop): lasting attitude of the player that gets the liberated city toward the
// liberator, added for each such city (CvPlayer::getLiberationAttitude)
int CvTraitInfo::getLiberationAttitudeChange() const
{
	return m_iLiberationAttitudeChange;
}

// Excommunication/AttitudeThreshold (added by Trait Workshop): the player may have a player of the same state religion
// excommunicated when its own attitude toward that player is this or worse (CvPlayer::canExcommunicate). NO_ATTITUDE: never
int CvTraitInfo::getExcommunicationAttitude() const
{
	return m_iExcommunicationAttitude;
}

// VoteSources/AlwaysSecretaryGeneral (added by Trait Workshop): the team of the player is the secretary general of the vote source
// while the player is a full member of it (CvGame::getSecretaryGeneral). No election of the secretary general then
bool CvTraitInfo::isAlwaysSecretaryGeneral(int iVoteSource) const
{
	return (std::find(m_aiAlwaysSecretaryGeneral.begin(), m_aiAlwaysSecretaryGeneral.end(), iVoteSource) != m_aiAlwaysSecretaryGeneral.end());
}

// VoteSources/ExtraVotes (added by Trait Workshop): extra votes of the player in each vote of the vote source while it is a voting
// member, as % of the votes of all players without extra votes. Not in the votes with bVictory (CvPlayer::getVotes)
int CvTraitInfo::getVoteSourceExtraVotesPercent(int iVoteSource) const
{
	return (iVoteSource >= 0 && iVoteSource < (int)m_aiVoteSourceExtraVotesPercent.size()) ? m_aiVoteSourceExtraVotesPercent[iVoteSource] : 0;
}

// VoteSources/IntervalPercents (added by Trait Workshop): % to the turns between two votes of the vote source while the team of the
// player is its secretary general (CvGame::doVoteSelection). -50: twice as often
int CvTraitInfo::getVoteSourceIntervalPercent(int iVoteSource) const
{
	return (iVoteSource >= 0 && iVoteSource < (int)m_aiVoteSourceIntervalPercent.size()) ? m_aiVoteSourceIntervalPercent[iVoteSource] : 0;
}


// iRouteMovementModifierInBorders (added by Trait Workshop): % to the movement cost of routes between plots of the team of the
// player (CvPlot::movementCost). -50: the roads of the player are twice as fast there
int CvTraitInfo::getRouteMovementModifierInBorders() const
{
	return m_iRouteMovementModifierInBorders;
}

// iHappinessPerReligion and CommercePerReligion (added by Trait Workshop): happiness and commerce of each city of the player for each
// religion in the city (CvCity::getTraitReligionHappiness, getTraitReligionCommerce)
int CvTraitInfo::getHappinessPerReligion() const
{
	return m_iHappinessPerReligion;
}

int CvTraitInfo::getCommercePerReligion(int i) const
{
	FAssertMsg(i < NUM_COMMERCE_TYPES, "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return m_paiCommercePerReligion ? m_paiCommercePerReligion[i] : 0;
}

// CommercePercentPerReligion (added by Trait Workshop): commerce % of each city of the player for each religion in the city
// (CvCity::getTotalCommerceRateModifier)
int CvTraitInfo::getCommercePercentPerReligion(int i) const
{
	FAssertMsg(i < NUM_COMMERCE_TYPES, "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return m_paiCommercePercentPerReligion ? m_paiCommercePercentPerReligion[i] : 0;
}

// iExperiencePerReligion (added by Trait Workshop): experience of the units built in a city for each religion in it
// (CvCity::getProductionExperience)
int CvTraitInfo::getExperiencePerReligion() const
{
	return m_iExperiencePerReligion;
}

// iGreatPeopleRatePerReligion (added by Trait Workshop): great people rate % of a city for each religion in it
// (CvCity::getTotalGreatPeopleRateModifier)
int CvTraitInfo::getGreatPeopleRatePerReligion() const
{
	return m_iGreatPeopleRatePerReligion;
}

// SpecialBuildingNotRequireds (added by Trait Workshop): as the civics, units that need a building of the special building (the
// missionaries and their monastery) can be trained without it (CvPlayer::isSpecialBuildingNotRequired)
bool CvTraitInfo::isSpecialBuildingNotRequired(int i) const
{
	return (m_pabSpecialBuildingNotRequired != NULL && i > -1 && i < GC.getNumSpecialBuildingInfos()) ? m_pabSpecialBuildingNotRequired[i] : false;
}

// bNoCorporationCompetition (added by Trait Workshop): corporations that use the same resources can be together in the cities of the
// player, their headquarters too (CvCity::isCompetingCorporation)
bool CvTraitInfo::isNoCorporationCompetition() const
{
	return m_bNoCorporationCompetition;
}

// bOtherReligionsToCapital (added by Trait Workshop): a religion founded by another player spreads to the capital of the player
// (CvPlayer::foundReligion)
bool CvTraitInfo::isOtherReligionsToCapital() const
{
	return m_bOtherReligionsToCapital;
}

// Religion/bNoStateReligion (added by Trait Workshop): the player never has a state religion, whatever its civics are
// (CvPlayer::isStateReligion)
bool CvTraitInfo::isNoStateReligion() const
{
	return m_bNoStateReligion;
}

// Religion/NaturalSpread (added by Trait Workshop): religions spread by themselves also into cities that have one already
// (CvCity::doNaturalSpread)
bool CvTraitInfo::isNaturalSpreadIntoOwnCities() const
{
	return m_bNaturalSpreadIntoOwnCities;
}

bool CvTraitInfo::isNaturalSpreadStateReligion() const
{
	return m_bNaturalSpreadStateReligion;
}

// 0: no limit
int CvTraitInfo::getNaturalSpreadMaxReligions() const
{
	return m_iNaturalSpreadMaxReligions;
}

// Added to the 100 % of the chance of BtS
int CvTraitInfo::getNaturalSpreadChancePercent() const
{
	return m_iNaturalSpreadChancePercent;
}

// bNoForeignCultureAnger (added by Trait Workshop): no unhappiness from the culture of other players (CvCity::getCulturePercentAnger)
bool CvTraitInfo::isNoForeignCultureAnger() const
{
	return m_bNoForeignCultureAnger;
}

// CityPlotBuildingProductionModifiers (added by Trait Workshop): see CvCity::getCityPlotBuildingProductionModifier
int CvTraitInfo::getNumCityPlotBuildingProductionModifiers() const
{
	return (int)m_aiCityPlotProdModifier.size();
}

int CvTraitInfo::getCityPlotBuildingProductionTerrain(int i) const
{
	return (i > -1 && i < (int)m_aiCityPlotProdTerrain.size()) ? m_aiCityPlotProdTerrain[i] : NO_TERRAIN;
}

int CvTraitInfo::getCityPlotBuildingProductionFeature(int i) const
{
	return (i > -1 && i < (int)m_aiCityPlotProdFeature.size()) ? m_aiCityPlotProdFeature[i] : NO_FEATURE;
}

int CvTraitInfo::getCityPlotBuildingProductionBuildingClass(int i) const
{
	return (i > -1 && i < (int)m_aiCityPlotProdBuildingClass.size()) ? m_aiCityPlotProdBuildingClass[i] : NO_BUILDINGCLASS;
}

int CvTraitInfo::getCityPlotBuildingProductionSpecialBuilding(int i) const
{
	return (i > -1 && i < (int)m_aiCityPlotProdSpecialBuilding.size()) ? m_aiCityPlotProdSpecialBuilding[i] : NO_SPECIALBUILDING;
}

bool CvTraitInfo::isCityPlotBuildingProductionReligious(int i) const
{
	return (i > -1 && i < (int)m_aiCityPlotProdReligious.size()) ? (m_aiCityPlotProdReligious[i] != 0) : false;
}

bool CvTraitInfo::isCityPlotBuildingProductionWorldWonders(int i) const
{
	return (i > -1 && i < (int)m_aiCityPlotProdWorldWonders.size()) ? (m_aiCityPlotProdWorldWonders[i] != 0) : false;
}

int CvTraitInfo::getCityPlotBuildingProductionModifier(int i) const
{
	return (i > -1 && i < (int)m_aiCityPlotProdModifier.size()) ? m_aiCityPlotProdModifier[i] : 0;
}

// iWonderGreatPeopleTurns (added by Trait Workshop): a world wonder completed by production gives its city the great people points
// of the wonder times this many turns (CvCity::doWonderCompletedTraits)
int CvTraitInfo::getWonderGreatPeopleTurns() const
{
	return m_iWonderGreatPeopleTurns;
}

// iWonderProductionCulturePercent (added by Trait Workshop): a world wonder completed by production gives its city this % of its
// production cost as culture (CvCity::doWonderCompletedTraits)
int CvTraitInfo::getWonderProductionCulturePercent() const
{
	return m_iWonderProductionCulturePercent;
}

// FeatureConversions (added by Trait Workshop): see CvPlot::doFeature
int CvTraitInfo::getNumFeatureConversions() const
{
	return (int)m_aiFeatureConversionChance.size();
}

int CvTraitInfo::getFeatureConversionFrom(int i) const
{
	return (i > -1 && i < (int)m_aiFeatureConversionFrom.size()) ? m_aiFeatureConversionFrom[i] : NO_FEATURE;
}

int CvTraitInfo::getFeatureConversionTo(int i) const
{
	return (i > -1 && i < (int)m_aiFeatureConversionTo.size()) ? m_aiFeatureConversionTo[i] : NO_FEATURE;
}

int CvTraitInfo::getFeatureConversionChance(int i) const
{
	return (i > -1 && i < (int)m_aiFeatureConversionChance.size()) ? m_aiFeatureConversionChance[i] : 0;
}

// WorldWonderCommerceChanges and GlobalWorldWonderCommerceChanges (added by Trait Workshop, as the tags of the buildings): commerce
// of each city of the player for each world wonder in the city, and for each world wonder of the player
// (CvCity::getTraitWorldWonderCommerce)
int CvTraitInfo::getWorldWonderCommerceChange(int i) const
{
	FAssertMsg(i < NUM_COMMERCE_TYPES, "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return m_paiWorldWonderCommerceChange ? m_paiWorldWonderCommerceChange[i] : 0;
}

int CvTraitInfo::getGlobalWorldWonderCommerceChange(int i) const
{
	FAssertMsg(i < NUM_COMMERCE_TYPES, "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return m_paiGlobalWorldWonderCommerceChange ? m_paiGlobalWorldWonderCommerceChange[i] : 0;
}

int* CvTraitInfo::getWorldWonderCommerceChangeArray() const
{
	return m_paiWorldWonderCommerceChange;
}

int* CvTraitInfo::getGlobalWorldWonderCommerceChangeArray() const
{
	return m_paiGlobalWorldWonderCommerceChange;
}

// iEnemyWarWearinessModifier (added by Trait Workshop, as the tag of the buildings): war weariness % of the teams at war with the team
// of the player, against that team (CvTeam::changeEnemyWarWearinessModifier in CvPlayer::processTrait)
int CvTraitInfo::getEnemyWarWearinessModifier() const
{
	return m_iEnemyWarWearinessModifier;
}

// Conquest/bStateReligion (added by Trait Workshop): the state religion spreads to the cities the player conquers
bool CvTraitInfo::isConquestStateReligion() const
{
	return m_bConquestStateReligion;
}

// Conquest/ReligionBuildings (added by Trait Workshop): the special buildings (temple, monastery, cathedral) of the state religion
// a conquered city gets, when it could build them (CvPlayer::acquireCity)
bool CvTraitInfo::isConquestReligionBuilding(int iSpecialBuilding) const
{
	FAssertMsg(iSpecialBuilding < GC.getNumSpecialBuildingInfos(), "Index out of bounds");
	FAssertMsg(iSpecialBuilding > -1, "Index out of bounds");
	return m_pabConquestReligionBuilding ? m_pabConquestReligionBuilding[iSpecialBuilding] : false;
}

// NoTechCivics (added by Trait Workshop): the player can adopt the civic without its tech (CvPlayer::canDoCivics)
bool CvTraitInfo::isNoTechCivic(int i) const
{
	FAssertMsg(i < GC.getNumCivicInfos(), "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return m_pabNoTechCivic ? m_pabNoTechCivic[i] : false;
}

// NoAnarchyCivics (added by Trait Workshop): changing to the civic causes no anarchy (CvPlayer::getCivicAnarchyLength)
bool CvTraitInfo::isNoAnarchyCivic(int i) const
{
	FAssertMsg(i < GC.getNumCivicInfos(), "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return m_pabNoAnarchyCivic ? m_pabNoAnarchyCivic[i] : false;
}

// CivicOptionExtraSlots (added by Trait Workshop): more civics of the civic option the player can adopt at the same time
int CvTraitInfo::getCivicOptionExtraSlots(int iCivicOption) const
{
	return (iCivicOption >= 0 && iCivicOption < (int)m_aiCivicOptionExtraSlots.size()) ? m_aiCivicOptionExtraSlots[iCivicOption] : 0;
}

// bOverseasByLandmass (added by Trait Workshop): for ExplorationRewards, the land that no land path joins to the capital is
// overseas too, also where shallow water joins it to the region of the home (CvPlayer::getExplorePlotType)
bool CvTraitInfo::isOverseasByLandmass() const
{
	return m_bOverseasByLandmass;
}

// ExplorationRewards (added by Trait Workshop): each entry gives iPercent/100 of the commerce for each plot of the kind the player
// reveals during its turn (CvPlayer::doExplorationRewards)
int CvTraitInfo::getNumExplorationRewards() const
{
	return (int)m_aiExplorationRewardPercent.size();
}

int CvTraitInfo::getExplorationRewardPlotType(int iIndex) const
{
	return (iIndex >= 0 && iIndex < getNumExplorationRewards()) ? m_aiExplorationRewardPlotType[iIndex] : NO_EXPLORE_PLOT;
}

int CvTraitInfo::getExplorationRewardCommerceType(int iIndex) const
{
	return (iIndex >= 0 && iIndex < getNumExplorationRewards()) ? m_aiExplorationRewardCommerceType[iIndex] : NO_COMMERCE;
}

int CvTraitInfo::getExplorationRewardPercent(int iIndex) const
{
	return (iIndex >= 0 && iIndex < getNumExplorationRewards()) ? m_aiExplorationRewardPercent[iIndex] : 0;
}

// The sum of iPercent of the entries with this kind of plot and commerce
int CvTraitInfo::getExplorationRewardPercentFor(int iExplorePlot, int iCommerce) const
{
	int iPercent = 0;
	int iI;

	for (iI = 0; iI < getNumExplorationRewards(); iI++)
	{
		if (m_aiExplorationRewardPlotType[iI] == iExplorePlot && m_aiExplorationRewardCommerceType[iI] == iCommerce)
		{
			iPercent += m_aiExplorationRewardPercent[iI];
		}
	}

	return iPercent;
}

// iMaxNationalWondersPerCity (added by Trait Workshop): replaces MAX_NATIONAL_WONDERS_PER_CITY of GlobalDefines for the player
// (CvPlayer::getMaxNationalWondersPerCity). 0: not set, -1: no limit
int CvTraitInfo::getMaxNationalWondersPerCity() const
{
	return m_iMaxNationalWondersPerCity;
}

// iMaxNationalWondersPerCityForOCC (added by Trait Workshop): the same for MAX_NATIONAL_WONDERS_PER_CITY_FOR_OCC (a human player
// in a One-City Challenge game)
int CvTraitInfo::getMaxNationalWondersPerCityForOCC() const
{
	return m_iMaxNationalWondersPerCityForOCC;
}

// bHumanCanBeVassal (added by Trait Workshop): a human player with the trait can become the vassal of an AI player (BtS allows
// human vassals only of humans: CvPlayer::canTradeItem)
bool CvTraitInfo::isHumanCanBeVassal() const
{
	return m_bHumanCanBeVassal;
}

// bBasicTrait (added by Trait Workshop): one of the basic traits (the 11 leader traits of BtS). bGainTraitOnCapitalCapture and
// bGainTraitsOnElimination take these from the leader of the conquered player (CvPlayer::gainBasicTraitsOf)
bool CvTraitInfo::isBasicTrait() const
{
	return m_bBasicTrait;
}

// bGainTraitOnCapitalCapture (added by Trait Workshop): conquering the capital of a player gives one random basic trait of that
// player that we do not have (CvPlayer::acquireCity)
bool CvTraitInfo::isGainTraitOnCapitalCapture() const
{
	return m_bGainTraitOnCapitalCapture;
}

// bGainTraitsOnElimination (added by Trait Workshop): eliminating a player gives all basic traits of that player that we do not
// have (CvPlayer::setAlive; the player who conquered its last city)
bool CvTraitInfo::isGainTraitsOnElimination() const
{
	return m_bGainTraitsOnElimination;
}

// RandomBasicTraits (iTurns, iCount; added by Trait Workshop; the Insane trait of FFH2): every iTurns turns (scaled by the game
// speed), the player gets iCount random basic traits in place of the ones it got last time (CvPlayer::doRandomBasicTraits).
// isRandomBasicTraits: the element is there
bool CvTraitInfo::isRandomBasicTraits() const
{
	return m_bRandomBasicTraits;
}

int CvTraitInfo::getRandomBasicTraitTurns() const
{
	return m_iRandomBasicTraitTurns;
}

int CvTraitInfo::getRandomBasicTraitCount() const
{
	return m_iRandomBasicTraitCount;
}

// GainTraitsOnFriendly (bAll; added by Trait Workshop): when an AI player first becomes friendly to the player, the player gets the
// basic traits of that player it does not have yet (CvPlayer::doGainTraitsOnFriendly). bAll 0: one of them at random, 1: all.
// isGainTraitsOnFriendly: the element is there
bool CvTraitInfo::isGainTraitsOnFriendly() const
{
	return m_bGainTraitsOnFriendly;
}

bool CvTraitInfo::isGainTraitsOnFriendlyAll() const
{
	return m_bGainTraitsOnFriendlyAll;
}

// iMaxExperienceAfterUpgrade (added by Trait Workshop): replaces MAX_EXPERIENCE_AFTER_UPGRADE, see
// CvPlayer::getMaxExperienceAfterUpgrade
int CvTraitInfo::getMaxExperienceAfterUpgrade() const
{
	return m_iMaxExperienceAfterUpgrade;
}

// bUpgradeKeepMoves (added by Trait Workshop): an upgraded unit keeps the moves it had (CvUnit::upgrade)
bool CvTraitInfo::isUpgradeKeepMoves() const
{
	return m_bUpgradeKeepMoves;
}

// bUpgradeWithoutMoves (added by Trait Workshop): a unit with no moves left can upgrade (CvUnit::isReadyForUpgrade)
bool CvTraitInfo::isUpgradeWithoutMoves() const
{
	return m_bUpgradeWithoutMoves;
}

// iExpOutsideBordersChange (added by Trait Workshop): experience added to the combat experience outside our borders
int CvTraitInfo::getExpOutsideBordersChange() const
{
	return m_iExpOutsideBordersChange;
}

// iWeLoveTheKingChance (added by Trait Workshop): % chance each turn that a city able to celebrate celebrates
int CvTraitInfo::getWeLoveTheKingChance() const
{
	return m_iWeLoveTheKingChance;
}

// SpecialistSlotChanges (added by Trait Workshop): slots of the specialist in every city, -1 (any negative value) for no limit
int CvTraitInfo::getSpecialistSlotChange(int iSpecialist) const
{
	if (iSpecialist < 0 || iSpecialist >= (int)m_aiSpecialistSlotChange.size())
	{
		return 0;
	}
	return m_aiSpecialistSlotChange[iSpecialist];
}

// RevealBonuses (added by Trait Workshop): the team sees the bonus without its TechReveal, as the random events that reveal a
// bonus. Using it (TechCityTrade) still needs the tech (CvTeam::isTraitRevealedBonus)
bool CvTraitInfo::isRevealBonus(int iBonus) const
{
	FAssertMsg(iBonus < GC.getNumBonusInfos(), "Index out of bounds");
	FAssertMsg(iBonus > -1, "Index out of bounds");
	return m_pabRevealBonus ? m_pabRevealBonus[iBonus] : false;
}

// LockedImprovements (added by Trait Workshop): on the plots of the player, nothing replaces the improvement (CvPlot::canBuild)
// and the units of the player do not pillage it (CvUnit::canPillage)
bool CvTraitInfo::isLockedImprovement(int iImprovement) const
{
	FAssertMsg(iImprovement < GC.getNumImprovementInfos(), "Index out of bounds");
	FAssertMsg(iImprovement > -1, "Index out of bounds");
	return m_pabLockedImprovement ? m_pabLockedImprovement[iImprovement] : false;
}

// NoTechProcesses (added by Trait Workshop): the cities can maintain the process without its tech (CvPlayer::canMaintain)
bool CvTraitInfo::isNoTechProcess(int iProcess) const
{
	FAssertMsg(iProcess > -1, "Index out of bounds");
	return (m_pabNoTechProcess != NULL && iProcess < GC.getNumProcessInfos()) ? m_pabNoTechProcess[iProcess] : false;
}

// Conscription/bNoExperiencePenalty (added by Trait Workshop): drafted units get all the experience of the city, not half
bool CvTraitInfo::isNoConscriptExperiencePenalty() const
{
	return m_bNoConscriptExperiencePenalty;
}

// FreeTechs (added by Trait Workshop): the team gets the tech at the start of the game (CvPlayer::initTraitFreeTechs)
bool CvTraitInfo::isFreeTech(int iTech) const
{
	FAssertMsg(iTech < GC.getNumTechInfos(), "Index out of bounds");
	FAssertMsg(iTech > -1, "Index out of bounds");
	return m_pabFreeTech ? m_pabFreeTech[iTech] : false;
}

// Element of a vector of values per info, 0 when the vector is empty (not set) or the index is out of it (added by Trait Workshop)
static int getVectorValue(const std::vector<int>& aiValues, int i)
{
	return ((i >= 0 && i < (int)aiValues.size()) ? aiValues[i] : 0);
}

// YieldChanges (added by Trait Workshop): yield of every city, as CommerceChanges for the commerce (CvCity::getTraitYield)
int CvTraitInfo::getYieldChange(int i) const
{
	FAssertMsg(i < NUM_YIELD_TYPES, "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return m_paiYieldChange ? m_paiYieldChange[i] : 0;
}

int* CvTraitInfo::getYieldChangeArray() const
{
	return m_paiYieldChange;
}

// iHealthPerReligion (added by Trait Workshop): health of a city for each religion in it, as iHappinessPerReligion
int CvTraitInfo::getHealthPerReligion() const
{
	return m_iHealthPerReligion;
}

// YieldPerReligion (added by Trait Workshop): yield of a city for each religion in it, as CommercePerReligion
int CvTraitInfo::getYieldPerReligion(int i) const
{
	FAssertMsg(i < NUM_YIELD_TYPES, "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return m_paiYieldPerReligion ? m_paiYieldPerReligion[i] : 0;
}

// Religion/YieldPercents (added by Trait Workshop): % of the yield of a city for each religion in it (CvCity::getCityEffectYieldModifier)
int CvTraitInfo::getYieldPercentPerReligion(int i) const
{
	return getVectorValue(m_aiYieldPercentPerReligion, i);
}

bool CvTraitInfo::isAnyYieldPercentPerReligion() const
{
	return !m_aiYieldPercentPerReligion.empty();
}

// FeatureHappinessChanges (added by Trait Workshop): as the civics, happiness for each such feature in the city radius
int CvTraitInfo::getFeatureHappinessChange(int iFeature) const
{
	return getVectorValue(m_aiFeatureHappinessChange, iFeature);
}

// WorldWonderYieldChanges / GlobalWorldWonderYieldChanges (added by Trait Workshop): as the commerce versions
int CvTraitInfo::getWorldWonderYieldChange(int i) const
{
	FAssertMsg(i < NUM_YIELD_TYPES, "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return m_paiWorldWonderYieldChange ? m_paiWorldWonderYieldChange[i] : 0;
}

int CvTraitInfo::getGlobalWorldWonderYieldChange(int i) const
{
	FAssertMsg(i < NUM_YIELD_TYPES, "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return m_paiGlobalWorldWonderYieldChange ? m_paiGlobalWorldWonderYieldChange[i] : 0;
}

// SpecialistExtraYields (added by Trait Workshop): yield of every specialist, as SpecialistExtraCommerces
int CvTraitInfo::getSpecialistExtraYield(int i) const
{
	FAssertMsg(i < NUM_YIELD_TYPES, "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return m_paiSpecialistExtraYield ? m_paiSpecialistExtraYield[i] : 0;
}

int* CvTraitInfo::getSpecialistExtraYieldArray() const
{
	return m_paiSpecialistExtraYield;
}

// iNonStateReligionHappiness (added by Trait Workshop): as the civics, happiness for each religion other than the state religion
int CvTraitInfo::getNonStateReligionHappiness() const
{
	return m_iNonStateReligionHappiness;
}

// BuildingHappinessChanges / BuildingHealthChanges (added by Trait Workshop): as the civics, for the buildings of the class
int CvTraitInfo::getBuildingHappinessChange(int iBuildingClass) const
{
	return getVectorValue(m_aiBuildingHappinessChange, iBuildingClass);
}

int CvTraitInfo::getBuildingHealthChange(int iBuildingClass) const
{
	return getVectorValue(m_aiBuildingHealthChange, iBuildingClass);
}

// BuildingEraChanges (added by Trait Workshop): the yields and the commerce of the buildings of the class for each era that the owner has
// entered since the building was built (CvCity::getBuildingEraYield, getBuildingEraCommerce)
int CvTraitInfo::getBuildingEraCommerceChange(int iBuildingClass, int iCommerce) const
{
	if ((iBuildingClass < 0) || (iBuildingClass >= (int)m_aaiBuildingEraCommerceChange.size()) || (iCommerce < 0) || (iCommerce >= NUM_COMMERCE_TYPES))
	{
		return 0;
	}
	return m_aaiBuildingEraCommerceChange[iBuildingClass][iCommerce];
}

// The commerces of one building class, or NULL when the trait has none (for the help text)
int* CvTraitInfo::getBuildingEraCommerceChangeArray(int iBuildingClass) const
{
	if ((iBuildingClass < 0) || (iBuildingClass >= (int)m_aaiBuildingEraCommerceChange.size()))
	{
		return NULL;
	}
	return const_cast<int*>(&m_aaiBuildingEraCommerceChange[iBuildingClass][0]);
}

int CvTraitInfo::getBuildingEraYieldChange(int iBuildingClass, int iYield) const
{
	if ((iBuildingClass < 0) || (iBuildingClass >= (int)m_aaiBuildingEraYieldChange.size()) || (iYield < 0) || (iYield >= NUM_YIELD_TYPES))
	{
		return 0;
	}
	return m_aaiBuildingEraYieldChange[iBuildingClass][iYield];
}

int* CvTraitInfo::getBuildingEraYieldChangeArray(int iBuildingClass) const
{
	if ((iBuildingClass < 0) || (iBuildingClass >= (int)m_aaiBuildingEraYieldChange.size()))
	{
		return NULL;
	}
	return const_cast<int*>(&m_aaiBuildingEraYieldChange[iBuildingClass][0]);
}

bool CvTraitInfo::isAnyBuildingEraYieldChange() const
{
	return !m_aaiBuildingEraYieldChange.empty();
}

// NationalWonderMaxChanges (added by Trait Workshop): more (or fewer) copies of the national wonders of the building class the
// player can have (CvPlayer::getMaxPlayerBuildingClassInstances)
int CvTraitInfo::getNationalWonderMaxChange(int iBuildingClass) const
{
	return getVectorValue(m_aiNationalWonderMaxChange, iBuildingClass);
}

// BonusHappinessChanges / BonusHealthChanges (added by Trait Workshop): as the buildings, for each city with the bonus
int CvTraitInfo::getBonusHappinessChange(int iBonus) const
{
	return getVectorValue(m_aiBonusHappinessChange, iBonus);
}

int CvTraitInfo::getBonusHealthChange(int iBonus) const
{
	return getVectorValue(m_aiBonusHealthChange, iBonus);
}

bool CvTraitInfo::isAnyBonusHappinessOrHealthChange() const
{
	return (!m_aiBonusHappinessChange.empty() || !m_aiBonusHealthChange.empty());
}

// iBonusStackLimit (added by Trait Workshop): the happiness and health of a bonus count once per copy the city has, up to this
// many copies. 0: not set (once, as usual), -1: every copy (CvCity::getTraitBonusHappiness)
int CvTraitInfo::getBonusStackLimit() const
{
	return m_iBonusStackLimit;
}

// TerrainTrades (added by Trait Workshop): as the techs, the terrain connects the trade network of the team (CvPlayer::processTrait)
bool CvTraitInfo::isTerrainTrade(int iTerrain) const
{
	FAssertMsg(iTerrain < GC.getNumTerrainInfos(), "Index out of bounds");
	FAssertMsg(iTerrain > -1, "Index out of bounds");
	return m_pabTerrainTrade ? m_pabTerrainTrade[iTerrain] : false;
}

// TimeZones (added by Trait Workshop): the map has iNumZones zones from west to east, and for each one with a city of the player the
// capital gets the YieldModifiers and CommerceModifiers (CvTimeZones.cpp)
int CvTraitInfo::getNumTimeZones() const
{
	return m_iNumTimeZones;
}

// iMinLandPlots: a zone with fewer land plots than this (peaks not counted) is a sea zone, counted once a ship of the player
// has been in it
int CvTraitInfo::getSeaZoneLand() const
{
	return m_iSeaZoneLand;
}

int CvTraitInfo::getTimeZoneYieldModifier(int iYield) const
{
	FAssertMsg(iYield < NUM_YIELD_TYPES, "Index out of bounds");
	FAssertMsg(iYield > -1, "Index out of bounds");
	return (m_aiTimeZoneYieldModifiers.empty() ? 0 : m_aiTimeZoneYieldModifiers[iYield]);
}

int CvTraitInfo::getTimeZoneCommerceModifier(int iCommerce) const
{
	return getVectorValue(m_aiTimeZoneCommerceModifiers, iCommerce);
}

// CityEffects (added by Trait Workshop): effects in the cities of the player that meet the CityCondition of each item
// (CvPlayer::sumCityEffectValues). readCityEffects also reads the tags of v1.0 it replaces into it
int CvTraitInfo::getNumCityEffects() const
{
	return (int)m_aCityEffects.size();
}

const CityEffect& CvTraitInfo::getCityEffect(int i) const
{
	FAssertMsg(i < getNumCityEffects(), "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return m_aCityEffects[i];
}

bool CvTraitInfo::isAnyCityEffect() const
{
	return !m_aCityEffects.empty();
}

bool CvTraitInfo::isAnyCityTerrainYieldPercent() const
{
	int iI;

	for (iI = 0; iI < getNumCityEffects(); iI++)
	{
		if (!m_aCityEffects[iI].aaiTerrainYieldPercents.empty())
		{
			return true;
		}
	}

	return false;
}

bool CvTraitInfo::isAnyNearbyCityCommerce() const
{
	int iI;

	for (iI = 0; iI < getNumCityEffects(); iI++)
	{
		if (m_aCityEffects[iI].isNearbyCityCommerce())
		{
			return true;
		}
	}

	return false;
}

bool CvTraitInfo::isAnyCityTradeRoutes() const
{
	int iI;

	for (iI = 0; iI < getNumCityEffects(); iI++)
	{
		if (m_aCityEffects[iI].iTradeRoutes != 0)
		{
			return true;
		}
	}

	return false;
}

// CityCondition (added by Trait Workshop): see CvInfos.h. CvCity::isCityConditionMet checks it
bool CityCondition::isEmpty() const
{
	return (getNumSet() == 0);
}

int CityCondition::getNumSet() const
{
	int iNum = 0;

	iNum += (bCapital ? 1 : 0);
	iNum += (bCoastal ? 1 : 0);
	iNum += (bFreshWater ? 1 : 0);
	iNum += (bRiver ? 1 : 0);
	iNum += (bFormerCapital ? 1 : 0);
	iNum += (bHills ? 1 : 0);
	iNum += (bOverseas ? 1 : 0);
	iNum += (bConquered ? 1 : 0);
	iNum += (bStateReligion ? 1 : 0);
	iNum += ((iMinPopulation > 0) ? 1 : 0);
	iNum += ((iMaxPopulation > 0) ? 1 : 0);
	iNum += ((iMinReligions > 0) ? 1 : 0);

	return iNum;
}

// Reads the node CityCondition under the current node, if it is there
void CityCondition::read(CvXMLLoadUtility* pXML)
{
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "CityCondition"))
	{
		pXML->GetChildXmlValByName(&bCapital, "bCapital");
		pXML->GetChildXmlValByName(&bCoastal, "bCoastal");
		pXML->GetChildXmlValByName(&bFreshWater, "bFreshWater");
		pXML->GetChildXmlValByName(&bRiver, "bRiver");
		pXML->GetChildXmlValByName(&bFormerCapital, "bFormerCapital");
		pXML->GetChildXmlValByName(&bHills, "bHills");
		pXML->GetChildXmlValByName(&bOverseas, "bOverseas");
		pXML->GetChildXmlValByName(&bConquered, "bConquered");
		pXML->GetChildXmlValByName(&bStateReligion, "bStateReligion");
		pXML->GetChildXmlValByName(&iMinPopulation, "iMinPopulation");
		pXML->GetChildXmlValByName(&iMaxPopulation, "iMaxPopulation");
		pXML->GetChildXmlValByName(&iMinReligions, "iMinReligions");
		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
}

// CapitalBuildingEffect (added by Trait Workshop): see CvInfos.h
int CapitalBuildingEffect::getFreeSpecialist() const
{
	return iFreeSpecialist;
}

int CapitalBuildingEffect::getHappiness() const
{
	return iHappiness;
}

int CapitalBuildingEffect::getHealth() const
{
	return iHealth;
}

int CapitalBuildingEffect::getYieldChange(int iYield) const
{
	return getVectorValue(aiYieldChanges, iYield);
}

int CapitalBuildingEffect::getCommerceChange(int iCommerce) const
{
	return getVectorValue(aiCommerceChanges, iCommerce);
}

// CityEffect (added by Trait Workshop): see CvInfos.h
int CityEffect::getHappiness() const
{
	return iHappiness;
}

int CityEffect::getHealth() const
{
	return iHealth;
}

int CityEffect::getFreeSpecialist() const
{
	return iFreeSpecialist;
}

int CityEffect::getTradeRoutes() const
{
	return iTradeRoutes;
}

int CityEffect::getFreshWater() const
{
	return (bFreshWater ? 1 : 0);
}

int CityEffect::getAddsFreshWater() const
{
	return (bAddsFreshWater ? 1 : 0);
}

int CityEffect::getFreeCitizen() const
{
	return iFreeCitizen;
}

int CityEffect::getYieldChange(int iYield) const
{
	return getVectorValue(aiYieldChanges, iYield);
}

int CityEffect::getCommerceChange(int iCommerce) const
{
	return getVectorValue(aiCommerceChanges, iCommerce);
}

int CityEffect::getPopulationYieldPercent(int iYield) const
{
	return getVectorValue(aiPopulationYieldPercents, iYield);
}

int CityEffect::getPopulationCommercePercent(int iCommerce) const
{
	return getVectorValue(aiPopulationCommercePercents, iCommerce);
}

int CityEffect::getYieldModifier(int iYield) const
{
	return getVectorValue(aiYieldModifiers, iYield);
}

int CityEffect::getCommerceModifier(int iCommerce) const
{
	return getVectorValue(aiCommerceModifiers, iCommerce);
}

int CityEffect::getTerrainYieldPercent(int iTerrain, int iYield) const
{
	if (iTerrain < 0 || iTerrain >= (int)aaiTerrainYieldPercents.size())
	{
		return 0;
	}
	return getVectorValue(aaiTerrainYieldPercents[iTerrain], iYield);
}

int CityEffect::getBuildingProductionModifier(int iBuildingClass) const
{
	return getVectorValue(aiBuildingProductionModifiers, iBuildingClass);
}

int CityEffect::getNearbyCityCommerce(int iCommerce) const
{
	return ((iNearbyCityRange > 0) ? getVectorValue(aiNearbyCityCommerce, iCommerce) : 0);
}

bool CityEffect::isNearbyCityCommerce() const
{
	return (iNearbyCityRange > 0 && !aiNearbyCityCommerce.empty());
}

// No effect at all: readCityEffects leaves the item out, so every effect must be checked here
bool CityEffect::isEmpty() const
{
	return (iHappiness == 0 && iHealth == 0 && iFreeSpecialist == 0 && iTradeRoutes == 0 && !bFreshWater && !bAddsFreshWater && iFreeCitizen == 0 && aiYieldChanges.empty() && aiCommerceChanges.empty() && aiPopulationYieldPercents.empty() && aiPopulationCommercePercents.empty() && aiYieldModifiers.empty() && aiCommerceModifiers.empty() && aaiTerrainYieldPercents.empty() && aiBuildingProductionModifiers.empty() && aszBuildingProductionTypes.empty() && !isNearbyCityCommerce());
}

// The item applies to the unit or building (added by Trait Workshop). No flag: any unit or building
bool TraitHurry::isTarget(UnitTypes eUnit, BuildingTypes eBuilding) const
{
	if (!bUnitsOnly && !bBuildingsOnly && !bWondersOnly && !bWorldWondersOnly && !bNationalWondersOnly)
	{
		return (eUnit != NO_UNIT || eBuilding != NO_BUILDING);
	}

	if (eUnit != NO_UNIT)
	{
		return bUnitsOnly;
	}

	if (eBuilding != NO_BUILDING)
	{
		BuildingClassTypes eClass = (BuildingClassTypes)GC.getBuildingInfo(eBuilding).getBuildingClassType();

		if (bBuildingsOnly || (bWondersOnly && isLimitedWonderClass(eClass)) || (bWorldWondersOnly && isWorldWonderClass(eClass)) || (bNationalWondersOnly && isNationalWonderClass(eClass)))
		{
			return true;
		}
	}

	return false;
}

// Hurrys (added by Trait Workshop): see TraitHurry and CvPlayer::isTraitHurry
int CvTraitInfo::getNumHurrys() const
{
	return (int)m_aHurrys.size();
}

const TraitHurry& CvTraitInfo::getHurry(int i) const
{
	FAssertMsg(i >= 0 && i < getNumHurrys(), "Index out of bounds");
	return m_aHurrys[i];
}

int CvTraitInfo::getHurryType(int i) const
{
	return getHurry(i).iHurry;
}

int CvTraitInfo::getHurryCostModifier(int i) const
{
	return getHurry(i).iCostModifier;
}

int CvTraitInfo::getHurryExperience(int i) const
{
	return getHurry(i).iExperience;
}

// SpecialistGreatPeoplePoints (added by Trait Workshop): the points each specialist gives for a great person
// (CvCity::processTraitGreatPeoplePoints)
int CvTraitInfo::getNumSpecialistGreatPeoplePoints() const
{
	return (int)m_aSpecialistGreatPeoplePoints.size();
}

const SpecialistGreatPeoplePoint& CvTraitInfo::getSpecialistGreatPeoplePoint(int i) const
{
	FAssertMsg(i >= 0 && i < getNumSpecialistGreatPeoplePoints(), "Index out of bounds");
	return m_aSpecialistGreatPeoplePoints[i];
}

int CvTraitInfo::getSpecialistGreatPeopleSpecialist(int i) const
{
	return ((i >= 0 && i < getNumSpecialistGreatPeoplePoints()) ? m_aSpecialistGreatPeoplePoints[i].iSpecialist : NO_SPECIALIST);
}

int CvTraitInfo::getSpecialistGreatPeopleUnitClass(int i) const
{
	return ((i >= 0 && i < getNumSpecialistGreatPeoplePoints()) ? m_aSpecialistGreatPeoplePoints[i].iUnitClass : NO_UNITCLASS);
}

int CvTraitInfo::getSpecialistGreatPeoplePoints(int i) const
{
	return ((i >= 0 && i < getNumSpecialistGreatPeoplePoints()) ? m_aSpecialistGreatPeoplePoints[i].iPoints : 0);
}

// ImprovementSpecialistThresholds (added by Trait Workshop): a city has a free specialist for every so many of its plots with the
// improvement (CvCity::getTraitImprovementSpecialists). 0 = none
int CvTraitInfo::getImprovementSpecialistThreshold(int iImprovement) const
{
	return getVectorValue(m_aiImprovementSpecialistThreshold, iImprovement);
}

bool CvTraitInfo::isAnyImprovementSpecialistThreshold() const
{
	return !m_aiImprovementSpecialistThreshold.empty();
}

// FreeBonuses (added by Trait Workshop): as FreeBonus of the buildings, the player has the bonuses in the trade network of the
// capital, as the imported ones (CvPlot::updatePlotGroupBonus), so they follow the capital
int CvTraitInfo::getFreeBonus(int iBonus) const
{
	return getVectorValue(m_aiFreeBonus, iBonus);
}

bool CvTraitInfo::isAnyFreeBonus() const
{
	return !m_aiFreeBonus.empty();
}

// BonusProductionModifiers (added by Trait Workshop): production % in the cities with the bonus, of everything, or of the world
// wonders only (bWorldWondersOnly: getBonusWonderProductionModifier)
int CvTraitInfo::getBonusProductionModifier(int iBonus) const
{
	return getVectorValue(m_aiBonusProductionModifier, iBonus);
}

int CvTraitInfo::getBonusWonderProductionModifier(int iBonus) const
{
	return getVectorValue(m_aiBonusWonderProductionModifier, iBonus);
}

// CommerceHappinesses (as the buildings) and CommerceHealths (added by Trait Workshop): happiness / health of every city per 100%
// of the commerce rate (10 = +1 per 10%)
int CvTraitInfo::getCommerceHappiness(int i) const
{
	FAssertMsg(i < NUM_COMMERCE_TYPES, "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return m_paiCommerceHappiness ? m_paiCommerceHappiness[i] : 0;
}

int CvTraitInfo::getCommerceHealth(int i) const
{
	FAssertMsg(i < NUM_COMMERCE_TYPES, "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return m_paiCommerceHealth ? m_paiCommerceHealth[i] : 0;
}

// iBaseFreeUnits (added by Trait Workshop): as the civics, units the player supports for free
int CvTraitInfo::getBaseFreeUnits() const
{
	return m_iBaseFreeUnits;
}

// iBaseFreeMilitaryUnits (added by Trait Workshop): as the civics, military units the player supports for free
int CvTraitInfo::getBaseFreeMilitaryUnits() const
{
	return m_iBaseFreeMilitaryUnits;
}

// iFreeUnitsPopulationPercent (added by Trait Workshop): as the civics, free units: % of the total population
int CvTraitInfo::getFreeUnitsPopulationPercent() const
{
	return m_iFreeUnitsPopulationPercent;
}

// iFreeMilitaryUnitsPopulationPercent (added by Trait Workshop): as the civics, free military units: % of the total population
int CvTraitInfo::getFreeMilitaryUnitsPopulationPercent() const
{
	return m_iFreeMilitaryUnitsPopulationPercent;
}

// iGoldPerUnit (added by Trait Workshop): as the civics, gold for each unit beyond the free ones
int CvTraitInfo::getGoldPerUnit() const
{
	return m_iGoldPerUnit;
}

// iGoldPerMilitaryUnit (added by Trait Workshop): as the civics, gold for each military unit beyond the free ones
int CvTraitInfo::getGoldPerMilitaryUnit() const
{
	return m_iGoldPerMilitaryUnit;
}

// iNonMilitaryProductionModifier (added by Trait Workshop): production % of the units with bMilitaryProduction 0
int CvTraitInfo::getNonMilitaryProductionModifier() const
{
	return m_iNonMilitaryProductionModifier;
}

// iUnitUpkeepModifier (added by Trait Workshop): % change of the unit cost
int CvTraitInfo::getUnitUpkeepModifier() const
{
	return m_iUnitUpkeepModifier;
}

// iUnitSupplyModifier (added by Trait Workshop): % change of the supply cost of the units abroad
int CvTraitInfo::getUnitSupplyModifier() const
{
	return m_iUnitSupplyModifier;
}

// iCorporationMaintenanceModifier (added by Trait Workshop): as the civics, maintenance % of the corporations
int CvTraitInfo::getCorporationMaintenanceModifier() const
{
	return m_iCorporationMaintenanceModifier;
}

// iMaintenanceModifier (added by Trait Workshop): as the buildings, maintenance % of every city (CvCity::getMaintenanceModifier)
int CvTraitInfo::getMaintenanceModifier() const
{
	return m_iMaintenanceModifier;
}

// iMaxConscript (added by Trait Workshop): as the civics, units the player can draft per turn, before the world size modifier
int CvTraitInfo::getMaxConscript() const
{
	return m_iMaxConscript;
}

// Conscription/iPopulationModifier (added by Trait Workshop): % to the unit cost when the population lost by a draft is counted. See CvCity::getConscriptPopulation
int CvTraitInfo::getConscriptPopulationModifier() const
{
	return m_iConscriptPopulationModifier;
}

// Conscription/iMinCityPopulationChange (added by Trait Workshop): added to CONSCRIPT_MIN_CITY_POPULATION. See CvCity::conscriptMinCityPopulation
int CvTraitInfo::getConscriptMinCityPopulationChange() const
{
	return m_iConscriptMinCityPopulationChange;
}

// Conscription/iMinCulturePercentChange (added by Trait Workshop): added to CONSCRIPT_MIN_CULTURE_PERCENT. See CvCity::conscriptMinCulturePercent
int CvTraitInfo::getConscriptMinCulturePercentChange() const
{
	return m_iConscriptMinCulturePercentChange;
}

// Conscription/iPopAngerChange (added by Trait Workshop): added to CONSCRIPT_POP_ANGER. See CvCity::conscriptPopAnger
int CvTraitInfo::getConscriptPopAngerChange() const
{
	return m_iConscriptPopAngerChange;
}

// Conscription/iAngerLengthPercent (added by Trait Workshop): % to the turns of the anger of a draft. See CvCity::flatConscriptAngerLength
int CvTraitInfo::getConscriptAngerLengthPercent() const
{
	return m_iConscriptAngerLengthPercent;
}

// bMilitaryFoodProduction (added by Trait Workshop): as the civics, the food surplus goes into military units
bool CvTraitInfo::isMilitaryFoodProduction() const
{
	return m_bMilitaryFoodProduction;
}

// FoodProduction (added by Trait Workshop): as the civics (CvInfoTags.cpp)
const FoodProductionItems& CvTraitInfo::getFoodProductionItems() const
{
	return m_kFoodProduction;
}

bool CvTraitInfo::isFoodProductionUnits() const
{
	return m_kFoodProduction.bUnits;
}

bool CvTraitInfo::isFoodProductionBuildings() const
{
	return m_kFoodProduction.bBuildings;
}

bool CvTraitInfo::isFoodProductionWorldWonders() const
{
	return m_kFoodProduction.bWorldWonders;
}

bool CvTraitInfo::isFoodProductionNationalWonders() const
{
	return m_kFoodProduction.bNationalWonders;
}

bool CvTraitInfo::isFoodProductionProjects() const
{
	return m_kFoodProduction.bProjects;
}

// iHealRateChange (added by Trait Workshop): as the buildings, extra heal % of the units in every city (CvCity::getHealRate)
int CvTraitInfo::getHealRateChange() const
{
	return m_iHealRateChange;
}

// DomainFreeExperiences / DomainProductionModifiers (added by Trait Workshop): as the buildings, for every city
int CvTraitInfo::getDomainFreeExperience(int iDomain) const
{
	return getVectorValue(m_aiDomainFreeExperience, iDomain);
}

int CvTraitInfo::getDomainProductionModifier(int iDomain) const
{
	return getVectorValue(m_aiDomainProductionModifier, iDomain);
}

// iLargestCityHappiness (added by Trait Workshop): as the civics, happiness of the largest cities (CvPlayer::processTrait)
int CvTraitInfo::getLargestCityHappiness() const
{
	return m_iLargestCityHappiness;
}

// iHappyPerMilitaryUnit (added by Trait Workshop): as the civics, happiness for each military unit in a city (CvPlayer::processTrait)
int CvTraitInfo::getHappyPerMilitaryUnit() const
{
	return m_iHappyPerMilitaryUnit;
}

// iFoodKept (added by Trait Workshop): as the buildings, % of the food kept after growth in every city (CvCity::getMaxFoodKeptPercent)
int CvTraitInfo::getFoodKept() const
{
	return m_iFoodKept;
}

// FoodSharing (added by Trait Workshop): % of the surplus food of the cities that goes to the cities that would starve and to the small
// ones, and % of the surplus of a city where another citizen would be angry. See CvFoodSharing.cpp
int CvTraitInfo::getFoodSharingPercent() const
{
	return m_iFoodSharingPercent;
}

int CvTraitInfo::getFoodSharingCappedPercent() const
{
	return m_iFoodSharingCappedPercent;
}

// iDeliveryBonus (added by Trait Workshop): the food that goes to the other cities arrives that much % bigger
int CvTraitInfo::getFoodSharingDeliveryBonus() const
{
	return m_iFoodSharingDeliveryBonus;
}

// bNoUnhealthyPopulation (added by Trait Workshop): as the civics, no unhealthiness from the population (CvPlayer::processTrait)
bool CvTraitInfo::isNoUnhealthyPopulation() const
{
	return m_bNoUnhealthyPopulation;
}

// bBuildingOnlyHealthy (added by Trait Workshop): as the civics, no unhealthiness from the buildings (CvPlayer::processTrait)
bool CvTraitInfo::isBuildingOnlyHealthy() const
{
	return m_bBuildingOnlyHealthy;
}

// iCoastalTradeRoutes (added by Trait Workshop): as the buildings, trade routes of every coastal city (CvPlayer::processTrait)
int CvTraitInfo::getCoastalTradeRoutes() const
{
	return m_iCoastalTradeRoutes;
}

// iTradeRouteModifier (added by Trait Workshop): as the buildings, trade route yield % of every city (CvCity::totalTradeModifier)
int CvTraitInfo::getTradeRouteModifier() const
{
	return m_iTradeRouteModifier;
}

// iForeignTradeRouteModifier (added by Trait Workshop): as the buildings, foreign trade route yield % of every city (CvCity::getForeignTradeRouteModifier)
int CvTraitInfo::getForeignTradeRouteModifier() const
{
	return m_iForeignTradeRouteModifier;
}

// iTradeRouteCulturePercent (added by Trait Workshop): this % of the culture of a city also goes to each foreign city on its trade
// routes (CvCity::doTradeRouteCulture)
int CvTraitInfo::getTradeRouteCulturePercent() const
{
	return m_iTradeRouteCulturePercent;
}

// iTradeRouteCultureToCapitalPercent (added by Trait Workshop): this % of the culture of the foreign cities on the trade routes of all
// the cities also goes to the capital (CvCity::getTradeRouteCultureIncomeTimes100)
int CvTraitInfo::getTradeRouteCultureToCapitalPercent() const
{
	return m_iTradeRouteCultureToCapitalPercent;
}

// bKeepTradeRoutesDuringWar (added by Trait Workshop): a war does not cut the trade routes with foreign cities (CvCity::isTradeRoutePossible)
bool CvTraitInfo::isKeepTradeRoutesDuringWar() const
{
	return m_bKeepTradeRoutesDuringWar;
}

// TransitTrade (added by Trait Workshop): what the player gets from the trade between two other teams it can trade with itself
// (CvPlayer::updateTransitTrade, CvTradeRoutes.cpp)
bool CvTraitInfo::isTransitTrade() const
{
	return m_bTransitTrade;
}

int CvTraitInfo::getTransitTradeRoutePercent() const
{
	return m_iTransitTradeRoutePercent;
}

int CvTraitInfo::getTransitTradeMaxGold() const
{
	return m_iTransitTradeMaxGold;
}

bool CvTraitInfo::isTransitTradeSupplyBonuses() const
{
	return m_bTransitTradeSupplyBonuses;
}

int CvTraitInfo::getTransitTradeMaxBonuses() const
{
	return m_iTransitTradeMaxBonuses;
}

// IncomingTradeRoutes (added by Trait Workshop): the trade routes of the cities of other teams to the cities of the player
// (CvCity::preferTradeCities and CvPlayer::updateTransitTrade, CvTradeRoutes.cpp)
bool CvTraitInfo::isIncomingTradeRoutesPreferred() const
{
	return m_bIncomingTradeRoutesPreferred;
}

int CvTraitInfo::getIncomingTradeRoutePercent() const
{
	return m_iIncomingTradeRoutePercent;
}

int CvTraitInfo::getIncomingTradeMaxGold() const
{
	return m_iIncomingTradeMaxGold;
}

// iAllCityDefense (added by Trait Workshop): as the buildings, defense % of every city (CvPlayer::processTrait)
int CvTraitInfo::getAllCityDefense() const
{
	return m_iAllCityDefense;
}

// iBombardDefense (added by Trait Workshop): as the buildings, % less damage to the defense of every city from bombardment (CvCity::getBuildingBombardDefense)
int CvTraitInfo::getBombardDefense() const
{
	return m_iBombardDefense;
}

// iEspionageDefense (added by Trait Workshop): as the buildings, defense % of every city against espionage (CvCity::getEspionageDefenseModifier)
int CvTraitInfo::getEspionageDefense() const
{
	return m_iEspionageDefense;
}

// bStockEspionageBeforeContact (added by Trait Workshop): the espionage points the player makes before it has met another
// civilization are kept for the civilizations it meets, in BtS they are lost (CvPlayer::receiveEspionage)
bool CvTraitInfo::isStockEspionageBeforeContact() const
{
	return m_bStockEspionageBeforeContact;
}

// ImprovedBonusYieldChanges (added by Trait Workshop): yields of a plot with the bonus and an improvement that trades it
int CvTraitInfo::getImprovedBonusYieldChange(int iBonus, int iYield) const
{
	if ((iBonus < 0) || (iBonus >= (int)m_aaiImprovedBonusYieldChange.size()) || (iYield < 0) || (iYield >= NUM_YIELD_TYPES))
	{
		return 0;
	}
	return m_aaiImprovedBonusYieldChange[iBonus][iYield];
}

// HappyYieldPercents, HappyCommercePercents, HealthyYieldPercents and HealthyCommercePercents (added by Trait Workshop): the
// yield or commerce per extra happiness (health) in 1/100, see CvCity::updateMiseryChanges
int CvTraitInfo::getHappyYieldPercent(int i) const
{
	FAssertMsg(i < NUM_YIELD_TYPES, "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return m_paiHappyYieldPercent ? m_paiHappyYieldPercent[i] : 0;
}

int* CvTraitInfo::getHappyYieldPercentArray() const
{
	return m_paiHappyYieldPercent;
}

int CvTraitInfo::getHappyCommercePercent(int i) const
{
	FAssertMsg(i < NUM_COMMERCE_TYPES, "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return m_paiHappyCommercePercent ? m_paiHappyCommercePercent[i] : 0;
}

int* CvTraitInfo::getHappyCommercePercentArray() const
{
	return m_paiHappyCommercePercent;
}

int CvTraitInfo::getHealthyYieldPercent(int i) const
{
	FAssertMsg(i < NUM_YIELD_TYPES, "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return m_paiHealthyYieldPercent ? m_paiHealthyYieldPercent[i] : 0;
}

int* CvTraitInfo::getHealthyYieldPercentArray() const
{
	return m_paiHealthyYieldPercent;
}

int CvTraitInfo::getHealthyCommercePercent(int i) const
{
	FAssertMsg(i < NUM_COMMERCE_TYPES, "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return m_paiHealthyCommercePercent ? m_paiHealthyCommercePercent[i] : 0;
}

int* CvTraitInfo::getHealthyCommercePercentArray() const
{
	return m_paiHealthyCommercePercent;
}

const TCHAR* CvTraitInfo::getShortDescription() const
{
	return m_szShortDescription; 
}

void CvTraitInfo::setShortDescription(const TCHAR* szVal)
{
	m_szShortDescription = szVal; 
}

// Arrays

int CvTraitInfo::getExtraYieldThreshold(int i) const
{
	return m_paiExtraYieldThreshold ? m_paiExtraYieldThreshold[i] : -1; 
}

int CvTraitInfo::getTradeYieldModifier(int i) const
{
	return m_paiTradeYieldModifier ? m_paiTradeYieldModifier[i] : -1; 
}

int CvTraitInfo::getCommerceChange(int i) const			
{
	return m_paiCommerceChange ? m_paiCommerceChange[i] : -1; 
}

int CvTraitInfo::getCommerceModifier(int i) const		
{
	return m_paiCommerceModifier ? m_paiCommerceModifier[i] : -1; 
}

int CvTraitInfo::getYieldModifier(int i) const
{
	FAssertMsg(i < NUM_YIELD_TYPES, "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return m_paiYieldModifier ? m_paiYieldModifier[i] : 0;
}

int* CvTraitInfo::getYieldModifierArray() const
{
	return m_paiYieldModifier;
}

int CvTraitInfo::getSpecialistExtraCommerce(int i) const
{
	FAssertMsg(i < NUM_COMMERCE_TYPES, "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return m_paiSpecialistExtraCommerce ? m_paiSpecialistExtraCommerce[i] : 0;
}

int* CvTraitInfo::getSpecialistExtraCommerceArray() const
{
	return m_paiSpecialistExtraCommerce;
}

int CvTraitInfo::getUnitCombatFreeExperience(int i) const
{
	FAssertMsg(i < GC.getNumUnitCombatInfos(), "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return m_paiUnitCombatFreeExperience ? m_paiUnitCombatFreeExperience[i] : 0;
}

int CvTraitInfo::getUnitCombatProductionModifier(int i) const
{
	FAssertMsg(i < GC.getNumUnitCombatInfos(), "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return m_paiUnitCombatProductionModifier ? m_paiUnitCombatProductionModifier[i] : 0;
}

int CvTraitInfo::getUnitCombatUpgradeDiscount(int i) const
{
	FAssertMsg(i < GC.getNumUnitCombatInfos(), "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return m_paiUnitCombatUpgradeDiscount ? m_paiUnitCombatUpgradeDiscount[i] : 0;
}

bool CvTraitInfo::isUpgradeAnywhereUnitCombat(int i) const
{
	FAssertMsg(i < GC.getNumUnitCombatInfos(), "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return m_pabUpgradeAnywhereUnitCombat ? m_pabUpgradeAnywhereUnitCombat[i] : false;
}

bool CvTraitInfo::isUpgradeAnywhereExcludeEnemy(int i) const
{
	FAssertMsg(i < GC.getNumUnitCombatInfos(), "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return m_pabUpgradeAnywhereExcludeEnemy ? m_pabUpgradeAnywhereExcludeEnemy[i] : false;
}

// Builds with an improvement keep the feature on the plots of the player (added by Trait Workshop, as FFH2's civilizations)
bool CvTraitInfo::isMaintainFeatures(int i) const
{
	FAssertMsg(i < GC.getNumFeatureInfos(), "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return m_pabMaintainFeatures ? m_pabMaintainFeatures[i] : false;
}

// The route type the feature counts as in the territory of the player (added by Trait Workshop; NO_ROUTE: none)
// TerritoryRoutes (added by Trait Workshop): TERRAIN_HILL stands for hills, TERRAIN_PEAK for peaks (see CvPlayer::getTerritoryRouteType)
int CvTraitInfo::getTerritoryRouteType(int iTerrain) const
{
	return ((iTerrain > -1) && (iTerrain < (int)m_aiTerritoryRoute.size())) ? m_aiTerritoryRoute[iTerrain] : NO_ROUTE;
}

int CvTraitInfo::getFeatureRouteType(int i) const
{
	FAssertMsg(i < GC.getNumFeatureInfos(), "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return m_paiFeatureRoute ? m_paiFeatureRoute[i] : NO_ROUTE;
}

// NoObsolescence/bAllBuildings: no building of the player becomes obsolete (added by Trait Workshop)
bool CvTraitInfo::isIgnoreBuildingObsolescence() const
{
	return m_bIgnoreBuildingObsolescence;
}

// NoObsolescence/BuildingClasses: the buildings of the building class do not become obsolete for the player (added by Trait Workshop)
bool CvTraitInfo::isNoObsoleteBuildingClass(int i) const
{
	FAssertMsg(i < GC.getNumBuildingClassInfos(), "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return m_pabNoObsoleteBuildingClass ? m_pabNoObsoleteBuildingClass[i] : false;
}

// The buildings of the special building type (monasteries) do not become obsolete for the player (added by Trait Workshop)
// NoObsolescence/bAllBonuses and Bonuses (added by Trait Workshop): the bonuses of the team do not become obsolete
bool CvTraitInfo::isIgnoreBonusObsolescence() const
{
	return m_bIgnoreBonusObsolescence;
}

bool CvTraitInfo::isNoObsoleteBonus(int i) const
{
	FAssertMsg(i < GC.getNumBonusInfos(), "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return m_pabNoObsoleteBonus ? m_pabNoObsoleteBonus[i] : false;
}

bool CvTraitInfo::isBonusObsolescenceIgnored(int iBonus) const
{
	return (m_bIgnoreBonusObsolescence || isNoObsoleteBonus(iBonus));
}

bool CvTraitInfo::isNoObsoleteSpecialBuilding(int i) const
{
	FAssertMsg(i < GC.getNumSpecialBuildingInfos(), "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return m_pabNoObsoleteSpecialBuilding ? m_pabNoObsoleteSpecialBuilding[i] : false;
}

// Python hooks (added by Trait Workshop): the expression evaluated in CvTraitInterface.py, or an empty string
const TCHAR* CvTraitInfo::getPythonHook(TraitPythonHookTypes eHook) const
{
	FAssertMsg(eHook >= 0 && eHook < NUM_TRAIT_PYHOOK_TYPES, "Index out of bounds");
	return m_aszPythonHook[eHook];
}

const TCHAR* CvTraitInfo::getPythonHookByTag(const char* szTag) const
{
	int iI;

	for (iI = 0; iI < NUM_TRAIT_PYHOOK_TYPES; iI++)
	{
		if (strcmp(getTraitPythonHookTag((TraitPythonHookTypes)iI), szTag) == 0)
		{
			return m_aszPythonHook[iI];
		}
	}

	FAssertMsg(false, "Unknown trait hook");
	return "";
}

const char* getTraitPythonHookTag(TraitPythonHookTypes eHook)
{
#define TRAIT_PYHOOK_TAG(eName, szTag) szTag,
	static const char* const aszTags[NUM_TRAIT_PYHOOK_TYPES] = { TRAIT_PYHOOK_LIST(TRAIT_PYHOOK_TAG) };
#undef TRAIT_PYHOOK_TAG

	FAssertMsg(eHook >= 0 && eHook < NUM_TRAIT_PYHOOK_TYPES, "Index out of bounds");
	return aszTags[eHook];
}

// Abilities (added by Trait Workshop): what a tech does to the team, given by the trait (CvPlayer::processTraitAbilities)
bool CvTraitInfo::isAbility(TraitAbilityTypes eAbility) const
{
	FAssertMsg(eAbility >= 0 && eAbility < NUM_TRAIT_ABILITY_TYPES, "Index out of bounds");
	return m_abAbility[eAbility];
}

bool CvTraitInfo::isAbilityByTag(const char* szTag) const
{
	int iI;

	for (iI = 0; iI < NUM_TRAIT_ABILITY_TYPES; iI++)
	{
		if (strcmp(getTraitAbilityTag((TraitAbilityTypes)iI), szTag) == 0)
		{
			return m_abAbility[iI];
		}
	}

	FAssertMsg(false, "Unknown trait ability");
	return false;
}

int CvTraitInfo::getDomainExtraMoves(int iDomain) const
{
	FAssertMsg(iDomain >= 0 && iDomain < NUM_DOMAIN_TYPES, "Index out of bounds");
	return m_aiDomainExtraMoves[iDomain];
}

bool CvTraitInfo::isCommerceFlexible(int iCommerce) const
{
	FAssertMsg(iCommerce >= 0 && iCommerce < NUM_COMMERCE_TYPES, "Index out of bounds");
	return m_abCommerceFlexible[iCommerce];
}

int CvTraitInfo::getFeatureProductionModifier() const
{
	return m_iFeatureProductionModifier;
}

const char* getTraitAbilityTag(TraitAbilityTypes eAbility)
{
#define TRAIT_ABILITY_TAG(eName, szTag, szTextKey) szTag,
	static const char* const aszTags[NUM_TRAIT_ABILITY_TYPES] = { TRAIT_ABILITY_LIST(TRAIT_ABILITY_TAG) };
#undef TRAIT_ABILITY_TAG

	FAssertMsg(eAbility >= 0 && eAbility < NUM_TRAIT_ABILITY_TYPES, "Index out of bounds");
	return aszTags[eAbility];
}

const char* getTraitAbilityTextKey(TraitAbilityTypes eAbility)
{
#define TRAIT_ABILITY_TEXT_KEY(eName, szTag, szTextKey) szTextKey,
	static const char* const aszTextKeys[NUM_TRAIT_ABILITY_TYPES] = { TRAIT_ABILITY_LIST(TRAIT_ABILITY_TEXT_KEY) };
#undef TRAIT_ABILITY_TEXT_KEY

	FAssertMsg(eAbility >= 0 && eAbility < NUM_TRAIT_ABILITY_TYPES, "Index out of bounds");
	return aszTextKeys[eAbility];
}

// CivicRules (added by Trait Workshop): what a civic does to the player, given by the trait (CvPlayer::processTraitCivicRules)
bool CvTraitInfo::isCivicRule(TraitCivicRuleTypes eRule) const
{
	FAssertMsg(eRule >= 0 && eRule < NUM_TRAIT_CIVIC_RULE_TYPES, "Index out of bounds");
	return m_abCivicRule[eRule];
}

bool CvTraitInfo::isCivicRuleByTag(const char* szTag) const
{
	int iI;

	for (iI = 0; iI < NUM_TRAIT_CIVIC_RULE_TYPES; iI++)
	{
		if (strcmp(getTraitCivicRuleTag((TraitCivicRuleTypes)iI), szTag) == 0)
		{
			return m_abCivicRule[iI];
		}
	}

	FAssertMsg(false, "Unknown trait civic rule");
	return false;
}

const char* getTraitCivicRuleTag(TraitCivicRuleTypes eRule)
{
#define TRAIT_CIVIC_RULE_TAG(eName, szTag, szTextKey) szTag,
	static const char* const aszTags[NUM_TRAIT_CIVIC_RULE_TYPES] = { TRAIT_CIVIC_RULE_LIST(TRAIT_CIVIC_RULE_TAG) };
#undef TRAIT_CIVIC_RULE_TAG

	FAssertMsg(eRule >= 0 && eRule < NUM_TRAIT_CIVIC_RULE_TYPES, "Index out of bounds");
	return aszTags[eRule];
}

const char* getTraitCivicRuleTextKey(TraitCivicRuleTypes eRule)
{
#define TRAIT_CIVIC_RULE_TEXT_KEY(eName, szTag, szTextKey) szTextKey,
	static const char* const aszTextKeys[NUM_TRAIT_CIVIC_RULE_TYPES] = { TRAIT_CIVIC_RULE_LIST(TRAIT_CIVIC_RULE_TEXT_KEY) };
#undef TRAIT_CIVIC_RULE_TEXT_KEY

	FAssertMsg(eRule >= 0 && eRule < NUM_TRAIT_CIVIC_RULE_TYPES, "Index out of bounds");
	return aszTextKeys[eRule];
}

// RuleChanges (added by Trait Workshop): what the trait adds to a constant of GlobalDefines.xml for its player (CvRuleChanges.cpp)
int CvTraitInfo::getRuleChange(TraitRuleTypes eRule) const
{
	FAssertMsg(eRule >= 0 && eRule < NUM_TRAIT_RULE_TYPES, "Index out of bounds");
	return m_aiRuleChanges[eRule];
}

int CvTraitInfo::getRuleChangeByName(const char* szName) const
{
	TraitRuleTypes eRule = findTraitRule(szName);

	FAssertMsg(eRule != NO_TRAIT_RULE, "Unknown constant of RuleChanges");
	return ((eRule != NO_TRAIT_RULE) ? m_aiRuleChanges[eRule] : 0);
}

// BuildingEffects (added by Trait Workshop): what a building does to all the cities or to the player, given by the trait
// (CvPlayer::processTraitBuildingEffects, CvCity::getHurryAngerModifier / getMaxAirlift / getAirUnitCapacity, CvPlot::nuke)
int CvTraitInfo::getAnarchyModifier() const
{
	return m_iAnarchyModifier;
}

int CvTraitInfo::getHurryAngerModifier() const
{
	return m_iHurryAngerModifier;
}

int CvTraitInfo::getAirUnitCapacity() const
{
	return m_iAirUnitCapacity;
}

int CvTraitInfo::getAirlift() const
{
	return m_iAirlift;
}

// BuildingEffects/Airlift (added by Trait Workshop), the limits of iAirlift: see CvCity::getTraitAirlift and canTraitAirliftTo. The slots of the buildings
// (airport) have no limit
int CvTraitInfo::getAirliftRange() const
{
	return m_iAirliftRange;
}

const CityCondition& CvTraitInfo::getAirliftCityCondition() const
{
	return m_kAirliftCityCondition;
}

bool CvTraitInfo::isAirliftNoOcean() const
{
	return m_bAirliftNoOcean;
}

const TCHAR* CvTraitInfo::getAirliftText() const
{
	return m_szAirliftText;
}

const TCHAR* CvTraitInfo::getAirliftHelp() const
{
	return m_szAirliftHelp;
}

const TCHAR* CvTraitInfo::getAirliftButton() const
{
	return m_szAirliftButton;
}

int CvTraitInfo::getAirliftOceanTech() const
{
	return m_iAirliftOceanTech;
}

bool CvTraitInfo::isAllowsNukes() const
{
	return m_bAllowsNukes;
}

bool CvTraitInfo::isNukeImmuneBuildings() const
{
	return m_bNukeImmuneBuildings;
}

int CvTraitInfo::getGlobalSeaPlotYieldChange(int i) const
{
	FAssertMsg(i >= 0 && i < NUM_YIELD_TYPES, "Index out of bounds");
	return m_paiGlobalSeaPlotYieldChange ? m_paiGlobalSeaPlotYieldChange[i] : 0;
}

int* CvTraitInfo::getGlobalSeaPlotYieldChangeArray() const
{
	return m_paiGlobalSeaPlotYieldChange;
}

// BuildingEffects/iGlobalSpaceProductionModifier: CvPlayer::processTraitBuildingEffects adds it to CvPlayer::getSpaceProductionModifier
int CvTraitInfo::getGlobalSpaceProductionModifier() const
{
	return m_iGlobalSpaceProductionModifier;
}

// Spaceship (added by Trait Workshop): what a trait does to the launch of a victory with projects (CvTeam::getVictoryDelay and
// CvTeam::getLaunchSuccessRate sum the values of the players of the team)
int CvTraitInfo::getLaunchDelayPercent() const
{
	return m_iLaunchDelayPercent;
}

int CvTraitInfo::getLaunchSuccessChange() const
{
	return m_iLaunchSuccessChange;
}

// ConditionalFreeTraits (added by Trait Workshop): the traits the player has while the conditions hold
int CvTraitInfo::getNumConditionalFreeTraits() const
{
	return (int)m_aConditionalFreeTraits.size();
}

int CvTraitInfo::getConditionalFreeTraitType(int i) const
{
	FAssertMsg(i >= 0 && i < getNumConditionalFreeTraits(), "Index out of bounds");
	return m_aConditionalFreeTraits[i].iTrait;
}

const ConditionalFreeTrait& CvTraitInfo::getConditionalFreeTrait(int i) const
{
	FAssertMsg(i >= 0 && i < getNumConditionalFreeTraits(), "Index out of bounds");
	return m_aConditionalFreeTraits[i];
}

// PyCondition of an item of ConditionalFreeTraits, or an empty string: CvHookErrors.py looks for mistakes in it
const TCHAR* CvTraitInfo::getConditionalFreeTraitPyCondition(int i) const
{
	return getConditionalFreeTrait(i).szPyCondition;
}

// Actions (added by Trait Workshop): what happens at an event, without Python (CvActions.cpp)
const CvActionList& CvTraitInfo::getActions() const
{
	return m_kActions;
}

// bActionProgressScreen (added by Trait Workshop): the holder has a button on the main screen that opens a screen with how far the
// named Actions of the trait are (CvActionProgressScreen.py)
bool CvTraitInfo::isActionProgressScreen() const
{
	return m_bActionProgressScreen;
}

int CvTraitInfo::getNumActions() const
{
	return m_kActions.getNumActions();
}

const char* CvTraitInfo::getActionWhen(int i) const
{
	return m_kActions.getWhen(i);
}

const char* CvTraitInfo::getActionPython(int i) const
{
	return m_kActions.getPython(i);
}

const char* CvTraitInfo::getActionPyCondition(int i) const
{
	return m_kActions.getPyCondition(i);
}

// CvXMLLoadUtility::LoadPreMenuGlobals calls this after the other infos
void CvTraitInfo::resolveActions(int iTrait)
{
	m_kActions.resolveTypes(ACTION_OWNER_TRAIT, iTrait, getType());
}

int CvTraitInfo::isFreePromotion(int i) const
{
	return m_pabFreePromotion ? m_pabFreePromotion[i] : -1; 
}

int CvTraitInfo::isFreePromotionUnitCombat(int i) const
{
	return m_pabFreePromotionUnitCombat ? m_pabFreePromotionUnitCombat[i] : -1; 
}

int CvTraitInfo::getNumFreePromotionSets() const
{
	return (int)m_aabFreePromotionSetPromotion.size();
}

bool CvTraitInfo::isFreePromotionSetPromotion(int iSet, int iPromotion) const
{
	FAssertMsg(iSet < getNumFreePromotionSets(), "Index out of bounds");
	FAssertMsg(iSet > -1, "Index out of bounds");
	FAssertMsg(iPromotion < GC.getNumPromotionInfos(), "Index out of bounds");
	FAssertMsg(iPromotion > -1, "Index out of bounds");
	if ((iSet < 0) || (iSet >= getNumFreePromotionSets()) || (iPromotion < 0) || (iPromotion >= GC.getNumPromotionInfos()))
	{
		return false;
	}
	return m_aabFreePromotionSetPromotion[iSet][iPromotion];
}

bool CvTraitInfo::isFreePromotionSetUnitCombat(int iSet, int iUnitCombat) const
{
	FAssertMsg(iSet < getNumFreePromotionSets(), "Index out of bounds");
	FAssertMsg(iSet > -1, "Index out of bounds");
	FAssertMsg(iUnitCombat < GC.getNumUnitCombatInfos(), "Index out of bounds");
	FAssertMsg(iUnitCombat > -1, "Index out of bounds");
	if ((iSet < 0) || (iSet >= getNumFreePromotionSets()) || (iUnitCombat < 0) || (iUnitCombat >= GC.getNumUnitCombatInfos()))
	{
		return false;
	}
	return m_aabFreePromotionSetUnitCombat[iSet][iUnitCombat];
}

// FreePromotionUnitClasses, bFreePromotionNoUnitCombat and FreePromotionDomains of a FreePromotionSet (added by Trait Workshop)
bool CvTraitInfo::isFreePromotionSetUnitClass(int iSet, int iUnitClass) const
{
	if (iSet < 0 || iSet >= getNumFreePromotionSets())
	{
		return false;
	}
	return (std::find(m_aaiFreePromotionSetUnitClasses[iSet].begin(), m_aaiFreePromotionSetUnitClasses[iSet].end(), iUnitClass) != m_aaiFreePromotionSetUnitClasses[iSet].end());
}

bool CvTraitInfo::isFreePromotionSetNoUnitCombat(int iSet) const
{
	return (iSet > -1 && iSet < getNumFreePromotionSets()) ? m_abFreePromotionSetNoUnitCombat[iSet] : false;
}

// bFreePromotionAllUnitCombats (added by Trait Workshop): every unit with a unit combat (the combat units of all domains, or of
// FreePromotionDomains)
bool CvTraitInfo::isFreePromotionSetAllUnitCombats(int iSet) const
{
	return (iSet > -1 && iSet < getNumFreePromotionSets()) ? m_abFreePromotionSetAllUnitCombats[iSet] : false;
}

bool CvTraitInfo::isFreePromotionSetDomain(int iSet, int iDomain) const
{
	if (iSet < 0 || iSet >= getNumFreePromotionSets())
	{
		return false;
	}
	return (m_aaiFreePromotionSetDomains[iSet].empty() || std::find(m_aaiFreePromotionSetDomains[iSet].begin(), m_aaiFreePromotionSetDomains[iSet].end(), iDomain) != m_aaiFreePromotionSetDomains[iSet].end());
}

// The set gives its promotions to units of iUnit (added by Trait Workshop): its unit combat (any unit combat with
// bFreePromotionAllUnitCombats), its unit class, or any unit without a unit combat with bFreePromotionNoUnitCombat; and its
// domain, when the set has FreePromotionDomains
bool CvTraitInfo::isFreePromotionSetUnit(int iSet, int iUnit) const
{
	if (iSet < 0 || iSet >= getNumFreePromotionSets() || iUnit < 0 || iUnit >= GC.getNumUnitInfos())
	{
		return false;
	}

	CvUnitInfo& kUnit = GC.getUnitInfo((UnitTypes)iUnit);
	bool bTarget = ((kUnit.getUnitCombatType() != NO_UNITCOMBAT && (isFreePromotionSetAllUnitCombats(iSet) || isFreePromotionSetUnitCombat(iSet, kUnit.getUnitCombatType())))
		|| isFreePromotionSetUnitClass(iSet, kUnit.getUnitClassType())
		|| (kUnit.getUnitCombatType() == NO_UNITCOMBAT && isFreePromotionSetNoUnitCombat(iSet)));

	return (bTarget && isFreePromotionSetDomain(iSet, kUnit.getDomainType()));
}

bool CvTraitInfo::isUnitFreePromotion(int iUnit, int iPromotion) const
{
	for (int iSet = 0; iSet < getNumFreePromotionSets(); iSet++)
	{
		if (isFreePromotionSetPromotion(iSet, iPromotion) && isFreePromotionSetUnit(iSet, iUnit))
		{
			return true;
		}
	}
	return false;
}

// True if any FreePromotionSet gives iPromotion to units of iUnitCombat
bool CvTraitInfo::isUnitCombatFreePromotion(int iUnitCombat, int iPromotion) const
{
	for (int iSet = 0; iSet < getNumFreePromotionSets(); iSet++)
	{
		if (isFreePromotionSetUnitCombat(iSet, iUnitCombat) && isFreePromotionSetPromotion(iSet, iPromotion))
		{
			return true;
		}
	}
	return false;
}

int CvTraitInfo::getTerrainYieldChange(int iTerrain, int iYield) const
{
	FAssertMsg(iTerrain < GC.getNumTerrainInfos(), "Index out of bounds");
	FAssertMsg(iTerrain > -1, "Index out of bounds");
	FAssertMsg(iYield < NUM_YIELD_TYPES, "Index out of bounds");
	FAssertMsg(iYield > -1, "Index out of bounds");
	if ((iTerrain < 0) || (iTerrain >= (int)m_aaiTerrainYieldChange.size()) || (iYield < 0) || (iYield >= NUM_YIELD_TYPES))
	{
		return 0;
	}
	return m_aaiTerrainYieldChange[iTerrain][iYield];
}

// TerrainYieldChangesPerEra (added by Trait Workshop): times the current era of the player (0 in the ancient era)
int CvTraitInfo::getTerrainYieldChangePerEra(int iTerrain, int iYield) const
{
	if ((iTerrain < 0) || (iTerrain >= (int)m_aaiTerrainYieldChangePerEra.size()) || (iYield < 0) || (iYield >= NUM_YIELD_TYPES))
	{
		return 0;
	}
	return m_aaiTerrainYieldChangePerEra[iTerrain][iYield];
}

int CvTraitInfo::getFeatureYieldChange(int iFeature, int iYield) const
{
	FAssertMsg(iFeature < GC.getNumFeatureInfos(), "Index out of bounds");
	FAssertMsg(iFeature > -1, "Index out of bounds");
	FAssertMsg(iYield < NUM_YIELD_TYPES, "Index out of bounds");
	FAssertMsg(iYield > -1, "Index out of bounds");
	if ((iFeature < 0) || (iFeature >= (int)m_aaiFeatureYieldChange.size()) || (iYield < 0) || (iYield >= NUM_YIELD_TYPES))
	{
		return 0;
	}
	return m_aaiFeatureYieldChange[iFeature][iYield];
}

int CvTraitInfo::getFeatureProductionChange(int iFeature) const
{
	FAssertMsg(iFeature < GC.getNumFeatureInfos(), "Index out of bounds");
	FAssertMsg(iFeature > -1, "Index out of bounds");
	return ((iFeature > -1) && (iFeature < (int)m_aiFeatureProductionChange.size())) ? m_aiFeatureProductionChange[iFeature] : 0;
}

int CvTraitInfo::getFeatureGrowthChange(int iFeature) const
{
	FAssertMsg(iFeature < GC.getNumFeatureInfos(), "Index out of bounds");
	FAssertMsg(iFeature > -1, "Index out of bounds");
	return ((iFeature > -1) && (iFeature < (int)m_aiFeatureGrowthChange.size())) ? m_aiFeatureGrowthChange[iFeature] : 0;
}

int CvTraitInfo::getFeatureHealthChange(int iFeature) const
{
	FAssertMsg(iFeature < GC.getNumFeatureInfos(), "Index out of bounds");
	FAssertMsg(iFeature > -1, "Index out of bounds");
	return ((iFeature > -1) && (iFeature < (int)m_aiFeatureHealthChange.size())) ? m_aiFeatureHealthChange[iFeature] : 0;
}

int CvTraitInfo::getSpecialistYieldChange(int iSpecialist, int iYield) const
{
	if ((iSpecialist < 0) || (iSpecialist >= (int)m_aaiSpecialistYieldChange.size()) || (iYield < 0) || (iYield >= NUM_YIELD_TYPES))
	{
		return 0;
	}
	return m_aaiSpecialistYieldChange[iSpecialist][iYield];
}

int CvTraitInfo::getSpecialistCommerceChange(int iSpecialist, int iCommerce) const
{
	if ((iSpecialist < 0) || (iSpecialist >= (int)m_aaiSpecialistCommerceChange.size()) || (iCommerce < 0) || (iCommerce >= NUM_COMMERCE_TYPES))
	{
		return 0;
	}
	return m_aaiSpecialistCommerceChange[iSpecialist][iCommerce];
}

// The yields of one specialist type, or NULL when the trait has none (for the help text)
int* CvTraitInfo::getSpecialistYieldChangeArray(int iSpecialist) const
{
	if ((iSpecialist < 0) || (iSpecialist >= (int)m_aaiSpecialistYieldChange.size()))
	{
		return NULL;
	}
	return const_cast<int*>(&m_aaiSpecialistYieldChange[iSpecialist][0]);
}

int* CvTraitInfo::getSpecialistCommerceChangeArray(int iSpecialist) const
{
	if ((iSpecialist < 0) || (iSpecialist >= (int)m_aaiSpecialistCommerceChange.size()))
	{
		return NULL;
	}
	return const_cast<int*>(&m_aaiSpecialistCommerceChange[iSpecialist][0]);
}

int CvTraitInfo::getImprovementYieldChanges(int iImprovement, int iYield) const
{
	FAssertMsg(iImprovement < GC.getNumImprovementInfos(), "Index out of bounds");
	FAssertMsg(iImprovement > -1, "Index out of bounds");
	FAssertMsg(iYield < NUM_YIELD_TYPES, "Index out of bounds");
	FAssertMsg(iYield > -1, "Index out of bounds");
	if ((iImprovement < 0) || (iImprovement >= (int)m_aaiImprovementYieldChange.size()) || (iYield < 0) || (iYield >= NUM_YIELD_TYPES))
	{
		return 0;
	}
	return m_aaiImprovementYieldChange[iImprovement][iYield];
}

int CvTraitInfo::getRiverPlotYieldChange(int i) const
{
	FAssertMsg(i < NUM_YIELD_TYPES, "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return m_paiRiverPlotYieldChange ? m_paiRiverPlotYieldChange[i] : 0;
}

int* CvTraitInfo::getRiverPlotYieldChangeArray() const
{
	return m_paiRiverPlotYieldChange;
}

// RiverEdgeYieldPercents (added by Trait Workshop): % of a yield for each edge of a plot with a river along it (0 to 4 edges). The
// sum is rounded down: 100 gives +1 for each edge, 34 gives +1 for 3 edges (CvPlot::calculateTraitYieldChange)
int CvTraitInfo::getRiverEdgeYieldPercent(int i) const
{
	FAssertMsg(i < NUM_YIELD_TYPES, "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return m_paiRiverEdgeYieldPercent ? m_paiRiverEdgeYieldPercent[i] : 0;
}

// Water/LongAqueduct (added by Trait Workshop): the aqueduct of a city brings the water from the farthest peak, lake or oasis within
// iRange plots (at most MAX_LONG_AQUEDUCT_RANGE, 0 without the tag), or else from an adjacent hill. See CvAqueduct.cpp
int CvTraitInfo::getLongAqueductRange() const
{
	return m_iLongAqueductRange;
}

int CvTraitInfo::getLongAqueductBuildingClass() const
{
	return m_iLongAqueductBuildingClass;
}

bool CvTraitInfo::isLongAqueductBuildingClass(int i) const
{
	return (m_iLongAqueductRange > 0 && m_iLongAqueductBuildingClass == i);
}

int CvTraitInfo::getLongAqueductHealthPerPlot() const
{
	return m_iLongAqueductHealthPerPlot;
}

bool CvTraitInfo::isLongAqueductFreshWater() const
{
	return m_bLongAqueductFreshWater;
}

int CvTraitInfo::getLongAqueductPlotYieldChange(int i) const
{
	FAssertMsg(i < NUM_YIELD_TYPES, "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return m_paiLongAqueductPlotYieldChange ? m_paiLongAqueductPlotYieldChange[i] : 0;
}

int* CvTraitInfo::getLongAqueductPlotYieldChangeArray() const
{
	return m_paiLongAqueductPlotYieldChange;
}

// Yields of the lake plots in the territory of the player (added by Trait Workshop, from the Touhou Epic mod)
int CvTraitInfo::getLakePlotYieldChange(int i) const
{
	FAssertMsg(i < NUM_YIELD_TYPES, "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return m_paiLakePlotYieldChange ? m_paiLakePlotYieldChange[i] : 0;
}

int* CvTraitInfo::getLakePlotYieldChangeArray() const
{
	return m_paiLakePlotYieldChange;
}

// UniqueUnits and UniqueBuildings: for the players with this trait, instead of what the civilization has (added by Trait Workshop).
// See CvPlayer::getCivilizationUnit()
int CvTraitInfo::getNumUniqueUnits() const
{
	return (int)m_aiUniqueUnits.size();
}

int CvTraitInfo::getUniqueUnitClass(int i) const
{
	return m_aiUniqueUnitClasses[i];
}

int CvTraitInfo::getUniqueUnit(int i) const
{
	return m_aiUniqueUnits[i];
}

int CvTraitInfo::getUniqueUnitForClass(int iUnitClass) const
{
	int iI;

	for (iI = 0; iI < (int)m_aiUniqueUnits.size(); iI++)
	{
		if (m_aiUniqueUnitClasses[iI] == iUnitClass)
		{
			return m_aiUniqueUnits[iI];
		}
	}

	return NO_UNIT;
}

int CvTraitInfo::getNumUniqueBuildings() const
{
	return (int)m_aiUniqueBuildings.size();
}

int CvTraitInfo::getUniqueBuildingClass(int i) const
{
	return m_aiUniqueBuildingClasses[i];
}

int CvTraitInfo::getUniqueBuilding(int i) const
{
	return m_aiUniqueBuildings[i];
}

int CvTraitInfo::getUniqueBuildingForClass(int iBuildingClass) const
{
	int iI;

	for (iI = 0; iI < (int)m_aiUniqueBuildings.size(); iI++)
	{
		if (m_aiUniqueBuildingClasses[iI] == iBuildingClass)
		{
			return m_aiUniqueBuildings[iI];
		}
	}

	return NO_BUILDING;
}

// BuildingCosts (added by Trait Workshop): the production cost of the building for the players with the trait, instead of the cost of
// the building. It lets them construct a building without a cost (iCost -1: the headquarters of the corporations). 0: none
int CvTraitInfo::getBuildingProductionCost(int iBuilding) const
{
	return getVectorValue(m_aiBuildingCost, iBuilding);
}

int CvTraitInfo::getAngryYieldChange(int i) const
{
	FAssertMsg(i < NUM_YIELD_TYPES, "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return m_paiAngryYieldChange ? m_paiAngryYieldChange[i] : 0;
}

int* CvTraitInfo::getAngryYieldChangeArray() const
{
	return m_paiAngryYieldChange;
}

int CvTraitInfo::getAngryCommerceChange(int i) const
{
	FAssertMsg(i < NUM_COMMERCE_TYPES, "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return m_paiAngryCommerceChange ? m_paiAngryCommerceChange[i] : 0;
}

int* CvTraitInfo::getAngryCommerceChangeArray() const
{
	return m_paiAngryCommerceChange;
}

int CvTraitInfo::getUnhealthyYieldChange(int i) const
{
	FAssertMsg(i < NUM_YIELD_TYPES, "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return m_paiUnhealthyYieldChange ? m_paiUnhealthyYieldChange[i] : 0;
}

int* CvTraitInfo::getUnhealthyYieldChangeArray() const
{
	return m_paiUnhealthyYieldChange;
}

int CvTraitInfo::getUnhealthyCommerceChange(int i) const
{
	FAssertMsg(i < NUM_COMMERCE_TYPES, "Index out of bounds");
	FAssertMsg(i > -1, "Index out of bounds");
	return m_paiUnhealthyCommerceChange ? m_paiUnhealthyCommerceChange[i] : 0;
}

int* CvTraitInfo::getUnhealthyCommerceChangeArray() const
{
	return m_paiUnhealthyCommerceChange;
}

// Turns the types from readTypeList() into a flag per info (iNumInfos), or NULL when nothing is set. NONE is skipped,
// and an unknown type (or a type of another info class) shows the same message as FindInInfoClass.
static void resolveTypeList(const TCHAR* szListTag, const std::vector<CvString>& aszTypes, int iNumInfos, bool** ppabFlags)
{
	char szMessage[1024];
	int iIndex;
	int i, j;

	SAFE_DELETE_ARRAY(*ppabFlags);

	for (i = 0; i < (int)aszTypes.size(); i++)
	{
		if (aszTypes[i].empty() || aszTypes[i] == "NONE")
		{
			continue;
		}

		iIndex = GC.getInfoTypeForString(aszTypes[i].GetCString(), true);
		if (iIndex < 0 || iIndex >= iNumInfos)
		{
			sprintf(szMessage, "Tag: %s in %s of CIV4TraitInfos.xml was incorrect", aszTypes[i].GetCString(), szListTag);
			gDLL->MessageBox(szMessage, "XML Error");
			continue;
		}

		if (*ppabFlags == NULL)
		{
			*ppabFlags = new bool[iNumInfos];
			for (j = 0; j < iNumInfos; j++)
			{
				(*ppabFlags)[j] = false;
			}
		}
		(*ppabFlags)[iIndex] = true;
	}
}

// UniqueUnits and UniqueBuildings of the traits: pairs of a class and what the trait has for it (added by Trait Workshop)
static void readUniqueTypes(CvXMLLoadUtility* pXML, const TCHAR* szListTag, const TCHAR* szItemTag, const TCHAR* szClassTag, const TCHAR* szTypeTag, std::vector<CvString>& aszClasses, std::vector<CvString>& aszTypes)
{
	CvString szClass;
	CvString szType;

	aszClasses.clear();
	aszTypes.clear();

	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), szListTag))
	{
		if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), szItemTag))
		{
			do
			{
				pXML->GetChildXmlValByName(szClass, szClassTag);
				pXML->GetChildXmlValByName(szType, szTypeTag);
				aszClasses.push_back(szClass);
				aszTypes.push_back(szType);
			}
			while (gDLL->getXMLIFace()->LocateNextSiblingNodeByTagName(pXML->GetXML(), const_cast<TCHAR*>(szItemTag)));

			gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
		}

		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
}

static bool readCityEffectArray(CvXMLLoadUtility* pXML, const TCHAR* szTag, bool bCommerce, std::vector<int>& aiValues);

// CapitalBuildingEffects (added by Trait Workshop): the building classes are loaded after the traits, so they stay strings until readPass3()
static void readCapitalBuildingEffects(CvXMLLoadUtility* pXML, std::vector<CvString>& aszClasses, std::vector<CapitalBuildingEffect>& aEffects)
{
	CvString szClass;

	aszClasses.clear();
	aEffects.clear();

	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "CapitalBuildingEffects"))
	{
		if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "CapitalBuildingEffect"))
		{
			do
			{
				CapitalBuildingEffect kEffect;
				kEffect.iBuildingClass = NO_BUILDINGCLASS;
				pXML->GetChildXmlValByName(szClass, "BuildingClassType");
				pXML->GetChildXmlValByName(&kEffect.iFreeSpecialist, "iFreeSpecialist", 0);
				pXML->GetChildXmlValByName(&kEffect.iHappiness, "iHappiness", 0);
				pXML->GetChildXmlValByName(&kEffect.iHealth, "iHealth", 0);
				readCityEffectArray(pXML, "YieldChanges", false, kEffect.aiYieldChanges);
				readCityEffectArray(pXML, "CommerceChanges", true, kEffect.aiCommerceChanges);
				aszClasses.push_back(szClass);
				aEffects.push_back(kEffect);
			}
			while (gDLL->getXMLIFace()->LocateNextSiblingNodeByTagName(pXML->GetXML(), "CapitalBuildingEffect"));

			gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
		}

		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
}

// The part of read() for the simple values of the mod (iWorkerSpeedModifier ... bBarbarianAlly) (added by Trait Workshop)
void CvTraitInfo::readModValues(CvXMLLoadUtility* pXML)
{
	pXML->GetChildXmlValByName(&m_iWorkerSpeedModifier, "iWorkerSpeedModifier");
	pXML->GetChildXmlValByName(&m_iFreeExperience, "iFreeExperience");
	pXML->GetChildXmlValByName(&m_iMilitaryProductionModifier, "iMilitaryProductionModifier");
	pXML->GetChildXmlValByName(&m_iNonMilitaryProductionModifier, "iNonMilitaryProductionModifier");
	pXML->GetChildXmlValByName(&m_iImprovementUpgradeRateModifier, "iImprovementUpgradeRateModifier");
	pXML->GetChildXmlValByName(&m_iDistanceMaintenanceModifier, "iDistanceMaintenanceModifier");
	pXML->GetChildXmlValByName(&m_iNumCitiesMaintenanceModifier, "iNumCitiesMaintenanceModifier");
	pXML->GetChildXmlValByName(&m_iWarWearinessModifier, "iWarWearinessModifier");
	pXML->GetChildXmlValByName(&m_iFreeSpecialist, "iFreeSpecialist");
	pXML->GetChildXmlValByName(&m_iTradeRoutes, "iTradeRoutes");
	pXML->GetChildXmlValByName(&m_iExpInBorderModifier, "iExpInBorderModifier");
	pXML->GetChildXmlValByName(&m_iCityRadiusChange, "iCityRadiusChange");
	// The culture levels are loaded after the traits: readPass3() finds the type
	pXML->GetChildXmlValByName(m_szCityRadiusCultureLevel, "CityRadiusCultureLevel");
	pXML->GetChildXmlValByName(&m_iMaxCities, "iMaxCities");
	pXML->GetChildXmlValByName(&m_iMaxCitiesPercent, "iMaxCitiesPercent");
	pXML->GetChildXmlValByName(&m_bOneCityChallenge, "bOneCityChallenge");
	pXML->GetChildXmlValByName(&m_iSummonDuration, "iSummonDuration");
	pXML->GetChildXmlValByName(&m_iGoldenAgeModifier, "iGoldenAgeModifier");
	pXML->GetChildXmlValByName(&m_iCapitalBuildingProductionModifier, "iCapitalBuildingProductionModifier");
	pXML->GetChildXmlValByName(&m_iPillageGoldModifier, "iPillageGoldModifier");
	pXML->GetChildXmlValByName(&m_iUnitCostModifier, "iUnitCostModifier");
	pXML->GetChildXmlValByName(&m_iBuildingCostModifier, "iBuildingCostModifier");
	pXML->GetChildXmlValByName(&m_iMinCityRangeChange, "iMinCityRangeChange");
	pXML->GetChildXmlValByName(&m_bFoundInForeignTerritory, "bFoundInForeignTerritory");
	// SeaCities (the terrains are loaded before the traits)
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "SeaCities"))
	{
		CvString szIslandTerrain;
		pXML->GetChildXmlValByName(&m_bFoundInOcean, "bFoundInOcean");
		pXML->GetChildXmlValByName(szIslandTerrain, "IslandTerrain", "NONE");
		m_iIslandTerrain = pXML->FindInInfoClass(szIslandTerrain);
		pXML->GetChildXmlValByName(&m_bIslandHills, "bIslandHills");
		pXML->GetChildXmlValByName(&m_bNoInlandCities, "bNoInlandCities");
		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
	pXML->GetChildXmlValByName(&m_iReligionSpreadChange, "iReligionSpreadChange");
	pXML->GetChildXmlValByName(&m_iCorporationSpreadChange, "iCorporationSpreadChange");
	pXML->GetChildXmlValByName(&m_iInflationModifier, "iInflationModifier");
	pXML->GetChildXmlValByName(&m_bInlandCanals, "bInlandCanals");
}

// The part of read() for CityFoundedTerrains (added by Trait Workshop): the terrains are loaded before the traits. An item with a
// missing terrain, or one that would turn land into water or water into land, is dropped
void CvTraitInfo::readCityFoundedTerrains(CvXMLLoadUtility* pXML)
{
	m_iCityFoundedTerrainRange = 1;
	m_aiCityFoundedTerrainFrom.clear();
	m_aiCityFoundedTerrainTo.clear();
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "CityFoundedTerrains"))
	{
		pXML->GetChildXmlValByName(&m_iCityFoundedTerrainRange, "iRange", 1);

		if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "CityFoundedTerrain"))
		{
			do
			{
				CvString szTerrain;
				int iFrom;
				int iTo;

				pXML->GetChildXmlValByName(szTerrain, "TerrainType");
				iFrom = pXML->FindInInfoClass(szTerrain);
				szTerrain = "";
				pXML->GetChildXmlValByName(szTerrain, "NewTerrainType");
				iTo = pXML->FindInInfoClass(szTerrain);

				if (iFrom > -1 && iTo > -1 && iFrom != iTo && GC.getTerrainInfo((TerrainTypes)iFrom).isWater() == GC.getTerrainInfo((TerrainTypes)iTo).isWater())
				{
					m_aiCityFoundedTerrainFrom.push_back(iFrom);
					m_aiCityFoundedTerrainTo.push_back(iTo);
				}
			}
			while (gDLL->getXMLIFace()->LocateNextSiblingNodeByTagName(pXML->GetXML(), "CityFoundedTerrain"));

			gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
		}

		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
}

// The part of read() for CityFoundedUnits (added by Trait Workshop). v3 removed bCoastalOnly of v1.0 (CityCondition/bCoastal)
void CvTraitInfo::readCityFoundedUnits(CvXMLLoadUtility* pXML)
{
	CvString szTextVal;

	// CityFoundedUnits (added by Trait Workshop): the unit classes are loaded before the traits
	m_aiCityFoundedUnitClasses.clear();
	m_aiCityFoundedUnitNums.clear();
	m_aCityFoundedUnitConditions.clear();
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "CityFoundedUnits"))
	{
		if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "CityFoundedUnit"))
		{
			do
			{
				int iFoundedUnitClass;
				int iFoundedUnitNum = 1;
				CityCondition kFoundedUnitCondition;

				pXML->GetChildXmlValByName(szTextVal, "UnitClassType");
				iFoundedUnitClass = pXML->FindInInfoClass(szTextVal);
				pXML->GetChildXmlValByName(&iFoundedUnitNum, "iNumUnits", 1);
				kFoundedUnitCondition.read(pXML);

				if (iFoundedUnitClass > -1 && iFoundedUnitNum > 0)
				{
					m_aiCityFoundedUnitClasses.push_back(iFoundedUnitClass);
					m_aiCityFoundedUnitNums.push_back(iFoundedUnitNum);
					m_aCityFoundedUnitConditions.push_back(kFoundedUnitCondition);
				}
			}
			while (gDLL->getXMLIFace()->LocateNextSiblingNodeByTagName(pXML->GetXML(), "CityFoundedUnit"));

			gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
		}

		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
}

// The part of read() for SpecialBuildingProductionModifiers (added by Trait Workshop): the special buildings are loaded after the
// traits, so the types are kept as strings and resolved in readPass3
void CvTraitInfo::readSpecialBuildingProductionModifiers(CvXMLLoadUtility* pXML)
{
	CvString szTextVal;
	int iValue;

	m_aszSpecialBuildingProductionTypes.clear();
	m_aiSpecialBuildingProductionValues.clear();
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "SpecialBuildingProductionModifiers"))
	{
		if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "SpecialBuildingProductionModifier"))
		{
			do
			{
				iValue = 0;
				pXML->GetChildXmlValByName(szTextVal, "SpecialBuildingType");
				pXML->GetChildXmlValByName(&iValue, "iProductionModifier", 0);
				if (!szTextVal.empty() && szTextVal != "NONE" && iValue != 0)
				{
					m_aszSpecialBuildingProductionTypes.push_back(szTextVal);
					m_aiSpecialBuildingProductionValues.push_back(iValue);
				}
			}
			while (gDLL->getXMLIFace()->LocateNextSiblingNodeByTagName(pXML->GetXML(), "SpecialBuildingProductionModifier"));

			gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
		}

		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
}

// The part of read() for CivicOptionExtraSlots (added by Trait Workshop): the civic options are loaded after the traits, so the
// types are kept as strings and resolved in readPass3
void CvTraitInfo::readCivicOptionExtraSlots(CvXMLLoadUtility* pXML)
{
	CvString szTextVal;
	int iValue;

	m_aszCivicOptionExtraSlotTypes.clear();
	m_aiCivicOptionExtraSlotValues.clear();
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "CivicOptionExtraSlots"))
	{
		if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "CivicOptionExtraSlot"))
		{
			do
			{
				iValue = 0;
				pXML->GetChildXmlValByName(szTextVal, "CivicOptionType");
				pXML->GetChildXmlValByName(&iValue, "iExtraSlots", 0);
				if (!szTextVal.empty() && szTextVal != "NONE" && iValue != 0)
				{
					m_aszCivicOptionExtraSlotTypes.push_back(szTextVal);
					m_aiCivicOptionExtraSlotValues.push_back(iValue);
				}
			}
			while (gDLL->getXMLIFace()->LocateNextSiblingNodeByTagName(pXML->GetXML(), "CivicOptionExtraSlot"));

			gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
		}

		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
}

// The part of read() for ExplorationRewards (added by Trait Workshop). The commerce infos are loaded after the traits, so the
// names are matched here (CommerceTypes is a fixed enum, in the order of CIV4CommerceInfo.xml)
void CvTraitInfo::readExplorationRewards(CvXMLLoadUtility* pXML)
{
	static const char* aszExplorePlotNames[NUM_EXPLORE_PLOT_TYPES] =
	{
		"EXPLORE_PLOT_WATER",
		"EXPLORE_PLOT_HOME",
		"EXPLORE_PLOT_OVERSEAS_OLD_WORLD",
		"EXPLORE_PLOT_OVERSEAS_NEW_WORLD",
	};
	static const char* aszCommerceNames[NUM_COMMERCE_TYPES] =
	{
		"COMMERCE_GOLD",
		"COMMERCE_RESEARCH",
		"COMMERCE_CULTURE",
		"COMMERCE_ESPIONAGE",
	};
	CvString szTextVal;
	int iPlotType;
	int iCommerce;
	int iPercent;
	int iI;

	m_aiExplorationRewardPlotType.clear();
	m_aiExplorationRewardCommerceType.clear();
	m_aiExplorationRewardPercent.clear();
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "ExplorationRewards"))
	{
		if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "ExplorationReward"))
		{
			do
			{
				iPlotType = NO_EXPLORE_PLOT;
				pXML->GetChildXmlValByName(szTextVal, "ExplorePlotType");
				for (iI = 0; iI < NUM_EXPLORE_PLOT_TYPES; iI++)
				{
					if (szTextVal == aszExplorePlotNames[iI])
					{
						iPlotType = iI;
					}
				}
				FAssertMsg(iPlotType != NO_EXPLORE_PLOT, CvString::format("ExplorationRewards: unknown ExplorePlotType %s", szTextVal.c_str()).c_str());

				pXML->GetChildXmlValByName(szTextVal, "CommerceType");
				iCommerce = NO_COMMERCE;
				for (iI = 0; iI < NUM_COMMERCE_TYPES; iI++)
				{
					if (szTextVal == aszCommerceNames[iI])
					{
						iCommerce = iI;
					}
				}
				FAssertMsg(iCommerce != NO_COMMERCE, CvString::format("ExplorationRewards: unknown CommerceType %s", szTextVal.c_str()).c_str());

				iPercent = 0;
				pXML->GetChildXmlValByName(&iPercent, "iPercent", 0);

				// Negative rewards are not supported (the remainder carried to the next turn is never negative)
				if (iPlotType != NO_EXPLORE_PLOT && iCommerce >= 0 && iCommerce < NUM_COMMERCE_TYPES && iPercent > 0)
				{
					m_aiExplorationRewardPlotType.push_back(iPlotType);
					m_aiExplorationRewardCommerceType.push_back(iCommerce);
					m_aiExplorationRewardPercent.push_back(iPercent);
				}
			}
			while (gDLL->getXMLIFace()->LocateNextSiblingNodeByTagName(pXML->GetXML(), "ExplorationReward"));

			gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
		}

		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
}

// The part of read() for the start bias (added by Trait Workshop)
void CvTraitInfo::readStartBias(CvXMLLoadUtility* pXML)
{
	// StartBias (added by Trait Workshop): iCoastal, iRiver, iLake, Latitudes, Terrains, Features, BonusBiases, SeaStart.
	// The terrains and features are loaded before the traits, the bonuses after them
	m_aszStartBiasBonusTypes.clear();
	m_aiStartBiasBonusValues.clear();
	m_bSeaStart = false;
	m_iSeaStartUnitClass = NO_UNITCLASS;
	m_iSeaStartMinLandDistance = 0;
	m_iSeaStartMaxLandDistance = 0;
	// MapWrap (added by Trait Workshop): bWrapX, bWrapY, bMeltIce, bOwnerWrapX, bOwnerWrapY, bNoWrapX, bNoWrapY
	m_bWrapX = false;
	m_bWrapY = false;
	m_bMeltIce = false;
	m_bUnitsWrapX = false;
	m_bUnitsWrapY = false;
	m_bNoWrapX = false;
	m_bNoWrapY = false;
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "MapWrap"))
	{
		pXML->GetChildXmlValByName(&m_bWrapX, "bWrapX");
		pXML->GetChildXmlValByName(&m_bWrapY, "bWrapY");
		pXML->GetChildXmlValByName(&m_bMeltIce, "bMeltIce");
		readRenamedValue(pXML, &m_bUnitsWrapX, "bOwnerWrapX", "bUnitsWrapX", false);
		readRenamedValue(pXML, &m_bUnitsWrapY, "bOwnerWrapY", "bUnitsWrapY", false);
		pXML->GetChildXmlValByName(&m_bNoWrapX, "bNoWrapX");
		pXML->GetChildXmlValByName(&m_bNoWrapY, "bNoWrapY");
		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "StartBias"))
	{
		pXML->GetChildXmlValByName(&m_iStartBiasCoastal, "iCoastal");
		pXML->GetChildXmlValByName(&m_iStartBiasRiver, "iRiver");
		pXML->GetChildXmlValByName(&m_iStartBiasLake, "iLake");
		StartBiasLatitude::read(pXML, "Latitudes", getType(), m_aStartBiasLatitudes);
		pXML->SetVariableListTagPair(&m_piStartBiasTerrains, "Terrains", sizeof(GC.getTerrainInfo((TerrainTypes)0)), GC.getNumTerrainInfos());
		pXML->SetVariableListTagPair(&m_piStartBiasFeatures, "Features", sizeof(GC.getFeatureInfo((FeatureTypes)0)), GC.getNumFeatureInfos());
		if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "BonusBiases"))
		{
			if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "StartBiasBonus"))
			{
				do
				{
					CvString szBiasBonus;
					int iBiasBonus = 0;
					pXML->GetChildXmlValByName(szBiasBonus, "BonusType");
					pXML->GetChildXmlValByName(&iBiasBonus, "iStartBias");
					m_aszStartBiasBonusTypes.push_back(szBiasBonus);
					m_aiStartBiasBonusValues.push_back(iBiasBonus);
				}
				while (gDLL->getXMLIFace()->LocateNextSiblingNodeByTagName(pXML->GetXML(), "StartBiasBonus"));

				gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
			}

			gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
		}

		// SeaStart: ShipUnitClass (the unit classes are loaded before the traits). NONE: no ships. The plots from land: 2 to 5 when not set
		if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "SeaStart"))
		{
			CvString szShipClass;
			m_bSeaStart = true;
			pXML->GetChildXmlValByName(szShipClass, "ShipUnitClass");
			m_iSeaStartUnitClass = pXML->FindInInfoClass(szShipClass);
			pXML->GetChildXmlValByName(&m_iSeaStartMinLandDistance, "iMinLandDistance", 2);
			pXML->GetChildXmlValByName(&m_iSeaStartMaxLandDistance, "iMaxLandDistance", 5);
			gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
		}

		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}

	// FoundingVassal: the types stay strings until readPass3(). iRange: 5 when not set
	m_bFoundingVassal = false;
	m_iFoundingVassalRange = 0;
	m_bFoundingVassalTechCostMember = false;
	m_bFoundingVassalState = false;
	m_szFoundingVassalCivilization.clear();
	m_szFoundingVassalLeader.clear();
	m_szFoundingVassalHandicap.clear();
	m_aszFoundingVassalCivilizations.clear();
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "FoundingVassal"))
	{
		m_bFoundingVassal = true;
		pXML->GetChildXmlValByName(m_szFoundingVassalCivilization, "CivilizationType");
		pXML->GetChildXmlValByName(m_szFoundingVassalLeader, "LeaderType");
		pXML->GetChildXmlValByName(m_szFoundingVassalHandicap, "HandicapType");
		pXML->GetChildXmlValByName(&m_iFoundingVassalRange, "iRange", 5);
		readTypeList(pXML, "CivilizationTypes", m_aszFoundingVassalCivilizations);
		pXML->GetChildXmlValByName(&m_bFoundingVassalTechCostMember, "bTechCostMember");
		pXML->GetChildXmlValByName(&m_bFoundingVassalState, "bVassalState");
		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}

	// FoundingOverlord: the types stay strings until readFoundingVassalTypes(). iMinAreaPlots: 20 when not set. The golden
	// ages: 100, 200 and 300 when not set
	m_bFoundingOverlord = false;
	m_iIndependencePeaceGoldenAgePercent = 0;
	m_iFoundingOverlordMinAreaPlots = 0;
	m_iIndependenceCityGoldenAgePercent = 0;
	m_iIndependenceEliminateGoldenAgePercent = 0;
	m_szFoundingOverlordCivilization.clear();
	m_szFoundingOverlordLeader.clear();
	m_szFoundingOverlordHandicap.clear();
	m_aszFoundingOverlordCivilizations.clear();
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "FoundingOverlord"))
	{
		m_bFoundingOverlord = true;
		pXML->GetChildXmlValByName(m_szFoundingOverlordCivilization, "CivilizationType");
		pXML->GetChildXmlValByName(m_szFoundingOverlordLeader, "LeaderType");
		pXML->GetChildXmlValByName(m_szFoundingOverlordHandicap, "HandicapType");
		readTypeList(pXML, "CivilizationTypes", m_aszFoundingOverlordCivilizations);
		pXML->GetChildXmlValByName(&m_iFoundingOverlordMinAreaPlots, "iMinAreaPlots", 20);
		pXML->GetChildXmlValByName(&m_iIndependencePeaceGoldenAgePercent, "iPeaceGoldenAgePercent", 100);
		pXML->GetChildXmlValByName(&m_iIndependenceCityGoldenAgePercent, "iCityGoldenAgePercent", 200);
		pXML->GetChildXmlValByName(&m_iIndependenceEliminateGoldenAgePercent, "iEliminateGoldenAgePercent", 300);
		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}

	// PersonalUnion: the types stay strings until readFoundingVassalTypes()
	m_bPersonalUnion = false;
	m_iPersonalUnionRange = 0;
	m_iPersonalUnionMinRange = 0;
	m_bPersonalUnionPlayBoth = false;
	m_bPersonalUnionShareGold = false;
	m_bPersonalUnionShareBonuses = false;
	m_szPersonalUnionCivilization.clear();
	m_szPersonalUnionLeader.clear();
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "PersonalUnion"))
	{
		m_bPersonalUnion = true;
		pXML->GetChildXmlValByName(m_szPersonalUnionCivilization, "CivilizationType");
		pXML->GetChildXmlValByName(m_szPersonalUnionLeader, "LeaderType");
		pXML->GetChildXmlValByName(&m_iPersonalUnionRange, "iRange", 5);
		pXML->GetChildXmlValByName(&m_iPersonalUnionMinRange, "iMinRange", 3);
		pXML->GetChildXmlValByName(&m_bPersonalUnionPlayBoth, "bPlayBoth");
		pXML->GetChildXmlValByName(&m_bPersonalUnionShareGold, "bShareGold");
		pXML->GetChildXmlValByName(&m_bPersonalUnionShareBonuses, "bShareBonuses");
		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}

	// SplitEmpire and VassalLoyalty (CvSplitEmpire.cpp)
	m_bSplitEmpire = false;
	m_bSplitSameArea = false;
	m_bSplitColonyArea = false;
	m_iSplitRange = 0;
	m_iSplitMinCities = 0;
	m_iSplitMaxColonies = -1;
	m_aszSplitCivilizations.clear();
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "SplitEmpire"))
	{
		m_bSplitEmpire = true;
		pXML->GetChildXmlValByName(&m_bSplitSameArea, "bSameArea");
		pXML->GetChildXmlValByName(&m_bSplitColonyArea, "bColonyArea");
		pXML->GetChildXmlValByName(&m_iSplitRange, "iRange");
		pXML->GetChildXmlValByName(&m_iSplitMinCities, "iMinCities");
		pXML->GetChildXmlValByName(&m_iSplitMaxColonies, "iMaxColonies", -1);
		readTypeList(pXML, "CivilizationTypes", m_aszSplitCivilizations);
		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}

	m_bVassalLoyaltyAll = false;
	m_bVassalNoIndependence = false;
	m_iVassalLoyaltyAttitude = 0;
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "VassalLoyalty"))
	{
		pXML->GetChildXmlValByName(&m_bVassalLoyaltyAll, "bAllVassals");
		pXML->GetChildXmlValByName(&m_bVassalNoIndependence, "bNoIndependence");
		pXML->GetChildXmlValByName(&m_iVassalLoyaltyAttitude, "iAttitude");
		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}

	// MultipleMasters and CapitalBuildingEffects (CvMultipleMasters.cpp)
	m_bMultipleMasters = false;
	m_iMaxMasters = -1;
	m_iMastersTech = NO_TECH;
	m_iMasterTradePercent = 0;
	m_bNoMasterUnhappiness = false;
	m_iMasterHappiness = 0;
	m_iMasterHealth = 0;
	m_iMaxBonusMasters = -1;
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "MultipleMasters"))
	{
		m_bMultipleMasters = true;
		pXML->GetChildXmlValByName(&m_iMaxMasters, "iMaxMasters", -1);
		CvString szMastersTech;
		pXML->GetChildXmlValByName(szMastersTech, "TechType");
		m_iMastersTech = (szMastersTech.empty() ? NO_TECH : pXML->FindInInfoClass(szMastersTech));	// the techs are loaded before the traits
		pXML->GetChildXmlValByName(&m_iMasterTradePercent, "iTradeCommercePercent");
		pXML->GetChildXmlValByName(&m_bNoMasterUnhappiness, "bNoUnhappiness");
		pXML->GetChildXmlValByName(&m_iMasterHappiness, "iHappiness");
		pXML->GetChildXmlValByName(&m_iMasterHealth, "iHealth");
		pXML->GetChildXmlValByName(&m_iMaxBonusMasters, "iMaxBonusMasters", -1);
		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
	readCapitalBuildingEffects(pXML, m_aszCapitalBuildingClassTypes, m_aCapitalBuildingEffects);

	// Submission (CvWarDiplomacy.cpp)
	m_bSubmissionBeforeWar = false;
	m_iSubmissionPowerModifier = 0;
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "Submission"))
	{
		pXML->GetChildXmlValByName(&m_bSubmissionBeforeWar, "bBeforeWar");
		pXML->GetChildXmlValByName(&m_iSubmissionPowerModifier, "iPowerModifier");
		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}

	// WonderReplica (CvWonderReplica.cpp)
	m_bWonderReplica = false;
	m_iWonderReplicaCostModifier = 0;
	m_bWonderReplicaDefeatedOnly = false;
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "WonderReplica"))
	{
		m_bWonderReplica = true;
		pXML->GetChildXmlValByName(&m_iWonderReplicaCostModifier, "iCostModifier");
		pXML->GetChildXmlValByName(&m_bWonderReplicaDefeatedOnly, "bDefeatedOnly");
		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}

	readRenamedValue(pXML, &m_iGreatPeoplePoolPercent, "iGreatPeopleToCapitalPercent", "iGreatPeoplePoolPercent", 0);

	// TechShare (CvTeamTags.cpp; the attitudes are loaded before the traits)
	m_iTechShare = 0;
	m_iTechShareAttitude = NO_ATTITUDE;
	m_iTechShareMaxPerTurn = 0;
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "TechShare"))
	{
		CvString szAttitude;
		pXML->GetChildXmlValByName(&m_iTechShare, "iTeams", 1);
		pXML->GetChildXmlValByName(szAttitude, "AttitudeThreshold");
		m_iTechShareAttitude = szAttitude.empty() ? NO_ATTITUDE : pXML->FindInInfoClass(szAttitude);
		pXML->GetChildXmlValByName(&m_iTechShareMaxPerTurn, "iMaxPerTurn");
		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
}

// The part of read() for gold interest, peace anger, culture range and the new cities (added by Trait Workshop)
void CvTraitInfo::readCityAndEconomyValues(CvXMLLoadUtility* pXML)
{
	pXML->GetChildXmlValByName(&m_iDebtTurns, "iDebtTurns");
	// GoldInterest: iPercent, iMax (0 = no limit)
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "GoldInterest"))
	{
		pXML->GetChildXmlValByName(&m_iGoldInterestPercent, "iPercent");
		pXML->GetChildXmlValByName(&m_iGoldInterestMax, "iMax");
		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}

	// PeaceAnger: iPerTurn, iDecayPerTurn, iMax
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "PeaceAnger"))
	{
		pXML->GetChildXmlValByName(&m_iPeaceAngerPerTurn, "iPerTurn");
		pXML->GetChildXmlValByName(&m_iPeaceAngerDecayPerTurn, "iDecayPerTurn");
		pXML->GetChildXmlValByName(&m_iPeaceAngerMax, "iMax");
		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
	pXML->GetChildXmlValByName(&m_iCultureRangeChange, "iCultureRangeChange");
	readCultureVictory(pXML);
	// The culture levels are loaded after the traits: readPass3() finds the type
	pXML->GetChildXmlValByName(m_szNewCityCultureLevel, "NewCityCultureLevel");
	pXML->GetChildXmlValByName(&m_iNewCityPopulation, "iNewCityPopulation");
	pXML->GetChildXmlValByName(&m_bNewCityStateReligion, "bNewCityStateReligion");
	pXML->GetChildXmlValByName(&m_iOccupationTimeModifier, "iOccupationTimeModifier");
	// Conquest: iCulturePercent, iBuildingSurviveModifier, bNoPopulationLoss, bNoAutoRaze, bLearnUniqueUnits, bLearnUniqueBuildings,
	// bHeal, bStateReligion, ReligionBuildings (special buildings: readPass3()), iGoldModifier, Knowledge
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "Conquest"))
	{
		pXML->GetChildXmlValByName(&m_iConquestCulturePercent, "iCulturePercent");
		pXML->GetChildXmlValByName(&m_iConquestBuildingSurviveModifier, "iBuildingSurviveModifier");
		pXML->GetChildXmlValByName(&m_bNoConquestPopulationLoss, "bNoPopulationLoss");
		pXML->GetChildXmlValByName(&m_bNoAutoRaze, "bNoAutoRaze");
		pXML->GetChildXmlValByName(&m_bConquestLearnUniqueUnits, "bLearnUniqueUnits");
		pXML->GetChildXmlValByName(&m_bConquestLearnUniqueBuildings, "bLearnUniqueBuildings");
		pXML->GetChildXmlValByName(&m_bLearnFromVassals, "bLearnFromVassals");
		pXML->GetChildXmlValByName(&m_bStackUniques, "bStackUniques");
		pXML->GetChildXmlValByName(&m_bConquestHeal, "bHeal");
		pXML->GetChildXmlValByName(&m_bConquestStateReligion, "bStateReligion");
		readTypeList(pXML, "ReligionBuildings", m_aszConquestReligionBuildingTypes);
		pXML->GetChildXmlValByName(&m_iCityCaptureGoldModifier, "iGoldModifier");
		// The numbers that are left out are those of the manual
		if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "Knowledge"))
		{
			m_bConquestKnowledge = true;
			pXML->GetChildXmlValByName(&m_bConquestTech, "bTech", true);
			pXML->GetChildXmlValByName(&m_bConquestTechFromBarbarians, "bTechFromBarbarians");
			pXML->GetChildXmlValByName(&m_iConquestResearchPerPopulation, "iResearchPerPopulation", 20);
			pXML->GetChildXmlValByName(&m_iConquestResearchBuildingCostPercent, "iResearchBuildingCostPercent", 20);
			pXML->GetChildXmlValByName(&m_iConquestResearchCulturePercent, "iResearchCulturePercent", 10);
			gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
		}
		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
	pXML->GetChildXmlValByName(&m_iStateReligionHappiness, "iStateReligionHappiness");
	pXML->GetChildXmlValByName(&m_iStateReligionHealth, "iStateReligionHealth");
	pXML->GetChildXmlValByName(&m_iStateReligionGreatPeopleRateModifier, "iStateReligionGreatPeopleRateModifier");
	pXML->GetChildXmlValByName(&m_iStateReligionUnitProductionModifier, "iStateReligionUnitProductionModifier");
	pXML->GetChildXmlValByName(&m_iStateReligionBuildingProductionModifier, "iStateReligionBuildingProductionModifier");
	pXML->GetChildXmlValByName(&m_iStateReligionFreeExperience, "iStateReligionFreeExperience");
	// KnownTechCost: iModifier, iLimit (0 = no limit), iUnknownModifier
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "KnownTechCost"))
	{
		pXML->GetChildXmlValByName(&m_iKnownTechCostModifier, "iModifier");
		pXML->GetChildXmlValByName(&m_iKnownTechCostLimit, "iLimit");
		pXML->GetChildXmlValByName(&m_iKnownTechCostUnknownModifier, "iUnknownModifier");
		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
	// IgnoreTechPrereqs: iEras, Techs (the techs are loaded before the traits)
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "IgnoreTechPrereqs"))
	{
		pXML->GetChildXmlValByName(&m_iIgnoreTechPrereqEras, "iEras");
		readTypeList(pXML, "Techs", m_aiIgnoreTechPrereqTechs);
		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
	readTypeValueList(pXML, "RivalTechCosts", "RivalTechCost", "TechType", "iModifier", GC.getNumTechInfos(), m_aiRivalTechCostModifier);
	pXML->GetChildXmlValByName(&m_bStackCityDefense, "bStackCityDefense");
	pXML->GetChildXmlValByName(&m_bLongCountCalendar, "bLongCountCalendar");
	pXML->GetChildXmlValByName(&m_bImprovementUpgradeUnworked, "bImprovementUpgradeUnworked");
	pXML->GetChildXmlValByName(&m_bUnsettleGreatPeople, "bUnsettleGreatPeople");
	pXML->GetChildXmlValByName(&m_bClaimLastReligion, "bClaimLastReligion");
	readTypeList(pXML, "UnsettleSpecialists", m_aiUnsettleSpecialists);	// specialists are loaded before traits
	readStackPromotions(pXML, m_aStackPromotionSets);
	// CultureFlip: bNoFlip, bNoRevoltAndNoFlip, bInstantFlip, iRevoltChance
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "CultureFlip"))
	{
		pXML->GetChildXmlValByName(&m_bNoCultureFlip, "bNoFlip");
		pXML->GetChildXmlValByName(&m_bNoRevoltAndNoCultureFlip, "bNoRevoltAndNoFlip");
		pXML->GetChildXmlValByName(&m_bInstantCultureFlip, "bInstantFlip");
		pXML->GetChildXmlValByName(&m_iCultureRevoltChance, "iRevoltChance");
		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
	// GreatPeopleClassRateModifiers: the unit classes are loaded before the traits
	readTypeValueList(pXML, "GreatPeopleClassRateModifiers", "GreatPeopleClassRateModifier", "UnitClassType", "iGreatPeopleRateModifier", GC.getNumUnitClassInfos(), m_aiGreatPeopleClassRateModifier);
	readSpecialBuildingProductionModifiers(pXML);
	pXML->GetChildXmlValByName(&m_iTechCostModifier, "iTechCostModifier");
	pXML->GetChildXmlValByName(&m_iAttitudeChange, "iAttitudeChange");
	pXML->GetChildXmlValByName(&m_iDenounceAttitudeChange, "iDenounceAttitudeChange");
	pXML->GetChildXmlValByName(&m_iTributeDemandTurns, "iTributeDemandTurns");
	pXML->GetChildXmlValByName(&m_iNonAggressionTurns, "iNonAggressionTurns");
	// ProvokeWar: OptionText, MessageText. The node turns it on (bProvokeWar of 3.0, not needed any more, can still turn it off)
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "ProvokeWar"))
	{
		pXML->GetChildXmlValByName(&m_bProvokeWar, "bProvokeWar", true);
		pXML->GetChildXmlValByName(m_szProvokeWarOptionText, "OptionText");
		pXML->GetChildXmlValByName(m_szProvokeWarMessageText, "MessageText");
		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
	// HireWar: bIgnoreAttitude, iPriceModifier, iMaxCities, CityCondition, iGarrison, iTurns, bTotalWar
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "HireWar"))
	{
		pXML->GetChildXmlValByName(&m_bHireWarIgnoreAttitude, "bIgnoreAttitude");
		pXML->GetChildXmlValByName(&m_iHireWarPriceModifier, "iPriceModifier");
		pXML->GetChildXmlValByName(&m_iHireWarMaxCities, "iMaxCities");
		m_kHireWarCityCondition.read(pXML);
		pXML->GetChildXmlValByName(&m_iHireWarGarrison, "iGarrison");
		pXML->GetChildXmlValByName(&m_iHireWarTurns, "iTurns");
		pXML->GetChildXmlValByName(&m_bHireWarTotal, "bTotalWar");
		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
	// Marriage: iTurns, AttitudeThreshold, iAttitudeChange, iMinCities, iMaxCities, bExtinction, iGarrison (the attitudes are loaded
	// before the traits)
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "Marriage"))
	{
		CvString szAttitude;
		pXML->GetChildXmlValByName(&m_iMarriageTurns, "iTurns");
		pXML->GetChildXmlValByName(szAttitude, "AttitudeThreshold");
		m_iMarriageAttitudeThreshold = szAttitude.empty() ? NO_ATTITUDE : pXML->FindInInfoClass(szAttitude);
		pXML->GetChildXmlValByName(&m_iMarriageAttitudeChange, "iAttitudeChange");
		pXML->GetChildXmlValByName(&m_iMarriageMinCities, "iMinCities");
		pXML->GetChildXmlValByName(&m_iMarriageMaxCities, "iMaxCities");
		pXML->GetChildXmlValByName(&m_bMarriageExtinction, "bExtinction");
		pXML->GetChildXmlValByName(&m_iMarriageGarrison, "iGarrison");
		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
	// PeaceTribute: iTurns, iPayments, iPopulation, iMinWarSuccess
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "PeaceTribute"))
	{
		pXML->GetChildXmlValByName(&m_iPeaceTributeTurns, "iTurns");
		pXML->GetChildXmlValByName(&m_iPeaceTributePayments, "iPayments", 1);
		pXML->GetChildXmlValByName(&m_iPeaceTributePopulation, "iPopulation", 1);
		pXML->GetChildXmlValByName(&m_iPeaceTributeMinWarSuccess, "iMinWarSuccess", 1);
		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
	// JustWar: bDefense, bRecovery, bPunishment, bNoWarWeariness, bNoAttitudePenalty
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "JustWar"))
	{
		pXML->GetChildXmlValByName(&m_bJustWarDefense, "bDefense");
		pXML->GetChildXmlValByName(&m_bJustWarRecovery, "bRecovery");
		pXML->GetChildXmlValByName(&m_bJustWarPunishment, "bPunishment");
		pXML->GetChildXmlValByName(&m_bJustWarNoWarWeariness, "bNoWarWeariness");
		pXML->GetChildXmlValByName(&m_bJustWarNoAttitudePenalty, "bNoAttitudePenalty");
		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}

	// Deals: bBuyCities, iCityValueModifier, iGoldLimitModifier, iGoldValueModifier, bReexport
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "Deals"))
	{
		pXML->GetChildXmlValByName(&m_bBuyCities, "bBuyCities");
		pXML->GetChildXmlValByName(&m_iDealCityValueModifier, "iCityValueModifier");
		pXML->GetChildXmlValByName(&m_iDealGoldLimitModifier, "iGoldLimitModifier");
		pXML->GetChildXmlValByName(&m_iDealGoldValueModifier, "iGoldValueModifier");
		pXML->GetChildXmlValByName(&m_bReexport, "bReexport");
		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
	// LendLease: bLendLease, iResearchPercent, iGoldPercent, iAttitudeChange, iAttitudeLimit, bOpenBordersOnly, bMilitaryOnly
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "LendLease"))
	{
		pXML->GetChildXmlValByName(&m_bLendLease, "bLendLease");
		pXML->GetChildXmlValByName(&m_iLendLeaseResearchPercent, "iResearchPercent");
		pXML->GetChildXmlValByName(&m_iLendLeaseGoldPercent, "iGoldPercent");
		pXML->GetChildXmlValByName(&m_iLendLeaseAttitudeChange, "iAttitudeChange");
		pXML->GetChildXmlValByName(&m_iLendLeaseAttitudeLimit, "iAttitudeLimit");
		pXML->GetChildXmlValByName(&m_bLendLeaseOpenBordersOnly, "bOpenBordersOnly");
		pXML->GetChildXmlValByName(&m_bLendLeaseMilitaryOnly, "bMilitaryOnly");
		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
	// Liberation: iGreatGenerals, iAttitudeChange
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "Liberation"))
	{
		pXML->GetChildXmlValByName(&m_iLiberationGreatGenerals, "iGreatGenerals");
		pXML->GetChildXmlValByName(&m_iLiberationAttitudeChange, "iAttitudeChange");
		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
	// Excommunication: AttitudeThreshold (the attitudes are loaded before the traits)
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "Excommunication"))
	{
		CvString szAttitude;
		pXML->GetChildXmlValByName(szAttitude, "AttitudeThreshold");
		m_iExcommunicationAttitude = szAttitude.empty() ? NO_ATTITUDE : pXML->FindInInfoClass(szAttitude);
		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
	// VoteSources: AlwaysSecretaryGeneral, ExtraVotes, IntervalPercents (the vote sources are loaded before the traits)
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "VoteSources"))
	{
		readTypeList(pXML, "AlwaysSecretaryGeneral", m_aiAlwaysSecretaryGeneral);
		readTypeValueList(pXML, "ExtraVotes", "ExtraVote", "DiploVoteType", "iPercent", GC.getNumVoteSourceInfos(), m_aiVoteSourceExtraVotesPercent);
		readTypeValueList(pXML, "IntervalPercents", "IntervalPercent", "DiploVoteType", "iPercent", GC.getNumVoteSourceInfos(), m_aiVoteSourceIntervalPercent);
		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
	// GreatPeopleHurry: iGoldPerPoint, UnitClassType (the unit classes are loaded before the traits)
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "GreatPeopleHurry"))
	{
		CvString szUnitClass;
		pXML->GetChildXmlValByName(&m_iGreatPeopleHurryGold, "iGoldPerPoint");
		pXML->GetChildXmlValByName(szUnitClass, "UnitClassType");
		m_iGreatPeopleHurryUnitClass = szUnitClass.empty() ? NO_UNITCLASS : pXML->FindInInfoClass(szUnitClass);
		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
	// SpecialBuildingNotRequireds: the special buildings are loaded after the traits, so readPass3() finds them
	readTypeStringValueList(pXML, "SpecialBuildingNotRequireds", "SpecialBuildingNotRequired", "SpecialBuildingType", "bNotRequired", m_aszSpecialBuildingNotRequiredTypes, m_aiSpecialBuildingNotRequiredValues);
	pXML->GetChildXmlValByName(&m_bNoCorporationCompetition, "bNoCorporationCompetition");
	pXML->GetChildXmlValByName(&m_bOtherReligionsToCapital, "bOtherReligionsToCapital");
	pXML->GetChildXmlValByName(&m_bNoForeignCultureAnger, "bNoForeignCultureAnger");
	pXML->GetChildXmlValByName(&m_iWonderGreatPeopleTurns, "iWonderGreatPeopleTurns");
	pXML->GetChildXmlValByName(&m_iWonderProductionCulturePercent, "iWonderProductionCulturePercent");

	// CityPlotBuildingProductionModifiers: the terrains and features are loaded before the traits, the building classes and
	// special buildings after them (readPass3())
	m_aiCityPlotProdTerrain.clear();
	m_aiCityPlotProdFeature.clear();
	m_aiCityPlotProdBuildingClass.clear();
	m_aiCityPlotProdSpecialBuilding.clear();
	m_aszCityPlotProdBuildingClass.clear();
	m_aszCityPlotProdSpecialBuilding.clear();
	m_aiCityPlotProdReligious.clear();
	m_aiCityPlotProdWorldWonders.clear();
	m_aiCityPlotProdModifier.clear();
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "CityPlotBuildingProductionModifiers"))
	{
		if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "CityPlotBuildingProductionModifier"))
		{
			do
			{
				CvString szPlotText;
				bool bPlotFlag;
				int iPlotValue = 0;
				pXML->GetChildXmlValByName(szPlotText, "TerrainType");
				m_aiCityPlotProdTerrain.push_back(pXML->FindInInfoClass(szPlotText));
				szPlotText = "";
				pXML->GetChildXmlValByName(szPlotText, "FeatureType");
				m_aiCityPlotProdFeature.push_back(pXML->FindInInfoClass(szPlotText));
				szPlotText = "";
				pXML->GetChildXmlValByName(szPlotText, "BuildingClassType");
				m_aszCityPlotProdBuildingClass.push_back(szPlotText);
				szPlotText = "";
				pXML->GetChildXmlValByName(szPlotText, "SpecialBuildingType");
				m_aszCityPlotProdSpecialBuilding.push_back(szPlotText);
				bPlotFlag = false;
				pXML->GetChildXmlValByName(&bPlotFlag, "bReligiousBuildings");
				m_aiCityPlotProdReligious.push_back(bPlotFlag ? 1 : 0);
				bPlotFlag = false;
				pXML->GetChildXmlValByName(&bPlotFlag, "bWorldWonders");
				m_aiCityPlotProdWorldWonders.push_back(bPlotFlag ? 1 : 0);
				pXML->GetChildXmlValByName(&iPlotValue, "iProductionModifier", 0);
				m_aiCityPlotProdModifier.push_back(iPlotValue);
			}
			while (gDLL->getXMLIFace()->LocateNextSiblingNodeByTagName(pXML->GetXML(), "CityPlotBuildingProductionModifier"));

			gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
		}

		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
	readCommerceChanges(pXML, "WorldWonderCommerceChanges", &m_paiWorldWonderCommerceChange);
	readCommerceChanges(pXML, "GlobalWorldWonderCommerceChanges", &m_paiGlobalWorldWonderCommerceChange);
	pXML->GetChildXmlValByName(&m_iEnemyWarWearinessModifier, "iEnemyWarWearinessModifier");
	// NearbyCityCommerce: readCityEffects
	readTypeList(pXML, "NoTechCivics", m_aszNoTechCivicTypes);	// civics are loaded later: readPass3()
	readTypeList(pXML, "NoAnarchyCivics", m_aszNoAnarchyCivicTypes);	// civics are loaded later: readPass3()
	readCivicOptionExtraSlots(pXML);
	readExplorationRewards(pXML);
	pXML->GetChildXmlValByName(&m_iMaxNationalWondersPerCity, "iMaxNationalWondersPerCity");
	pXML->GetChildXmlValByName(&m_iMaxNationalWondersPerCityForOCC, "iMaxNationalWondersPerCityForOCC");
	pXML->GetChildXmlValByName(&m_bHumanCanBeVassal, "bHumanCanBeVassal");
	pXML->GetChildXmlValByName(&m_bBasicTrait, "bBasicTrait");
}

// The part of read() for the yield and commerce arrays, the unit combat arrays and the free promotions (added by Trait Workshop)
void CvTraitInfo::readYieldAndUnitArrays(CvXMLLoadUtility* pXML)
{
	readYieldChanges(pXML, "ExtraYieldThresholds", &m_paiExtraYieldThreshold);
	readYieldChanges(pXML, "TradeYieldModifiers", &m_paiTradeYieldModifier);
	readCommerceChanges(pXML, "CommerceChanges", &m_paiCommerceChange);
	readCommerceChanges(pXML, "CommerceModifiers", &m_paiCommerceModifier);
	readYieldChanges(pXML, "YieldModifiers", &m_paiYieldModifier);
	readCommerceChanges(pXML, "SpecialistExtraCommerces", &m_paiSpecialistExtraCommerce);

	pXML->SetVariableListTagPair(&m_paiUnitCombatFreeExperience, "UnitCombatFreeExperiences", sizeof(GC.getUnitCombatInfo((UnitCombatTypes)0)), GC.getNumUnitCombatInfos());
	pXML->SetVariableListTagPair(&m_paiUnitCombatProductionModifier, "UnitCombatProductionModifiers", sizeof(GC.getUnitCombatInfo((UnitCombatTypes)0)), GC.getNumUnitCombatInfos());
	pXML->SetVariableListTagPair(&m_paiUnitCombatUpgradeDiscount, "UnitCombatUpgradeDiscounts", sizeof(GC.getUnitCombatInfo((UnitCombatTypes)0)), GC.getNumUnitCombatInfos());
	readUpgradeAnywhereUnitCombats(pXML, &m_pabUpgradeAnywhereUnitCombat, &m_pabUpgradeAnywhereExcludeEnemy);

	pXML->SetVariableListTagPair(&m_pabFreePromotion, "FreePromotions", sizeof(GC.getPromotionInfo((PromotionTypes)0)), GC.getNumPromotionInfos());

	pXML->SetVariableListTagPair(&m_pabFreePromotionUnitCombat, "FreePromotionUnitCombats", sizeof(GC.getUnitCombatInfo((UnitCombatTypes)0)), GC.getNumUnitCombatInfos());
}

// The part of read() for the unique units and buildings and TerritoryRoutes (added by Trait Workshop; FeatureRoutes moved to readNodes2)
void CvTraitInfo::readFeatureRoutes(CvXMLLoadUtility* pXML)
{
	CvString szTextVal;

	readUniqueTypes(pXML, "UniqueUnits", "UniqueUnit", "UnitClassType", "UnitType", m_aszUniqueUnitClassTypes, m_aszUniqueUnitTypes);
	readUniqueTypes(pXML, "UniqueBuildings", "UniqueBuilding", "BuildingClassType", "BuildingType", m_aszUniqueBuildingClassTypes, m_aszUniqueBuildingTypes);

	// TerritoryRoutes (added by Trait Workshop): <TerritoryRoute> with a TerrainType and a RouteType. The terrains are loaded before
	// the traits, the route types after them (readPass3())
	m_aiTerritoryRoute.clear();
	m_aiTerritoryRouteTerrains.clear();
	m_aszTerritoryRouteTypes.clear();
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "TerritoryRoutes"))
	{
		if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "TerritoryRoute"))
		{
			do
			{
				pXML->GetChildXmlValByName(szTextVal, "TerrainType");
				int iTerrain = pXML->FindInInfoClass(szTextVal);
				pXML->GetChildXmlValByName(szTextVal, "RouteType");
				if (iTerrain > -1)
				{
					m_aiTerritoryRouteTerrains.push_back(iTerrain);
					m_aszTerritoryRouteTypes.push_back(szTextVal);
				}
			}
			while (gDLL->getXMLIFace()->LocateNextSiblingNodeByTagName(pXML->GetXML(), "TerritoryRoute"));

			gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
		}

		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
}

// The part of read() for the obsolescence lists and the Python hooks (added by Trait Workshop)
void CvTraitInfo::readObsolescenceAndHooks(CvXMLLoadUtility* pXML)
{
	int iHook;

	// NoObsolescence: bAllBuildings, BuildingClasses, SpecialBuildings, bAllBonuses, Bonuses.
	// Building classes and bonuses are loaded after the traits, so readPass3() finds the types
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "NoObsolescence"))
	{
		pXML->GetChildXmlValByName(&m_bIgnoreBuildingObsolescence, "bAllBuildings");
		readTypeList(pXML, "BuildingClasses", m_aszNoObsoleteBuildingClassTypes);
		readTypeList(pXML, "SpecialBuildings", m_aszNoObsoleteSpecialBuildingTypes);
		pXML->GetChildXmlValByName(&m_bIgnoreBonusObsolescence, "bAllBonuses");
		readTypeList(pXML, "Bonuses", m_aszNoObsoleteBonusTypes);
		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}

	// LockedImprovements: readPass3()
	readTypeList(pXML, "LockedImprovements", m_aszLockedImprovementTypes);

	// Python hooks: expressions evaluated in CvTraitInterface.py
	for (iHook = 0; iHook < NUM_TRAIT_PYHOOK_TYPES; iHook++)
	{
		pXML->GetChildXmlValByName(m_aszPythonHook[iHook], getTraitPythonHookTag((TraitPythonHookTypes)iHook));
	}
}

// The part of read() for the node Abilities (added by Trait Workshop): the tags of the techs that the trait gives to the team,
// in the format of CIV4TechInfos.xml (DomainExtraMoves, CommerceFlexible)
void CvTraitInfo::readAbilities(CvXMLLoadUtility* pXML)
{
	int* piDomainExtraMoves = NULL;
	bool* pabCommerceFlexible = NULL;
	int iI;

	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "Abilities"))
	{
		for (iI = 0; iI < NUM_TRAIT_ABILITY_TYPES; iI++)
		{
			pXML->GetChildXmlValByName(&m_abAbility[iI], getTraitAbilityTag((TraitAbilityTypes)iI));
		}

		pXML->GetChildXmlValByName(&m_iFeatureProductionModifier, "iFeatureProductionModifier");

		pXML->SetVariableListTagPair(&piDomainExtraMoves, "DomainExtraMoves", sizeof(GC.getDomainInfo((DomainTypes)0)), NUM_DOMAIN_TYPES);
		for (iI = 0; iI < NUM_DOMAIN_TYPES; iI++)
		{
			m_aiDomainExtraMoves[iI] = piDomainExtraMoves[iI];
		}
		SAFE_DELETE_ARRAY(piDomainExtraMoves);

		if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "CommerceFlexible"))
		{
			pXML->SetCommerce(&pabCommerceFlexible);
			for (iI = 0; iI < NUM_COMMERCE_TYPES; iI++)
			{
				m_abCommerceFlexible[iI] = pabCommerceFlexible[iI];
			}
			SAFE_DELETE_ARRAY(pabCommerceFlexible);
			gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
		}

		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
}

// The part of read() for the node CivicRules (added by Trait Workshop): the tags of the civics that the trait gives to the player
void CvTraitInfo::readCivicRules(CvXMLLoadUtility* pXML)
{
	int iI;

	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "CivicRules"))
	{
		for (iI = 0; iI < NUM_TRAIT_CIVIC_RULE_TYPES; iI++)
		{
			pXML->GetChildXmlValByName(&m_abCivicRule[iI], getTraitCivicRuleTag((TraitCivicRuleTypes)iI));
		}

		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
}

// The part of read() for the node RuleChanges (added by Trait Workshop): the constants of GlobalDefines.xml by name
void CvTraitInfo::readRuleChanges(CvXMLLoadUtility* pXML)
{
	std::vector<CvString> aszNames;
	std::vector<int> aiChanges;
	CvString szMessage;
	int iI;

	readTypeStringValueList(pXML, "RuleChanges", "RuleChange", "DefineName", "iChange", aszNames, aiChanges);

	for (iI = 0; iI < (int)aszNames.size(); iI++)
	{
		TraitRuleTypes eRule = findTraitRule(aszNames[iI].GetCString());

		if (eRule == NO_TRAIT_RULE)
		{
			szMessage.Format("RuleChanges of %s: the traits cannot change %s", getType(), aszNames[iI].GetCString());
			gDLL->MessageBox(szMessage.GetCString(), "XML Error");
			continue;
		}

		m_aiRuleChanges[eRule] += aiChanges[iI];
	}
}

// The part of read() for the node BuildingEffects (added by Trait Workshop): the tags of the buildings that the trait gives to all
// the cities or to the player, in the format of CIV4BuildingInfos.xml
void CvTraitInfo::readBuildingEffects(CvXMLLoadUtility* pXML)
{
	CvString szTextVal;

	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "BuildingEffects"))
	{
		pXML->GetChildXmlValByName(&m_iAnarchyModifier, "iAnarchyModifier");
		pXML->GetChildXmlValByName(&m_iHurryAngerModifier, "iHurryAngerModifier");
		pXML->GetChildXmlValByName(&m_iAirUnitCapacity, "iAirUnitCapacity");
		pXML->GetChildXmlValByName(&m_iAirlift, "iAirlift");
		// Airlift: iRange, CityCondition, bNoOcean, OceanTech, Text, Help, Button
		if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "Airlift"))
		{
			pXML->GetChildXmlValByName(&m_iAirliftRange, "iRange");
			m_kAirliftCityCondition.read(pXML);
			pXML->GetChildXmlValByName(&m_bAirliftNoOcean, "bNoOcean");
			pXML->GetChildXmlValByName(m_szAirliftText, "Text");
			pXML->GetChildXmlValByName(m_szAirliftHelp, "Help");
			pXML->GetChildXmlValByName(m_szAirliftButton, "Button");
			if (pXML->GetChildXmlValByName(szTextVal, "OceanTech"))
			{
				m_iAirliftOceanTech = pXML->FindInInfoClass(szTextVal);	// the techs are loaded before the traits
			}
			gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
		}
		pXML->GetChildXmlValByName(&m_bAllowsNukes, "bAllowsNukes");
		pXML->GetChildXmlValByName(&m_bNukeImmuneBuildings, "bNukeImmuneBuildings");
		readYieldChanges(pXML, "GlobalSeaPlotYieldChanges", &m_paiGlobalSeaPlotYieldChange);
		pXML->GetChildXmlValByName(&m_iGlobalSpaceProductionModifier, "iGlobalSpaceProductionModifier");

		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
}

// The part of read() for CultureVictory, iVictoryLandPercentChange and ExtraCultureLevels (added by Trait Workshop)
void CvTraitInfo::readCultureVictory(CvXMLLoadUtility* pXML)
{
	int iPercent;

	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "CultureVictory"))
	{
		pXML->GetChildXmlValByName(&m_iCultureVictoryCities, "iNumCities");
		pXML->GetChildXmlValByName(&m_iCultureVictoryPercent, "iCulturePercent");
		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}

	pXML->GetChildXmlValByName(&m_iVictoryLandPercentChange, "iVictoryLandPercentChange");

	m_aiExtraCultureLevelPercents.clear();
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "ExtraCultureLevels"))
	{
		if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "ExtraCultureLevel"))
		{
			do
			{
				iPercent = 0;
				pXML->GetChildXmlValByName(&iPercent, "iCulturePercent");
				if (iPercent > 100)
				{
					m_aiExtraCultureLevelPercents.push_back(iPercent);
				}
			}
			while (gDLL->getXMLIFace()->LocateNextSiblingNodeByTagName(pXML->GetXML(), "ExtraCultureLevel"));

			gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
		}

		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
}

// The part of read() for the node Spaceship (added by Trait Workshop): the launch of a victory with projects (the spaceship)
void CvTraitInfo::readSpaceship(CvXMLLoadUtility* pXML)
{
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "Spaceship"))
	{
		pXML->GetChildXmlValByName(&m_iLaunchDelayPercent, "iLaunchDelayPercent");
		pXML->GetChildXmlValByName(&m_iLaunchSuccessChange, "iLaunchSuccessChange");

		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
}

// The index of a type of ConditionalFreeTraits or Actions (iNumInfos: the size of its info class), -1 for an empty string or NONE.
// An unknown type (or a type of another info class) shows the same message as FindInInfoClass.
static int resolveConditionalType(const CvString& szType, int iNumInfos, const char* szWhere)
{
	char szMessage[1024];
	int iIndex;

	if (szType.empty() || szType == "NONE")
	{
		return -1;
	}

	iIndex = GC.getInfoTypeForString(szType.GetCString(), true);
	if (iIndex < 0 || iIndex >= iNumInfos)
	{
		sprintf(szMessage, "Tag: %s in %s was incorrect", szType.GetCString(), szWhere);
		gDLL->MessageBox(szMessage, "XML Error");
		return -1;
	}

	return iIndex;
}

// CityEffects/FreeCitizenPlots/Improvements (added by Trait Workshop): the types that readCityEffects kept become indices
static void resolveFreeCitizenImprovements(CityEffect& kEffect)
{
	int iImprovement;
	int i;

	for (i = 0; i < (int)kEffect.aszFreeCitizenImprovementTypes.size(); i++)
	{
		iImprovement = resolveConditionalType(kEffect.aszFreeCitizenImprovementTypes[i], GC.getNumImprovementInfos(), "CityEffects/FreeCitizenPlots of CIV4TraitInfos.xml");
		if (iImprovement != -1)
		{
			kEffect.aiFreeCitizenImprovements.push_back(iImprovement);
		}
	}
	kEffect.aszFreeCitizenImprovementTypes.clear();
}

// The conditions of ConditionalFreeTraits and of If of the Actions (added by Trait Workshop): see CvInfos.h
ConditionalFreeTrait::ConditionalFreeTrait()
{
	iTrait = NO_TRAIT;
	bAtWar = false;
	bAtPeace = false;
	bDefensiveWar = false;
	bOutmatched = false;
	bInvaded = false;
	iStateReligion = NO_RELIGION;
	bNoStateReligion = false;
	iEraMin = NO_ERA;
	iEraMax = NO_ERA;
	iPrereqCivic = NO_CIVIC;
	bFavoriteCivic = false;
	iMinUnitsKilled = 0;
	iMinCitiesConquered = 0;
	bGoldenAge = false;
	bNoGoldenAge = false;
	bAnarchy = false;
	bNoAnarchy = false;
	iMinCities = 0;
	iMaxCities = 0;
	iPrereqBonus = NO_BONUS;
	iPrereqBuildingClass = NO_BUILDINGCLASS;
	bVassal = false;
	bHasVassal = false;
	iMinScoreRank = 0;
	iPrereqTech = NO_TECH;
}

// Reads the conditions under the current node. The types loaded after the traits are appended to aszTypes as strings
void ConditionalFreeTrait::readConditions(CvXMLLoadUtility* pXML, std::vector<CvString>& aszTypes)
{
	static const char* aszTags[NUM_CONDITION_TYPES] = { "StateReligion", "EraMin", "EraMax", "PrereqCivic", "PrereqBonus", "PrereqBuildingClass" };
	CvString szTextVal;
	int iI;

	// PrereqTech (added by Trait Workshop): the techs are loaded before the traits
	szTextVal = "";
	pXML->GetChildXmlValByName(szTextVal, "PrereqTech");
	iPrereqTech = pXML->FindInInfoClass(szTextVal);
	pXML->GetChildXmlValByName(&bAtWar, "bAtWar");
	pXML->GetChildXmlValByName(&bAtPeace, "bAtPeace");
	pXML->GetChildXmlValByName(&bDefensiveWar, "bDefensiveWar");
	pXML->GetChildXmlValByName(&bOutmatched, "bOutmatched");
	pXML->GetChildXmlValByName(&bInvaded, "bInvaded");
	pXML->GetChildXmlValByName(&bNoStateReligion, "bNoStateReligion");
	pXML->GetChildXmlValByName(&bFavoriteCivic, "bFavoriteCivic");
	pXML->GetChildXmlValByName(&iMinUnitsKilled, "iMinUnitsKilled");
	pXML->GetChildXmlValByName(&iMinCitiesConquered, "iMinCitiesConquered");
	pXML->GetChildXmlValByName(&bGoldenAge, "bGoldenAge");
	pXML->GetChildXmlValByName(&bNoGoldenAge, "bNoGoldenAge");
	pXML->GetChildXmlValByName(&bAnarchy, "bAnarchy");
	pXML->GetChildXmlValByName(&bNoAnarchy, "bNoAnarchy");
	pXML->GetChildXmlValByName(&iMinCities, "iMinCities");
	pXML->GetChildXmlValByName(&iMaxCities, "iMaxCities");
	pXML->GetChildXmlValByName(&bVassal, "bVassal");
	pXML->GetChildXmlValByName(&bHasVassal, "bHasVassal");
	pXML->GetChildXmlValByName(&iMinScoreRank, "iMinScoreRank");
	readTypeList(pXML, "PrereqAndTraits", aszPrereqAndTraitTypes);
	pXML->GetChildXmlValByName(szPyCondition, "PyCondition");
	pXML->GetChildXmlValByName(szPyConditionText, "PyConditionText");

	for (iI = 0; iI < NUM_CONDITION_TYPES; iI++)
	{
		szTextVal = "";
		pXML->GetChildXmlValByName(szTextVal, aszTags[iI]);
		aszTypes.push_back(szTextVal);
	}
}

// The types of readConditions, in the order of its tags
void ConditionalFreeTrait::resolveConditions(const std::vector<CvString>& aszTypes, int iFirst, const char* szWhere)
{
	int iTrait;
	int iI;

	aiPrereqAndTraits.clear();
	for (iI = 0; iI < (int)aszPrereqAndTraitTypes.size(); iI++)
	{
		iTrait = resolveConditionalType(aszPrereqAndTraitTypes[iI], GC.getNumTraitInfos(), szWhere);
		if (iTrait != NO_TRAIT)
		{
			aiPrereqAndTraits.push_back(iTrait);
		}
	}

	if (iFirst + NUM_CONDITION_TYPES > (int)aszTypes.size())
	{
		return;		// an Action without If
	}

	iStateReligion = resolveConditionalType(aszTypes[iFirst], GC.getNumReligionInfos(), szWhere);
	iEraMin = resolveConditionalType(aszTypes[iFirst + 1], GC.getNumEraInfos(), szWhere);
	iEraMax = resolveConditionalType(aszTypes[iFirst + 2], GC.getNumEraInfos(), szWhere);
	iPrereqCivic = resolveConditionalType(aszTypes[iFirst + 3], GC.getNumCivicInfos(), szWhere);
	iPrereqBonus = resolveConditionalType(aszTypes[iFirst + 4], GC.getNumBonusInfos(), szWhere);
	iPrereqBuildingClass = resolveConditionalType(aszTypes[iFirst + 5], GC.getNumBuildingClassInfos(), szWhere);
}

// The part of read() for ConditionalFreeTraits (added by Trait Workshop)
void CvTraitInfo::readConditionalFreeTraits(CvXMLLoadUtility* pXML)
{
	CvString szTextVal;

	// ConditionalFreeTraits: <ConditionalFreeTrait> with a TraitType and the conditions. The traits after this one and the
	// civics are loaded later, so readPass3() finds the types
	m_aConditionalFreeTraits.clear();
	m_aszConditionalFreeTraitTypes.clear();
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "ConditionalFreeTraits"))
	{
		if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "ConditionalFreeTrait"))
		{
			do
			{
				ConditionalFreeTrait kCondition;

				// The trait, then the types of the conditions
				szTextVal = "";
				pXML->GetChildXmlValByName(szTextVal, "TraitType");
				m_aszConditionalFreeTraitTypes.push_back(szTextVal);
				kCondition.readConditions(pXML, m_aszConditionalFreeTraitTypes);
				m_aConditionalFreeTraits.push_back(kCondition);
			}
			while (gDLL->getXMLIFace()->LocateNextSiblingNodeByTagName(pXML->GetXML(), "ConditionalFreeTrait"));

			gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
		}

		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
}

// The part of read() for FreePromotionSets (added by Trait Workshop)
void CvTraitInfo::readFreePromotionSets(CvXMLLoadUtility* pXML)
{
	// FreePromotionSets: any number of <FreePromotions> x <FreePromotionUnitCombats> pairs
	m_aabFreePromotionSetPromotion.clear();
	m_aabFreePromotionSetUnitCombat.clear();
	m_aaiFreePromotionSetUnitClasses.clear();
	m_abFreePromotionSetNoUnitCombat.clear();
	m_abFreePromotionSetAllUnitCombats.clear();
	m_aaiFreePromotionSetDomains.clear();
	m_abFreePromotionSetExistingUnits.clear();
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "FreePromotionSets"))
	{
		if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "FreePromotionSet"))
		{
			do
			{
				bool* pabPromotions = NULL;
				bool* pabUnitCombats = NULL;
				pXML->SetVariableListTagPair(&pabPromotions, "FreePromotions", sizeof(GC.getPromotionInfo((PromotionTypes)0)), GC.getNumPromotionInfos());
				pXML->SetVariableListTagPair(&pabUnitCombats, "FreePromotionUnitCombats", sizeof(GC.getUnitCombatInfo((UnitCombatTypes)0)), GC.getNumUnitCombatInfos());

				m_aabFreePromotionSetPromotion.push_back(std::vector<bool>(pabPromotions, pabPromotions + GC.getNumPromotionInfos()));
				m_aabFreePromotionSetUnitCombat.push_back(std::vector<bool>(pabUnitCombats, pabUnitCombats + GC.getNumUnitCombatInfos()));

				SAFE_DELETE_ARRAY(pabPromotions);
				SAFE_DELETE_ARRAY(pabUnitCombats);

				// The units without a unit combat, by unit class or all of them, and the domains (added by Trait Workshop). Unit classes and
				// domains are loaded before the traits
				std::vector<int> aiSetUnitClasses;
				std::vector<int> aiSetDomains;
				bool bSetNoUnitCombat = false;
				bool bSetAllUnitCombats = false;
				readTypeList(pXML, "FreePromotionUnitClasses", aiSetUnitClasses);
				pXML->GetChildXmlValByName(&bSetNoUnitCombat, "bFreePromotionNoUnitCombat");
				pXML->GetChildXmlValByName(&bSetAllUnitCombats, "bFreePromotionAllUnitCombats");
				readTypeList(pXML, "FreePromotionDomains", aiSetDomains);
				m_aaiFreePromotionSetUnitClasses.push_back(aiSetUnitClasses);
				m_abFreePromotionSetNoUnitCombat.push_back(bSetNoUnitCombat);
				m_abFreePromotionSetAllUnitCombats.push_back(bSetAllUnitCombats);
				m_aaiFreePromotionSetDomains.push_back(aiSetDomains);

				// The units we have get the promotions too when the trait is gained (added by Trait Workshop)
				bool bSetExistingUnits = false;
				pXML->GetChildXmlValByName(&bSetExistingUnits, "bFreePromotionExistingUnits");
				m_abFreePromotionSetExistingUnits.push_back(bSetExistingUnits);
			}
			while (gDLL->getXMLIFace()->LocateNextSiblingNodeByTagName(pXML->GetXML(), "FreePromotionSet"));

			gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
		}

		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
}

// The part of read() for the plot yield changes and the changes per angry citizen and unhealthiness (added by Trait Workshop)
void CvTraitInfo::readPlotYieldChanges(CvXMLLoadUtility* pXML)
{
	std::vector<CvString> aszTypes;
	std::vector< std::vector<int> > aaiYields;
	readYieldChanges(pXML, "TerrainYieldChanges", "TerrainYieldChange", "TerrainType", "Yields", aszTypes, aaiYields);
	resolveYieldChanges("TerrainYieldChanges", aszTypes, aaiYields, GC.getNumTerrainInfos(), m_aaiTerrainYieldChange);
	readYieldChanges(pXML, "TerrainYieldChangesPerEra", "TerrainYieldChangePerEra", "TerrainType", "Yields", aszTypes, aaiYields);
	resolveYieldChanges("TerrainYieldChangesPerEra", aszTypes, aaiYields, GC.getNumTerrainInfos(), m_aaiTerrainYieldChangePerEra);
	// The same format as the building SpecialistYieldChanges. The specialists are loaded before the traits
	readYieldChanges(pXML, "SpecialistYieldChanges", "SpecialistYieldChange", "SpecialistType", "YieldChanges", aszTypes, aaiYields);
	resolveYieldChanges("SpecialistYieldChanges", aszTypes, aaiYields, GC.getNumSpecialistInfos(), m_aaiSpecialistYieldChange);
	readYieldChanges(pXML, "SpecialistCommerceChanges", "SpecialistCommerceChange", "SpecialistType", "CommerceChanges", aszTypes, aaiYields, true);
	resolveYieldChanges("SpecialistCommerceChanges", aszTypes, aaiYields, GC.getNumSpecialistInfos(), m_aaiSpecialistCommerceChange, NUM_COMMERCE_TYPES);
	// Same format as the civic ImprovementYieldChanges. Resolved in readPass3()
	readYieldChanges(pXML, "ImprovementYieldChanges", "ImprovementYieldChange", "ImprovementType", "ImprovementYields", m_aszImprovementYieldChangeTypes, m_aaiImprovementYieldChangeValues);
	// Same format as TerrainYieldChanges. Resolved in readPass3()
	readYieldChanges(pXML, "BonusYieldChanges", "BonusYieldChange", "BonusType", "Yields", m_aszBonusYieldChangeTypes, m_aaiBonusYieldChangeValues);
	readYieldChanges(pXML, "RiverPlotYieldChanges", &m_paiRiverPlotYieldChange);
	readYieldChanges(pXML, "AngryYieldChanges", &m_paiAngryYieldChange);
	readCommerceChanges(pXML, "AngryCommerceChanges", &m_paiAngryCommerceChange);
	readYieldChanges(pXML, "UnhealthyYieldChanges", &m_paiUnhealthyYieldChange);
	readCommerceChanges(pXML, "UnhealthyCommerceChanges", &m_paiUnhealthyCommerceChange);
}

// SpecialistGreatPeoplePoints (added by Trait Workshop): the specialists and the unit classes are loaded before the traits
static void readSpecialistGreatPeoplePoints(CvXMLLoadUtility* pXML, std::vector<SpecialistGreatPeoplePoint>& aPoints)
{
	CvString szTextVal;

	aPoints.clear();
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "SpecialistGreatPeoplePoints"))
	{
		if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "SpecialistGreatPeoplePoint"))
		{
			do
			{
				SpecialistGreatPeoplePoint kPoint;
				pXML->GetChildXmlValByName(szTextVal, "SpecialistType");
				kPoint.iSpecialist = pXML->FindInInfoClass(szTextVal);
				pXML->GetChildXmlValByName(szTextVal, "UnitClassType");
				kPoint.iUnitClass = pXML->FindInInfoClass(szTextVal);
				pXML->GetChildXmlValByName(&kPoint.iPoints, "iGreatPeoplePoints", 0);
				if (kPoint.iSpecialist >= 0 && kPoint.iUnitClass >= 0 && kPoint.iPoints != 0)
				{
					aPoints.push_back(kPoint);
				}
			}
			while (gDLL->getXMLIFace()->LocateNextSiblingNodeByTagName(pXML->GetXML(), "SpecialistGreatPeoplePoint"));

			gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
		}

		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
}

// The part of read() for the tags of 2026-11-18: upgrades, combat experience, celebration, specialist slots, hurry, improved
// bonuses and the changes per extra happiness and health (added by Trait Workshop)
void CvTraitInfo::readUnitAndCityValues(CvXMLLoadUtility* pXML)
{
	pXML->GetChildXmlValByName(&m_iMaxExperienceAfterUpgrade, "iMaxExperienceAfterUpgrade");
	pXML->GetChildXmlValByName(&m_bUpgradeKeepMoves, "bUpgradeKeepMoves");
	pXML->GetChildXmlValByName(&m_bUpgradeWithoutMoves, "bUpgradeWithoutMoves");
	pXML->GetChildXmlValByName(&m_iExpOutsideBordersChange, "iExpOutsideBordersChange");
	pXML->GetChildXmlValByName(&m_iWeLoveTheKingChance, "iWeLoveTheKingChance");
	// The specialists are loaded before the traits
	readTypeValueList(pXML, "SpecialistSlotChanges", "SpecialistSlotChange", "SpecialistType", "iSlots", GC.getNumSpecialistInfos(), m_aiSpecialistSlotChange);
	// The improvements are loaded after the traits: readPass3()
	readTypeStringValueList(pXML, "ImprovementSpecialistThresholds", "ImprovementSpecialistThreshold", "ImprovementType", "iThreshold", m_aszImprovementSpecialistTypes, m_aiImprovementSpecialistValues);
	readSpecialistGreatPeoplePoints(pXML, m_aSpecialistGreatPeoplePoints);
	// The techs are loaded before the traits
	readTypeValueList(pXML, "RelocateWaterRanges", "RelocateWaterRange", "TechType", "iWaterPlots", GC.getNumTechInfos(), m_aiRelocateWaterPlots);
	// The values of the corporations (1/100 per copy). The bonuses are loaded after the traits: readPass3()
	readYieldChanges(pXML, "BonusCountYields", "BonusCountYield", "BonusType", "YieldsProduced", m_aszBonusCountYieldTypes, m_aaiBonusCountYieldValues);
	// The hurries are loaded after the traits: readPass3() finds the types
	// Same format as BonusYieldChanges. Resolved in readPass3()
	readYieldChanges(pXML, "ImprovedBonusYieldChanges", "ImprovedBonusYieldChange", "BonusType", "Yields", m_aszImprovedBonusYieldChangeTypes, m_aaiImprovedBonusYieldChangeValues);
	readYieldChanges(pXML, "HappyYieldPercents", &m_paiHappyYieldPercent);
	readCommerceChanges(pXML, "HappyCommercePercents", &m_paiHappyCommercePercent);
	readYieldChanges(pXML, "HealthyYieldPercents", &m_paiHealthyYieldPercent);
	readCommerceChanges(pXML, "HealthyCommercePercents", &m_paiHealthyCommercePercent);
}

// The part of read() for the tags of 2026-11-19: revealed bonuses, processes without tech, drafted units and the techs at
// the start of the game (added by Trait Workshop)
void CvTraitInfo::readRevealAndStartValues(CvXMLLoadUtility* pXML)
{
	// Bonuses: readPass3(). Processes are loaded after that: readPass4()
	readTypeList(pXML, "NoTechProcesses", m_aszNoTechProcessTypes);
	// Same format as FreeTechs of the civilizations. The techs are loaded before the traits
	pXML->SetVariableListTagPair(&m_pabFreeTech, "FreeTechs", sizeof(GC.getTechInfo((TechTypes)0)), GC.getNumTechInfos());
}

// BonusProductionModifiers of the traits (added by Trait Workshop): <BonusProductionModifier> with BonusType, iProductionModifier
// and the optional bWorldWondersOnly
static void readBonusProductionModifiers(CvXMLLoadUtility* pXML, std::vector<CvString>& aszTypes, std::vector<int>& aiValues, std::vector<int>& aiWonders)
{
	CvString szTextVal;
	int iValue;
	bool bWonders;

	aszTypes.clear();
	aiValues.clear();
	aiWonders.clear();

	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "BonusProductionModifiers"))
	{
		if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "BonusProductionModifier"))
		{
			do
			{
				szTextVal = "";
				pXML->GetChildXmlValByName(szTextVal, "BonusType");
				pXML->GetChildXmlValByName(&iValue, "iProductionModifier", 0);
				pXML->GetChildXmlValByName(&bWonders, "bWorldWondersOnly", false);
				if (!szTextVal.empty() && iValue != 0)
				{
					aszTypes.push_back(szTextVal);
					aiValues.push_back(iValue);
					aiWonders.push_back(bWonders ? 1 : 0);
				}
			}
			while (gDLL->getXMLIFace()->LocateNextSiblingNodeByTagName(pXML->GetXML(), "BonusProductionModifier"));

			gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
		}

		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
}

// Hurrys of the traits (added by Trait Workshop): <Hurry> with HurryType and the optional flags and values of TraitHurry
static void readTraitHurrys(CvXMLLoadUtility* pXML, std::vector<TraitHurry>& aHurrys, std::vector<CvString>& aszTypes)
{
	CvString szTextVal;

	aHurrys.clear();
	aszTypes.clear();

	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "Hurrys"))
	{
		if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "Hurry"))
		{
			do
			{
				TraitHurry kHurry;
				szTextVal = "";
				pXML->GetChildXmlValByName(szTextVal, "HurryType");
				kHurry.iHurry = NO_HURRY;
				pXML->GetChildXmlValByName(&kHurry.bUnitsOnly, "bUnitsOnly", false);
				pXML->GetChildXmlValByName(&kHurry.bBuildingsOnly, "bBuildingsOnly", false);
				pXML->GetChildXmlValByName(&kHurry.bWondersOnly, "bWondersOnly", false);
				pXML->GetChildXmlValByName(&kHurry.bWorldWondersOnly, "bWorldWondersOnly", false);
				pXML->GetChildXmlValByName(&kHurry.bNationalWondersOnly, "bNationalWondersOnly", false);
				pXML->GetChildXmlValByName(&kHurry.iCostModifier, "iCostModifier", 0);
				pXML->GetChildXmlValByName(&kHurry.bIgnoreCostModifier, "bIgnoreCostModifier", false);
				pXML->GetChildXmlValByName(&kHurry.iExperience, "iExperience", 0);
				if (!szTextVal.empty())
				{
					aHurrys.push_back(kHurry);
					aszTypes.push_back(szTextVal);
				}
			}
			while (gDLL->getXMLIFace()->LocateNextSiblingNodeByTagName(pXML->GetXML(), "Hurry"));

			gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
		}

		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
}

// The part of read() for the counterparts of the tags that existed for only one of happiness/health or yield/commerce
// (added by Trait Workshop)
void CvTraitInfo::readCounterpartValues(CvXMLLoadUtility* pXML)
{
	readYieldChanges(pXML, "YieldChanges", &m_paiYieldChange);
	// The features are loaded before the traits. Same format as the civics
	readTypeValueList(pXML, "FeatureHappinessChanges", "FeatureHappinessChange", "FeatureType", "iHappinessChange", GC.getNumFeatureInfos(), m_aiFeatureHappinessChange);
	readYieldChanges(pXML, "WorldWonderYieldChanges", &m_paiWorldWonderYieldChange);
	readYieldChanges(pXML, "GlobalWorldWonderYieldChanges", &m_paiGlobalWorldWonderYieldChange);
	readYieldChanges(pXML, "SpecialistExtraYields", &m_paiSpecialistExtraYield);
	pXML->GetChildXmlValByName(&m_iNonStateReligionHappiness, "iNonStateReligionHappiness");
	// Building classes and bonuses are loaded after the traits: readPass3()
	readTypeStringValueList(pXML, "BuildingHappinessChanges", "BuildingHappinessChange", "BuildingClassType", "iHappinessChange", m_aszBuildingHappinessChangeTypes, m_aiBuildingHappinessChangeValues);
	readTypeStringValueList(pXML, "BuildingHealthChanges", "BuildingHealthChange", "BuildingClassType", "iHealthChange", m_aszBuildingHealthChangeTypes, m_aiBuildingHealthChangeValues);
	readYieldChanges(pXML, "BuildingEraChanges", "BuildingEraChange", "BuildingClassType", "YieldChanges", m_aszBuildingEraYieldChangeTypes, m_aaiBuildingEraYieldChangeValues);
	readYieldChanges(pXML, "BuildingEraChanges", "BuildingEraChange", "BuildingClassType", "CommerceChanges", m_aszBuildingEraCommerceChangeTypes, m_aaiBuildingEraCommerceChangeValues, true);
	readTypeStringValueList(pXML, "BuildingCosts", "BuildingCost", "BuildingType", "iCost", m_aszBuildingCostTypes, m_aiBuildingCostValues);
	readTypeStringValueList(pXML, "NationalWonderMaxChanges", "NationalWonderMaxChange", "BuildingClassType", "iMaxChange", m_aszNationalWonderMaxChangeTypes, m_aiNationalWonderMaxChangeValues);
	readTypeStringValueList(pXML, "BonusHappinessChanges", "BonusHappinessChange", "BonusType", "iHappinessChange", m_aszBonusHappinessChangeTypes, m_aiBonusHappinessChangeValues);
	readTypeStringValueList(pXML, "BonusHealthChanges", "BonusHealthChange", "BonusType", "iHealthChange", m_aszBonusHealthChangeTypes, m_aiBonusHealthChangeValues);
	pXML->GetChildXmlValByName(&m_iBonusStackLimit, "iBonusStackLimit");
	// TerrainTrades (the format of the techs). The terrains are loaded before the traits
	pXML->SetVariableListTagPair(&m_pabTerrainTrade, "TerrainTrades", sizeof(GC.getTerrainInfo((TerrainTypes)0)), GC.getNumTerrainInfos(), false);
	// Hurrys. The hurries are loaded after the traits: readPass3()
	readTraitHurrys(pXML, m_aHurrys, m_aszHurryTypes);
	// Bonuses and commerce rates. The bonuses are loaded after the traits: readPass3()
	readTypeStringValueList(pXML, "FreeBonuses", "FreeBonus", "BonusType", "iNumBonuses", m_aszFreeBonusTypes, m_aiFreeBonusValues);
	readBonusProductionModifiers(pXML, m_aszBonusProductionModifierTypes, m_aiBonusProductionModifierValues, m_aiBonusProductionModifierWonders);
	readCommerceChanges(pXML, "CommerceHappinesses", &m_paiCommerceHappiness);
	readCommerceChanges(pXML, "CommerceHealths", &m_paiCommerceHealth);
	// Unit support and maintenance, as the civics and buildings
	pXML->GetChildXmlValByName(&m_iBaseFreeUnits, "iBaseFreeUnits");
	pXML->GetChildXmlValByName(&m_iBaseFreeMilitaryUnits, "iBaseFreeMilitaryUnits");
	pXML->GetChildXmlValByName(&m_iFreeUnitsPopulationPercent, "iFreeUnitsPopulationPercent");
	pXML->GetChildXmlValByName(&m_iFreeMilitaryUnitsPopulationPercent, "iFreeMilitaryUnitsPopulationPercent");
	pXML->GetChildXmlValByName(&m_iGoldPerUnit, "iGoldPerUnit");
	pXML->GetChildXmlValByName(&m_iGoldPerMilitaryUnit, "iGoldPerMilitaryUnit");
	pXML->GetChildXmlValByName(&m_iUnitUpkeepModifier, "iUnitUpkeepModifier");
	pXML->GetChildXmlValByName(&m_iUnitSupplyModifier, "iUnitSupplyModifier");
	pXML->GetChildXmlValByName(&m_iCorporationMaintenanceModifier, "iCorporationMaintenanceModifier");
	pXML->GetChildXmlValByName(&m_iMaintenanceModifier, "iMaintenanceModifier");
	// Military, as the civics and buildings. The domains are loaded before the traits
	// Conscription: iMaxConscript, iPopulationModifier, iMinCityPopulationChange, iMinCulturePercentChange, iPopAngerChange, iAngerLengthPercent,
	// bNoExperiencePenalty
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "Conscription"))
	{
		pXML->GetChildXmlValByName(&m_iMaxConscript, "iMaxConscript");
		pXML->GetChildXmlValByName(&m_iConscriptPopulationModifier, "iPopulationModifier");
		pXML->GetChildXmlValByName(&m_iConscriptMinCityPopulationChange, "iMinCityPopulationChange");
		pXML->GetChildXmlValByName(&m_iConscriptMinCulturePercentChange, "iMinCulturePercentChange");
		pXML->GetChildXmlValByName(&m_iConscriptPopAngerChange, "iPopAngerChange");
		pXML->GetChildXmlValByName(&m_iConscriptAngerLengthPercent, "iAngerLengthPercent");
		pXML->GetChildXmlValByName(&m_bNoConscriptExperiencePenalty, "bNoExperiencePenalty");
		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
	pXML->GetChildXmlValByName(&m_bMilitaryFoodProduction, "bMilitaryFoodProduction");
	m_kFoodProduction.read(pXML);	// FoodProduction (added by Trait Workshop)
	pXML->GetChildXmlValByName(&m_iHealRateChange, "iHealRateChange");
	pXML->GetChildXmlValByName(&m_iLandMovesChange, "iLandMovesChange");
	pXML->GetChildXmlValByName(&m_iSeaMovesChange, "iSeaMovesChange");
	readTypeValueList(pXML, "DomainFreeExperiences", "DomainFreeExperience", "DomainType", "iExperience", NUM_DOMAIN_TYPES, m_aiDomainFreeExperience);
	readTypeValueList(pXML, "DomainProductionModifiers", "DomainProductionModifier", "DomainType", "iProductionModifier", NUM_DOMAIN_TYPES, m_aiDomainProductionModifier);
	// Cities and population, as the civics and buildings
	pXML->GetChildXmlValByName(&m_iLargestCityHappiness, "iLargestCityHappiness");
	pXML->GetChildXmlValByName(&m_iHappyPerMilitaryUnit, "iHappyPerMilitaryUnit");
	pXML->GetChildXmlValByName(&m_iFoodKept, "iFoodKept");
	// FoodSharing: iPercent, iFullCityPercent (added by Trait Workshop). Without iFullCityPercent, all cities give the same part
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "FoodSharing"))
	{
		pXML->GetChildXmlValByName(&m_iFoodSharingPercent, "iPercent");
		readRenamedValue(pXML, &m_iFoodSharingCappedPercent, "iFullCityPercent", "iCappedPercent", m_iFoodSharingPercent);
		pXML->GetChildXmlValByName(&m_iFoodSharingDeliveryBonus, "iDeliveryBonus");
		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
	pXML->GetChildXmlValByName(&m_bNoUnhealthyPopulation, "bNoUnhealthyPopulation");
	pXML->GetChildXmlValByName(&m_bBuildingOnlyHealthy, "bBuildingOnlyHealthy");
	// Trade routes and defense, as the buildings
	pXML->GetChildXmlValByName(&m_iCoastalTradeRoutes, "iCoastalTradeRoutes");
	pXML->GetChildXmlValByName(&m_iTradeRouteModifier, "iTradeRouteModifier");
	pXML->GetChildXmlValByName(&m_iForeignTradeRouteModifier, "iForeignTradeRouteModifier");
	pXML->GetChildXmlValByName(&m_iTradeRouteCulturePercent, "iTradeRouteCulturePercent");
	pXML->GetChildXmlValByName(&m_iTradeRouteCultureToCapitalPercent, "iTradeRouteCultureToCapitalPercent");
	pXML->GetChildXmlValByName(&m_bKeepTradeRoutesDuringWar, "bKeepTradeRoutesDuringWar");
	m_bTransitTrade = false;
	m_iTransitTradeRoutePercent = 0;
	m_iTransitTradeMaxGold = -1;
	m_bTransitTradeSupplyBonuses = false;
	m_iTransitTradeMaxBonuses = -1;
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "TransitTrade"))
	{
		m_bTransitTrade = true;
		pXML->GetChildXmlValByName(&m_iTransitTradeRoutePercent, "iTradeRoutePercent");
		pXML->GetChildXmlValByName(&m_iTransitTradeMaxGold, "iMaxGold", -1);
		pXML->GetChildXmlValByName(&m_bTransitTradeSupplyBonuses, "bSupplyBonuses");
		pXML->GetChildXmlValByName(&m_iTransitTradeMaxBonuses, "iMaxBonuses", -1);
		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
	// IncomingTradeRoutes: bPreferred, iTradeRoutePercent, iMaxGold (added by Trait Workshop)
	m_bIncomingTradeRoutesPreferred = false;
	m_iIncomingTradeRoutePercent = 0;
	m_iIncomingTradeMaxGold = -1;
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "IncomingTradeRoutes"))
	{
		pXML->GetChildXmlValByName(&m_bIncomingTradeRoutesPreferred, "bPreferred");
		pXML->GetChildXmlValByName(&m_iIncomingTradeRoutePercent, "iTradeRoutePercent");
		pXML->GetChildXmlValByName(&m_iIncomingTradeMaxGold, "iMaxGold", -1);
		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
	m_kExtraTrainedUnits.read(pXML);	// ExtraTrainedUnits (added by Trait Workshop, CvExtraTrainedUnits.cpp)
	pXML->GetChildXmlValByName(&m_iAllCityDefense, "iAllCityDefense");
	pXML->GetChildXmlValByName(&m_iBombardDefense, "iBombardDefense");
	pXML->GetChildXmlValByName(&m_iEspionageDefense, "iEspionageDefense");
	pXML->GetChildXmlValByName(&m_bStockEspionageBeforeContact, "bStockEspionageBeforeContact");
	pXML->GetChildXmlValByName(&m_bOverseasByLandmass, "bOverseasByLandmass");
}

// A list of yields (<iYield>) or commerce (<iCommerce>) under szTag for a CityEffect (added by Trait Workshop): aiValues is left
// empty when the tag is not there or all its values are 0. Returns whether the tag is there
static bool readCityEffectArray(CvXMLLoadUtility* pXML, const TCHAR* szTag, bool bCommerce, std::vector<int>& aiValues)
{
	int* piValues = NULL;
	int iNum = (bCommerce ? NUM_COMMERCE_TYPES : NUM_YIELD_TYPES);
	bool bFound = false;
	int iI;

	aiValues.clear();

	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), szTag))
	{
		bFound = true;
		if (bCommerce)
		{
			pXML->SetCommerce(&piValues);
		}
		else
		{
			pXML->SetYields(&piValues);
		}
		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}

	if (piValues != NULL)
	{
		for (iI = 0; iI < iNum; iI++)
		{
			if (piValues[iI] != 0)
			{
				aiValues.assign(piValues, piValues + iNum);
				break;
			}
		}
		SAFE_DELETE_ARRAY(piValues);
	}

	return bFound;
}

// NearbyCityCommerce under the current node (added by Trait Workshop): iRange and CommerceChanges. v3 removed bDoubleInCapital
// of v1.0 (one more CityEffect with CityCondition/bCapital)
static void readNearbyCityCommerce(CvXMLLoadUtility* pXML, CityEffect& kEffect)
{
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "NearbyCityCommerce"))
	{
		pXML->GetChildXmlValByName(&kEffect.iNearbyCityRange, "iRange");
		readCityEffectArray(pXML, "CommerceChanges", true, kEffect.aiNearbyCityCommerce);
		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
}

// CityEffects (added by Trait Workshop): any number of CityEffect, each a CityCondition and its effects (see CityEffect in
// CvInfos.h). NearbyCityCommerce directly under the trait is an item without a condition; written both ways, the effects add
// up. v3 removed the tags of v1.0 that CityEffects replaced (CapitalYieldModifiers, CapitalCommerceModifiers,
// CapitalTerrainYieldPercents, FormerCapitalBuildingProductionModifiers, NearbyCityCommerce/bDoubleInCapital)
void CvTraitInfo::readCityEffects(CvXMLLoadUtility* pXML)
{
	std::vector<CvString> aszTypes;
	std::vector< std::vector<int> > aaiYields;

	m_aCityEffects.clear();

	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "CityEffects"))
	{
		if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "CityEffect"))
		{
			do
			{
				CityEffect kEffect;
				kEffect.kCondition.read(pXML);
				pXML->GetChildXmlValByName(&kEffect.iHappiness, "iHappiness");
				pXML->GetChildXmlValByName(&kEffect.iHealth, "iHealth");
				pXML->GetChildXmlValByName(&kEffect.iFreeSpecialist, "iFreeSpecialist");
				pXML->GetChildXmlValByName(&kEffect.iTradeRoutes, "iTradeRoutes");
				pXML->GetChildXmlValByName(&kEffect.bFreshWater, "bFreshWater");
				pXML->GetChildXmlValByName(&kEffect.bAddsFreshWater, "bAddsFreshWater");
				// Fresh water that needs fresh water would keep itself alive: not with CityCondition/bFreshWater
				if (kEffect.kCondition.bFreshWater)
				{
					kEffect.bFreshWater = false;
					kEffect.bAddsFreshWater = false;
				}
				pXML->GetChildXmlValByName(&kEffect.iFreeCitizen, "iFreeCitizen");
				if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "FreeCitizenPlots"))
				{
					pXML->GetChildXmlValByName(&kEffect.bFreeCitizenUnimproved, "bUnimproved");
					// The improvements are loaded after the traits: readPass3()
					readTypeList(pXML, "Improvements", kEffect.aszFreeCitizenImprovementTypes);
					gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
				}
				readCityEffectArray(pXML, "YieldChanges", false, kEffect.aiYieldChanges);
				readCityEffectArray(pXML, "CommerceChanges", true, kEffect.aiCommerceChanges);
				readCityEffectArray(pXML, "PopulationYieldPercents", false, kEffect.aiPopulationYieldPercents);
				readCityEffectArray(pXML, "PopulationCommercePercents", true, kEffect.aiPopulationCommercePercents);
				readCityEffectArray(pXML, "YieldModifiers", false, kEffect.aiYieldModifiers);
				readCityEffectArray(pXML, "CommerceModifiers", true, kEffect.aiCommerceModifiers);
				// The terrains are loaded before the traits
				readYieldChanges(pXML, "TerrainYieldPercents", "TerrainYieldPercent", "TerrainType", "Yields", aszTypes, aaiYields);
				resolveYieldChanges("CityEffects/TerrainYieldPercents", aszTypes, aaiYields, GC.getNumTerrainInfos(), kEffect.aaiTerrainYieldPercents);
				// The building classes are loaded after the traits: readPass3()
				readTypeStringValueList(pXML, "BuildingProductionModifiers", "BuildingProductionModifier", "BuildingClassType", "iProductionModifier", kEffect.aszBuildingProductionTypes, kEffect.aiBuildingProductionValues);
				readNearbyCityCommerce(pXML, kEffect);

				if (!kEffect.isEmpty())
				{
					m_aCityEffects.push_back(kEffect);
				}
			}
			while (gDLL->getXMLIFace()->LocateNextSiblingNodeByTagName(pXML->GetXML(), "CityEffect"));

			gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
		}

		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}

	// NearbyCityCommerce directly under the trait: every city
	{
		CityEffect kEffect;
		readNearbyCityCommerce(pXML, kEffect);
		if (!kEffect.isEmpty())
		{
			m_aCityEffects.push_back(kEffect);
		}
	}

	// TimeZones
	m_iNumTimeZones = 0;
	m_iSeaZoneLand = 0;
	m_aiTimeZoneYieldModifiers.clear();
	m_aiTimeZoneCommerceModifiers.clear();
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "TimeZones"))
	{
		pXML->GetChildXmlValByName(&m_iNumTimeZones, "iNumZones", 12);
		m_iNumTimeZones = std::max(0, std::min(31, m_iNumTimeZones));	// the zones sailed are bits of an int
		readRenamedValue(pXML, &m_iSeaZoneLand, "iMinLandPlots", "iSeaZoneLand", 0);
		readCityEffectArray(pXML, "YieldModifiers", false, m_aiTimeZoneYieldModifiers);
		readCityEffectArray(pXML, "CommerceModifiers", true, m_aiTimeZoneCommerceModifiers);
		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
}

// Turns the types and values of readTypeStringValueList() into a value per info (iNumInfos), the vector left empty when
// nothing is set. An unknown type shows the same message as FindInInfoClass (added by Trait Workshop)
static void resolveTypeValueList(const TCHAR* szListTag, std::vector<CvString>& aszTypes, std::vector<int>& aiValues, int iNumInfos, std::vector<int>& aiResult)
{
	char szMessage[1024];
	int iIndex;
	int i;

	aiResult.clear();
	for (i = 0; i < (int)aszTypes.size() && i < (int)aiValues.size(); i++)
	{
		iIndex = GC.getInfoTypeForString(aszTypes[i].GetCString(), true);
		if (iIndex < 0 || iIndex >= iNumInfos)
		{
			sprintf(szMessage, "Tag: %s in %s of CIV4TraitInfos.xml was incorrect", aszTypes[i].GetCString(), szListTag);
			gDLL->MessageBox(szMessage, "XML Error");
			continue;
		}
		if (aiResult.empty())
		{
			aiResult.resize(iNumInfos, 0);
		}
		aiResult[iIndex] += aiValues[i];
	}
	aszTypes.clear();
	aiValues.clear();
}

// NoTechProcesses (added by Trait Workshop): CvXMLLoadUtility::LoadPreMenuGlobals calls this after it loads the processes
void CvTraitInfo::readPass4()
{
	resolveTypeList("NoTechProcesses", m_aszNoTechProcessTypes, GC.getNumProcessInfos(), &m_pabNoTechProcess);
}

// The nodes of the trait tags (added by Trait Workshop): related tags of the mod are grouped under one element. The getters keep
// the old names. A list that is an array is set to zero when its node is left out
void CvTraitInfo::readNodes(CvXMLLoadUtility* pXML)
{
	// Religion: the effects per religion in the cities, and no state religion
	m_aiYieldPercentPerReligion.clear();
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "Religion"))
	{
		pXML->GetChildXmlValByName(&m_iHappinessPerReligion, "iHappiness");
		pXML->GetChildXmlValByName(&m_iHealthPerReligion, "iHealth");
		readCommerceChanges(pXML, "Commerces", &m_paiCommercePerReligion);
		readCommerceChanges(pXML, "CommercePercents", &m_paiCommercePercentPerReligion);
		readYieldChanges(pXML, "Yields", &m_paiYieldPerReligion);
		readCityEffectArray(pXML, "YieldPercents", false, m_aiYieldPercentPerReligion);
		pXML->GetChildXmlValByName(&m_iExperiencePerReligion, "iExperience");
		pXML->GetChildXmlValByName(&m_iGreatPeopleRatePerReligion, "iGreatPeopleRate");
		pXML->GetChildXmlValByName(&m_bNoStateReligion, "bNoStateReligion");
		if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "NaturalSpread"))
		{
			pXML->GetChildXmlValByName(&m_bNaturalSpreadIntoOwnCities, "bIntoOwnCities");
			pXML->GetChildXmlValByName(&m_bNaturalSpreadStateReligion, "bStateReligion");
			pXML->GetChildXmlValByName(&m_iNaturalSpreadMaxReligions, "iMaxReligions", -1);
			pXML->GetChildXmlValByName(&m_iNaturalSpreadChancePercent, "iChancePercent");
			gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
		}
		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
	else
	{
		pXML->InitList(&m_paiCommercePerReligion, NUM_COMMERCE_TYPES);
		pXML->InitList(&m_paiCommercePercentPerReligion, NUM_COMMERCE_TYPES);
		pXML->InitList(&m_paiYieldPerReligion, NUM_YIELD_TYPES);
	}

	// GoldenAge (iGoldenAgeModifier stays outside: the buildings have the same tag)
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "GoldenAge"))
	{
		pXML->GetChildXmlValByName(&m_iGoldenAgeGreatPeopleRateModifier, "iGreatPeopleRateModifier");
		pXML->GetChildXmlValByName(&m_iGoldenAgeLandMovesChange, "iLandMovesChange");
		pXML->GetChildXmlValByName(&m_iGoldenAgeSeaMovesChange, "iSeaMovesChange");
		pXML->GetChildXmlValByName(&m_iGoldenAgeUnitsChange, "iUnitsChange");
		readTypeList(pXML, "UnitClasses", m_aiGoldenAgeUnitClasses);	// the unit classes are loaded before the traits
		pXML->GetChildXmlValByName(&m_iAnarchyGoldenAgePercent, "iAnarchyPercent");
		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}

	// Reveal. Bonuses: readPass3()
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "Reveal"))
	{
		pXML->GetChildXmlValByName(&m_bRevealWonderProduction, "bWonderProduction");
		pXML->GetChildXmlValByName(&m_bRevealWarPlans, "bWarPlans");
		pXML->GetChildXmlValByName(&m_bRevealHiddenAttitude, "bHiddenAttitude");
		readTypeList(pXML, "Bonuses", m_aszRevealBonusTypes);
		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}

	// TraitGain
	m_bRandomBasicTraits = false;
	m_bGainTraitsOnFriendly = false;
	m_bGainTraitsOnFriendlyAll = false;
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "TraitGain"))
	{
		pXML->GetChildXmlValByName(&m_bGainTraitOnCapitalCapture, "bOnCapitalCapture");
		pXML->GetChildXmlValByName(&m_bGainTraitsOnElimination, "bOnElimination");
		// RandomBasic: iTurns and iCount; on when the element is there
		if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "RandomBasic"))
		{
			m_bRandomBasicTraits = true;
			pXML->GetChildXmlValByName(&m_iRandomBasicTraitTurns, "iTurns");
			pXML->GetChildXmlValByName(&m_iRandomBasicTraitCount, "iCount");
			gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
		}
		// OnFriendly: bAll; on when the element is there
		if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "OnFriendly"))
		{
			m_bGainTraitsOnFriendly = true;
			pXML->GetChildXmlValByName(&m_bGainTraitsOnFriendlyAll, "bAll");
			gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
		}
		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}

	// Events: random events
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "Events"))
	{
		pXML->GetChildXmlValByName(&m_bIgnoreEvents, "bIgnore");
		pXML->GetChildXmlValByName(&m_bAvoidBadEvents, "bAvoidBad");
		pXML->GetChildXmlValByName(&m_iEventChanceChange, "iChanceChange");
		pXML->GetChildXmlValByName(&m_bNoFirstEventDelay, "bNoFirstDelay");
		pXML->GetChildXmlValByName(&m_iEventChancePercent, "iChancePercent");
		pXML->GetChildXmlValByName(m_szIgnoreEventButton, "IgnoreButton");
		readTypeList(pXML, "IgnoreMessages", m_aszIgnoreEventMessages);
		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
}

void CvTraitInfo::readNodes2(CvXMLLoadUtility* pXML)
{
	CvString szTextVal;
	std::vector<CvString> aszTypes;
	std::vector< std::vector<int> > aaiYields;

	// Regions: the effects that use the regions
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "Regions"))
	{
		pXML->GetChildXmlValByName(&m_iNewWorldCityPopulation, "iNewWorldCityPopulation");
		pXML->GetChildXmlValByName(&m_iOverseasCityPopulation, "iOverseasCityPopulation");
		pXML->GetChildXmlValByName(&m_iOverseasMaintenanceModifier, "iOverseasMaintenanceModifier");
		pXML->GetChildXmlValByName(&m_iDistantTradeRouteModifier, "iDistantTradeRouteModifier");
		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}

	// Borders: the effects in the own territory. The terrains and features are loaded before the traits
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "Borders"))
	{
		pXML->GetChildXmlValByName(&m_iEnemyMoveCostInBorders, "iEnemyMoveCost");
		pXML->GetChildXmlValByName(&m_iRouteMovementModifierInBorders, "iRouteMovementModifier");
		pXML->GetChildXmlValByName(&m_bNoPillageInBorders, "bNoPillage");
		pXML->GetChildXmlValByName(&m_bNoGlobalWarmingInBorders, "bNoGlobalWarming");
		readTypeList(pXML, "PassableTerrains", m_aiPassableTerrainsInBorders);
		readTypeList(pXML, "PassableFeatures", m_aiPassableFeaturesInBorders);
		// Wall: iGateEdges (4 when left out)
		if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "Wall"))
		{
			m_bBorderWall = true;
			pXML->GetChildXmlValByName(&m_iBorderWallGateEdges, "iGateEdges", 4);
			m_iBorderWallGateEdges = std::max(0, m_iBorderWallGateEdges);
			gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
		}

		// Occupation: iTurnsAfterPeace (as long as a peace treaty when left out), iTurnsWithoutUnit, bRetakeOnEnter
		if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "Occupation"))
		{
			m_bOccupation = true;
			readRenamedValue(pXML, &m_iOccupationKeepTurns, "iTurnsAfterPeace", "iKeepTurns", GC.getDefineINT("PEACE_TREATY_LENGTH"));
			m_iOccupationKeepTurns = std::max(-1, m_iOccupationKeepTurns);
			readRenamedValue(pXML, &m_iOccupationUnheldTurns, "iTurnsWithoutUnit", "iUnheldTurns", 0);
			pXML->GetChildXmlValByName(&m_bOccupationRetakeOnEnter, "bRetakeOnEnter");
			gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
		}

		// EnemyAttrition: iPercent, iLimit (100 when left out)
		if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "EnemyAttrition"))
		{
			pXML->GetChildXmlValByName(&m_iEnemyAttritionInBorders, "iPercent");
			pXML->GetChildXmlValByName(&m_iEnemyAttritionLimit, "iLimit", 100);
			gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
		}

		// ExtendAlong: Features, Routes (the route types are loaded after the traits: readPass3()), iRange
		if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "ExtendAlong"))
		{
			readTypeList(pXML, "Features", m_aiFollowedBorderFeatures);
			readTypeList(pXML, "Routes", m_aszFollowedBorderRouteTypes);
			pXML->GetChildXmlValByName(&m_iFollowBorderRange, "iRange");
			m_iFollowBorderRange = std::max(0, m_iFollowBorderRange);
			gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
		}
		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}

	// Commander (added by Trait Workshop): the unit class is loaded before the traits, the tactics are traits (readPass3())
	m_aszCommanderTacticTypes.clear();
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "Commander"))
	{
		CvString szUnitClass;
		pXML->GetChildXmlValByName(szUnitClass, "UnitClassType");
		m_iCommanderUnitClass = pXML->FindInInfoClass(szUnitClass);
		pXML->GetChildXmlValByName(&m_iCommanderMaxExperiencePerCombat, "iMaxExperiencePerCombat", -1);
		readTypeList(pXML, "TacticTraits", m_aszCommanderTacticTypes);
		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}

	// CombatLevel (added by Trait Workshop)
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "CombatLevel"))
	{
		pXML->GetChildXmlValByName(&m_iCombatLevelPercent, "iCombatPercent");
		pXML->GetChildXmlValByName(&m_iMaxCombatLevel, "iMaxLevel", -1);
		pXML->GetChildXmlValByName(&m_bCombatLevelGreatGenerals, "bGreatGenerals");
		pXML->GetChildXmlValByName(&m_bCombatLevelNoGreatGeneralUnit, "bNoGreatGeneralUnit");
		pXML->GetChildXmlValByName(&m_bCombatLevelAfterTactics, "bAfterTactics");
		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}

	// Siege: the numbers that are left out are those of the manual
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "Siege"))
	{
		m_bSiege = true;
		readRenamedValue(pXML, &m_iSiegeMaxGap, "iMaxOpenPlots", "iMaxGap", 1);
		pXML->GetChildXmlValByName(&m_iSiegeFoodPercent, "iFoodPercent");
		pXML->GetChildXmlValByName(&m_iSiegeSurrenderTurns, "iSurrenderTurns", 5);
		pXML->GetChildXmlValByName(&m_iSiegeGarrisonDamage, "iGarrisonDamage", 10);
		pXML->GetChildXmlValByName(&m_iSiegeGarrisonDamageLimit, "iGarrisonDamageLimit", 90);
		m_iSiegeMaxGap = range(m_iSiegeMaxGap, 0, NUM_DIRECTION_TYPES);
		m_iSiegeFoodPercent = range(m_iSiegeFoodPercent, 0, 100);
		m_iSiegeSurrenderTurns = std::max(0, m_iSiegeSurrenderTurns);
		m_iSiegeGarrisonDamage = range(m_iSiegeGarrisonDamage, 0, 100);
		m_iSiegeGarrisonDamageLimit = range(m_iSiegeGarrisonDamageLimit, 0, 100);
		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}

	// Barbarian
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "Barbarian"))
	{
		pXML->GetChildXmlValByName(&m_bBarbarianAlly, "bAlly");
		pXML->GetChildXmlValByName(&m_bBarbarianVision, "bVision");
		pXML->GetChildXmlValByName(&m_bBarbarianPermanentAlliance, "bPermanentAlliance");
		pXML->GetChildXmlValByName(&m_bBarbarianNoAIBonus, "bNoAIBonus");
		pXML->GetChildXmlValByName(&m_bBarbarianNoCityFlip, "bNoCityFlip");
		pXML->GetChildXmlValByName(&m_bBarbarianHeal, "bHeal");
		pXML->GetChildXmlValByName(&m_bBarbarianHandOverCities, "bHandOverCities");
		pXML->GetChildXmlValByName(&m_bBarbarianCityView, "bCityView");
		pXML->GetChildXmlValByName(&m_bBarbarianUnitsJoin, "bUnitsJoin");
		pXML->GetChildXmlValByName(&m_iBarbarianGatherRange, "iGatherRange");
		pXML->GetChildXmlValByName(&m_bBarbarianShareMilitaryTech, "bShareMilitaryTech");
		pXML->GetChildXmlValByName(&m_bBarbarianTrade, "bTrade");
		pXML->GetChildXmlValByName(&m_bBarbarianUseBonuses, "bUseBonuses");
		pXML->GetChildXmlValByName(&m_bBarbarianSpawnInSight, "bSpawnInSight");
		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}

	// FeatureEffects (FeatureHappinessChanges stays outside: the civics have the same tag). The features are loaded before
	// the traits, the route types after them (readPass3())
	m_aiFeatureConversionFrom.clear();
	m_aiFeatureConversionTo.clear();
	m_aiFeatureConversionChance.clear();
	m_aiFeatureRouteFeatures.clear();
	m_aszFeatureRouteTypes.clear();
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "FeatureEffects"))
	{
		// Conversions: the features are loaded before the traits. An item with a missing feature or no chance is dropped
		m_aiFeatureConversionFrom.clear();
		m_aiFeatureConversionTo.clear();
		m_aiFeatureConversionChance.clear();
		if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "Conversions"))
		{
			if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "FeatureConversion"))
			{
				do
				{
					CvString szConvertText;
					int iConvertFrom;
					int iConvertTo;
					int iConvertChance = 0;
					pXML->GetChildXmlValByName(szConvertText, "FeatureType");
					iConvertFrom = pXML->FindInInfoClass(szConvertText);
					szConvertText = "";
					pXML->GetChildXmlValByName(szConvertText, "ConvertFeatureType");
					iConvertTo = pXML->FindInInfoClass(szConvertText);
					pXML->GetChildXmlValByName(&iConvertChance, "iConversionChance", 0);
					if (iConvertFrom > -1 && iConvertTo > -1 && iConvertFrom != iConvertTo && iConvertChance > 0)
					{
						m_aiFeatureConversionFrom.push_back(iConvertFrom);
						m_aiFeatureConversionTo.push_back(iConvertTo);
						m_aiFeatureConversionChance.push_back(iConvertChance);
					}
				}
				while (gDLL->getXMLIFace()->LocateNextSiblingNodeByTagName(pXML->GetXML(), "FeatureConversion"));

				gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
			}

			gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
		}

		readYieldChanges(pXML, "YieldChangeList", "FeatureYieldChange", "FeatureType", "Yields", aszTypes, aaiYields);
		resolveYieldChanges("FeatureEffects/YieldChangeList", aszTypes, aaiYields, GC.getNumFeatureInfos(), m_aaiFeatureYieldChange);
		readTypeValueList(pXML, "ProductionChanges", "FeatureProductionChange", "FeatureType", "iProductionChange", GC.getNumFeatureInfos(), m_aiFeatureProductionChange);
		readTypeValueList(pXML, "GrowthChanges", "FeatureGrowthChange", "FeatureType", "iGrowthChange", GC.getNumFeatureInfos(), m_aiFeatureGrowthChange);
		readTypeValueList(pXML, "HealthChanges", "FeatureHealthChange", "FeatureType", "iHealthPercent", GC.getNumFeatureInfos(), m_aiFeatureHealthChange);
		readTypeValueList(pXML, "HealChanges", "FeatureHealChange", "FeatureType", "iHealChange", GC.getNumFeatureInfos(), m_aiFeatureHealChange);
		pXML->SetVariableListTagPair(&m_pabMaintainFeatures, "Maintain", sizeof(GC.getFeatureInfo((FeatureTypes)0)), GC.getNumFeatureInfos());

		// Routes: <FeatureRoute> with a FeatureType and a RouteType
		if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "Routes"))
		{
			if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "FeatureRoute"))
			{
				do
				{
					pXML->GetChildXmlValByName(szTextVal, "FeatureType");
					int iFeature = pXML->FindInInfoClass(szTextVal);
					pXML->GetChildXmlValByName(szTextVal, "RouteType");
					if (iFeature > -1)
					{
						m_aiFeatureRouteFeatures.push_back(iFeature);
						m_aszFeatureRouteTypes.push_back(szTextVal);
					}
				}
				while (gDLL->getXMLIFace()->LocateNextSiblingNodeByTagName(pXML->GetXML(), "FeatureRoute"));

				gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
			}

			gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
		}

		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
	else
	{
		pXML->InitList(&m_pabMaintainFeatures, GC.getNumFeatureInfos());
	}

	// Water: rivers and lakes (RiverPlotYieldChanges stays outside: the buildings have the same tag)
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "Water"))
	{
		readYieldChanges(pXML, "RiverEdgeYieldPercents", &m_paiRiverEdgeYieldPercent);
		readYieldChanges(pXML, "LakeYieldChanges", &m_paiLakePlotYieldChange);
		readYieldChanges(pXML, "LakeYieldChangesPerEra", &m_paiLakePlotYieldChangePerEra);

		// LongAqueduct. The building classes are loaded after the traits: readPass3()
		if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "LongAqueduct"))
		{
			pXML->GetChildXmlValByName(m_szLongAqueductBuildingClass, "BuildingClassType");
			pXML->GetChildXmlValByName(&m_iLongAqueductRange, "iRange");
			m_iLongAqueductRange = range(m_iLongAqueductRange, 0, MAX_LONG_AQUEDUCT_RANGE);
			pXML->GetChildXmlValByName(&m_bLongAqueductFreshWater, "bFreshWater");
			pXML->GetChildXmlValByName(&m_iLongAqueductHealthPerPlot, "iHealthPerPlot");
			readYieldChanges(pXML, "PlotYieldChanges", &m_paiLongAqueductPlotYieldChange);
			gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
		}

		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
	else
	{
		pXML->InitList(&m_paiRiverEdgeYieldPercent, NUM_YIELD_TYPES);
		pXML->InitList(&m_paiLakePlotYieldChange, NUM_YIELD_TYPES);
		pXML->InitList(&m_paiLakePlotYieldChangePerEra, NUM_YIELD_TYPES);
	}
}

bool CvTraitInfo::read(CvXMLLoadUtility* pXML)
{
	CvString szTextVal;
	if (!CvInfoBase::read(pXML))
	{
		return false;
	}

	pXML->GetChildXmlValByName(szTextVal, "ShortDescription");
	setShortDescription(szTextVal);

	pXML->GetChildXmlValByName(&m_iHealth, "iHealth");
	pXML->GetChildXmlValByName(&m_iHappiness, "iHappiness");
	pXML->GetChildXmlValByName(&m_iMaxAnarchy, "iMaxAnarchy", -1);
	pXML->GetChildXmlValByName(&m_iUpkeepModifier, "iUpkeepModifier");
	pXML->GetChildXmlValByName(&m_iLevelExperienceModifier, "iLevelExperienceModifier");
	pXML->GetChildXmlValByName(&m_iGreatPeopleRateModifier, "iGreatPeopleRateModifier");
	pXML->GetChildXmlValByName(&m_iGreatGeneralRateModifier, "iGreatGeneralRateModifier");
	pXML->GetChildXmlValByName(&m_iDomesticGreatGeneralRateModifier, "iDomesticGreatGeneralRateModifier");
	pXML->GetChildXmlValByName(&m_iMaxGlobalBuildingProductionModifier, "iMaxGlobalBuildingProductionModifier");
	pXML->GetChildXmlValByName(&m_iMaxTeamBuildingProductionModifier, "iMaxTeamBuildingProductionModifier");
	pXML->GetChildXmlValByName(&m_iMaxPlayerBuildingProductionModifier, "iMaxPlayerBuildingProductionModifier");
	// The rest, in parts in the order it was read before: the tags of the mod and some arrays of BtS (changed by Trait Workshop)
	readModValues(pXML);
	readCityFoundedUnits(pXML);
	readCityFoundedTerrains(pXML);
	pXML->GetChildXmlValByName(&m_iDistantCityPlotHelp, "iDistantCityPlotHelp");
	readStartBias(pXML);
	readCityAndEconomyValues(pXML);
	readYieldAndUnitArrays(pXML);
	readFeatureRoutes(pXML);
	readObsolescenceAndHooks(pXML);
	readAbilities(pXML);
	readCivicRules(pXML);
	readRuleChanges(pXML);
	readBuildingEffects(pXML);
	readSpaceship(pXML);
	readConditionalFreeTraits(pXML);
	pXML->GetChildXmlValByName(&m_bActionProgressScreen, "bActionProgressScreen");	// added by Trait Workshop
	m_kActions.read(pXML);		// resolveActions() finds the types
	readFreePromotionSets(pXML);
	readPlotYieldChanges(pXML);
	readUnitAndCityValues(pXML);
	readRevealAndStartValues(pXML);
	readCounterpartValues(pXML);
	readNodes(pXML);
	readNodes2(pXML);
	readCityEffects(pXML);

	return true;
}

// Improvements, building classes and civics are loaded after traits (CvXMLLoadUtility::LoadPreMenuGlobals calls this
// after them)
// UniqueUnits: the unit must be of the class, as in the civilizations (added by Trait Workshop). Units are loaded after readPass3()
void CvTraitInfo::readUniqueUnits()
{
	char szMessage[1024];
	int i;

	m_aiUniqueUnitClasses.clear();
	m_aiUniqueUnits.clear();
	for (i = 0; i < (int)m_aszUniqueUnitTypes.size(); i++)
	{
		int iClass = GC.getInfoTypeForString(m_aszUniqueUnitClassTypes[i].GetCString(), true);
		int iUnit = GC.getInfoTypeForString(m_aszUniqueUnitTypes[i].GetCString(), true);
		if (iClass < 0 || iUnit < 0 || GC.getUnitInfo((UnitTypes)iUnit).getUnitClassType() != iClass)
		{
			sprintf(szMessage, "UniqueUnits of CIV4TraitInfos.xml: %s is not of %s", m_aszUniqueUnitTypes[i].GetCString(), m_aszUniqueUnitClassTypes[i].GetCString());
			gDLL->MessageBox(szMessage, "XML Error");
		}
		else
		{
			m_aiUniqueUnitClasses.push_back(iClass);
			m_aiUniqueUnits.push_back(iUnit);
		}
	}
}

// A type of CIV4TraitInfos.xml kept as a string until readPass3() (added by Trait Workshop): -1 for an empty string or NONE, and
// for an unknown type (with a message box naming szTag)
static int resolveTraitTypeString(const CvString& szType, const char* szTag)
{
	char szMessage[1024];
	int iType;

	if (szType.empty() || szType == "NONE")
	{
		return -1;
	}

	iType = GC.getInfoTypeForString(szType.GetCString(), true);
	if (iType < 0)
	{
		sprintf(szMessage, "Tag: %s in %s of CIV4TraitInfos.xml was incorrect", szType.GetCString(), szTag);
		gDLL->MessageBox(szMessage, "XML Error");
	}
	return iType;
}

// FoundingVassal (added by Trait Workshop): the civilization, the leader and the difficulty. The leaders and the civilizations are
// loaded after readPass3(), so CvXMLLoadUtility::LoadPreMenuGlobals calls this after the civilizations. NONE or no tag: -1
void CvTraitInfo::readFoundingVassalTypes()
{
	m_iFoundingVassalCivilization = resolveTraitTypeString(m_szFoundingVassalCivilization, "FoundingVassal/CivilizationType");
	m_iFoundingVassalLeader = resolveTraitTypeString(m_szFoundingVassalLeader, "FoundingVassal/LeaderType");
	m_iFoundingVassalHandicap = resolveTraitTypeString(m_szFoundingVassalHandicap, "FoundingVassal/HandicapType");

	int iI;
	m_aiFoundingVassalCivilizations.clear();
	for (iI = 0; iI < (int)m_aszFoundingVassalCivilizations.size(); iI++)
	{
		int iCiv = resolveTraitTypeString(m_aszFoundingVassalCivilizations[iI], "FoundingVassal/CivilizationTypes");
		if (iCiv >= 0)
		{
			m_aiFoundingVassalCivilizations.push_back(iCiv);
		}
	}

	// SplitEmpire/CivilizationTypes (added by Trait Workshop)
	m_aiSplitCivilizations.clear();
	for (iI = 0; iI < (int)m_aszSplitCivilizations.size(); iI++)
	{
		int iCiv = resolveTraitTypeString(m_aszSplitCivilizations[iI], "SplitEmpire/CivilizationTypes");
		if (iCiv >= 0)
		{
			m_aiSplitCivilizations.push_back(iCiv);
		}
	}

	// FoundingOverlord (added by Trait Workshop): the same types
	m_iFoundingOverlordCivilization = resolveTraitTypeString(m_szFoundingOverlordCivilization, "FoundingOverlord/CivilizationType");
	m_iFoundingOverlordLeader = resolveTraitTypeString(m_szFoundingOverlordLeader, "FoundingOverlord/LeaderType");
	m_iFoundingOverlordHandicap = resolveTraitTypeString(m_szFoundingOverlordHandicap, "FoundingOverlord/HandicapType");

	m_aiFoundingOverlordCivilizations.clear();
	for (iI = 0; iI < (int)m_aszFoundingOverlordCivilizations.size(); iI++)
	{
		int iCiv = resolveTraitTypeString(m_aszFoundingOverlordCivilizations[iI], "FoundingOverlord/CivilizationTypes");
		if (iCiv >= 0)
		{
			m_aiFoundingOverlordCivilizations.push_back(iCiv);
		}
	}

	// PersonalUnion (added by Trait Workshop)
	m_iPersonalUnionCivilization = resolveTraitTypeString(m_szPersonalUnionCivilization, "PersonalUnion/CivilizationType");
	m_iPersonalUnionLeader = resolveTraitTypeString(m_szPersonalUnionLeader, "PersonalUnion/LeaderType");
}

bool CvTraitInfo::readPass3()
{
	char szMessage[1024];
	int iRoute;
	int i;

	// Commander/TacticTraits (added by Trait Workshop): traits, also those after this one
	m_aiCommanderTactics.clear();
	for (i = 0; i < (int)m_aszCommanderTacticTypes.size(); i++)
	{
		int iTactic = GC.getInfoTypeForString(m_aszCommanderTacticTypes[i].GetCString());
		if (iTactic > -1)
		{
			m_aiCommanderTactics.push_back(iTactic);
		}
		else
		{
			sprintf(szMessage, "Tag: %s in Commander/TacticTraits of CIV4TraitInfos.xml was incorrect", m_aszCommanderTacticTypes[i].GetCString());
			gDLL->MessageBox(szMessage, "XML Error");
		}
	}

	// StartBias/BonusBiases (added by Trait Workshop)
	SAFE_DELETE_ARRAY(m_piStartBiasBonuses);
	if (!m_aszStartBiasBonusTypes.empty())
	{
		m_piStartBiasBonuses = new int[GC.getNumBonusInfos()];
		for (i = 0; i < GC.getNumBonusInfos(); i++)
		{
			m_piStartBiasBonuses[i] = 0;
		}
		for (i = 0; i < (int)m_aszStartBiasBonusTypes.size(); i++)
		{
			int iBiasBonus = GC.getInfoTypeForString(m_aszStartBiasBonusTypes[i].GetCString());
			if (iBiasBonus > -1)
			{
				m_piStartBiasBonuses[iBiasBonus] = m_aiStartBiasBonusValues[i];
			}
		}
	}
	m_aszStartBiasBonusTypes.clear();
	m_aiStartBiasBonusValues.clear();

	// UniqueBuildings: the building must be of the class, as in the civilizations (added by Trait Workshop)
	m_aiUniqueBuildingClasses.clear();
	m_aiUniqueBuildings.clear();
	for (i = 0; i < (int)m_aszUniqueBuildingTypes.size(); i++)
	{
		int iClass = GC.getInfoTypeForString(m_aszUniqueBuildingClassTypes[i].GetCString(), true);
		int iBuilding = GC.getInfoTypeForString(m_aszUniqueBuildingTypes[i].GetCString(), true);
		if (iClass < 0 || iBuilding < 0 || GC.getBuildingInfo((BuildingTypes)iBuilding).getBuildingClassType() != iClass)
		{
			sprintf(szMessage, "UniqueBuildings of CIV4TraitInfos.xml: %s is not of %s", m_aszUniqueBuildingTypes[i].GetCString(), m_aszUniqueBuildingClassTypes[i].GetCString());
			gDLL->MessageBox(szMessage, "XML Error");
		}
		else
		{
			m_aiUniqueBuildingClasses.push_back(iClass);
			m_aiUniqueBuildings.push_back(iBuilding);
		}
	}

	SAFE_DELETE_ARRAY(m_paiFeatureRoute);
	if (!m_aiFeatureRouteFeatures.empty())
	{
		m_paiFeatureRoute = new int[GC.getNumFeatureInfos()];
		for (i = 0; i < GC.getNumFeatureInfos(); i++)
		{
			m_paiFeatureRoute[i] = NO_ROUTE;
		}

		for (i = 0; i < (int)m_aiFeatureRouteFeatures.size(); i++)
		{
			iRoute = GC.getInfoTypeForString(m_aszFeatureRouteTypes[i].GetCString(), true);
			if (iRoute < 0 && !m_aszFeatureRouteTypes[i].empty() && m_aszFeatureRouteTypes[i] != "NONE")
			{
				sprintf(szMessage, "Tag: %s in FeatureEffects/Routes of CIV4TraitInfos.xml was incorrect", m_aszFeatureRouteTypes[i].GetCString());
				gDLL->MessageBox(szMessage, "XML Error");
			}
			m_paiFeatureRoute[m_aiFeatureRouteFeatures[i]] = std::max(iRoute, (int)NO_ROUTE);
		}
	}

	// TerritoryRoutes (added by Trait Workshop)
	if (!m_aiTerritoryRouteTerrains.empty())
	{
		m_aiTerritoryRoute.assign(GC.getNumTerrainInfos(), NO_ROUTE);
		for (i = 0; i < (int)m_aiTerritoryRouteTerrains.size(); i++)
		{
			iRoute = GC.getInfoTypeForString(m_aszTerritoryRouteTypes[i].GetCString(), true);
			if (iRoute < 0 && !m_aszTerritoryRouteTypes[i].empty() && m_aszTerritoryRouteTypes[i] != "NONE")
			{
				sprintf(szMessage, "Tag: %s in TerritoryRoutes of CIV4TraitInfos.xml was incorrect", m_aszTerritoryRouteTypes[i].GetCString());
				gDLL->MessageBox(szMessage, "XML Error");
			}
			m_aiTerritoryRoute[m_aiTerritoryRouteTerrains[i]] = std::max(iRoute, (int)NO_ROUTE);
		}
		m_aiTerritoryRouteTerrains.clear();
		m_aszTerritoryRouteTypes.clear();
	}

	// Borders/ExtendAlong (added by Trait Workshop)
	if (!m_aszFollowedBorderRouteTypes.empty())
	{
		m_aiFollowedBorderRoutes.clear();
		for (i = 0; i < (int)m_aszFollowedBorderRouteTypes.size(); i++)
		{
			iRoute = GC.getInfoTypeForString(m_aszFollowedBorderRouteTypes[i].GetCString(), true);
			if (iRoute >= 0)
			{
				m_aiFollowedBorderRoutes.push_back(iRoute);
			}
			else if (!m_aszFollowedBorderRouteTypes[i].empty() && m_aszFollowedBorderRouteTypes[i] != "NONE")
			{
				sprintf(szMessage, "Tag: %s in Borders/ExtendAlong of CIV4TraitInfos.xml was incorrect", m_aszFollowedBorderRouteTypes[i].GetCString());
				gDLL->MessageBox(szMessage, "XML Error");
			}
		}
		m_aszFollowedBorderRouteTypes.clear();
	}

	m_iCityRadiusCultureLevel = NO_CULTURELEVEL;
	if (!m_szCityRadiusCultureLevel.empty() && m_szCityRadiusCultureLevel != "NONE")
	{
		m_iCityRadiusCultureLevel = GC.getInfoTypeForString(m_szCityRadiusCultureLevel.GetCString(), true);
		if (m_iCityRadiusCultureLevel < 0)
		{
			sprintf(szMessage, "Tag: %s in CityRadiusCultureLevel of CIV4TraitInfos.xml was incorrect", m_szCityRadiusCultureLevel.GetCString());
			gDLL->MessageBox(szMessage, "XML Error");
			m_iCityRadiusCultureLevel = NO_CULTURELEVEL;
		}
	}

	resolveYieldChanges("ImprovementYieldChanges", m_aszImprovementYieldChangeTypes, m_aaiImprovementYieldChangeValues, GC.getNumImprovementInfos(), m_aaiImprovementYieldChange);
	m_aszImprovementYieldChangeTypes.clear();
	m_aaiImprovementYieldChangeValues.clear();

	resolveYieldChanges("BonusYieldChanges", m_aszBonusYieldChangeTypes, m_aaiBonusYieldChangeValues, GC.getNumBonusInfos(), m_aaiBonusYieldChange);
	m_aszBonusYieldChangeTypes.clear();
	m_aaiBonusYieldChangeValues.clear();

	resolveYieldChanges("BonusCountYields", m_aszBonusCountYieldTypes, m_aaiBonusCountYieldValues, GC.getNumBonusInfos(), m_aaiBonusCountYield);
	m_aszBonusCountYieldTypes.clear();
	m_aaiBonusCountYieldValues.clear();

	m_iNewCityCultureLevel = NO_CULTURELEVEL;
	if (!m_szNewCityCultureLevel.empty() && m_szNewCityCultureLevel != "NONE")
	{
		m_iNewCityCultureLevel = GC.getInfoTypeForString(m_szNewCityCultureLevel.GetCString(), true);
		if (m_iNewCityCultureLevel < 0)
		{
			sprintf(szMessage, "Tag: %s in NewCityCultureLevel of CIV4TraitInfos.xml was incorrect", m_szNewCityCultureLevel.GetCString());
			gDLL->MessageBox(szMessage, "XML Error");
			m_iNewCityCultureLevel = NO_CULTURELEVEL;
		}
	}

	// ConditionalFreeTraits: items without a valid trait are removed. readConditionalFreeTraits keeps the trait and the types of
	// the conditions of each item
	const char* szConditionsWhere = "ConditionalFreeTraits of CIV4TraitInfos.xml";
	const int iNumTypes = 1 + NUM_CONDITION_TYPES;
	std::vector<ConditionalFreeTrait> aConditions;
	for (i = 0; i < (int)m_aConditionalFreeTraits.size() && (i * iNumTypes + iNumTypes - 1) < (int)m_aszConditionalFreeTraitTypes.size(); i++)
	{
		ConditionalFreeTrait kCondition = m_aConditionalFreeTraits[i];
		kCondition.iTrait = resolveConditionalType(m_aszConditionalFreeTraitTypes[i * iNumTypes], GC.getNumTraitInfos(), szConditionsWhere);
		kCondition.resolveConditions(m_aszConditionalFreeTraitTypes, i * iNumTypes + 1, szConditionsWhere);
		if (kCondition.iTrait != NO_TRAIT)
		{
			aConditions.push_back(kCondition);
		}
	}
	m_aConditionalFreeTraits = aConditions;
	m_aszConditionalFreeTraitTypes.clear();

	resolveTypeList("NoTechCivics", m_aszNoTechCivicTypes, GC.getNumCivicInfos(), &m_pabNoTechCivic);
	m_aszNoTechCivicTypes.clear();
	resolveTypeList("NoAnarchyCivics", m_aszNoAnarchyCivicTypes, GC.getNumCivicInfos(), &m_pabNoAnarchyCivic);
	m_aszNoAnarchyCivicTypes.clear();
	resolveTypeList("Conquest/ReligionBuildings", m_aszConquestReligionBuildingTypes, GC.getNumSpecialBuildingInfos(), &m_pabConquestReligionBuilding);
	m_aszConquestReligionBuildingTypes.clear();
	resolveTypeList("Reveal/Bonuses", m_aszRevealBonusTypes, GC.getNumBonusInfos(), &m_pabRevealBonus);
	m_aszRevealBonusTypes.clear();
	resolveTypeList("LockedImprovements", m_aszLockedImprovementTypes, GC.getNumImprovementInfos(), &m_pabLockedImprovement);
	m_aszLockedImprovementTypes.clear();
	resolveTypeValueList("BuildingHappinessChanges", m_aszBuildingHappinessChangeTypes, m_aiBuildingHappinessChangeValues, GC.getNumBuildingClassInfos(), m_aiBuildingHappinessChange);
	resolveTypeValueList("BuildingHealthChanges", m_aszBuildingHealthChangeTypes, m_aiBuildingHealthChangeValues, GC.getNumBuildingClassInfos(), m_aiBuildingHealthChange);
	resolveYieldChanges("BuildingEraChanges", m_aszBuildingEraCommerceChangeTypes, m_aaiBuildingEraCommerceChangeValues, GC.getNumBuildingClassInfos(), m_aaiBuildingEraCommerceChange, NUM_COMMERCE_TYPES);
	resolveYieldChanges("BuildingEraChanges", m_aszBuildingEraYieldChangeTypes, m_aaiBuildingEraYieldChangeValues, GC.getNumBuildingClassInfos(), m_aaiBuildingEraYieldChange);
	m_aszBuildingEraCommerceChangeTypes.clear();
	m_aszBuildingEraYieldChangeTypes.clear();
	m_aaiBuildingEraCommerceChangeValues.clear();
	m_aaiBuildingEraYieldChangeValues.clear();
	resolveTypeValueList("BuildingCosts", m_aszBuildingCostTypes, m_aiBuildingCostValues, GC.getNumBuildingInfos(), m_aiBuildingCost);
	resolveTypeValueList("NationalWonderMaxChanges", m_aszNationalWonderMaxChangeTypes, m_aiNationalWonderMaxChangeValues, GC.getNumBuildingClassInfos(), m_aiNationalWonderMaxChange);
	// CityEffects/BuildingProductionModifiers and FreeCitizenPlots/Improvements (added by Trait Workshop)
	for (i = 0; i < (int)m_aCityEffects.size(); i++)
	{
		CityEffect& kEffect = m_aCityEffects[i];
		resolveTypeValueList("CityEffects/BuildingProductionModifiers", kEffect.aszBuildingProductionTypes, kEffect.aiBuildingProductionValues, GC.getNumBuildingClassInfos(), kEffect.aiBuildingProductionModifiers);
		resolveFreeCitizenImprovements(kEffect);
	}
	resolveTypeValueList("BonusHappinessChanges", m_aszBonusHappinessChangeTypes, m_aiBonusHappinessChangeValues, GC.getNumBonusInfos(), m_aiBonusHappinessChange);
	resolveTypeValueList("BonusHealthChanges", m_aszBonusHealthChangeTypes, m_aiBonusHealthChangeValues, GC.getNumBonusInfos(), m_aiBonusHealthChange);
	resolveTypeValueList("FreeBonuses", m_aszFreeBonusTypes, m_aiFreeBonusValues, GC.getNumBonusInfos(), m_aiFreeBonus);
	// ImprovementSpecialistThresholds (added by Trait Workshop)
	resolveTypeValueList("ImprovementSpecialistThresholds", m_aszImprovementSpecialistTypes, m_aiImprovementSpecialistValues, GC.getNumImprovementInfos(), m_aiImprovementSpecialistThreshold);
	// BonusProductionModifiers: the items with bWorldWondersOnly go to their own vector
	{
		std::vector<CvString> aszAll, aszWonders;
		std::vector<int> aiAll, aiWonders;
		for (i = 0; i < (int)m_aszBonusProductionModifierTypes.size(); i++)
		{
			if (m_aiBonusProductionModifierWonders[i] != 0)
			{
				aszWonders.push_back(m_aszBonusProductionModifierTypes[i]);
				aiWonders.push_back(m_aiBonusProductionModifierValues[i]);
			}
			else
			{
				aszAll.push_back(m_aszBonusProductionModifierTypes[i]);
				aiAll.push_back(m_aiBonusProductionModifierValues[i]);
			}
		}
		resolveTypeValueList("BonusProductionModifiers", aszAll, aiAll, GC.getNumBonusInfos(), m_aiBonusProductionModifier);
		resolveTypeValueList("BonusProductionModifiers", aszWonders, aiWonders, GC.getNumBonusInfos(), m_aiBonusWonderProductionModifier);
		m_aszBonusProductionModifierTypes.clear();
		m_aiBonusProductionModifierValues.clear();
		m_aiBonusProductionModifierWonders.clear();
	}

	// Hurrys (added by Trait Workshop): items without a valid hurry are removed
	{
		std::vector<TraitHurry> aHurrys;
		for (i = 0; i < (int)m_aHurrys.size() && i < (int)m_aszHurryTypes.size(); i++)
		{
			TraitHurry kHurry = m_aHurrys[i];
			kHurry.iHurry = GC.getInfoTypeForString(m_aszHurryTypes[i].GetCString(), true);
			if (kHurry.iHurry < 0 || kHurry.iHurry >= GC.getNumHurryInfos())
			{
				sprintf(szMessage, "Tag: %s in Hurrys of CIV4TraitInfos.xml was incorrect", m_aszHurryTypes[i].GetCString());
				gDLL->MessageBox(szMessage, "XML Error");
				continue;
			}
			aHurrys.push_back(kHurry);
		}
		m_aHurrys = aHurrys;
		m_aszHurryTypes.clear();
	}

	resolveYieldChanges("ImprovedBonusYieldChanges", m_aszImprovedBonusYieldChangeTypes, m_aaiImprovedBonusYieldChangeValues, GC.getNumBonusInfos(), m_aaiImprovedBonusYieldChange);
	m_aszImprovedBonusYieldChangeTypes.clear();
	m_aaiImprovedBonusYieldChangeValues.clear();
	// Water/LongAqueduct (added by Trait Workshop)
	if (m_iLongAqueductRange > 0)
	{
		m_iLongAqueductBuildingClass = GC.getInfoTypeForString(m_szLongAqueductBuildingClass.GetCString(), true);
		if (m_iLongAqueductBuildingClass < 0)
		{
			sprintf(szMessage, "Tag: %s in Water/LongAqueduct of CIV4TraitInfos.xml was incorrect", m_szLongAqueductBuildingClass.GetCString());
			gDLL->MessageBox(szMessage, "XML Error");
			m_iLongAqueductBuildingClass = NO_BUILDINGCLASS;
			m_iLongAqueductRange = 0;
		}
	}

	resolveTypeList("NoObsolescence/BuildingClasses", m_aszNoObsoleteBuildingClassTypes, GC.getNumBuildingClassInfos(), &m_pabNoObsoleteBuildingClass);
	m_aszNoObsoleteBuildingClassTypes.clear();
	resolveTypeList("NoObsolescence/SpecialBuildings", m_aszNoObsoleteSpecialBuildingTypes, GC.getNumSpecialBuildingInfos(), &m_pabNoObsoleteSpecialBuilding);
	m_aszNoObsoleteSpecialBuildingTypes.clear();
	resolveTypeList("NoObsolescence/Bonuses", m_aszNoObsoleteBonusTypes, GC.getNumBonusInfos(), &m_pabNoObsoleteBonus);
	m_aszNoObsoleteBonusTypes.clear();

	// CityPlotBuildingProductionModifiers (added by Trait Workshop): the building classes and special buildings
	m_aiCityPlotProdBuildingClass.clear();
	m_aiCityPlotProdSpecialBuilding.clear();
	for (i = 0; i < (int)m_aszCityPlotProdBuildingClass.size(); i++)
	{
		int iCityPlotType = NO_BUILDINGCLASS;
		if (!m_aszCityPlotProdBuildingClass[i].empty() && m_aszCityPlotProdBuildingClass[i] != "NONE")
		{
			iCityPlotType = GC.getInfoTypeForString(m_aszCityPlotProdBuildingClass[i].GetCString(), true);
			if (iCityPlotType < 0)
			{
				sprintf(szMessage, "Tag: %s in CityPlotBuildingProductionModifiers of CIV4TraitInfos.xml was incorrect", m_aszCityPlotProdBuildingClass[i].GetCString());
				gDLL->MessageBox(szMessage, "XML Error");
			}
		}
		m_aiCityPlotProdBuildingClass.push_back(std::max(iCityPlotType, (int)NO_BUILDINGCLASS));

		iCityPlotType = NO_SPECIALBUILDING;
		if (!m_aszCityPlotProdSpecialBuilding[i].empty() && m_aszCityPlotProdSpecialBuilding[i] != "NONE")
		{
			iCityPlotType = GC.getInfoTypeForString(m_aszCityPlotProdSpecialBuilding[i].GetCString(), true);
			if (iCityPlotType < 0)
			{
				sprintf(szMessage, "Tag: %s in CityPlotBuildingProductionModifiers of CIV4TraitInfos.xml was incorrect", m_aszCityPlotProdSpecialBuilding[i].GetCString());
				gDLL->MessageBox(szMessage, "XML Error");
			}
		}
		m_aiCityPlotProdSpecialBuilding.push_back(std::max(iCityPlotType, (int)NO_SPECIALBUILDING));
	}
	m_aszCityPlotProdBuildingClass.clear();
	m_aszCityPlotProdSpecialBuilding.clear();

	// SpecialBuildingNotRequireds (added by Trait Workshop): bNotRequired 0 items are dropped by readTypeStringValueList
	resolveTypeList("SpecialBuildingNotRequireds", m_aszSpecialBuildingNotRequiredTypes, GC.getNumSpecialBuildingInfos(), &m_pabSpecialBuildingNotRequired);
	m_aszSpecialBuildingNotRequiredTypes.clear();
	m_aiSpecialBuildingNotRequiredValues.clear();

	// SpecialBuildingProductionModifiers (added by Trait Workshop)
	m_aiSpecialBuildingProductionModifier.clear();
	for (i = 0; i < (int)m_aszSpecialBuildingProductionTypes.size(); i++)
	{
		int iSpecialBuilding = GC.getInfoTypeForString(m_aszSpecialBuildingProductionTypes[i].GetCString(), true);
		if (iSpecialBuilding < 0 || iSpecialBuilding >= GC.getNumSpecialBuildingInfos())
		{
			sprintf(szMessage, "Tag: %s in SpecialBuildingProductionModifiers of CIV4TraitInfos.xml was incorrect", m_aszSpecialBuildingProductionTypes[i].GetCString());
			gDLL->MessageBox(szMessage, "XML Error");
			continue;
		}
		if (m_aiSpecialBuildingProductionModifier.empty())
		{
			m_aiSpecialBuildingProductionModifier.resize(GC.getNumSpecialBuildingInfos(), 0);
		}
		m_aiSpecialBuildingProductionModifier[iSpecialBuilding] += m_aiSpecialBuildingProductionValues[i];
	}
	m_aszSpecialBuildingProductionTypes.clear();
	m_aiSpecialBuildingProductionValues.clear();

	// CapitalBuildingEffects (added by Trait Workshop)
	for (i = (int)m_aszCapitalBuildingClassTypes.size() - 1; i >= 0; i--)
	{
		m_aCapitalBuildingEffects[i].iBuildingClass = GC.getInfoTypeForString(m_aszCapitalBuildingClassTypes[i].GetCString(), true);
		if (m_aCapitalBuildingEffects[i].iBuildingClass < 0 || m_aCapitalBuildingEffects[i].iBuildingClass >= GC.getNumBuildingClassInfos())
		{
			sprintf(szMessage, "Tag: %s in CapitalBuildingEffects of CIV4TraitInfos.xml was incorrect", m_aszCapitalBuildingClassTypes[i].GetCString());
			gDLL->MessageBox(szMessage, "XML Error");
			m_aCapitalBuildingEffects.erase(m_aCapitalBuildingEffects.begin() + i);
		}
	}
	m_aszCapitalBuildingClassTypes.clear();

	// CivicOptionExtraSlots (added by Trait Workshop)
	m_aiCivicOptionExtraSlots.clear();
	for (i = 0; i < (int)m_aszCivicOptionExtraSlotTypes.size(); i++)
	{
		int iCivicOption = GC.getInfoTypeForString(m_aszCivicOptionExtraSlotTypes[i].GetCString(), true);
		if (iCivicOption < 0 || iCivicOption >= GC.getNumCivicOptionInfos())
		{
			sprintf(szMessage, "Tag: %s in CivicOptionExtraSlots of CIV4TraitInfos.xml was incorrect", m_aszCivicOptionExtraSlotTypes[i].GetCString());
			gDLL->MessageBox(szMessage, "XML Error");
			continue;
		}
		if (m_aiCivicOptionExtraSlots.empty())
		{
			m_aiCivicOptionExtraSlots.resize(GC.getNumCivicOptionInfos(), 0);
		}
		m_aiCivicOptionExtraSlots[iCivicOption] += m_aiCivicOptionExtraSlotValues[i];
	}
	m_aszCivicOptionExtraSlotTypes.clear();
	m_aiCivicOptionExtraSlotValues.clear();

	return true;
}
