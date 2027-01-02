#pragma once

#ifndef CyPlayer_h
#define CyPlayer_h
//
// Python wrapper class for CvPlayer 
// 

//#include "CvEnums.h"
//#include "CvStructs.h"

class CyUnit;
class CvPlayer;
class CyCity;
class CyArea;
class CyPlot;
class CySelectionGroup;
class CyPlayer
{
public:
	CyPlayer();
	CyPlayer(CvPlayer* pPlayer);		// Call from C++
	CvPlayer* getPlayer() { return m_pPlayer;	}	// Call from C++
	bool isNone() { return (m_pPlayer==NULL); }

	int startingPlotRange();
	bool startingPlotWithinRange(CyPlot *pPlot, int /*PlayerTypes*/ ePlayer, int iRange, int iPass);

	CyPlot* findStartingPlot(bool bRandomize);

	CyCity* initCity(int x, int y);
	void acquireCity(CyCity* pCity, bool bConquest, bool bTrade);
	void killCities();

	std::wstring getNewCityName();

	CyUnit* initUnit(int /*UnitTypes*/ iIndex, int iX, int iY, UnitAITypes eUnitAI, DirectionTypes eFacingDirection);
	void disbandUnit(bool bAnnounce);

	void killUnits();
	bool hasTrait(int /*TraitTypes*/ iIndex);
	bool isHuman();
	bool isBarbarian();
	std::wstring getName();
	std::wstring getNameForm(int iForm);
	std::wstring getNameKey();
	std::wstring getCivilizationDescription(int iForm);
	std::wstring getCivilizationDescriptionKey();
	std::wstring getCivilizationShortDescription(int iForm);
	std::wstring getCivilizationShortDescriptionKey();
	std::wstring getCivilizationAdjective(int iForm);
	std::wstring getCivilizationAdjectiveKey();
	std::wstring getFlagDecal();
	bool isWhiteFlag();
	std::wstring getStateReligionName(int iForm);
	std::wstring getStateReligionKey();
	std::wstring getBestAttackUnitName(int iForm);
	std::wstring getWorstEnemyName();
	std::wstring getBestAttackUnitKey();
	int /*ArtStyleTypes*/ getArtStyleType();
	std::string getUnitButton(int eUnit);
	
	int findBestFoundValue();

	int countReligionSpreadUnits(CyArea* pArea, int /*ReligionTypes*/ eReligion);

	int countNumCoastalCities();
	int countNumCoastalCitiesByArea(CyArea* pArea);

	int countTotalCulture();
	int countOwnedBonuses(int /*BonusTypes*/ eBonus);
	int countUnimprovedBonuses(CyArea* pArea, CyPlot* pFromPlot);
	int countCityFeatures(int /*FeatureTypes*/ eFeature);
	int countNumBuildings(int /*BuildingTypes*/ eBuilding);
	int countPotentialForeignTradeCities(CyArea* pIgnoreArea);
	int countPotentialForeignTradeCitiesConnected();
	int countNumCitiesConnectedToCapital();

	bool canContact(int /*PlayerTypes*/ ePlayer);
	void contact(int /*PlayerTypes*/ ePlayer);
	bool canTradeWith(int /*PlayerTypes*/ eWhoTo);
	bool canTradeItem(int /*PlayerTypes*/ eWhoTo, TradeData item, bool bTestDenial);
	DenialTypes getTradeDenial(int /*PlayerTypes*/ eWhoTo, TradeData item);
	bool canTradeNetworkWith(int /*PlayerTypes*/ iPlayer);
	int getNumAvailableBonuses(int /*BonusTypes*/ eBonus);
	int getNumTradeableBonuses(int /*BonusTypes*/ eBonus);
	int getNumTradeBonusImports(int /*PlayerTypes*/ ePlayer);
	bool hasBonus(int /*BonusTypes*/ eBonus);

	bool canStopTradingWithTeam(int /*TeamTypes*/ eTeam);
	void stopTradingWithTeam(int /*TeamTypes*/ eTeam);
	void killAllDeals();
	bool isTurnActive( void );

	void findNewCapital();	
	int getNumGovernmentCenters();
	bool canRaze(CyCity* pCity);
	void raze(CyCity* pCity);
	void disband(CyCity* pCity);
	bool canReceiveGoody(CyPlot* pPlot, int /*GoodyTypes*/ eGoody, CyUnit* pUnit);
	void receiveGoody(CyPlot* pPlot, int /*GoodyTypes*/ eGoody, CyUnit* pUnit);
	void doGoody(CyPlot* pPlot, CyUnit* pUnit);
	bool canFound(int iX, int iY);
	void found(int iX, int iY);
	bool canTrain(int /*UnitTypes*/ eUnit, bool bContinue, bool bTestVisible);
	bool canConstruct(int /*BuildingTypes*/eBuilding, bool bContinue, bool bTestVisible, bool bIgnoreCost);
	bool canCreate(int /*ProjectTypes*/ eProject, bool bContinue, bool bTestVisible);
	bool canMaintain(int /*ProcessTypes*/ eProcess, bool bContinue);	
	bool isProductionMaxedUnitClass(int /*UnitClassTypes*/ eUnitClass);
	bool isProductionMaxedBuildingClass(int /*BuildingClassTypes*/ eBuildingClass, bool bAcquireCity);
	bool isProductionMaxedProject(int /*ProjectTypes*/ eProject);
	int getUnitProductionNeeded(int /*UnitTypes*/ iIndex);
	int getBuildingProductionNeeded(int /*BuildingTypes*/ iIndex);
	int getProjectProductionNeeded(int /*ProjectTypes*/ iIndex);

	void chooseTech(int iDiscover, std::wstring szText, bool bFront);

	int getBuildingClassPrereqBuilding(int /*BuildingTypes*/ eBuilding, int /*BuildingClassTypes*/ ePrereqBuildingClass, int iExtra);

	void removeBuildingClass(int /*BuildingClassTypes*/ eBuildingClass);
	bool canBuild(CyPlot* pPlot, int /*BuildTypes*/ eBuild, bool bTestEra, bool bTestVisible);
	int /*RouteTypes*/ getBestRoute(CyPlot* pPlot) const;
	int getImprovementUpgradeRate() const;

	int calculateTotalYield(int /*YieldTypes*/ eYield);
	int calculateTotalExports(int /*YieldTypes*/ eYield);
	int calculateTotalImports(int /*YieldTypes*/ eYield);

	int calculateTotalCityHappiness();
	int calculateTotalCityUnhappiness();

	int calculateTotalCityHealthiness();
	int calculateTotalCityUnhealthiness();

	int calculateUnitCost();
	int calculateUnitSupply();
	int calculatePreInflatedCosts();
	int calculateInflationRate();
	int calculateInflatedCosts();
	int calculateGoldRate();
	int calculateTotalCommerce();
	int calculateResearchRate(int /*TechTypes*/ eTech);
	int calculateResearchModifier(int /*TechTypes*/ eTech);
	int calculateBaseNetResearch();
	bool isResearch();
	bool canEverResearch(int /*TechTypes*/ eTech);
	bool canResearch(int /*TechTypes*/ eTech, bool bTrade);
	int /* TechTypes */ getCurrentResearch();
	bool isCurrentResearchRepeat();
	bool isNoResearchAvailable();
	int getResearchTurnsLeft(int /*TechTypes*/ eTech, bool bOverflow);

	bool isCivic(int /*CivicTypes*/ eCivic);
	bool canDoCivics(int /*CivicTypes*/ eCivic);
	bool canRevolution(int /*CivicTypes**/ paeNewCivics);
	void revolution(int /*CivicTypes**/ paeNewCivics, bool bForce);
	int getCivicPercentAnger(int /*CivicTypes*/ eCivic);

	bool canDoReligion(int /*ReligionTypes*/ eReligion);
	bool canChangeReligion();
	bool canConvert(int /*ReligionTypes*/ iIndex);
	void convert(int /*ReligionTypes*/ iIndex);
	bool hasHolyCity(int /*ReligionTypes*/ eReligion);
	int countHolyCities();

	void foundReligion(int /*ReligionTypes*/ eReligion, int /*ReligionTypes*/ iSlotReligion, bool bAward);
	int getCivicAnarchyLength(boost::python::list& /*CivicTypes**/ paeNewCivics);
	int getReligionAnarchyLength();

	bool hasHeadquarters(int /*CorporationTypes*/ eCorporation);
	int countHeadquarters();
	int countCorporations(int /*CorporationTypes*/ eCorporation);
	void foundCorporation(int /*CorporationTypes*/ eCorporation);

	int unitsRequiredForGoldenAge();
	int unitsGoldenAgeCapable();
	int unitsGoldenAgeReady();
	int greatPeopleThreshold(bool bMilitary);
	int specialistYield(int /*SpecialistTypes*/ eSpecialist, int /*YieldTypes*/ eCommerce);
	int specialistCommerce(int /*SpecialistTypes*/ eSpecialist, int /*CommerceTypes*/ eCommerce);

	CyPlot* getStartingPlot();
	void setStartingPlot(CyPlot* pPlot, bool bUpdateStartDist);
	int getTotalPopulation();
	int getAveragePopulation();
	long getRealPopulation();

	int getTotalLand();
	int getTotalLandScored();

	int getGold();
	void setGold(int iNewValue);
	void changeGold(int iChange);
	int getGoldPerTurn();

	int getAdvancedStartPoints();
	void setAdvancedStartPoints(int iNewValue);
	void changeAdvancedStartPoints(int iChange);
	int getAdvancedStartUnitCost(int /*UnitTypes*/ eUnit, bool bAdd, CyPlot* pPlot);
	int getAdvancedStartCityCost(bool bAdd, CyPlot* pPlot);
	int getAdvancedStartPopCost(bool bAdd, CyCity* pCity);
	int getAdvancedStartCultureCost(bool bAdd, CyCity* pCity);
	int getAdvancedStartBuildingCost(int /*BuildingTypes*/ eBuilding, bool bAdd, CyCity* pCity);
	int getAdvancedStartImprovementCost(int /*ImprovementTypes*/ eImprovement, bool bAdd, CyPlot* pPlot);
	int getAdvancedStartRouteCost(int /*RouteTypes*/ eRoute, bool bAdd, CyPlot* pPlot);
	int getAdvancedStartTechCost(int /*TechTypes*/ eTech, bool bAdd);
	int getAdvancedStartVisibilityCost(bool bAdd, CyPlot* pPlot);

	int getEspionageSpending(int /*PlayerTypes*/ ePlayer);
	bool canDoEspionageMission(int /*EspionageMissionTypes*/ eMission, int /*PlayerTypes*/ eTargetPlayer, CyPlot* pPlot, int iExtraData);
	int getEspionageMissionCost(int /*EspionageMissionTypes*/ eMission, int /*PlayerTypes*/ eTargetPlayer, CyPlot* pPlot, int iExtraData);
	void doEspionageMission(int /*EspionageMissionTypes*/ eMission, int /*PlayerTypes*/ eTargetPlayer, CyPlot* pPlot, int iExtraData, CyUnit* pUnit);

	int getEspionageSpendingWeightAgainstTeam(int /*TeamTypes*/ eIndex);
	void setEspionageSpendingWeightAgainstTeam(int /*TeamTypes*/ eIndex, int iValue);
	void changeEspionageSpendingWeightAgainstTeam(int /*TeamTypes*/ eIndex, int iChange);

	int getGoldenAgeTurns();
	int getGoldenAgeLength();
	bool isGoldenAge();
	void changeGoldenAgeTurns(int iChange);	
	int getNumUnitGoldenAges();
	void changeNumUnitGoldenAges(int iChange);	
	int getAnarchyTurns();
	bool isAnarchy();
	void changeAnarchyTurns(int iChange);
	int getStrikeTurns();
	int getMaxAnarchyTurns();
	int getAnarchyModifier();
	int getGoldenAgeModifier();
	int getHurryModifier();
	void createGreatPeople(int eGreatPersonUnit, bool bIncrementThreshold, bool bIncrementExperience, int iX, int iY);
	int getGreatPeopleCreated();
	int getGreatGeneralsCreated();
	int getGreatPeopleThresholdModifier();
	int getGreatGeneralsThresholdModifier();
	int getGreatPeopleRateModifier();
	int getGreatGeneralRateModifier();
	int getDomesticGreatGeneralRateModifier();
	int getStateReligionGreatPeopleRateModifier();

	int getMaxGlobalBuildingProductionModifier();
	int getMaxTeamBuildingProductionModifier();
	int getMaxPlayerBuildingProductionModifier();
	int getFreeExperience();
	int getFeatureProductionModifier();
	int getWorkerSpeedModifier();
	int getImprovementUpgradeRateModifier();
	int getMilitaryProductionModifier();
	int getSpaceProductionModifier();
	int getCityDefenseModifier();
	int getNumNukeUnits();
	int getNumOutsideUnits();
	int getBaseFreeUnits();
	int getBaseFreeMilitaryUnits();

	int getFreeUnitsPopulationPercent();
	int getFreeMilitaryUnitsPopulationPercent();
	int getGoldPerUnit();
	int getGoldPerMilitaryUnit();
	int getExtraUnitCost();
	int getNumMilitaryUnits();
	int getHappyPerMilitaryUnit();
	bool isMilitaryFoodProduction();
	int getHighestUnitLevel();

	int getConscriptCount();
	void setConscriptCount(int iNewValue);
	void changeConscriptCount(int iChange);

	int getMaxConscript();
	int getOverflowResearch();
	bool isNoUnhealthyPopulation();
	bool getExpInBorderModifier();
	bool isBuildingOnlyHealthy();

	int getDistanceMaintenanceModifier();
	int getNumCitiesMaintenanceModifier();
	int getCorporationMaintenanceModifier();
	int getTotalMaintenance();
	int getUpkeepModifier();
	int getLevelExperienceModifier() const;

	int getExtraHealth();
	int getBuildingGoodHealth();
	int getBuildingBadHealth();

	int getExtraHappiness();
	void changeExtraHappiness(int iChange);

	int getBuildingHappiness();
	int getLargestCityHappiness();
	int getWarWearinessPercentAnger();
	int getWarWearinessModifier();
	int getFreeSpecialist();
	bool isNoForeignTrade();
	bool isNoCorporations();
	bool isNoForeignCorporations();
	int getCoastalTradeRoutes();
	void changeCoastalTradeRoutes(int iChange);
	int getTradeRoutes();
	int getConversionTimer();
	int getRevolutionTimer();

	bool isStateReligion();
	bool isNoNonStateReligionSpread();
	int getStateReligionHappiness();
	int getNonStateReligionHappiness();
	int getStateReligionUnitProductionModifier();
	void changeStateReligionUnitProductionModifier(int iChange);
	int getStateReligionBuildingProductionModifier();
	void changeStateReligionBuildingProductionModifier(int iChange);
	int getStateReligionFreeExperience();
	CyCity* getCapitalCity();
	int getCitiesLost();

	int getWinsVsBarbs();

	int getAssets();
	void changeAssets(int iChange);
	int getPower();
	int getPopScore();
	int getLandScore();
	int getWondersScore();
	int getTechScore();
	int getTotalTimePlayed();
	bool isMinorCiv();
	bool isAlive();
	// Commander of the traits (added by Trait Workshop, CyTraitWorkshop.cpp)
	bool isCommanderPlayer();
	int getCommanderRights();
	int countCommanderTacticsLeft();
	int countCommanderTacticsReady();
	void showCommanderPopup();
	int getCombatLevel();
	int getCombatLevelPercent();
	// added by Trait Workshop: liberation and occupation
	int getNumLiberations();
	int getNumOccupiedCities();
	bool isEverAlive();
	bool isExtendedGame();
	bool isFoundedFirstCity();
	
	bool isStrike();

	int getID();
	int /* HandicapTypes */ getHandicapType();
	int /* CivilizationTypes */ getCivilizationType();
	int /*LeaderHeadTypes*/ getLeaderType();
	int /*LeaderHeadTypes*/ getPersonalityType();
	void setPersonalityType(int /*LeaderHeadTypes*/ eNewValue);
	int /*ErasTypes*/ getCurrentEra();
	void setCurrentEra(int /*EraTypes*/ iNewValue);

	int /*ReligonTypes*/ getStateReligion();
	void setLastStateReligion(int /*ReligionTypes*/ iNewReligion);

	int getTeam();
	
	int /*PlayerColorTypes*/ getPlayerColor();
	int getPlayerTextColorR();
	int getPlayerTextColorG();
	int getPlayerTextColorB();
	int getPlayerTextColorA();

	int getSeaPlotYield(YieldTypes eIndex);
	int getYieldRateModifier(YieldTypes eIndex);
	int getCapitalYieldRateModifier(YieldTypes eIndex);
	int getExtraYieldThreshold(YieldTypes eIndex);
	int getTradeYieldModifier(YieldTypes eIndex);
	int getFreeCityCommerce(CommerceTypes eIndex);
	int getCommercePercent(int /*CommerceTypes*/ eIndex);
	void setCommercePercent(CommerceTypes eIndex, int iNewValue);
	void changeCommercePercent(CommerceTypes eIndex, int iChange);
	int getCommerceRate(CommerceTypes eIndex);
	int getCommerceRateModifier(CommerceTypes eIndex);
	int getCapitalCommerceRateModifier(CommerceTypes eIndex);
	int getStateReligionBuildingCommerce(CommerceTypes eIndex);
	int getSpecialistExtraCommerce(CommerceTypes eIndex);

	bool isCommerceFlexible(int /*CommerceTypes*/ eIndex);
	int getGoldPerTurnByPlayer(int /*PlayerTypes*/ eIndex);
	void setGoldPerTurnByPlayer(int /*PlayerTypes*/ eIndex, int iValue);

	bool isFeatAccomplished(int /*FeatTypes*/ eIndex);	
	void setFeatAccomplished(int /*FeatTypes*/ eIndex, bool bNewValue);
	bool isOption(int /*PlayerOptionTypes*/ eIndex);	
	void setOption(int /*PlayerOptionTypes*/ eIndex, bool bNewValue);
	bool isLoyalMember(int /*VoteSourceTypes*/ eIndex);	
	void setLoyalMember(int /*VoteSourceTypes*/ eIndex, bool bNewValue);
	int getVotes(int /*VoteTypes*/ eVote, int /*VoteSourceTypes*/ eVoteSource);
	bool isFullMember(int /*VoteSourceTypes*/ eVoteSource) const;
	bool isVotingMember(int /*VoteSourceTypes*/ eVoteSource) const;
	bool isPlayable();
	void setPlayable(bool bNewValue);
	int getBonusExport(int /*BonusTypes*/ iIndex);
	int getBonusImport(int /*BonusTypes*/ iIndex);

	int getImprovementCount(int /*ImprovementTypes*/ iIndex);

	bool isBuildingFree(int /*BuildingTypes*/ iIndex);
	int getExtraBuildingHappiness(int /*BuildingTypes*/ iIndex);
	int getExtraBuildingHealth(int /*BuildingTypes*/ iIndex);
	int getFeatureHappiness(int /*FeatureTypes*/ iIndex);
	int getUnitClassCount(int /*UnitClassTypes*/ eIndex);
	bool isUnitClassMaxedOut(int /*UnitClassTypes*/ eIndex, int iExtra);
	int getUnitClassMaking(int /*UnitClassTypes*/ eIndex);
	int getUnitClassCountPlusMaking(int /*UnitClassTypes*/ eIndex);

	int getBuildingClassCount(int /*BuildingClassTypes*/ iIndex);
	bool isBuildingClassMaxedOut(int /*BuildingClassTypes*/ iIndex, int iExtra);
	int getBuildingClassMaking(int /*BuildingClassTypes*/ iIndex);
	int getBuildingClassCountPlusMaking(int /*BuildingClassTypes*/ iIndex);
	int getHurryCount(int /*HurryTypes*/ eIndex);
	bool canHurry(int /*HurryTypes*/ eIndex);
	int getSpecialBuildingNotRequiredCount(int /*SpecialBuildingTypes*/ eIndex);
	bool isSpecialBuildingNotRequired(int /*SpecialBuildingTypes*/ eIndex);

	bool isHasCivicOption(int /*CivicOptionTypes*/ eIndex);
	bool isNoCivicUpkeep(int /*CivicOptionTypes*/ iIndex);
	int getHasReligionCount(int /*ReligionTypes*/ eIndex);
	int countTotalHasReligion();
	int findHighestHasReligionCount();
	int getHasCorporationCount(int /*CorporationTypes*/ eIndex);
	int countTotalHasCorporation();

	int getUpkeepCount(int /*UpkeepTypes*/ eIndex);
	bool isSpecialistValid(int /*SpecialistTypes*/ iIndex);
	bool isResearchingTech(int /*TechTypes*/ iIndex);
	int /*CivicTypes*/ getCivics(int /*CivicOptionTypes*/ iIndex);
	int getSingleCivicUpkeep(int /*CivicTypes*/ eCivic, bool bIgnoreAnarchy);
	int getCivicUpkeep(boost::python::list&  /*CivicTypes*/ paiCivics, bool bIgnoreAnarchy);
	void setCivics(int /*CivicOptionTypes*/ eIndex, int /*CivicTypes*/ eNewValue);

	int getCombatExperience() const;
	void changeCombatExperience(int iChange);
	void setCombatExperience(int iExperience);

	int getSpecialistExtraYield(int /*SpecialistTypes*/ eIndex1, int /*YieldTypes*/ eIndex2);

	int findPathLength(int /*TechTypes*/ eTech, bool bCost);

	int getQueuePosition( int /*TechTypes*/ eTech );
	void clearResearchQueue();
	bool pushResearch(int /*TechTypes*/ iIndex, bool bClear);
	void popResearch(int /*TechTypes*/ eTech);
	int getLengthResearchQueue();
	void addCityName(std::wstring szName);
	int getNumCityNames();
	std::wstring getCityName(int iIndex);
	python::tuple firstCity(bool bRev);	// returns tuple of (CyCity, iterOut)
	python::tuple nextCity(int iterIn, bool bRev);		// returns tuple of (CyCity, iterOut)
	int getNumCities();
	CyCity* getCity(int iID);
	python::tuple firstUnit(bool bRev);	// returns tuple of (CyUnit, iterOut)
	python::tuple nextUnit(int iterIn, bool bRev);		// returns tuple of (CyUnit, iterOut)
	int getNumUnits();
	int getSummonDuration();
	int getNewCityPopulation();
	bool isNewCityStateReligion();
	bool isMaintainFeatures(int /*FeatureTypes*/ eFeature);
	int getFeatureRouteType(int /*FeatureTypes*/ eFeature);
	int getMaxCities();
	int getNumWorldWonders();
	bool isNoPillageInBorders();
	int getMinCityRange();
	bool isFoundInForeignTerritory();
	bool isNoGlobalWarmingInBorders();
	int getGoldenAgeMovesChange(int /*DomainTypes*/ eDomain);
	bool isInlandCanals();
	int getGoldInterest();
	int getDebtLimit();	// added by Trait Workshop
	int getNonAggressionTurns(int /*PlayerTypes*/ ePlayer);	// added by Trait Workshop
	bool canProvokeWar(int /*PlayerTypes*/ eTarget);	// added by Trait Workshop
	void provokeWar(int /*PlayerTypes*/ eTarget);	// added by Trait Workshop
	std::wstring getProvokeWarOptionKey();	// added by Trait Workshop
	int getHireWarPriceModifier();	// added by Trait Workshop
	int getHireWarCitiesLeft(int /*TeamTypes*/ eHired, int /*TeamTypes*/ eTarget);	// added by Trait Workshop
	bool canMarry(int /*PlayerTypes*/ ePlayer);	// added by Trait Workshop
	bool isMarried(int /*PlayerTypes*/ ePlayer);	// added by Trait Workshop
	int getMarriageTurns(int /*PlayerTypes*/ ePlayer);	// added by Trait Workshop
	int getTributePaymentsLeft(int /*PlayerTypes*/ ePayer);	// added by Trait Workshop
	int getTributeTurnsLeft(int /*PlayerTypes*/ ePayer);	// added by Trait Workshop
	int getTributeWarSuccessLeft(int /*TeamTypes*/ eTeam);	// added by Trait Workshop
	bool hasJustWarTrait();	// added by Trait Workshop
	int getJustWarCauses(int /*TeamTypes*/ eTeam);	// added by Trait Workshop
	bool isJustWar(int /*TeamTypes*/ eTeam);	// added by Trait Workshop
	int getJustWarCombatPercent(int /*TeamTypes*/ eTeam);	// added by Trait Workshop
	std::wstring getJustWarCausesText(int /*TeamTypes*/ eTeam);	// added by Trait Workshop
	int getFarthestVoyage();	// added by Trait Workshop
	python::list getTraitActionGoals(int /*TraitTypes*/ eTrait, bool bDetails);	// added by Trait Workshop
	// TimeZones of the traits (added by Trait Workshop)
	int getNumTimeZones();
	int getTimeZone(int iX);
	bool isCityTimeZone(int iZone);
	bool isSeaTimeZone(int iZone);
	bool isTimeZoneHeld(int iZone);
	int getNumCityTimeZones();
	int getTimeZoneRecord();
	int getCultureVictoryCities(int /*VictoryTypes*/ eVictory);	// added by Trait Workshop
	int getCultureVictoryThreshold(int /*VictoryTypes*/ eVictory);	// added by Trait Workshop
	bool hasCultureVictoryCities(int /*VictoryTypes*/ eVictory);	// added by Trait Workshop
	int getVictoryLandPercent(int /*VictoryTypes*/ eVictory);	// added by Trait Workshop
	// SeaCities of the traits (added by Trait Workshop)
	bool isFoundInOcean();
	bool isNoInlandCities();
	int /*PlayerTypes*/ getUnionPlayer();	// added by Trait Workshop
	bool isUnionHead();	// added by Trait Workshop
	bool isUnionHuman();	// added by Trait Workshop
	bool isUnionLinked();	// added by Trait Workshop
	int getUnionBonus(int /*BonusTypes*/ eBonus);	// added by Trait Workshop
	int getTransitTradeGold();	// added by Trait Workshop
	int getIncomingTradeGold();	// added by Trait Workshop
	int getTransitBonus(int /*BonusTypes*/ eBonus);	// added by Trait Workshop
	int getPresenceAttitude(int /*PlayerTypes*/ ePlayer);	// added by Trait Workshop
	bool AI_isWillingToTalk(int /*PlayerTypes*/ ePlayer);	// added by Trait Workshop
	bool isReexport();	// added by Trait Workshop
	int getBuildingProductionCost(int /*BuildingTypes*/ eBuilding);	// added by Trait Workshop
	int getSmuggledBonus(int /*BonusTypes*/ eBonus);	// added by Trait Workshop
	int getProductionTransferPercent(int /*ProcessTypes*/ iProcess);	// added by Trait Workshop
	bool isProcessTraitAllowed(int /*ProcessTypes*/ iProcess);	// added by Trait Workshop
	int getPeaceAngerPercentAnger();
	int getCultureRangeChange();
	int getCivilizationUnit(int iUnitClass);
	int getCivilizationBuilding(int iBuildingClass);
	bool isCivicReplaced(int /*CivicTypes*/ eCivic);
	bool isFavoriteCivicWithTraits(int /*CivicTypes*/ eCivic);
	bool canDoCivicByTraits(int /*CivicTypes*/ eCivic);
	bool canBuildByTraits(int /*BuildTypes*/ eBuild);
	int getUnitCostModifier();
	int getBuildingCostModifier();
	bool isMaxCitiesReached();
	int getRuleValue(std::string szDefineName);	// added by Trait Workshop
	bool canReplicateWonder(int /*BuildingClassTypes*/ eBuildingClass);	// added by Trait Workshop
	bool isWonderReplica(int /*BuildingTypes*/ eBuilding);	// added by Trait Workshop
	bool hasBaseTrait(int /*TraitTypes*/ eTrait);
	int getConditionalTraitCount(int /*TraitTypes*/ eTrait);
	int getTraitTurns(int /*TraitTypes*/ eTrait);
	void setTraitTurns(int /*TraitTypes*/ eTrait, int iTurns);
	int getTraitCounter(int /*TraitTypes*/ eTrait);	// added by Trait Workshop
	void setTraitCounter(int /*TraitTypes*/ eTrait, int iValue);	// added by Trait Workshop
	void changeTraitCounter(int /*TraitTypes*/ eTrait, int iChange);	// added by Trait Workshop
	bool isRandomBasicTrait(int /*TraitTypes*/ eTrait);	// added by Trait Workshop
	int getRandomBasicTraitTurn();	// added by Trait Workshop
	bool isFriendlyTraitGainedFrom(int /*PlayerTypes*/ ePlayer);	// added by Trait Workshop
	bool isEspionageMissionAllowed(int /*EspionageMissionTypes*/ eMission);	// added by Trait Workshop
	int getGreatPersonUnit(int /*SpecialistTypes*/ eSpecialist);	// added by Trait Workshop
	int getNumCivicSlots(int /*CivicOptionTypes*/ eCivicOption);	// added by Trait Workshop (civic slots)
	int getExploredPlotCount(int /*ExplorePlotTypes*/ eExplorePlot);	// added by Trait Workshop (ExplorationRewards)
	int getStockedEspionage();	// added by Trait Workshop (bStockEspionageBeforeContact of the traits)
	int getCivicSlot(int /*CivicOptionTypes*/ eCivicOption, int iSlot);	// added by Trait Workshop (civic slots)
	int getMaxCivicSlots();	// added by Trait Workshop (civic slots)
	int getAIHandicapType();	// added by Trait Workshop (FoundingVassal)
	bool isFoundingVassal();	// added by Trait Workshop (FoundingVassal)
	int getFoundingOverlord();	// added by Trait Workshop (FoundingOverlord)
	int getIndependenceState();	// added by Trait Workshop (FoundingOverlord)
	bool canDeclareIndependenceWar();	// added by Trait Workshop (FoundingOverlord)
	int getTributeDemandTurns();	// added by Trait Workshop (iTributeDemandTurns)
	bool isTributeDemandWaiting();	// added by Trait Workshop (iTributeDemandTurns)
	int getMasterHappiness();	// added by Trait Workshop (MultipleMasters)
	int getMasterHealth();	// added by Trait Workshop (MultipleMasters)
	int getMasterTradeCommerce();	// added by Trait Workshop (MultipleMasters)
	int getBuildingClassExtraCommerce(int /*BuildingClassTypes*/ eBuildingClass, int /*CommerceTypes*/ eCommerce);
	void updateConditionalTraits();
	int getNumUnitsKilled();
	int getNumCitiesConquered();
	int getFreeTraitCount(int /*TraitTypes*/ eTrait);
	void changeFreeTraitCount(int /*TraitTypes*/ eTrait, int iChange);
	bool isIgnoreObsoleteBuilding(int /*BuildingTypes*/ eBuilding);
	bool isObsoleteBuilding(int /*BuildingTypes*/ eBuilding);
	int getGoldenAgeGreatPeopleRateModifier();
	int getCapitalBuildingProductionModifier();
	int getPillageGoldModifier();
	int getCityCaptureGoldModifier();
	int getNewCityCultureLevel();
	int getOccupationTimeModifier();
	int getConquestCulturePercent();
	int getConquestBuildingSurviveModifier();
	bool isNoConquestPopulationLoss();
	bool isNoAutoRaze();
	int getNewWorldCityPopulation();	// added by Trait Workshop
	int getOverseasCityPopulation();	// added by Trait Workshop
	int getOverseasMaintenanceModifier();	// added by Trait Workshop
	int getDistantTradeRouteModifier();	// added by Trait Workshop
	int getEnemyAttritionInBorders();	// added by Trait Workshop
	int getEnemyAttritionLimit();	// added by Trait Workshop
	int getAnarchyGoldenAgePercent();	// added by Trait Workshop
	int getTechCostModifier();	// added by Trait Workshop
	int getAttitudeChange();	// added by Trait Workshop
	int getDenounceAttitudeChange();	// added by Trait Workshop
	int getLiberationAttitude(int /*PlayerTypes*/ ePlayer);	// added by Trait Workshop
	int getExcommunicationAttitude();	// added by Trait Workshop
	bool canExcommunicate(int /*PlayerTypes*/ eTarget);	// added by Trait Workshop
	int getExcommunicationJudgeAttitude(int /*PlayerTypes*/ eTarget);	// added by Trait Workshop
	int getExcommunicationReligion();	// added by Trait Workshop
	bool isAlwaysSecretaryGeneral(int /*VoteSourceTypes*/ eVoteSource);	// added by Trait Workshop
	int getVoteSourceExtraVotesPercent(int /*VoteSourceTypes*/ eVoteSource);	// added by Trait Workshop
	int getVoteSourceIntervalPercent(int /*VoteSourceTypes*/ eVoteSource);	// added by Trait Workshop
	int getExcommunicationUnhappiness();	// added by Trait Workshop
	int getExcommunicatedAttitude(int /*PlayerTypes*/ eFromPlayer);	// added by Trait Workshop
	bool isExcommunicated(int /*VoteSourceTypes*/ eVoteSource);	// added by Trait Workshop
	bool isExcommunicationTradeBanned(int /*PlayerTypes*/ eOther);	// added by Trait Workshop
	int getExcommunicationTurnsLeft();	// added by Trait Workshop
	int getCrusadeVote();	// added by Trait Workshop
	int getCrusadeTurns();	// added by Trait Workshop
	int getCrusadeCooldown();	// added by Trait Workshop
	bool isCrusader(int /*PlayerTypes*/ ePlayer);	// added by Trait Workshop
	int getCrusadeAttitude(int /*PlayerTypes*/ eFromPlayer);	// added by Trait Workshop
	int getMaxPlayerBuildingClassInstances(int /*BuildingClassTypes*/ eBuildingClass);	// added by Trait Workshop
	int getRouteMovementModifierInBorders();	// added by Trait Workshop
	int getHappinessPerReligion();	// added by Trait Workshop
	int getCommercePerReligion(int /*CommerceTypes*/ eCommerce);	// added by Trait Workshop
	int getAttitudeCombatCount(int /*AttitudeTypes*/ eAttitude);	// added by Trait Workshop
	bool isNoForcedCivics();	// added by Trait Workshop
	bool isForcedCivicOption(int /*CivicOptionTypes*/ eCivicOption);	// added by Trait Workshop
	bool isLockedImprovement(int /*ImprovementTypes*/ eImprovement);	// added by Trait Workshop
	bool isCorporationTraitAllowed(int /*CorporationTypes*/ eCorporation);	// added by Trait Workshop
	int getTraitRiverEdgeYieldPercent(int /*YieldTypes*/ eYield);	// added by Trait Workshop
	int getTraitWorldWonderCommerce(int /*CommerceTypes*/ eCommerce);	// added by Trait Workshop
	int getTraitGlobalWorldWonderCommerce(int /*CommerceTypes*/ eCommerce);	// added by Trait Workshop
	bool hasStartBias();	// added by Trait Workshop
	int getStartBiasValue(CyPlot* pPlot, int iFoundValue);	// added by Trait Workshop
	bool isConquestStateReligion();	// added by Trait Workshop
	bool isConquestReligionBuilding(int /*SpecialBuildingTypes*/ eSpecialBuilding);	// added by Trait Workshop
	bool isNoTechCivic(int /*CivicTypes*/ eCivic);	// added by Trait Workshop
	bool isNoAnarchyCivic(int /*CivicTypes*/ eCivic);	// added by Trait Workshop
	int getMaxNationalWondersPerCity();	// added by Trait Workshop
	bool isOneCityChallenge();	// added by Trait Workshop
	int getBonusStackLimit();	// added by Trait Workshop
	bool isHumanCanBeVassal();	// added by Trait Workshop
	bool isConquestLearnUniqueUnits();	// added by Trait Workshop
	bool isConquestLearnUniqueBuildings();	// added by Trait Workshop
	int getLearnedUnit(int iUnitClass);	// added by Trait Workshop
	int getLearnedBuilding(int iBuildingClass);	// added by Trait Workshop
	bool isLearnFromVassals();	// added by Trait Workshop
	bool isStackUniques();	// added by Trait Workshop
	bool isNoStateReligion();	// added by Trait Workshop
	int getProjectsCreated(int /*ProjectTypes*/ eProject);	// added by Trait Workshop
	int getProjectStock(int /*ProjectTypes*/ eProject);	// added by Trait Workshop
	int /*ReligionTypes*/ getLastStateReligion();	// added by Trait Workshop
	int getNumTrainableUnits();	// added by Trait Workshop
	int getTrainableUnit(int iIndex);	// added by Trait Workshop
	int getNumConstructableBuildings();	// added by Trait Workshop
	int getConstructableBuilding(int iIndex);	// added by Trait Workshop
	int getTraitStateReligionHealth();	// added by Trait Workshop
	int getGreatPeopleClassRateModifier(int iUnitClass);	// added by Trait Workshop
	int getEnemyMoveCostInBorders();	// added by Trait Workshop
	int getWarWearinessAngerPercentAgainst(int ePlayer);	// added by Trait Workshop
	bool isCityConqueredBy(int ePlayer);	// added by Trait Workshop
	int getSpecialBuildingProductionModifier(int eSpecialBuilding);	// added by Trait Workshop
	int getKnownTechCostModifier();	// added by Trait Workshop
	int getKnownTechCostLimit();	// added by Trait Workshop
	int getKnownTechCostUnknownModifier();	// added by Trait Workshop
	int getIgnoreTechPrereqEras();	// added by Trait Workshop
	bool canIgnoreTechPrereqs(int /*TechTypes*/ eTech);	// added by Trait Workshop
	bool isTechPrereqsKnown(int /*TechTypes*/ eTech, bool bTrade);	// added by Trait Workshop
	bool makeLabyrinth(int iOpenPercent, int iGateEdges);	// added by Trait Workshop
	bool hasLabyrinth();	// added by Trait Workshop
	int getBorderWallGateEdges();	// added by Trait Workshop
	bool hasBorderWalls();	// added by Trait Workshop
	void changeLeader(int /*LeaderHeadTypes*/ eNewLeader);	// added by Trait Workshop
	// added by Trait Workshop: functions that set the mechanisms of the mod going
	void clearLabyrinth();
	void excommunicate(int /*VoteTypes*/ eVote, int /*VoteSourceTypes*/ eVoteSource);
	void endCrusade();
	void lendLease(int /*PlayerTypes*/ eTarget, int iUnitID);
	void changeLiberationAttitude(int /*PlayerTypes*/ ePlayer, int iChange);
	void gainBasicTraitsOf(int /*PlayerTypes*/ eFrom, bool bAll, std::string szMessageKey);
	bool liftExcommunication();
	bool startCrusade(int /*VoteTypes*/ eVote, int /*PlayerTypes*/ eLeader, int /*VoteSourceTypes*/ eVoteSource, int /*ReligionTypes*/ eReligion, bool bAtWar, bool bDeclareWar, int iTurns, bool bCheckCooldown, std::string szMessageKey);
	int getCrusadeReligion();
	bool setIndependenceMaster(int /*PlayerTypes*/ eMaster, int iPeacePercent, int iCityPercent, int iEliminatePercent);
	bool declareIndependence();
	bool isConquestHeal();	// added by Trait Workshop
	bool isStackCityDefense();	// added by Trait Workshop
	bool isRevealWonderProduction();	// added by Trait Workshop
	bool isRevealWarPlans();	// added by Trait Workshop
	bool isRevealHiddenAttitude();	// added by Trait Workshop
	bool canSeeWonderProduction(int /*PlayerTypes*/ eTarget);	// added by Trait Workshop
	bool canSeeWarPlans(int /*PlayerTypes*/ eTarget);	// added by Trait Workshop
	bool canSeeHiddenAttitude(int /*PlayerTypes*/ eTarget);	// added by Trait Workshop
	bool isLongCountCalendar();	// added by Trait Workshop
	bool isImprovementUpgradeUnworked();	// added by Trait Workshop
	bool isUnsettleGreatPeople();	// added by Trait Workshop
	int getGreatPeopleHurryGold();	// added by Trait Workshop
	int getGreatPeopleHurryUnit();	// added by Trait Workshop
	bool canUnsettleSpecialist(int /*SpecialistTypes*/ eSpecialist);	// added by Trait Workshop
	bool isIgnoreEvents();	// added by Trait Workshop
	bool isAvoidBadEvents();	// added by Trait Workshop
	int getEventChanceChange();	// added by Trait Workshop
	bool isNoFirstEventDelay();	// added by Trait Workshop
	int getEventChancePercent();	// added by Trait Workshop
	bool isBuyCities();	// added by Trait Workshop
	int getDealCityValueModifier();	// added by Trait Workshop
	int getDealGoldLimitModifier();	// added by Trait Workshop
	int getDealGoldValueModifier();	// added by Trait Workshop
	bool isLendLease();	// added by Trait Workshop
	int getLendLeaseResearchPercent();	// added by Trait Workshop
	int getLendLeaseGoldPercent();	// added by Trait Workshop
	int getLendLeaseAttitudeChange();	// added by Trait Workshop
	int getLendLeaseAttitudeLimit();	// added by Trait Workshop
	bool isLendLeaseOpenBordersOnly();	// added by Trait Workshop
	bool isLendLeaseMilitaryOnly();	// added by Trait Workshop
	bool canLendLeaseTo(int /*PlayerTypes*/ eTarget);	// added by Trait Workshop
	void ignoreEvent(int iEventTriggeredId);	// added by Trait Workshop
	bool isNoCultureFlip();	// added by Trait Workshop
	bool isNoRevoltAndNoCultureFlip();	// added by Trait Workshop
	bool isInstantCultureFlip();	// added by Trait Workshop
	int getCultureRevoltChance();	// added by Trait Workshop
	int getMaxExperienceAfterUpgrade();	// added by Trait Workshop
	int getExpOutsideBordersChange();	// added by Trait Workshop
	int getWeLoveTheKingChance();	// added by Trait Workshop
	int getTraitSpecialistSlotChange(int /*SpecialistTypes*/ eSpecialist);	// added by Trait Workshop
	bool isTraitRevealBonus(int /*BonusTypes*/ eBonus);	// added by Trait Workshop
	bool isNoTechProcess(int /*ProcessTypes*/ eProcess);	// added by Trait Workshop
	bool isNoConscriptExperiencePenalty();	// added by Trait Workshop
	int getTraitYieldChange(int /*YieldTypes*/ eYield);	// added by Trait Workshop
	int getTraitCommerceHappiness(int /*CommerceTypes*/ eCommerce);	// added by Trait Workshop
	int getTraitCommerceHealth(int /*CommerceTypes*/ eCommerce);	// added by Trait Workshop
	bool isTraitHurry(int /*HurryTypes*/ eHurry, int /*UnitTypes*/ eUnit, int /*BuildingTypes*/ eBuilding);	// added by Trait Workshop
	int getTraitHurryCostModifier(int /*HurryTypes*/ eHurry, int /*UnitTypes*/ eUnit, int /*BuildingTypes*/ eBuilding);	// added by Trait Workshop
	int getTraitHurryExperience(int /*HurryTypes*/ eHurry, int /*UnitTypes*/ eUnit);	// added by Trait Workshop
	int getHealthPerReligion();	// added by Trait Workshop
	int getYieldPerReligion(int /*YieldTypes*/ eYield);	// added by Trait Workshop
	int getTraitWorldWonderYield(int /*YieldTypes*/ eYield);	// added by Trait Workshop
	int getTraitGlobalWorldWonderYield(int /*YieldTypes*/ eYield);	// added by Trait Workshop
	int getSpecialistTypeExtraCommerce(int /*SpecialistTypes*/ eSpecialist, int /*CommerceTypes*/ eCommerce);
	int getBonusHealChange();
	int getBonusHealChangeEnemy();
	int getBonusDiscoverRandModifier();
	int getFeatureProductionChange(int /*FeatureTypes*/ eFeature);
	int getFeatureGrowthChange(int /*FeatureTypes*/ eFeature);
	int getFeatureHealthChange(int /*FeatureTypes*/ eFeature);
	CyUnit* getUnit(int iID);
	python::tuple firstSelectionGroup(bool bRev);	// returns tuple of (CySelectionGroup, iterOut)
	python::tuple nextSelectionGroup(int iterIn, bool bRev);	// returns tuple of (CySelectionGroup, iterOut)
	int getNumSelectionGroups();
	CySelectionGroup* getSelectionGroup(int iID);

	void trigger(/*EventTriggerTypes*/int eEventTrigger);
	const EventTriggeredData* getEventOccured(int /*EventTypes*/ eEvent) const;
	void resetEventOccured(/*EventTypes*/ int eEvent);
	EventTriggeredData* getEventTriggered(int iID) const;
	EventTriggeredData* initTriggeredData(int /*EventTriggerTypes*/ eEventTrigger, bool bFire, int iCityId, int iPlotX, int iPlotY, int /*PlayerTypes*/ eOtherPlayer, int iOtherPlayerCityId, int /*ReligionTypes*/ eReligion, int /*CorporationTypes*/ eCorporation, int iUnitId, int /*BuildingTypes*/ eBuilding);
	int getEventTriggerWeight(int /*EventTriggerTypes*/ eTrigger);

	void AI_updateFoundValues(bool bStartingLoc);
	int AI_foundValue(int iX, int iY, int iMinUnitRange/* = -1*/, bool bStartingLoc/* = false*/);
	bool AI_isFinancialTrouble();
	bool AI_demandRebukedWar(int /*PlayerTypes*/ ePlayer);
	AttitudeTypes AI_getAttitude(int /*PlayerTypes*/ ePlayer);
	int AI_unitValue(int /*UnitTypes*/ eUnit, int /*UnitAITypes*/ eUnitAI, CyArea* pArea);
	int AI_civicValue(int /*CivicTypes*/ eCivic);
	int AI_totalUnitAIs(int /*UnitAITypes*/ eUnitAI);
	int AI_totalAreaUnitAIs(CyArea* pArea, int /*UnitAITypes*/ eUnitAI);
	int AI_totalWaterAreaUnitAIs(CyArea* pArea, int /*UnitAITypes*/ eUnitAI);
	int AI_getNumAIUnits(int /*UnitAITypes*/ eIndex);
	int AI_getAttitudeExtra(int /*PlayerTypes*/ eIndex);
	void AI_setAttitudeExtra(int /*PlayerTypes*/ eIndex, int iNewValue);
	void AI_changeAttitudeExtra(int /*PlayerTypes*/ eIndex, int iChange);
	int AI_getMemoryCount(int /*PlayerTypes*/ eIndex1, int /*MemoryTypes*/ eIndex2);
	void AI_changeMemoryCount(int /*PlayerTypes*/ eIndex1, int /*MemoryTypes*/ eIndex2, int iChange);
	int AI_getExtraGoldTarget() const;
	void AI_setExtraGoldTarget(int iNewValue);


	int getScoreHistory(int iTurn) const;
	int getEconomyHistory(int iTurn) const;
	int getIndustryHistory(int iTurn) const;
	int getAgricultureHistory(int iTurn) const;
	int getPowerHistory(int iTurn) const;
	int getCultureHistory(int iTurn) const;
	int getEspionageHistory(int iTurn) const;

	std::string getScriptData() const;
	void setScriptData(std::string szNewValue);

	int AI_maxGoldTrade(int iPlayer);
	int AI_maxGoldPerTurnTrade(int iPlayer);

	bool splitEmpire(int iAreaId);
	bool canSplitEmpire() const;
	bool canSplitArea(int iAreaId) const;
	// SplitEmpire of the traits (added by Trait Workshop)
	bool isSplitSameArea() const;
	bool isSplitColonyArea() const;
	int getSplitMaxColonies() const;
	int getNumColonies() const;
	bool canSplitCity(CyCity* pCity) const;
	bool splitEmpireCity(CyCity* pCity);

	bool canHaveTradeRoutesWith(int iPlayer);

	void forcePeace(int iPlayer);

private:
	CvPlayer* m_pPlayer;
};

#endif	// CyPlayer_h
