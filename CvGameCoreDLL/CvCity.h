#pragma once

// city.h

#ifndef CIV4_CITY_H
#define CIV4_CITY_H

#include "CvDLLEntity.h"
#include "LinkedList.h"
#include "CvInfoEvents.h"	// added by Trait Workshop: CvActionRecordList, BuildingEventTypes

class CvPlot;
class CvPlotGroup;
class CvArea;
class CvGenericBuilding;
class CvArtInfoBuilding;
class CvSpecialistInfo;	// added by Trait Workshop
struct CityCondition;	// CvInfos.h (added by Trait Workshop)
struct SpecialistGreatPeoplePoint;	// CvInfos.h (added by Trait Workshop)

class CvCity : public CvDLLEntity
{

public:
	CvCity();
	virtual ~CvCity();

	void init(int iID, PlayerTypes eOwner, int iX, int iY, bool bBumpUnits, bool bUpdatePlotGroups);
	void uninit();
	void reset(int iID = 0, PlayerTypes eOwner = NO_PLAYER, int iX = 0, int iY = 0, bool bConstructorCall = false);
	void setupGraphical();

	void kill(bool bUpdatePlotGroups);																								// Exposed to Python

	// RelocateDirection of the projects (added by Trait Workshop, CvCityRelocate.cpp): the same city moves one plot, or across
	// water, keeping all its data
	CvPlot* getRelocatePlot(DirectionTypes eDirection) const;	// Exposed to Python: the plot it would move to, or NULL
	bool canRelocate(DirectionTypes eDirection) const;			// Exposed to Python
	bool relocate(DirectionTypes eDirection);
	static const wchar* getRelocateDirectionTextKey(DirectionTypes eDirection);	// the name of the direction
	void showRelocateColoredPlots() const;	// the destination of the move in production, on the map
	void changeAreaCounts(CvArea* pArea, int iChange);	// the values of the city in the counts of the area
	void beginMapWrapChange();	// MapWrap of the traits: before an edge next to the city is connected or disconnected
	void endMapWrapChange();	// and after it (CvMap::setWrap)

	void doTurn();

	bool isCitySelected();
	DllExport bool canBeSelected() const;
	DllExport void updateSelectedCity(bool bTestProduction);
	void updateCityScreenCamera() const;				// added by Trait Workshop

	void updateYield();

	void updateVisibility();

	void createGreatPeople(UnitTypes eGreatPersonUnit, bool bIncrementThreshold, bool bIncrementExperience);		// Exposed to Python

	void doTask(TaskTypes eTask, int iData1 = -1, int iData2 = -1, bool bOption = false, bool bAlt = false, bool bShift = false, bool bCtrl = false);		// Exposed to Python

	void chooseProduction(UnitTypes eTrainUnit = NO_UNIT, BuildingTypes eConstructBuilding = NO_BUILDING, ProjectTypes eCreateProject = NO_PROJECT, bool bFinish = false, bool bFront = false);		// Exposed to Python

	int getCityPlotIndex(const CvPlot* pPlot) const;				// Exposed to Python 
	CvPlot* getCityIndexPlot(int iIndex) const;															// Exposed to Python
	// City plot radius (added by Trait Workshop): the city uses the city plot indexes below getNumCityPlots()
	int getPlotRadius() const;				// Exposed to Python
	int getNumCityPlots() const;				// Exposed to Python
	void setPlotRadius(int iNewValue);
	int calculatePlotRadius(CultureLevelTypes eCultureLevel) const;	// the radius from the traits and buildings with the culture level
	void updatePlotRadius();				// sets the radius from the traits, buildings and culture level

	bool canWork(CvPlot* pPlot) const;																			// Exposed to Python
	void verifyWorkingPlot(int iIndex);
	void verifyWorkingPlots();
	void clearWorkingOverride(int iIndex);														// Exposed to Python
	int countNumImprovedPlots(ImprovementTypes eImprovement = NO_IMPROVEMENT, bool bPotential = false) const;																			// Exposed to Python
	int countNumWaterPlots() const;																					// Exposed to Python
	int countNumRiverPlots() const;																					// Exposed to Python

	int findPopulationRank() const;																					// Exposed to Python
	int findBaseYieldRateRank(YieldTypes eYield) const;											// Exposed to Python
	int findYieldRateRank(YieldTypes eYield) const;								// Exposed to Python					
	int findCommerceRateRank(CommerceTypes eCommerce) const;			// Exposed to Python					

	UnitTypes allUpgradesAvailable(UnitTypes eUnit, int iUpgradeCount = 0) const;						// Exposed to Python
	bool isWorldWondersMaxed() const;																							// Exposed to Python
	bool isTeamWondersMaxed() const;																							// Exposed to Python
	bool isNationalWondersMaxed() const;																					// Exposed to Python
	bool isBuildingsMaxed() const;																								// Exposed to Python

	bool canTrain(UnitTypes eUnit, bool bContinue = false, bool bTestVisible = false, bool bIgnoreCost = false, bool bIgnoreUpgrades = false) const;					// Exposed to Python 
	bool canTrain(UnitCombatTypes eUnitCombat) const;
	bool canConstruct(BuildingTypes eBuilding, bool bContinue = false, bool bTestVisible = false, bool bIgnoreCost = false) const;	// Exposed to Python  
	bool canCreate(ProjectTypes eProject, bool bContinue = false, bool bTestVisible = false) const;		// Exposed to Python 
	bool canMaintain(ProcessTypes eProcess, bool bContinue = false) const;														// Exposed to Python  
	bool canJoin() const;																													// Exposed to Python

	int getFoodTurnsLeft() const;																				// Exposed to Python
	bool isProduction() const;																					// Exposed to Python
	bool isProductionLimited() const;																							// Exposed to Python
	bool isProductionUnit() const;																								// Exposed to Python
	bool isProductionBuilding() const;																						// Exposed to Python
	bool isProductionProject() const;																							// Exposed to Python
	bool isProductionProcess() const;																		// Exposed to Python
	// ProductionTransfer of the processes (added by Trait Workshop): see CvProductionTransfer.cpp
	bool canSendProduction(ProcessTypes eProcess, const CvCity* pCity) const;
	bool isProductionTargetAvailable(ProcessTypes eProcess) const;
	CvCity* getProductionTarget() const;																	// Exposed to Python
	CvCity* getBestProductionTarget(ProcessTypes eProcess) const;
	int getProductionTargetValue() const;
	int getProductionTransferValue(ProcessTypes eProcess) const;
	int getProductionSentBy(ProcessTypes eProcess) const;
	int getReceivedProduction() const;																		// Exposed to Python
	void setProductionTarget(int iCityID);
	void updateProductionTarget(bool bMessage);

	bool canContinueProduction(OrderData order);														// Exposed to Python
	int getProductionExperience(UnitTypes eUnit = NO_UNIT);									// Exposed to Python
	void addProductionExperience(CvUnit* pUnit, bool bConscript = false, int iPercent = 100);		// Exposed to Python (iPercent added by Trait Workshop)

	UnitTypes getProductionUnit() const;																// Exposed to Python
	UnitAITypes getProductionUnitAI() const;																			// Exposed to Python
	BuildingTypes getProductionBuilding() const;												// Exposed to Python
	ProjectTypes getProductionProject() const;													// Exposed to Python
	ProcessTypes getProductionProcess() const;													// Exposed to Python
	const wchar* getProductionName() const;															// Exposed to Python
	const wchar* getProductionNameKey() const;													// Exposed to Python
	int getGeneralProductionTurnsLeft() const;										// Exposed to Python

	bool isFoodProduction() const;																								// Exposed to Python
	bool isFoodProduction(UnitTypes eUnit) const;																	// Exposed to Python
	bool isFoodProduction(BuildingTypes eBuilding) const;	// Exposed to Python (added by Trait Workshop): FoodProduction of the traits and the civics
	bool isFoodProduction(ProjectTypes eProject) const;	// Exposed to Python (added by Trait Workshop)
	int getFirstUnitOrder(UnitTypes eUnit) const;																	// Exposed to Python
	int getFirstBuildingOrder(BuildingTypes eBuilding) const;											// Exposed to Python
	int getFirstProjectOrder(ProjectTypes eProject) const;												// Exposed to Python
	int getNumTrainUnitAI(UnitAITypes eUnitAI) const;															// Exposed to Python

	int getProduction() const;																						// Exposed to Python
	int getProductionNeeded() const;																						// Exposed to Python
	int getProductionNeeded(UnitTypes eUnit) const;
	int getProductionNeeded(BuildingTypes eBuilding) const;
	int getProductionNeeded(ProjectTypes eProject) const;		
	int getProductionTurnsLeft() const;																	// Exposed to Python 
	int getProductionTurnsLeft(UnitTypes eUnit, int iNum) const;					// Exposed to Python
	int getProductionTurnsLeft(BuildingTypes eBuilding, int iNum) const;	// Exposed to Python
	int getProductionTurnsLeft(ProjectTypes eProject, int iNum) const;		// Exposed to Python
	int getProductionTurnsLeft(int iProductionNeeded, int iProduction, int iFirstProductionDifference, int iProductionDifference) const;
	void setProduction(int iNewValue);																			// Exposed to Python
	void changeProduction(int iChange);																			// Exposed to Python

	int getProductionModifier() const;																						// Exposed to Python
	int getProductionModifier(UnitTypes eUnit) const;															// Exposed to Python
	int getProductionModifier(BuildingTypes eBuilding) const;											// Exposed to Python
	int getCapitalBuildingProductionModifier(BuildingTypes eBuilding) const;	// added by Trait Workshop
	int countCityPlots(TerrainTypes eTerrain, FeatureTypes eFeature) const;	// added by Trait Workshop. Exposed to Python
	int getCityPlotBuildingProductionModifier(BuildingTypes eBuilding) const;	// added by Trait Workshop. Exposed to Python

	// Parts of the functions of BtS moved to the files of the mod (added by Trait Workshop)
	void doTurnTraitWorkshop();
	void processBonusTraitWorkshop(BonusTypes eBonus, int iChange);
	void updateBuildingEffects(BuildingTypes eBuilding);
	int getTraitWorkshopGoodHealth() const;
	int getTraitBadHealth() const;
	void applyHurryExperience(CvUnit* pUnit, UnitTypes eTrainUnit);
	// ExtraTrainedUnits of the traits and the buildings (added by Trait Workshop, CvExtraTrainedUnits.cpp)
	void createExtraTrainedUnits(const CvUnit* pUnit);
	int getNextExtraTrainedUnits(UnitTypes eUnit) const;	// Exposed to Python
	int getExtraTrainedUnitsPercent(UnitTypes eUnit) const;	// Exposed to Python
	int getExtraTrainedUnitsCostPercent(UnitTypes eUnit) const;	// of the buildings only
	void doBuildingBuiltTraits(BuildingTypes eConstructBuilding, int iProductionNeeded);

	int getCityEffectBuildingProductionModifier(BuildingTypes eBuilding) const;	// added by Trait Workshop: CityEffects of the traits. Exposed to Python
	void doWonderCompletedTraits(BuildingTypes eBuilding, int iProductionNeeded);	// added by Trait Workshop
	int getProductionModifier(ProjectTypes eProject) const;												// Exposed to Python

	int getOverflowProductionDifference(int iProductionNeeded, int iProduction, int iProductionModifier, int iDiff, int iModifiedProduction) const;
	int getProductionDifference(int iProductionNeeded, int iProduction, int iProductionModifier, bool bFoodProduction, bool bOverflow) const;
	int getCurrentProductionDifference(bool bIgnoreFood, bool bOverflow) const;				// Exposed to Python
	int getExtraProductionDifference(int iExtra) const;																					// Exposed to Python

	bool canHurry(HurryTypes eHurry, bool bTestVisible = false) const;		// Exposed to Python
	void hurry(HurryTypes eHurry);																						// Exposed to Python

	UnitTypes getConscriptUnit() const;																// Exposed to Python
	CvUnit* initConscriptedUnit();
	int getConscriptPopulation() const;																// Exposed to Python
	int conscriptMinCityPopulation() const;																			// Exposed to Python
	int flatConscriptAngerLength() const;																				// Exposed to Python
	int conscriptMinCulturePercent() const;	// added by Trait Workshop
	int conscriptPopAnger() const;	// added by Trait Workshop
	bool canConscript() const;																				// Exposed to Python
	void conscript();																											// Exposed to Python

	int getBonusHealth(BonusTypes eBonus) const;																// Exposed to Python - getBonusHealth
	int getBonusHappiness(BonusTypes eBonus) const;															// Exposed to Python - getBonusHappiness
	int getBonusPower(BonusTypes eBonus, bool bDirty) const;										// Exposed to Python 
	int getBonusYieldRateModifier(YieldTypes eIndex, BonusTypes eBonus) const;	// Exposed to Python 

	void processBonus(BonusTypes eBonus, int iChange);
	void processBuilding(BuildingTypes eBuilding, int iChange, bool bObsolete = false);
	void processProcess(ProcessTypes eProcess, int iChange);
	void processSpecialist(SpecialistTypes eSpecialist, int iChange);
	void processSpecialistCityEffects(SpecialistTypes eSpecialist, int iChange);	// added by Trait Workshop
	void processTraitGreatPeoplePoints(SpecialistTypes eSpecialist, int iChange);	// added by Trait Workshop: SpecialistGreatPeoplePoints of the traits
	void changeTraitGreatPeoplePoints(const SpecialistGreatPeoplePoint& kPoint, int iChange);	// added by Trait Workshop
	bool hasSpecialistFlag(bool (CvSpecialistInfo::*pfFlag)() const) const;	// added by Trait Workshop
	bool isNoAnarchyDisorder() const;	// Exposed to Python, added by Trait Workshop
	bool isAnyExtraSpecialistCommerce() const;	// added by Trait Workshop

	HandicapTypes getHandicapType() const;												// Exposed to Python
	CivilizationTypes getCivilizationType() const;								// Exposed to Python
	LeaderHeadTypes getPersonalityType() const;															// Exposed to Python
	DllExport ArtStyleTypes getArtStyleType() const;														// Exposed to Python
	DllExport CitySizeTypes getCitySizeType() const;												// Exposed to Python
	DllExport const CvArtInfoBuilding* getBuildingArtInfo(BuildingTypes eBuilding) const;
	DllExport float getBuildingVisibilityPriority(BuildingTypes eBuilding) const;

	bool hasTrait(TraitTypes eTrait) const;																	// Exposed to Python
	bool isBarbarian() const;																								// Exposed to Python
	bool isHuman() const;																										// Exposed to Python
	DllExport bool isVisible(TeamTypes eTeam, bool bDebug) const;						// Exposed to Python

	bool isCapital() const;																				// Exposed to Python
	bool isCoastal(int iMinWaterSize) const;																									// Exposed to Python
	bool isCityConditionMet(const CityCondition& kCondition) const;	// added by Trait Workshop: CityCondition of the CityEffects
	int getPresenceMilitaryProductionModifier() const;	// Exposed to Python (added by Trait Workshop): Presences of the promotions (CvPresences.cpp)
	static bool isNewCityConditionMet(const CityCondition& kCondition, const CvPlot* pPlot, PlayerTypes ePlayer);	// added by Trait Workshop
	void updateCityEffects(bool bTradeRoutes = true);	// added by Trait Workshop: CityEffects of the traits
	void updateCityEffectValues(bool bTradeRoutes = true);	// added by Trait Workshop: the same without the fresh water
	// bFreshWater and bAddsFreshWater of the CityEffects of the traits (added by Trait Workshop)
	bool isFreshWaterCity(bool bAround) const;
	void updateFreshWaterEffect(bool bRemove = false);
	// LongAqueduct of the traits (added by Trait Workshop): see CvAqueduct.cpp
	CvPlot* getAqueductSource() const;
	int getAqueductLength() const;	// Exposed to Python
	int getAqueductHealth() const;
	int getAqueductHealth(BuildingTypes eBuilding) const;
	void updateAqueduct(bool bRemove = false);
	bool isDisorder() const;																			// Exposed to Python				 
	bool isHolyCity(ReligionTypes eIndex) const;									// Exposed to Python				
	bool isHolyCity() const;																			// Exposed to Python				
	bool isHeadquarters(CorporationTypes eIndex) const;									// Exposed to Python				
	bool isHeadquarters() const;																			// Exposed to Python				
	void setHeadquarters(CorporationTypes eIndex);

	int getOvercrowdingPercentAnger(int iExtra = 0) const;									// Exposed to Python
	int getNoMilitaryPercentAnger() const;																	// Exposed to Python 
	int getCulturePercentAnger() const;																			// Exposed to Python
	int getReligionPercentAnger() const;																		// Exposed to Python
	int getHurryPercentAnger(int iExtra = 0) const;																				// Exposed to Python
	int getConscriptPercentAnger(int iExtra = 0) const;																		// Exposed to Python
	int getDefyResolutionPercentAnger(int iExtra = 0) const;
	int getWarWearinessPercentAnger() const;																// Exposed to Python
	int getLargestCityHappiness() const;																		// Exposed to Python
	int getVassalHappiness() const;																		// Exposed to Python
	int getVassalUnhappiness() const;																		// Exposed to Python
	int unhappyLevel(int iExtra = 0) const;																	// Exposed to Python 
	int happyLevel() const;																				// Exposed to Python				
	int angryPopulation(int iExtra = 0) const;										// Exposed to Python

	int visiblePopulation() const;
	int totalFreeSpecialists() const;															// Exposed to Python				 
	int extraPopulation() const;																						// Exposed to Python
	int extraSpecialists() const;																						// Exposed to Python
	int extraFreeSpecialists() const;																				// Exposed to Python
	// iFreeCitizen of the CityEffects of the traits (added by Trait Workshop): see CvCityTags.cpp
	int getFreeCitizens() const;																						// Exposed to Python
	int getWorkingFreeCitizens() const;																			// Exposed to Python
	int extraFreeCitizens() const;
	int countWorkedFreeCitizenPlots() const;
	bool isFreeCitizenPlot(const CvPlot* pPlot) const;											// Exposed to Python
	bool isFreeCitizenAvailable(const CvPlot* pPlot) const;
	bool isFreeCitizenWorking(const CvPlot* pPlot) const;
	bool isOnlyFreeCitizenLeft() const;
	bool removeFreeCitizen(const CvPlot* pNewPlot);

	int unhealthyPopulation(bool bNoAngry = false, int iExtra = 0) const;	// Exposed to Python
	int totalGoodBuildingHealth() const;																		// Exposed to Python
	int totalBadBuildingHealth() const;														// Exposed to Python
	int goodHealth() const;																				// Exposed to Python
	int badHealth(bool bNoAngry = false, int iExtra = 0) const;		// Exposed to Python
	int healthRate(bool bNoAngry = false, int iExtra = 0) const;	// Exposed to Python
	int foodConsumption(bool bNoAngry = false, int iExtra = 0) const;				// Exposed to Python
	int foodDifference(bool bBottom = true) const;								// Exposed to Python
	int getSharedFood() const;	// Exposed to Python (added by Trait Workshop, CvFoodSharing.cpp): FoodSharing of the traits, in foodDifference(true)
	// Siege of the traits (added by Trait Workshop): see CvSiege.cpp
	int getSiegeClosedPlots(PlayerTypes ePlanner = NO_PLAYER) const;
	int getSiegeGap() const;	// Exposed to Python
	PlayerTypes calculateBesieger() const;
	PlayerTypes getBesieger() const;	// Exposed to Python
	bool isBesieged() const;
	int getSiegeTurns() const;	// Exposed to Python
	int getSiegeTurnsLeft() const;	// Exposed to Python
	int getFoodIncome() const;
	void updateSiege();
	void doSiegeHunger();
	void fixSharedFood(bool bFixed);	// added by Trait Workshop
	bool isSharedFoodWanted() const;	// added by Trait Workshop
	void updateSharedFoodWanted();	// added by Trait Workshop
	int growthThreshold() const;																	// Exposed to Python

	int productionLeft() const;																							// Exposed to Python
	int hurryCost(bool bExtra, HurryTypes eHurry = NO_HURRY) const;	// eHurry: Hurrys of the traits (added by Trait Workshop);																				// Exposed to Python
	int getHurryCostModifier(bool bIgnoreNew = false, HurryTypes eHurry = NO_HURRY) const;	// eHurry: Hurrys of the traits (added by Trait Workshop)
	int hurryGold(HurryTypes eHurry) const;												// Exposed to Python
	int hurryPopulation(HurryTypes eHurry) const;									// Exposed to Python
	int hurryProduction(HurryTypes eHurry) const;														// Exposed to Python
	int flatHurryAngerLength() const;																				// Exposed to Python
	int hurryAngerLength(HurryTypes eHurry) const;													// Exposed to Python
	int maxHurryPopulation() const;																					// Exposed to Python

	int cultureDistance(int iDX, int iDY) const;														// Exposed to Python
	int cultureStrength(PlayerTypes ePlayer) const;								// Exposed to Python					 
	int cultureGarrison(PlayerTypes ePlayer) const;								// Exposed to Python					 
																																		
	int getNumBuilding(BuildingTypes eIndex) const;									// Exposed to Python					
	int getNumActiveBuilding(BuildingTypes eIndex) const;						// Exposed to Python
	bool hasActiveWorldWonder() const;																			// Exposed to Python
/************************************************************************************************/
/* UNOFFICIAL_PATCH                       03/04/10                                jdog5000      */
/*                                                                                              */
/* Bugfix                                                                                       */
/************************************************************************************************/
	int getNumActiveWorldWonders() const;
/************************************************************************************************/
/* UNOFFICIAL_PATCH                        END                                                  */
/************************************************************************************************/

	int getReligionCount() const;																						// Exposed to Python  
	int getCorporationCount() const;																						// Exposed to Python  

	DllExport int getID() const;																			// Exposed to Python
	DllExport int getIndex() const;
	DllExport IDInfo getIDInfo() const;
	void setID(int iID);

	DllExport int getX() const;																			// Exposed to Python
#ifdef _USRDLL
	inline int getX_INLINE() const
	{
		return m_iX;
	}
#endif
	DllExport int getY() const;																			// Exposed to Python
#ifdef _USRDLL
	inline int getY_INLINE() const
	{
		return m_iY;
	}
#endif	
	bool at(int iX, int iY) const;																				// Exposed to Python
	bool at(CvPlot* pPlot) const;																					// Exposed to Python - atPlot
	DllExport CvPlot* plot() const;																	// Exposed to Python
	CvPlotGroup* plotGroup(PlayerTypes ePlayer) const;
	bool isConnectedTo(CvCity* pCity) const;															// Exposed to Python
	bool isConnectedToCapital(PlayerTypes ePlayer = NO_PLAYER) const;			// Exposed to Python
	int getArea() const;
	CvArea* area() const;																						// Exposed to Python
	CvArea* waterArea() const;																			// Exposed to Python

	CvPlot* getRallyPlot() const;																// Exposed to Python
	void setRallyPlot(CvPlot* pPlot);

	int getGameTurnFounded() const;																				// Exposed to Python
	void setGameTurnFounded(int iNewValue);

	int getGameTurnAcquired() const;																			// Exposed to Python
	void setGameTurnAcquired(int iNewValue);

	int getPopulation() const;														// Exposed to Python
	void setPopulation(int iNewValue);										// Exposed to Python
	void changePopulation(int iChange);										// Exposed to Python

	long getRealPopulation() const;																	// Exposed to Python

	int getHighestPopulation() const;																			// Exposed to Python 
	void setHighestPopulation(int iNewValue);

	int getWorkingPopulation() const;																			// Exposed to Python
	void changeWorkingPopulation(int iChange);														

	int getSpecialistPopulation() const;																	// Exposed to Python
	void changeSpecialistPopulation(int iChange);													

	int getNumGreatPeople() const;																				// Exposed to Python
	void changeNumGreatPeople(int iChange);															

	int getBaseGreatPeopleRate() const;																		// Exposed to Python
	int getGreatPeopleRate() const;																				// Exposed to Python
	int getTotalGreatPeopleRateModifier() const;													// Exposed to Python
	void changeBaseGreatPeopleRate(int iChange);										// Exposed to Python

	int getGreatPeopleRateModifier() const;																// Exposed to Python
	void changeGreatPeopleRateModifier(int iChange);

	int getGreatPeopleProgress() const;													// Exposed to Python
	void changeGreatPeopleProgress(int iChange);										// Exposed to Python

	int getNumWorldWonders() const;																				// Exposed to Python
	int calculateDynamicBuildingYield(YieldTypes eIndex) const;		// added by Trait Workshop
	int getDynamicBuildingYieldByBuilding(YieldTypes eIndex, BuildingTypes eBuilding) const;	// added by Trait Workshop
	int getDynamicBuildingYield(YieldTypes eIndex) const;			// added by Trait Workshop: the part of the base yield rate
	void updateDynamicBuildingYields();								// added by Trait Workshop
	int getAngryYield(YieldTypes eIndex) const;						// added by Trait Workshop: the part of the base yield rate
	int getUnhealthyYield(YieldTypes eIndex) const;					// added by Trait Workshop: the part of the base yield rate
	int getAngryCommerce(CommerceTypes eIndex) const;				// added by Trait Workshop: the part of the base commerce rate
	int getUnhealthyCommerce(CommerceTypes eIndex) const;			// added by Trait Workshop: the part of the base commerce rate
	int getMiseryYieldByBuilding(YieldTypes eIndex, BuildingTypes eBuilding) const;			// Exposed to Python
	int getMiseryCommerceByBuilding(CommerceTypes eIndex, BuildingTypes eBuilding) const;	// Exposed to Python
	void updateMiseryChanges();										// added by Trait Workshop
	void doRevealedWonderAnnouncement();								// added by Trait Workshop
	void doBuildingEvent(BuildingTypes eBuilding, BuildingEventTypes eEvent);	// added by Trait Workshop: OnBuilt / OnBeginTurn (CvInfoEvents.h)
	CvActionRecordList& getActionRecords();		// added by Trait Workshop: the counts of the Actions of the buildings
	const CvActionRecordList& getActionRecords() const;	// added by Trait Workshop
	bool isBuildingChangeActive(int iSourceType, int iSource) const;	// added by Trait Workshop
	int getBuildingChangeTotal(BuildingTypes eBuilding, int iEffect, int iIndex) const;	// added by Trait Workshop: for one building
	void updateBuildingChangeSpecialists();							// added by Trait Workshop
	void updateBuildingChangesForBonus(BonusTypes eBonus);			// added by Trait Workshop
	int getBuildingPopulationHappiness(BuildingTypes eBuilding) const;	// added by Trait Workshop: for one building
	int getBuildingPopulationHealth(BuildingTypes eBuilding) const;		// added by Trait Workshop: for one building
	void changeNumWorldWonders(int iChange);

	int getNumTeamWonders() const;																				// Exposed to Python
	void changeNumTeamWonders(int iChange);

	int getNumNationalWonders() const;																		// Exposed to Python
	void changeNumNationalWonders(int iChange);

	int getNumBuildings() const;																					// Exposed to Python
	void changeNumBuildings(int iChange);

	int getGovernmentCenterCount() const;																	
	bool isGovernmentCenter() const;														// Exposed to Python
	void changeGovernmentCenterCount(int iChange);													

	int getMaintenance() const;																	// Exposed to Python
	int getMaintenanceTimes100() const;																	// Exposed to Python
	void updateMaintenance();
	int calculateDistanceMaintenance() const;										// Exposed to Python
	int calculateNumCitiesMaintenance() const;									// Exposed to Python
	int calculateColonyMaintenance() const;									// Exposed to Python
	int calculateCorporationMaintenance() const;									// Exposed to Python
	int calculateDistanceMaintenanceTimes100() const;										// Exposed to Python
	int calculateNumCitiesMaintenanceTimes100() const;									// Exposed to Python
	int calculateColonyMaintenanceTimes100() const;									// Exposed to Python
	int calculateCorporationMaintenanceTimes100(CorporationTypes eCorporation) const;									// Exposed to Python
	int calculateCorporationMaintenanceTimes100() const;									// Exposed to Python
	int calculateBaseMaintenanceTimes100() const;
	bool isDistantTradeRoute(const CvCity* pOtherCity) const;	// added by Trait Workshop
	int getMaintenanceModifier() const;													// Exposed to Python
	void changeMaintenanceModifier(int iChange);													

	int getWarWearinessModifier() const;																	// Exposed to Python
	void changeWarWearinessModifier(int iChange);													

	int getHurryAngerModifier() const;																	// Exposed to Python
	void changeHurryAngerModifier(int iChange);													

	int getHealRate() const;																							// Exposed to Python
	void changeHealRate(int iChange);

	int getEspionageHealthCounter() const;														// Exposed to Python
	void changeEspionageHealthCounter(int iChange);													// Exposed to Python

	int getEspionageHappinessCounter() const;														// Exposed to Python
	void changeEspionageHappinessCounter(int iChange);													// Exposed to Python

	int getFreshWaterGoodHealth() const;																	// Exposed to Python
	int getFreshWaterBadHealth() const;													// Exposed to Python
	void updateFreshWaterHealth();

	int getFeatureGoodHealth() const;																			// Exposed to Python
	int getFeatureBadHealth() const;														// Exposed to Python
	void updateFeatureHealth();

	int getBuildingGoodHealth() const;																		// Exposed to Python
	int getBuildingBadHealth() const;																			// Exposed to Python
	int getBuildingHealth(BuildingTypes eBuilding) const;									// Exposed to Python
	int getBuildingGoodHealth(BuildingTypes eBuilding) const;
	int getBuildingBadHealth(BuildingTypes eBuilding) const;
	void changeBuildingGoodHealth(int iChange);
	void changeBuildingBadHealth(int iChange);

	int getPowerGoodHealth() const;																				// Exposed to Python 
	int getPowerBadHealth() const;															// Exposed to Python 
	void updatePowerHealth();

	int getBonusGoodHealth() const;																				// Exposed to Python  
	int getBonusBadHealth() const;															// Exposed to Python 
	void changeBonusGoodHealth(int iChange);
	void changeBonusBadHealth(int iChange);

	int getMilitaryHappiness() const;																			// Exposed to Python
	int getMilitaryHappinessUnits() const;																// Exposed to Python
	void changeMilitaryHappinessUnits(int iChange);

	int getBuildingGoodHappiness() const;																	// Exposed to Python 
	int getBuildingBadHappiness() const;																	// Exposed to Python 
	int getBuildingHappiness(BuildingTypes eBuilding) const;							// Exposed to Python
	void changeBuildingGoodHappiness(int iChange);
	void changeBuildingBadHappiness(int iChange);

	int getExtraBuildingGoodHappiness() const;														// Exposed to Python
	int getExtraBuildingBadHappiness() const;															// Exposed to Python
	void updateExtraBuildingHappiness();

	int getExtraBuildingGoodHealth() const;														// Exposed to Python
	int getExtraBuildingBadHealth() const;															// Exposed to Python
	void updateExtraBuildingHealth();

	int getFeatureGoodHappiness() const;																	// Exposed to Python
	int getFeatureBadHappiness() const;																		// Exposed to Python
	int getSpecialistFeatureHappiness(FeatureTypes eFeature) const;	// added by Trait Workshop
	void updateFeatureHappiness();

	int getBonusGoodHappiness() const;																		// Exposed to Python  
	int getTraitReligionHappiness() const;	// added by Trait Workshop: iHappinessPerReligion of the traits
	int getExcommunicationUnhappiness() const;	// added by Trait Workshop: Excommunication of the votes
	int getTraitReligionCommerce(CommerceTypes eIndex) const;	// added by Trait Workshop: CommercePerReligion of the traits
	int getTraitWorldWonderCommerce(CommerceTypes eIndex) const;	// added by Trait Workshop: (Global)WorldWonderCommerceChanges of the traits
	int getNearbyCityCommerce(CommerceTypes eIndex) const;	// added by Trait Workshop: NearbyCityCommerce of the traits
	int getSpecialistGoodHappiness() const;	// added by Trait Workshop
	int getSpecialistBadHappiness() const;	// added by Trait Workshop
	int getSpecialistGoodHealth() const;	// added by Trait Workshop
	int getSpecialistBadHealth() const;	// added by Trait Workshop
	int getStateReligionTraitHealth() const;	// added by Trait Workshop: iStateReligionHealth of the traits
	int getTraitReligionHealth() const;	// added by Trait Workshop: iHealthPerReligion of the traits
	int getTraitBonusHappiness(bool bGood) const;	// added by Trait Workshop: BonusHappinessChanges of the traits
	int getTraitBonusHealth(bool bGood) const;	// added by Trait Workshop: BonusHealthChanges of the traits
	int getTraitCityTerrainYield(YieldTypes eIndex) const;	// added by Trait Workshop: TerrainYieldPercents of the CityEffects of the traits
	// The CityEffects of the traits of the owner whose condition the city meets (added by Trait Workshop)
	int getCityEffectHappiness() const;	// iHappiness
	int getCityEffectHealth() const;	// iHealth
	int getCityEffectFreeSpecialist() const;	// iFreeSpecialist
	int getCityEffectTradeRoutes() const;	// iTradeRoutes
	// MultipleMasters and CapitalBuildingEffects of the traits of the owner (added by Trait Workshop, CvMultipleMasters.cpp)
	int getCapitalBuildingSpecialists() const;
	int getCapitalBuildingHappiness() const;
	int getCapitalBuildingHealth() const;
	int getCapitalBuildingYield(YieldTypes eIndex) const;
	int getCapitalBuildingCommerce(CommerceTypes eIndex) const;
	int getMasterAndCapitalHappiness() const;
	int getMasterAndCapitalHealth() const;
	int getMasterTradeYield(YieldTypes eIndex) const;
	int getCityEffectYield(YieldTypes eIndex) const;	// YieldChanges
	int getCityEffectCommerce(CommerceTypes eIndex) const;	// CommerceChanges
	int getPopulationYield(YieldTypes eIndex) const;	// PopulationYieldPercents
	int getPopulationCommerceTimes100(CommerceTypes eIndex) const;	// PopulationCommercePercents
	int getTraitCommerceTimes100(CommerceTypes eIndex) const;	// added by Trait Workshop: the part of getBaseCommerceRateTimes100
	int getTraitCommerceRateModifier(CommerceTypes eIndex) const;	// added by Trait Workshop: the part of getTotalCommerceRateModifier
	int getCityEffectYieldModifier(YieldTypes eIndex) const;	// added by Trait Workshop: YieldModifiers of the CityEffects of the traits
	int getCityEffectCommerceModifier(CommerceTypes eIndex, TraitTypes eTrait = NO_TRAIT) const;	// added by Trait Workshop: CommerceModifiers of the CityEffects
	int getTraitCommerceHealth() const;	// added by Trait Workshop: CommerceHealths of the traits
	int getTraitYield(YieldTypes eIndex) const;	// added by Trait Workshop: YieldChanges, YieldPerReligion, (Global)WorldWonderYieldChanges of the traits
	int getGreatPeopleUnitRateWithTraits(UnitTypes eIndex) const;	// added by Trait Workshop: GreatPeopleClassRateModifiers of the traits
	int getTraitGreatPeopleRateExtra() const;	// added by Trait Workshop
	int countImprovementPlots(ImprovementTypes eImprovement) const;	// added by Trait Workshop: with the improvements that replace it
	int getTraitImprovementSpecialists() const;	// added by Trait Workshop: ImprovementSpecialistThresholds of the traits
	int getBonusBadHappiness() const;																			// Exposed to Python  
	void changeBonusGoodHappiness(int iChange);
	void changeBonusBadHappiness(int iChange);

	int getReligionGoodHappiness() const;																	// Exposed to Python
	int getReligionBadHappiness() const;																	// Exposed to Python
	int getReligionHappiness(ReligionTypes eReligion) const;							// Exposed to Python
	void updateReligionHappiness();

	int getExtraHappiness() const;																				// Exposed to Python
	void changeExtraHappiness(int iChange);													// Exposed to Python

	int getExtraHealth() const;																				// Exposed to Python
	void changeExtraHealth(int iChange);													// Exposed to Python

	int getHurryAngerTimer() const;																				// Exposed to Python
	void changeHurryAngerTimer(int iChange);												// Exposed to Python

	int getConscriptAngerTimer() const;																		// Exposed to Python
	void changeConscriptAngerTimer(int iChange);										// Exposed to Python

	int getDefyResolutionAngerTimer() const;																		// Exposed to Python
	void changeDefyResolutionAngerTimer(int iChange);										// Exposed to Python
	int flatDefyResolutionAngerLength() const;																				// Exposed to Python

	int getHappinessTimer() const;																				// Exposed to Python
	void changeHappinessTimer(int iChange);												// Exposed to Python

	int getNoUnhappinessCount() const;
	bool isNoUnhappiness() const;																					// Exposed to Python
	void changeNoUnhappinessCount(int iChange);

	int getNoUnhealthyPopulationCount() const;
	bool isNoUnhealthyPopulation() const;																	// Exposed to Python
	void changeNoUnhealthyPopulationCount(int iChange);

	int getBuildingOnlyHealthyCount() const;
	bool isBuildingOnlyHealthy() const;																		// Exposed to Python
	void changeBuildingOnlyHealthyCount(int iChange);

	int getFood() const;																				// Exposed to Python
	void setFood(int iNewValue);																		// Exposed to Python
	void changeFood(int iChange);																		// Exposed to Python

	int getFoodKept() const;																							// Exposed to Python
	void setFoodKept(int iNewValue);
	void changeFoodKept(int iChange);

	int getMaxFoodKeptPercent() const;																		// Exposed to Python
	void changeMaxFoodKeptPercent(int iChange);

	int getOverflowProduction() const;																		// Exposed to Python
	void doMultipleProduction(bool bWasFoodProduction);					// added by Trait Workshop
	int doOverflowGold(int iLostProduction, int iItemProductionModifier, int iGoldPercent);	// added by Trait Workshop
	void setOverflowProduction(int iNewValue);											// Exposed to Python
	void changeOverflowProduction(int iChange, int iProductionModifier);

	int getFeatureProduction()const;																		// Exposed to Python
	void setFeatureProduction(int iNewValue);											// Exposed to Python
	void changeFeatureProduction(int iChange);
	int getImprovementProduction() const;	// Exposed to Python: production from replacing improvements, spent like chopping (added by Trait Workshop)
	void changeImprovementProduction(int iChange);	// Exposed to Python (added by Trait Workshop)

	int getMilitaryProductionModifier() const;														// Exposed to Python
	void changeMilitaryProductionModifier(int iChange);												

	int getSpaceProductionModifier() const;																// Exposed to Python
	void changeSpaceProductionModifier(int iChange);

	int getExtraTradeRoutes() const;																			// Exposed to Python
	void changeExtraTradeRoutes(int iChange);															// Exposed to Python

	int getTradeRouteModifier() const;																		// Exposed to Python
	void changeTradeRouteModifier(int iChange);

	int getForeignTradeRouteModifier() const;																		// Exposed to Python
	void changeForeignTradeRouteModifier(int iChange);

	int getBuildingDefense() const;																				// Exposed to Python
	void changeBuildingDefense(int iChange);

	int getBuildingBombardDefense() const;																				// Exposed to Python
	void changeBuildingBombardDefense(int iChange);

	int getFreeExperience() const;																				// Exposed to Python
	void changeFreeExperience(int iChange);															

	int getCurrAirlift() const;																						// Exposed to Python
	void setCurrAirlift(int iNewValue);
	void changeCurrAirlift(int iChange);

	int getMaxAirlift() const;																						// Exposed to Python
	int getTraitAirlift() const;	// added by Trait Workshop: BuildingEffects/iAirlift of the traits of the owner
	TraitTypes getAirliftTrait() const;	// added by Trait Workshop: the trait that renames the airlift of this city
	bool canTraitAirliftTo(const CvCity* pTargetCity) const;	// added by Trait Workshop: its limits
	void changeMaxAirlift(int iChange);

	int getAirModifier() const;																						// Exposed to Python
	void changeAirModifier(int iChange);

	int getAirUnitCapacity(TeamTypes eTeam) const;										// Exposed to Python
	void changeAirUnitCapacity(int iChange);										// Exposed to Python

	int getNukeModifier() const;																					// Exposed to Python
	void changeNukeModifier(int iChange);

	int getFreeSpecialist() const;																				// Exposed to Python  
	void changeFreeSpecialist(int iChange);

	int getPowerCount() const;
	bool isPower() const;																									// Exposed to Python
	bool isAreaCleanPower() const;																				// Exposed to Python
	int getDirtyPowerCount() const;
	bool isDirtyPower() const;																						// Exposed to Python
	void changePowerCount(int iChange, bool bDirty);

	bool isAreaBorderObstacle() const;																				// Exposed to Python

	int getDefenseDamage() const;																					// Exposed to Python
	void changeDefenseDamage(int iChange);													// Exposed to Python
	void changeDefenseModifier(int iChange);													// Exposed to Python

	int getLastDefenseDamage() const;																			// Exposed to Python
	void setLastDefenseDamage(int iNewValue);

	bool isBombardable(const CvUnit* pUnit) const;														// Exposed to Python
	int getNaturalDefense() const;																				// Exposed to Python
	int getTotalDefense(bool bIgnoreBuilding) const;											// Exposed to Python
	int getDefenseModifier(bool bIgnoreBuilding) const;										// Exposed to Python

	int getOccupationTimer() const;															// Exposed to Python
	bool isOccupation() const;																	// Exposed to Python 
	void setOccupationTimer(int iNewValue);													// Exposed to Python
	void changeOccupationTimer(int iChange);												// Exposed to Python

	int getCultureUpdateTimer() const;															// Exposed to Python
	void setCultureUpdateTimer(int iNewValue);
	void changeCultureUpdateTimer(int iChange);												// Exposed to Python

	int getCitySizeBoost() const;
	void setCitySizeBoost(int iBoost);

	bool isNeverLost() const;																							// Exposed to Python
	void setNeverLost(bool bNewValue);															// Exposed to Python

	bool isBombarded() const;																							// Exposed to Python
	void setBombarded(bool bNewValue);															// Exposed to Python

	bool isDrafted() const;																								// Exposed to Python
	void setDrafted(bool bNewValue);																// Exposed to Python

	bool isAirliftTargeted() const;																				// Exposed to Python
	void setAirliftTargeted(bool bNewValue);												// Exposed to Python

	bool isWeLoveTheKingDay() const;														// Exposed to Python 
	bool isTraitWeLoveTheKing() const;	// added by Trait Workshop: the roll of iWeLoveTheKingChance of the traits
	void setWeLoveTheKingDay(bool bNewValue);

	bool isCitizensAutomated() const;														// Exposed to Python 
	void setCitizensAutomated(bool bNewValue);											// Exposed to Python 

	bool isProductionAutomated() const;													// Exposed to Python
	void setProductionAutomated(bool bNewValue, bool bClear);										// Exposed to Python 

	/* allows you to programatically specify a cities walls rather than having them be generated automagically */
	DllExport bool isWallOverride() const; 
	void setWallOverride(bool bOverride);

	DllExport bool isInfoDirty() const;
	DllExport void setInfoDirty(bool bNewValue);

	DllExport bool isLayoutDirty() const;
	DllExport void setLayoutDirty(bool bNewValue);

	bool isPlundered() const;																		// Exposed to Python
	void setPlundered(bool bNewValue);																// Exposed to Python

	DllExport PlayerTypes getOwner() const;																// Exposed to Python
#ifdef _USRDLL
	inline PlayerTypes getOwnerINLINE() const
	{
		return m_eOwner;
	}
#endif
	DllExport TeamTypes getTeam() const;																	// Exposed to Python

	PlayerTypes getPreviousOwner() const;																	// Exposed to Python
	void setPreviousOwner(PlayerTypes eNewValue);

	PlayerTypes getOriginalOwner() const;																	// Exposed to Python
	void setOriginalOwner(PlayerTypes eNewValue);

	PlayerTypes getFormerCapitalOwner() const;	// Exposed to Python: the last player whose capital this city was (added by Trait Workshop)
	void setFormerCapitalOwner(PlayerTypes eNewValue);	// added by Trait Workshop
	bool isFormerForeignCapital() const;	// Exposed to Python: the capital of a player other than the owner (added by Trait Workshop)
	bool isAcquiredByConquest() const;	// Exposed to Python: the owner took the city by conquest (added by Trait Workshop)
	bool isConqueredForeignCity() const;	// added by Trait Workshop: the same, and the owner did not found it
	void setAcquiredByConquest(bool bNewValue);	// added by Trait Workshop
	bool isCededBy(PlayerTypes ePlayer) const;	// Exposed to Python: the player gave the city away (JustWar of the traits, added by Trait Workshop, CvJustWar.cpp)
	void setCededBy(PlayerTypes ePlayer, bool bNewValue);	// added by Trait Workshop

	CultureLevelTypes getCultureLevel() const;														// Exposed to Python
	int getCultureRange() const;																// Exposed to Python: how far the borders reach (added by Trait Workshop)
	void updateCultureRange(bool bUpdatePlotGroups);										// added by Trait Workshop
	int getExtraCultureLevel() const;														// Exposed to Python: ExtraCultureLevels of the traits (added by Trait Workshop, CvCultureVictory.cpp)
	int getExtraCultureThreshold() const;													// added by Trait Workshop
	CvWString getCultureLevelName() const;													// Exposed to Python (added by Trait Workshop)
	void updateExtraCultureLevel(bool bUpdatePlotGroups);									// added by Trait Workshop
	void initWiderBorderCulture(bool bBumpUnits);										// iCultureRangeChange of the traits at the founding (added by Trait Workshop)
	void changeCultureRangeCitiesAround(const CvPlot* pCenter, int iChange);				// added by Trait Workshop: the culture range counted around pCenter
	void getFollowedBorderPlots(std::vector<CvPlot*>& apPlots) const;						// added by Trait Workshop: Borders/Follow of the traits
	void doFollowedBorderCulture(bool bUpdate, PlayerTypes ePlayer, int iCultureRate);	// added by Trait Workshop
	int getTradeRouteCultureTimes100() const;											// added by Trait Workshop: iTradeRouteCulturePercent of the traits
	void doTradeRouteCulture();															// added by Trait Workshop
	int getTradeRouteCultureIncomeTimes100() const;										// added by Trait Workshop: iTradeRouteCultureToCapitalPercent of the traits
	int getCultureIncomeTimes100() const;													// Exposed to Python: the culture a turn, with it (added by Trait Workshop)
	void receiveTradeCulture(PlayerTypes ePlayer, int iCultureTimes100);					// added by Trait Workshop
	bool isTradeRoutePossible(const CvCity* pCity) const;									// added by Trait Workshop
	void preferTradeCities();															// added by Trait Workshop: IncomingTradeRoutes/bPreferred of the traits
	int calculateReligionSpread(ReligionTypes eReligion);							// added by Trait Workshop (out of doReligion)
	void doNaturalSpread();																// added by Trait Workshop: Religion/NaturalSpread of the traits
	int getCultureThreshold() const;																	// Exposed to Python
	static int getCultureThreshold(CultureLevelTypes eLevel);
	void setCultureLevel(CultureLevelTypes eNewValue, bool bUpdatePlotGroups);
	void updateCultureLevel(bool bUpdatePlotGroups);
	CultureLevelTypes calculateCultureLevel() const;	// added by Trait Workshop (out of updateCultureLevel)

	int getSeaPlotYield(YieldTypes eIndex) const;																// Exposed to Python
	void changeSeaPlotYield(YieldTypes eIndex, int iChange);

	int getRiverPlotYield(YieldTypes eIndex) const;																// Exposed to Python
	void changeRiverPlotYield(YieldTypes eIndex, int iChange);
	int getFeaturePlotYield(FeatureTypes eFeature, YieldTypes eYield) const;	// Exposed to Python (added by Trait Workshop): FeatureYieldChanges of the buildings

	int getBaseYieldRate(YieldTypes eIndex) const;															// Exposed to Python
	int getBaseYieldRateModifier(YieldTypes eIndex, int iExtra = 0) const;			// Exposed to Python
	int getYieldRate(YieldTypes eIndex) const;												// Exposed to Python
	void setBaseYieldRate(YieldTypes eIndex, int iNewValue);												// Exposed to Python
	void changeBaseYieldRate(YieldTypes eIndex, int iChange);												// Exposed to Python

	int getYieldRateModifier(YieldTypes eIndex) const;													// Exposed to Python
	void changeYieldRateModifier(YieldTypes eIndex, int iChange);

	int getPowerYieldRateModifier(YieldTypes eIndex) const;											// Exposed to Python 
	void changePowerYieldRateModifier(YieldTypes eIndex, int iChange);

	int getBonusYieldRateModifier(YieldTypes eIndex) const;											// Exposed to Python 
	void changeBonusYieldRateModifier(YieldTypes eIndex, int iChange);

	int getTradeYield(YieldTypes eIndex) const;																	// Exposed to Python
	int totalTradeModifier(CvCity* pOtherCity = NULL) const;																							// Exposed to Python
	int getPopulationTradeModifier() const;
	int getPeaceTradeModifier(TeamTypes eTeam) const;
	int getBaseTradeProfit(CvCity* pCity) const;
	int calculateTradeProfit(CvCity* pCity) const;															// Exposed to Python
	int calculateTradeYield(YieldTypes eIndex, int iTradeProfit) const;					// Exposed to Python
	void setTradeYield(YieldTypes eIndex, int iNewValue);

	int getExtraSpecialistYield(YieldTypes eIndex) const;																				// Exposed to Python
	int getExtraSpecialistYield(YieldTypes eIndex, SpecialistTypes eSpecialist) const;					// Exposed to Python
	void updateExtraSpecialistYield(YieldTypes eYield);
	void updateExtraSpecialistYield();

	int getCommerceRate(CommerceTypes eIndex) const;									// Exposed to Python
	int getCommerceRateTimes100(CommerceTypes eIndex) const;									// Exposed to Python
	int getCommerceFromPercent(CommerceTypes eIndex, int iYieldRate) const;			// Exposed to Python
	int getBaseCommerceRate(CommerceTypes eIndex) const;												// Exposed to Python
	int getBaseCommerceRateTimes100(CommerceTypes eIndex) const;												// Exposed to Python
	int getSpecialistTypeExtraCommerce(CommerceTypes eIndex) const;	// added by Trait Workshop
	int getTotalCommerceRateModifier(CommerceTypes eIndex) const;								// Exposed to Python
	void updateCommerce(CommerceTypes eIndex);
	void updateCommerce();

	int getProductionToCommerceModifier(CommerceTypes eIndex) const;						// Exposed to Python
	void changeProductionToCommerceModifier(CommerceTypes eIndex, int iChange);

	int getBuildingCommerce(CommerceTypes eIndex) const;																				// Exposed to Python
	int getBuildingCommerceByBuilding(CommerceTypes eIndex, BuildingTypes eBuilding) const;			// Exposed to Python
	int getNumErasSinceBuilt(BuildingTypes eBuilding) const;	// Exposed to Python (added by Trait Workshop)
	int getBuildingEraCommerce(BuildingTypes eBuilding, CommerceTypes eCommerce) const;	// BuildingEraChanges of the traits (added by Trait Workshop)
	int getBuildingEraYield(BuildingTypes eBuilding, YieldTypes eYield) const;	// BuildingEraChanges of the traits (added by Trait Workshop)
	bool isDynamicYieldBuilding(BuildingTypes eBuilding) const;	// added by Trait Workshop
	void updateBuildingCommerce();

	int getSpecialistCommerce(CommerceTypes eIndex) const;											// Exposed to Python
	void changeSpecialistCommerce(CommerceTypes eIndex, int iChange);			// Exposed to Python

	int getReligionCommerce(CommerceTypes eIndex) const;																				// Exposed to Python
	int getReligionCommerceByReligion(CommerceTypes eIndex, ReligionTypes eReligion) const;			// Exposed to Python
	void updateReligionCommerce(CommerceTypes eIndex);
	void updateReligionCommerce();

	void setCorporationYield(YieldTypes eIndex, int iNewValue);
	int getCorporationCommerce(CommerceTypes eIndex) const;																				// Exposed to Python
	int getCorporationCommerceByCorporation(CommerceTypes eIndex, CorporationTypes eCorporation) const;			// Exposed to Python
	int getCorporationYield(YieldTypes eIndex) const;																				// Exposed to Python
	int getCorporationYieldByCorporation(YieldTypes eIndex, CorporationTypes eCorporation) const;			// Exposed to Python
	void updateCorporation();
	void updateCorporationCommerce(CommerceTypes eIndex);
	void updateCorporationYield(YieldTypes eIndex);
	void updateCorporationBonus();

	// BonusCountYields of the traits (added by Trait Workshop): base yields for each copy of the bonuses of the city
	int getBonusCountYield(YieldTypes eIndex) const;
	void updateBonusCountYields();

	int getCommerceRateModifier(CommerceTypes eIndex) const;										// Exposed to Python
	void changeCommerceRateModifier(CommerceTypes eIndex, int iChange);

	int getCommerceHappinessPer(CommerceTypes eIndex) const;										// Exposed to Python
	int getCommerceHappinessByType(CommerceTypes eIndex) const;									// Exposed to Python
	int getCommerceHappiness() const;																						// Exposed to Python
	void changeCommerceHappinessPer(CommerceTypes eIndex, int iChange);

	int getDomainFreeExperience(DomainTypes eIndex) const;											// Exposed to Python
	void changeDomainFreeExperience(DomainTypes eIndex, int iChange);

	int getDomainProductionModifier(DomainTypes eIndex) const;									// Exposed to Python
	void changeDomainProductionModifier(DomainTypes eIndex, int iChange);

	int getCulture(PlayerTypes eIndex) const;													// Exposed to Python
	int getCultureTimes100(PlayerTypes eIndex) const;													// Exposed to Python
	int countTotalCultureTimes100() const;																							// Exposed to Python
	PlayerTypes findHighestCulture() const;																			// Exposed to Python
	int calculateCulturePercent(PlayerTypes eIndex) const;											// Exposed to Python
	int calculateTeamCulturePercent(TeamTypes eIndex) const;										// Exposed to Python
	void setCulture(PlayerTypes eIndex, int iNewValue, bool bPlots, bool bUpdatePlotGroups);			// Exposed to Python
	void setCultureTimes100(PlayerTypes eIndex, int iNewValue, bool bPlots, bool bUpdatePlotGroups);			// Exposed to Python
	void changeCulture(PlayerTypes eIndex, int iChange, bool bPlots, bool bUpdatePlotGroups);		// Exposed to Python
	void changeCultureTimes100(PlayerTypes eIndex, int iChange, bool bPlots, bool bUpdatePlotGroups);		// Exposed to Python

	int getNumRevolts(PlayerTypes eIndex) const;
	void changeNumRevolts(PlayerTypes eIndex, int iChange);
	int getRevoltTestProbability(PlayerTypes eCulturalOwner = NO_PLAYER) const;	// eCulturalOwner added by Trait Workshop

	bool isTradeRoute(PlayerTypes eIndex) const;																	// Exposed to Python
	void setTradeRoute(PlayerTypes eIndex, bool bNewValue);

	bool isEverOwned(PlayerTypes eIndex) const;																		// Exposed to Python
	void setEverOwned(PlayerTypes eIndex, bool bNewValue);

	DllExport bool isRevealed(TeamTypes eIndex, bool bDebug) const;								// Exposed to Python
	void setRevealed(TeamTypes eIndex, bool bNewValue);											// Exposed to Python

	bool getEspionageVisibility(TeamTypes eTeam) const;								// Exposed to Python
	void setEspionageVisibility(TeamTypes eTeam, bool bVisible, bool bUpdatePlotGroups);
	void updateEspionageVisibility(bool bUpdatePlotGroups);

	DllExport const CvWString getName(uint uiForm = 0) const;								// Exposed to Python
	DllExport const wchar* getNameKey() const;															// Exposed to Python
	void setName(const wchar* szNewValue, bool bFound = false);		// Exposed to Python
	void doFoundMessage();

	// Script data needs to be a narrow string for pickling in Python
	std::string getScriptData() const;																						// Exposed to Python
	void setScriptData(std::string szNewValue);															// Exposed to Python

	int getFreeBonus(BonusTypes eIndex) const;																		// Exposed to Python
	void changeFreeBonus(BonusTypes eIndex, int iChange);																		// Exposed to Python
	// Transform of the improvements (added by Trait Workshop): bonuses the city absorbed from transformed improvements, part of getFreeBonus
	int getAbsorbedBonus(BonusTypes eIndex) const;	// Exposed to Python
	void changeAbsorbedBonus(BonusTypes eIndex, int iChange);

	int getNumBonuses(BonusTypes eIndex) const;																		// Exposed to Python
	bool hasBonus(BonusTypes eIndex) const;															// Exposed to Python
	int getBonusEffectCount(BonusTypes eIndex) const;	// added by Trait Workshop
	int getBonusCommerceRateModifier(CommerceTypes eIndex) const;	// added by Trait Workshop
	int getBonusGreatPeopleRateModifier() const;	// added by Trait Workshop
	void processBonusPresence(BonusTypes eBonus, int iChange);	// added by Trait Workshop
	void changeNumBonuses(BonusTypes eIndex, int iChange);

	int getNumCorpProducedBonuses(BonusTypes eIndex) const;
	bool isCorporationBonus(BonusTypes eBonus) const;
	bool isActiveCorporation(CorporationTypes eCorporation) const;

	int getBuildingProduction(BuildingTypes eIndex) const;							// Exposed to Python
	void setBuildingProduction(BuildingTypes eIndex, int iNewValue);				// Exposed to Python
	void changeBuildingProduction(BuildingTypes eIndex, int iChange);				// Exposed to Python

	int getBuildingProductionTime(BuildingTypes eIndex) const;										// Exposed to Python
	void setBuildingProductionTime(BuildingTypes eIndex, int iNewValue);		// Exposed to Python
	void changeBuildingProductionTime(BuildingTypes eIndex, int iChange);		// Exposed to Python

	int getProjectProduction(ProjectTypes eIndex) const;								// Exposed to Python
	void setProjectProduction(ProjectTypes eIndex, int iNewValue);					// Exposed to Python
	void changeProjectProduction(ProjectTypes eIndex, int iChange);					// Exposed to Python

	int getBuildingOriginalOwner(BuildingTypes eIndex) const;											// Exposed to Python
	int getBuildingOriginalTime(BuildingTypes eIndex) const;											// Exposed to Python

	int getUnitProduction(UnitTypes eIndex) const;											// Exposed to Python
	void setUnitProduction(UnitTypes eIndex, int iNewValue);								// Exposed to Python
	void changeUnitProduction(UnitTypes eIndex, int iChange);								// Exposed to Python

	int getUnitProductionTime(UnitTypes eIndex) const;														// Exposed to Python
	void setUnitProductionTime(UnitTypes eIndex, int iNewValue);						// Exposed to Python
	void changeUnitProductionTime(UnitTypes eIndex, int iChange);						// Exposed to Python

	int getGreatPeopleUnitRate(UnitTypes eIndex) const;														// Exposed to Python
	void setGreatPeopleUnitRate(UnitTypes eIndex, int iNewValue);
	void changeGreatPeopleUnitRate(UnitTypes eIndex, int iChange);

	int getGreatPeopleUnitProgress(UnitTypes eIndex) const;							// Exposed to Python
	void setGreatPeopleUnitProgress(UnitTypes eIndex, int iNewValue);				// Exposed to Python
	void changeGreatPeopleUnitProgress(UnitTypes eIndex, int iChange);			// Exposed to Python

	int getSpecialistCount(SpecialistTypes eIndex) const;								// Exposed to Python
	void setSpecialistCount(SpecialistTypes eIndex, int iNewValue);
	void changeSpecialistCount(SpecialistTypes eIndex, int iChange);
	void alterSpecialistCount(SpecialistTypes eIndex, int iChange);					// Exposed to Python

	int getMaxSpecialistCount(SpecialistTypes eIndex) const;						// Exposed to Python
	bool isSpecialistValid(SpecialistTypes eIndex, int iExtra = 0) const;					// Exposed to Python
	void changeMaxSpecialistCount(SpecialistTypes eIndex, int iChange);

	int getForceSpecialistCount(SpecialistTypes eIndex) const;					// Exposed to Python
	bool isSpecialistForced() const;																							// Exposed to Python
	void setForceSpecialistCount(SpecialistTypes eIndex, int iNewValue);		// Exposed to Python
	void changeForceSpecialistCount(SpecialistTypes eIndex, int iChange);		// Exposed to Python

	int getFreeSpecialistCount(SpecialistTypes eIndex) const;					// Exposed to Python
	void setFreeSpecialistCount(SpecialistTypes eIndex, int iNewValue);			// Exposed to Python
	void changeFreeSpecialistCount(SpecialistTypes eIndex, int iChange);		// Exposed to Python
	bool hasPrereqAndSettledSpecialists(BuildingTypes eBuilding) const;	// added by Trait Workshop
	bool hasPrereqOrSettledSpecialists(BuildingTypes eBuilding) const;	// added by Trait Workshop
	bool canUnsettleGreatPerson(SpecialistTypes eSpecialist) const;	// Exposed to Python, added by Trait Workshop
	bool unsettleGreatPerson(SpecialistTypes eSpecialist);	// Exposed to Python, added by Trait Workshop
	int getTotalGreatPeopleUnitProgress() const;	// Exposed to Python, added by Trait Workshop
	int getGreatPeopleHurryPoints() const;	// Exposed to Python, added by Trait Workshop
	int getGreatPeopleHurryCost() const;	// Exposed to Python, added by Trait Workshop
	const char* getGreatPeopleHurryDenial() const;	// added by Trait Workshop
	bool canHurryGreatPeople() const;	// Exposed to Python, added by Trait Workshop
	bool hurryGreatPeople();	// Exposed to Python, added by Trait Workshop
	UnitTypes chooseGreatPeopleUnit();	// added by Trait Workshop
	void createGreatPeopleFromProgress(UnitTypes eGreatPersonUnit);	// added by Trait Workshop
	void doGreatPeopleBirth();	// added by Trait Workshop
	bool isCompetingCorporation(CorporationTypes eCorporation1, CorporationTypes eCorporation2) const;	// added by Trait Workshop: bNoCorporationCompetition of the traits of the owner
	int getRuleValue(TraitRuleTypes eRule) const;	// added by Trait Workshop: RuleChanges of the traits of the owner (CvRuleChanges.cpp)
	int getMaxDefenseDamage() const;	// added by Trait Workshop
	CvCity* getGreatPeoplePoolCity() const;	// added by Trait Workshop: iGreatPeopleToCapitalPercent of the traits (CvGreatPeople.cpp)
	int getGreatPeoplePoolProgress() const;	// Exposed to Python, added by Trait Workshop
	int getGreatPeopleBarRate() const;	// Exposed to Python, added by Trait Workshop
	bool doGreatPeoplePool();	// added by Trait Workshop
	bool hasPrereqOrBuildingClasses(BuildingTypes eBuilding) const;	// added by Trait Workshop
	bool hasBuildingOfClass(BuildingClassTypes eBuildingClass) const;	// added by Trait Workshop: also the uniques of bStackUniques
	bool hasOtherBuildingOfClass(BuildingTypes eBuilding) const;	// added by Trait Workshop
	bool hasPrereqNotInCityBuildingClasses(BuildingTypes eBuilding) const;	// added by Trait Workshop
	bool hasPrereqOrTerrains(const std::vector<int>& aiTerrains) const;	// added by Trait Workshop
	bool hasPrereqOrFeatures(const std::vector<int>& aiFeatures) const;	// added by Trait Workshop
	bool hasPrereqOrImprovements(const std::vector<int>& aiImprovements) const;	// added by Trait Workshop
	bool hasPrereqRawVicinityBonuses(const std::vector<int>& aiBonuses) const;	// added by Trait Workshop
	bool hasPrereqVicinityBonuses(const std::vector<int>& aiBonuses) const;	// added by Trait Workshop
	bool hasVicinityBonus(BonusTypes eBonus) const;	// added by Trait Workshop
	bool hasCityPrereqs(UnitTypes eUnit, bool bContinue, bool bTestVisible) const;	// added by Trait Workshop
	int getAddedFreeSpecialistCount(SpecialistTypes eIndex) const;		// Exposed to Python

	int getImprovementFreeSpecialists(ImprovementTypes eIndex) const;			// Exposed to Python
	void changeImprovementFreeSpecialists(ImprovementTypes eIndex, int iChange);		// Exposed to Python

	int getReligionInfluence(ReligionTypes eIndex) const;													// Exposed to Python
	void changeReligionInfluence(ReligionTypes eIndex, int iChange);				// Exposed to Python

	int getCurrentStateReligionHappiness() const;																	// Exposed to Python
	int getStateReligionHappiness(ReligionTypes eIndex) const;										// Exposed to Python
	void changeStateReligionHappiness(ReligionTypes eIndex, int iChange);		// Exposed to Python

	int getUnitCombatFreeExperience(UnitCombatTypes eIndex) const;								// Exposed to Python
	void changeUnitCombatFreeExperience(UnitCombatTypes eIndex, int iChange);

	int getFreePromotionCount(PromotionTypes eIndex) const;												// Exposed to Python
	bool isFreePromotion(PromotionTypes eIndex) const;														// Exposed to Python
	void changeFreePromotionCount(PromotionTypes eIndex, int iChange);

	int getSpecialistFreeExperience() const;								// Exposed to Python
	void changeSpecialistFreeExperience(int iChange);

	int getEspionageDefenseModifier() const;										// Exposed to Python
	void changeEspionageDefenseModifier(int iChange);

	bool isWorkingPlot(int iIndex) const;													// Exposed to Python
	bool isWorkingPlot(const CvPlot* pPlot) const;													// Exposed to Python
	void setWorkingPlot(int iIndex, bool bNewValue);
	void setWorkingPlot(CvPlot* pPlot, bool bNewValue);
	void alterWorkingPlot(int iIndex);																			// Exposed to Python

	int getNumRealBuilding(BuildingTypes eIndex) const;														// Exposed to Python
	void setNumRealBuilding(BuildingTypes eIndex, int iNewValue);		// Exposed to Python
	void setNumRealBuildingTimed(BuildingTypes eIndex, int iNewValue, bool bFirst, PlayerTypes eOriginalOwner, int iOriginalTime);

	bool isValidBuildingLocation(BuildingTypes eIndex) const;

	int getNumFreeBuilding(BuildingTypes eIndex) const;															// Exposed to Python
	void setNumFreeBuilding(BuildingTypes eIndex, int iNewValue);

	bool isHasReligion(ReligionTypes eIndex) const;
	void setHasReligion(ReligionTypes eIndex, bool bNewValue, bool bAnnounce, bool bArrows = true);

	bool isHasCorporation(CorporationTypes eIndex) const;
	void setHasCorporation(CorporationTypes eIndex, bool bNewValue, bool bAnnounce, bool bArrows = true, bool bKeepCompeting = false);	// bKeepCompeting: added by Trait Workshop

	CvCity* getTradeCity(int iIndex) const;																				// Exposed to Python
	int getTradeRoutes() const;																										// Exposed to Python
	void clearTradeRoutes();
	void updateTradeRoutes();

	void clearOrderQueue();																														// Exposed to Python
	void pushOrder(OrderTypes eOrder, int iData1, int iData2, bool bSave, bool bPop, bool bAppend, bool bForce = false);		// Exposed to Python
	void popOrder(int iNum, bool bFinish = false, bool bChoose = false);		// Exposed to Python
	void startHeadOrder();
	void stopHeadOrder();
	int getOrderQueueLength();																		// Exposed to Python
	OrderData* getOrderFromQueue(int iIndex);											// Exposed to Python
	CLLNode<OrderData>* nextOrderQueueNode(CLLNode<OrderData>* pNode) const;
	CLLNode<OrderData>* headOrderQueueNode() const;
	DllExport int getNumOrdersQueued() const;
	DllExport OrderData getOrderData(int iIndex) const;

	// fill the kVisible array with buildings that you want shown in city, as well as the number of generics
	// This function is called whenever CvCity::setLayoutDirty() is called
	DllExport void getVisibleBuildings(std::list<BuildingTypes>& kVisible, int& iNumGenerics);
	
	// Fill the kEffectNames array with references to effects in the CIV4EffectInfos.xml to have a
	// city play a given set of effects. This is called whenever the interface updates the city billboard
	// or when the zoom level changes
	DllExport void getVisibleEffects(ZoomLevelTypes eCurrentZoom, std::vector<const TCHAR*>& kEffectNames);


	// Billboard appearance controls
	DllExport void getCityBillboardSizeIconColors(NiColorA& kDotColor, NiColorA& kTextColor) const;
	DllExport const TCHAR* getCityBillboardProductionIcon() const;
	DllExport bool getFoodBarPercentages(std::vector<float>& afPercentages) const;
	DllExport bool getProductionBarPercentages(std::vector<float>& afPercentages) const;
	DllExport NiColorA getBarBackgroundColor() const;
	DllExport bool isStarCity() const;
	
	// Exposed to Python
	DllExport void setWallOverridePoints(const std::vector< std::pair<float, float> >& kPoints); /* points are given in world space ... i.e. PlotXToPointX, etc */
	DllExport const std::vector< std::pair<float, float> >& getWallOverridePoints() const;

	int getTriggerValue(EventTriggerTypes eTrigger) const;
	bool canApplyEvent(EventTypes eEvent, const EventTriggeredData& kTriggeredData) const;
	void applyEvent(EventTypes eEvent, const EventTriggeredData& kTriggeredData, bool bClear);
	bool isEventOccured(EventTypes eEvent) const;
	void setEventOccured(EventTypes eEvent, bool bOccured);

	int getBuildingYieldChange(BuildingClassTypes eBuildingClass, YieldTypes eYield) const;           // Exposed to Python
	void setBuildingYieldChange(BuildingClassTypes eBuildingClass, YieldTypes eYield, int iChange);          // Exposed to Python
	void changeBuildingYieldChange(BuildingClassTypes eBuildingClass, YieldTypes eYield, int iChange);
	int getBuildingCommerceChange(BuildingClassTypes eBuildingClass, CommerceTypes eCommerce) const;           // Exposed to Python
	void setBuildingCommerceChange(BuildingClassTypes eBuildingClass, CommerceTypes eCommerce, int iChange);          // Exposed to Python
	void changeBuildingCommerceChange(BuildingClassTypes eBuildingClass, CommerceTypes eCommerce, int iChange);
	int getBuildingHappyChange(BuildingClassTypes eBuildingClass) const;           // Exposed to Python
	void setBuildingHappyChange(BuildingClassTypes eBuildingClass, int iChange);          // Exposed to Python
	int getBuildingHealthChange(BuildingClassTypes eBuildingClass) const;           // Exposed to Python
	void setBuildingHealthChange(BuildingClassTypes eBuildingClass, int iChange);          // Exposed to Python

	PlayerTypes getLiberationPlayer(bool bConquest) const;   // Exposed to Python
	PlayerTypes getNearestColony() const;	// added by Trait Workshop: SplitEmpire of the traits (CvSplitEmpire.cpp)
	void liberate(bool bConquest);    // Exposed to Python

	void changeNoBonusCount(BonusTypes eBonus, int iChange);   // Exposed to Python
	int getNoBonusCount(BonusTypes eBonus) const;
	bool isNoBonus(BonusTypes eBonus) const;   // Exposed to Python

	bool isAutoRaze() const;

	DllExport int getMusicScriptId() const;
	DllExport int getSoundscapeScriptId() const;
	DllExport void cheat(bool bCtrl, bool bAlt, bool bShift);

	DllExport void getBuildQueue(std::vector<std::string>& astrQueue) const;

	void read(FDataStreamBase* pStream);
	void write(FDataStreamBase* pStream);

	// added by Trait Workshop: the initialization of the data of the mod (CvSaveBlocks.cpp)
	void constructTraitWorkshop();
	void destructTraitWorkshop();
	void resetTraitWorkshop(bool bConstructorCall);
	void uninitTraitWorkshop();
	// added by Trait Workshop: the data of the mod at the end of the save (CvSaveBlocks.cpp), and the saves of BtS and of
	// Trait Workshop before 3.0 (CvSaveLegacy.cpp)
	void readTraitWorkshop(FDataStreamBase* pStream);
	void writeTraitWorkshop(FDataStreamBase* pStream);
	void readLegacy(FDataStreamBase* pStream, uint uiFlag);

	virtual void AI_init() = 0;
	virtual void AI_reset() = 0;
	virtual void AI_doTurn() = 0;
	virtual void AI_assignWorkingPlots() = 0;
	virtual void AI_updateAssignWork() = 0;
	virtual bool AI_avoidGrowth() = 0;											// Exposed to Python
	virtual int AI_specialistValue(SpecialistTypes eSpecialist, bool bAvoidGrowth, bool bRemove) = 0;
	virtual void AI_chooseProduction() = 0;
	virtual UnitTypes AI_bestUnit(bool bAsync = false, AdvisorTypes eIgnoreAdvisor = NO_ADVISOR, UnitAITypes* peBestUnitAI = NULL) = 0;
	virtual UnitTypes AI_bestUnitAI(UnitAITypes eUnitAI, bool bAsync = false, AdvisorTypes eIgnoreAdvisor = NO_ADVISOR) = 0;
	virtual BuildingTypes AI_bestBuilding(int iFocusFlags = 0, int iMaxTurns = MAX_INT, bool bAsync = false, AdvisorTypes eIgnoreAdvisor = NO_ADVISOR) = 0;
	virtual int AI_buildingValue(BuildingTypes eBuilding, int iFocusFlags = 0) = 0;
	virtual int AI_projectValue(ProjectTypes eProject) = 0;
	virtual int AI_neededSeaWorkers() = 0;
	virtual bool AI_isDefended(int iExtra = 0) = 0;
	virtual bool AI_isAirDefended(int iExtra = 0) = 0;
	virtual bool AI_isDanger() = 0;
	virtual int AI_neededDefenders() = 0;
	virtual int AI_neededAirDefenders() = 0;
	virtual int AI_minDefenders() = 0;
	virtual bool AI_isEmphasizeAvoidGrowth() = 0;
	virtual bool AI_isAssignWorkDirty() = 0;
	virtual CvCity* AI_getRouteToCity() const = 0;
	virtual void AI_setAssignWorkDirty(bool bNewValue) = 0;
	virtual bool AI_isChooseProductionDirty() = 0;
	virtual void AI_setChooseProductionDirty(bool bNewValue) = 0;
	virtual bool AI_isEmphasize(EmphasizeTypes eIndex) = 0;											// Exposed to Python
	virtual void AI_setEmphasize(EmphasizeTypes eIndex, bool bNewValue) = 0;
	virtual int AI_getBestBuildValue(int iIndex) = 0;
	virtual int AI_totalBestBuildValue(CvArea* pArea) = 0;
	virtual int AI_countBestBuilds(CvArea* pArea) = 0;													// Exposed to Python
	virtual BuildTypes AI_getBestBuild(int iIndex) = 0;
	virtual void AI_updateBestBuild() = 0;
	virtual int AI_cityValue() const = 0;
	virtual int AI_clearFeatureValue(int iIndex) = 0;

	virtual int AI_calculateCulturePressure(bool bGreatWork = false) = 0;
	virtual int AI_calculateWaterWorldPercent() = 0;
	virtual int AI_countNumBonuses(BonusTypes eBonus, bool bIncludeOurs, bool bIncludeNeutral, int iOtherCultureThreshold, bool bLand = true, bool bWater = true) = 0;
	virtual int AI_yieldMultiplier(YieldTypes eYield) = 0;
	virtual int AI_playerCloseness(PlayerTypes eIndex, int iMaxDistance = 7) = 0;
	virtual int AI_cityThreat(bool bDangerPercent = false) = 0;
	virtual BuildingTypes AI_bestAdvancedStartBuilding(int iPass) = 0;
	
	virtual int AI_getWorkersHave() = 0;
	virtual int AI_getWorkersNeeded() = 0;
	virtual void AI_changeWorkersHave(int iChange) = 0;

	bool hasShrine(ReligionTypes eReligion);
	void processVoteSourceBonus(VoteSourceTypes eVoteSource, bool bActive);

	void invalidatePopulationRankCache();
	void invalidateYieldRankCache(YieldTypes eYield = NO_YIELD);
	void invalidateCommerceRankCache(CommerceTypes eCommerce = NO_COMMERCE);

	int getBestYieldAvailable(YieldTypes eYield) const;

protected:

	int m_iID;
	int m_iX;
	int m_iY;
	int m_iRallyX;
	int m_iRallyY;
	int m_iGameTurnFounded;
	int m_iGameTurnAcquired;
	int m_iPopulation;
	int m_iPlotRadius;
	int m_iHighestPopulation;
	int m_iWorkingPopulation;
	int m_iSpecialistPopulation;
	int m_iNumGreatPeople;
	int m_iBaseGreatPeopleRate;
	int m_iGreatPeopleRateModifier;
	int m_iGreatPeopleProgress;
	int m_iNumWorldWonders;
	int m_iNumTeamWonders;
	int m_iNumNationalWonders;
	int m_iNumBuildings;
	int m_iGovernmentCenterCount;
	int m_iMaintenance;
	int m_iMaintenanceModifier;
	int m_iWarWearinessModifier;
	int m_iHurryAngerModifier;
	int m_iHealRate;
	int m_iEspionageHealthCounter;
	int m_iEspionageHappinessCounter;
	int m_iFreshWaterGoodHealth;
	int m_iFreshWaterBadHealth;
	int m_iFeatureGoodHealth;
	int m_iFeatureBadHealth;
	int m_iBuildingGoodHealth;
	int m_iBuildingBadHealth;
	int m_iPowerGoodHealth;
	int m_iPowerBadHealth;
	int m_iBonusGoodHealth;
	int m_iBonusBadHealth;
	int m_iHurryAngerTimer;
	int m_iConscriptAngerTimer;
	int m_iDefyResolutionAngerTimer;
	int m_iHappinessTimer;
	int m_iMilitaryHappinessUnits;
	int m_iBuildingGoodHappiness;
	int m_iBuildingBadHappiness;
	int m_iExtraBuildingGoodHappiness;
	int m_iExtraBuildingBadHappiness;
	int m_iExtraBuildingGoodHealth;
	int m_iExtraBuildingBadHealth;
	int m_iFeatureGoodHappiness;
	int m_iFeatureBadHappiness;
	int m_iBonusGoodHappiness;
	int m_iBonusBadHappiness;
	int m_iReligionGoodHappiness;
	int m_iReligionBadHappiness;
	int m_iExtraHappiness;
	int m_iExtraHealth;
	int m_iNoUnhappinessCount;
	int m_iNoUnhealthyPopulationCount;
	int m_iBuildingOnlyHealthyCount;
	int m_iFood;
	int m_iFoodKept;
	int m_iMaxFoodKeptPercent;
	int m_iOverflowProduction;
	int m_iFeatureProduction;
	int m_iImprovementProduction;	// added by Trait Workshop
	int m_iMilitaryProductionModifier;
	int m_iSpaceProductionModifier;
	int m_iExtraTradeRoutes;
	int m_iTradeRouteModifier;
	int m_iForeignTradeRouteModifier;
	int m_iBuildingDefense;
	int m_iBuildingBombardDefense;
	int m_iFreeExperience;
	int m_iCurrAirlift;
	int m_iMaxAirlift;
	int m_iAirModifier;
	int m_iAirUnitCapacity;
	int m_iNukeModifier;
	int m_iFreeSpecialist;
	int m_iPowerCount;
	int m_iDirtyPowerCount;
	int m_iDefenseDamage;
	int m_iLastDefenseDamage;
	int m_iOccupationTimer;
	int m_iCultureUpdateTimer;
	int m_iCitySizeBoost;
	int m_iSpecialistFreeExperience;
	int m_iEspionageDefenseModifier;

	bool m_bNeverLost;
	bool m_bBombarded;
	bool m_bDrafted;
	bool m_bAirliftTargeted;
	bool m_bWeLoveTheKingDay;
	bool m_bCitizensAutomated;
	bool m_bProductionAutomated;
	bool m_bWallOverride;
	bool m_bInfoDirty;
	bool m_bLayoutDirty;
	bool m_bPlundered;
/************************************************************************************************/
/* UNOFFICIAL_PATCH                       12/07/09                         denev & jdog5000     */
/*                                                                                              */
/* Bugfix                                                                                       */
/************************************************************************************************/
	bool m_bPopProductionProcess;
/************************************************************************************************/
/* UNOFFICIAL_PATCH                        END                                                  */
/************************************************************************************************/

	PlayerTypes m_eOwner;
	PlayerTypes m_ePreviousOwner;
	PlayerTypes m_eOriginalOwner;
	PlayerTypes m_eFormerCapitalOwner;	// the last player that had this city as its capital, NO_PLAYER if none (added by Trait Workshop)
	bool m_bAcquiredByConquest;	// the owner took the city by conquest (Liberation of the traits, added by Trait Workshop)
	bool m_abCededBy[MAX_PLAYERS];	// the players that gave the city away and have not had it since (JustWar of the traits, added by Trait Workshop)
	int m_iAqueductSourceX;	// the source of the long aqueduct, INVALID_PLOT_COORD if none (LongAqueduct of the traits, added by Trait Workshop)
	int m_iAqueductSourceY;	// added by Trait Workshop
	bool m_bAqueductFreshWater;	// the plots count the long aqueduct as fresh water (added by Trait Workshop)
	int m_iFreshWaterEffect;	// the fresh water of the CityEffects of the traits: 1 the city plot, 2 the plots around it, too (added by Trait Workshop)
	int m_iProductionTarget;	// ProductionTransfer of the processes: the ID of the city that receives, -1 for none (added by Trait Workshop)
	int m_iSharedFood;	// FoodSharing of the traits, only while the cities of the owner grow (added by Trait Workshop, not saved)
	bool m_bSharedFoodFixed;
	bool m_bSharedFoodWanted;	// FoodSharing: another citizen would be angry, and another city can use the food (added by Trait Workshop)
	PlayerTypes m_eBesieger;	// Siege of the traits (added by Trait Workshop): the player that besieges the city
	int m_iSiegeTurns;	// added by Trait Workshop: the turns with an empty store in the siege
	CultureLevelTypes m_eCultureLevel;
	int m_iCultureRange;	// the culture level with iCultureRangeChange of the owner, as counted in the plots (added by Trait Workshop)
	CvActionRecordList m_kActionRecords;	// the counts of the Actions of the buildings in the city (added by Trait Workshop)
	BuildingTypes m_eRevealedWonderProduction;	// the world wonder of the production at the last check, not saved (bRevealWonderProduction, added by Trait Workshop)
	UnitTypes m_eHurriedUnit;	// the unit hurried this turn and how, for HurryUnitExperiences of the traits (added by Trait Workshop)
	HurryTypes m_eHurriedUnitHurry;

	int* m_aiSeaPlotYield;
	int* m_aiRiverPlotYield;
	int* m_aiAngryYield;		// the part of m_aiBaseYieldRate from the changes per angry citizen (added by Trait Workshop)
	int* m_aiUnhealthyYield;	// the part of m_aiBaseYieldRate from the changes per unhealthiness (added by Trait Workshop)
	int* m_aiAngryCommerce;		// the same for the base commerce rates (added by Trait Workshop)
	int* m_aiUnhealthyCommerce;	// the same for the base commerce rates (added by Trait Workshop)
	int* m_aiDynamicBuildingYield;	// the part of m_aiBaseYieldRate from the world wonder and tech changes of buildings (added by Trait Workshop)
	int* m_aiBaseYieldRate;
	int* m_aiYieldRateModifier;
	int* m_aiPowerYieldRateModifier;
	int* m_aiBonusYieldRateModifier;
	int* m_aiTradeYield;
	int* m_aiCorporationYield;
	int m_aiBonusCountYield[NUM_YIELD_TYPES];	// added by Trait Workshop
	int* m_aiExtraSpecialistYield;
	int* m_aiCommerceRate;
	int* m_aiProductionToCommerceModifier;
	int* m_aiBuildingCommerce;
	int* m_aiSpecialistCommerce;
	int* m_aiReligionCommerce;
	int* m_aiCorporationCommerce;
	int* m_aiCommerceRateModifier;
	int* m_aiCommerceHappinessPer;
	int* m_aiDomainFreeExperience;
	int* m_aiDomainProductionModifier;
	int* m_aiCulture;
	int* m_aiNumRevolts;

	bool* m_abEverOwned;
	bool* m_abTradeRoute;
	bool* m_abRevealed;
	bool* m_abEspionageVisibility;

	CvWString m_szName;
	CvString m_szScriptData;

	int* m_paiNoBonus;
	int* m_paiFreeBonus;
	int* m_paiAbsorbedBonus;	// added by Trait Workshop
	int* m_paiNumBonuses;
	int* m_paiNumCorpProducedBonuses;
	int* m_paiProjectProduction;
	int* m_paiBuildingProduction;
	int* m_paiBuildingProductionTime;
	int* m_paiBuildingOriginalOwner;
	int* m_paiBuildingOriginalTime;
	int* m_paiUnitProduction;
	int* m_paiUnitProductionTime;
	int* m_paiGreatPeopleUnitRate;
	int* m_paiGreatPeopleUnitProgress;
	int* m_paiSpecialistCount;
	int* m_paiMaxSpecialistCount;
	int* m_paiBuildingChangeSpecialist;	// the part of m_paiMaxSpecialistCount from the tech changes of buildings (added by Trait Workshop)
	int* m_paiForceSpecialistCount;
	int* m_paiFreeSpecialistCount;
	int* m_paiImprovementFreeSpecialists;
	int* m_paiReligionInfluence;
	int* m_paiStateReligionHappiness;
	int* m_paiUnitCombatFreeExperience;
	int* m_paiFreePromotionCount;
	int* m_paiNumRealBuilding;
	int* m_paiNumFreeBuilding;

	bool* m_pabWorkingPlot;
	bool* m_pabHasReligion;
	bool* m_pabHasCorporation;

	IDInfo* m_paTradeCities;

	mutable CLinkList<OrderData> m_orderQueue;

	std::vector< std::pair < float, float> > m_kWallOverridePoints;

	std::vector<EventTypes> m_aEventsOccured;
	std::vector<BuildingYieldChange> m_aBuildingYieldChange;
	std::vector<BuildingCommerceChange> m_aBuildingCommerceChange;
	BuildingChangeArray m_aBuildingHappyChange;
	BuildingChangeArray m_aBuildingHealthChange;

	// CACHE: cache frequently used values
	mutable int	m_iPopulationRank;
	mutable bool m_bPopulationRankValid;
	int*	m_aiBaseYieldRank;
	bool*	m_abBaseYieldRankValid;
	int*	m_aiYieldRank;
	bool*	m_abYieldRankValid;
	int*	m_aiCommerceRank;
	bool*	m_abCommerceRankValid;

	void doGrowth();
	void doCulture();
	void doPlotCulture(bool bUpdate, PlayerTypes ePlayer, int iCultureRate);
	void doProduction(bool bAllowNoProduction);
	void doDecay();
	void doReligion();
	void doGreatPeople();
	void doMeltdown();
	bool doCheckProduction();

	int getExtraProductionDifference(int iExtra, UnitTypes eUnit) const;
	int getExtraProductionDifference(int iExtra, BuildingTypes eBuilding) const;
	int getExtraProductionDifference(int iExtra, ProjectTypes eProject) const;
	int getExtraProductionDifference(int iExtra, int iModifier) const;
	int getHurryCostModifier(UnitTypes eUnit, bool bIgnoreNew, HurryTypes eHurry = NO_HURRY) const;
	int getHurryCostModifier(BuildingTypes eBuilding, bool bIgnoreNew, HurryTypes eHurry = NO_HURRY) const;
	int getHurryCostModifier(int iBaseModifier, int iProduction, bool bIgnoreNew) const;
	int getHurryCost(bool bExtra, UnitTypes eUnit, bool bIgnoreNew, HurryTypes eHurry = NO_HURRY) const;
	int getHurryCost(bool bExtra, BuildingTypes eBuilding, bool bIgnoreNew, HurryTypes eHurry = NO_HURRY) const;
	int getHurryCost(bool bExtra, int iProductionLeft, int iHurryModifier, int iModifier) const;
	int getHurryPopulation(HurryTypes eHurry, int iHurryCost) const;
	int getHurryGold(HurryTypes eHurry, int iHurryCost) const;
	bool canHurryUnit(HurryTypes eHurry, UnitTypes eUnit, bool bIgnoreNew) const;
	bool canHurryBuilding(HurryTypes eHurry, BuildingTypes eBuilding, bool bIgnoreNew) const;

	virtual bool AI_addBestCitizen(bool bWorkers, bool bSpecialists, int* piBestPlot = NULL, SpecialistTypes* peBestSpecialist = NULL) = 0;
	virtual bool AI_removeWorstCitizen(SpecialistTypes eIgnoreSpecialist = NO_SPECIALIST) = 0;
};

#endif
