#pragma once

// player.h

#ifndef CIV4_PLAYER_H
#define CIV4_PLAYER_H

#include "CvCityAI.h"
#include "CvUnitAI.h"
#include "CvSelectionGroupAI.h"
#include "CvPlotGroup.h"
#include "LinkedList.h"
#include "CvTalkingHeadMessage.h"
#include "CvActions.h"	// added by Trait Workshop: CvActionRecord
#include "CvInfoEvents.h"	// added by Trait Workshop: CivicEventTypes

struct CvPresence;	// added by Trait Workshop
class CvDiploParameters;
class CvPopupInfo;
class CvPopup;	// added by Trait Workshop
class CvEventTriggerInfo;

// HireWar of the traits (added by Trait Workshop, CvWarDiplomacy.cpp): a war that an AI fights for the player. Saved
struct CvHireWar
{
	TraitTypes eTrait;		// the trait with the terms
	TeamTypes eHired;
	TeamTypes eTarget;
	int iStartTurn;
	int iCitiesLeft;		// that still go to the player, -1: all
};

// Marriage of the traits (added by Trait Workshop, CvMarriage.cpp): the player inherits from eSpouse. Saved, also when it is over
struct CvMarriage
{
	TraitTypes eTrait;		// the trait with the terms
	PlayerTypes eSpouse;
	int iStartTurn;
	bool bActive;
	bool bExtinct;			// the capital of eSpouse was conquered: the heir gets everything at the start of its turn
};

// PeaceTribute of the traits (added by Trait Workshop, CvTribute.cpp): what ePayer still pays to the player. Saved
struct CvTribute
{
	TraitTypes eTrait;		// the trait with the terms
	PlayerTypes ePayer;
	int iNextTurn;			// the game turn of the next payment
	int iPaymentsLeft;
};

typedef std::list<CvTalkingHeadMessage> CvMessageQueue;
typedef std::list<CvPopupInfo*> CvPopupQueue;
typedef std::list<CvDiploParameters*> CvDiploQueue;
typedef stdext::hash_map<int, int> CvTurnScoreMap;
typedef stdext::hash_map<EventTypes, EventTriggeredData> CvEventMap;
typedef std::vector< std::pair<UnitCombatTypes, PromotionTypes> > UnitCombatPromotionArray;
typedef std::vector< std::pair<UnitClassTypes, PromotionTypes> > UnitClassPromotionArray;
typedef std::vector< std::pair<CivilizationTypes, LeaderHeadTypes> > CivLeaderArray;

struct ConditionalFreeTrait;		// CvInfos.h (added by Trait Workshop)
struct CityEffect;					// CvInfos.h (added by Trait Workshop)

class CvTraitInfo;

// The arguments of a Python hook of a trait after pPlayer and eTrait, in the order they are added (added by Trait Workshop). The
// names of the arguments are in CvTraitInterface.py. A city, unit or plot may be NULL: Python gets an object whose isNone() is true
class CvTraitHookArgs
{
public:
	CvTraitHookArgs& addInt(int iValue);
	CvTraitHookArgs& addCity(CvCity* pCity);
	CvTraitHookArgs& addUnit(CvUnit* pUnit);
	CvTraitHookArgs& addPlot(const CvPlot* pPlot);

	int getNumArgs() const;
	// An argument by its place: 0 or NULL when it is of another kind
	int getInt(int i) const;
	CvCity* getCity(int i) const;
	CvUnit* getUnit(int i) const;
	CvPlot* getPlot(int i) const;

protected:
	enum ArgKinds { ARG_INT, ARG_CITY, ARG_UNIT, ARG_PLOT };
	struct Arg
	{
		ArgKinds eKind;
		int iValue;
		void* pValue;
	};
	std::vector<Arg> m_aArgs;

	friend class CvPlayer;
};

class CvBonusInfo;	// added by Trait Workshop
class CvCivicInfo;	// added by Trait Workshop

class CvPlayer
{
public:
	CvPlayer();
	virtual ~CvPlayer();

	DllExport void init(PlayerTypes eID);
	DllExport void setupGraphical();
	DllExport void reset(PlayerTypes eID = NO_PLAYER, bool bConstructorCall = false);

protected:

	void uninit();

public:

	void initFreeState();
	void initFreeUnits();
	void addFreeUnitAI(UnitAITypes eUnitAI, int iCount);
	void addFreeUnit(UnitTypes eUnit, UnitAITypes eUnitAI = NO_UNITAI);
	void addStartingUnits();	// added by Trait Workshop: the part of initFreeUnits without Advanced Start
	void addStartingTechs();	// added by Trait Workshop: for a player that joins during the game

	int startingPlotRange() const;																																									// Exposed to Python
	bool startingPlotWithinRange(CvPlot* pPlot, PlayerTypes ePlayer, int iRange, int iPass) const;									// Exposed to Python
	int startingPlotDistanceFactor(CvPlot* pPlot, PlayerTypes ePlayer, int iRange) const;
	int findStartingArea() const;
	CvPlot* findStartingPlot(bool bRandomize = false);																																									// Exposed to Python

	CvPlotGroup* initPlotGroup(CvPlot* pPlot);													

	CvCity* initCity(int iX, int iY, bool bBumpUnits, bool bUpdatePlotGroups);																																// Exposed to Python
	void acquireCity(CvCity* pCity, bool bConquest, bool bTrade, bool bUpdatePlotGroups);																							// Exposed to Python
	void killCities();																																												// Exposed to Python
	CvWString getNewCityName() const;																																								// Exposed to Python
	void getCivilizationCityName(CvWString& szBuffer, CivilizationTypes eCivilization) const;
	bool isCityNameValid(CvWString& szName, bool bTestDestroyed = true) const;

	CvUnit* initUnit(UnitTypes eUnit, int iX, int iY, UnitAITypes eUnitAI = NO_UNITAI, DirectionTypes eFacingDirection = NO_DIRECTION);							// Exposed to Python
	void disbandUnit(bool bAnnounce);																																					// Exposed to Python
	void killUnits();																																													// Exposed to Python

	CvSelectionGroup* cycleSelectionGroups(CvUnit* pUnit, bool bForward, bool bWorkers, bool* pbWrap);

	bool hasTrait(TraitTypes eTrait) const;																																			// Exposed to Python						
	bool hasPrereqOrTrait(const std::vector<int>& aiPrereqOrTraits) const;	// PrereqOrTraits: empty, or the player has one of the traits
	bool hasDisableTrait(const std::vector<int>& aiDisableTraits) const;	// DisableTraits: not empty, and the player has one of the traits
	bool isCorporationTraitAllowed(CorporationTypes eCorporation) const;	// Exposed to Python: PrereqOrTraits of the corporation (added by Trait Workshop)
	bool hasPrereqAndCivics(BuildingTypes eBuilding) const;	// PrereqAndCivics of the building: the player runs every civic
	bool hasPrereqOrCivics(BuildingTypes eBuilding) const;	// PrereqOrCivics of the building: empty, or the player runs one of the civics
	bool hasBaseTrait(TraitTypes eTrait) const;				// Exposed to Python: from the leader or the civilization
	const std::vector<TraitTypes>& getHeldTraits() const;	// added by Trait Workshop: the traits hasTrait says yes to, by number. Not for a loop that changes them
	int getFreeTraitCount(TraitTypes eTrait) const;			// Exposed to Python: traits given during the game
	void changeFreeTraitCount(TraitTypes eTrait, int iChange);	// Exposed to Python
	int getConditionalTraitCount(TraitTypes eTrait) const;		// Exposed to Python: given by ConditionalFreeTraits
	int getTraitTurns(TraitTypes eTrait) const;					// Exposed to Python: turns left of a temporary trait (added by Trait Workshop)
	void setTraitTurns(TraitTypes eTrait, int iTurns);			// Exposed to Python
	void doTraitTurns();
	int getTraitCounter(TraitTypes eTrait) const;				// Exposed to Python: a number the hooks of the trait can count with (added by Trait Workshop)
	void setTraitCounter(TraitTypes eTrait, int iValue);		// Exposed to Python
	void changeTraitCounter(TraitTypes eTrait, int iChange);	// Exposed to Python
	// RandomBasicTraits of the traits (added by Trait Workshop)
	bool isRandomBasicTrait(TraitTypes eTrait) const;			// Exposed to Python: given by RandomBasicTraits now
	int getRandomBasicTraitTurn() const;						// Exposed to Python: game turn of the last change, -1 if none
	void doRandomBasicTraits();
	static int getRandomBasicTraitTurnsForSpeed(int iTurns);
	// GainTraitsOnFriendly of the traits (added by Trait Workshop)
	bool isFriendlyTraitGainedFrom(PlayerTypes ePlayer) const;	// Exposed to Python: the traits of ePlayer were checked when it became friendly
	void doGainTraitsOnFriendly();
	void doTraitGainedPythonHook(TraitTypes eTrait, bool bGained);	// PyOnGained / PyOnLost of the trait
	void callTraitPythonHook(TraitTypes eTrait, TraitPythonHookTypes eHook, const CvTraitHookArgs& kArgs);	// one trait, its Actions first; used by doTraitPythonHook
	long evalHookPython(ActionOwnerTypes eOwner, int iInfo, const char* szTag, const char* szExpression, const CvTraitHookArgs& kArgs, bool bCondition);	// the expression of a hook (PyOnCityFounded) or of an Action (OnCityFounded)
	CvActionRecordList& getActionRecords();		// the counts of the Actions of the traits
	const CvActionRecordList& getActionRecords() const;
	bool hasTraitEvent(TraitPythonHookTypes eHook) const;	// a trait of the player has the hook or an Action for its event
	int getFarthestVoyage() const;		// Exposed to Python: how far a ship has been from the capital, in % of the largest distance on the map
	void doFarthestVoyage(CvUnit* pShip, CvPlot* pPlot);	// from CvUnit::move: PyOnFarthestVoyage of the traits
	// TimeZones of the traits (added by Trait Workshop, CvTimeZones.cpp)
	int getNumTimeZones() const;		// Exposed to Python: 0 without the tag
	int getTimeZone(int iX) const;		// Exposed to Python: from 0, or -1 without the tag
	bool isCityTimeZone(int iZone, const CvCity* pIgnoreCity = NULL) const;	// Exposed to Python
	bool isSeaTimeZone(int iZone) const;	// Exposed to Python: fewer land plots than TimeZones/iMinLandPlots
	bool isTimeZoneHeld(int iZone, const CvCity* pIgnoreCity = NULL) const;	// Exposed to Python: a city, or a sea zone a ship has been in
	void visitTimeZone(const CvPlot* pPlot);	// from CvUnit::setXY of a ship
	int getNumCityTimeZones() const;	// Exposed to Python
	int getTimeZoneYieldModifier(YieldTypes eIndex) const;
	int getTimeZoneCommerceModifier(CommerceTypes eIndex, TraitTypes eTrait = NO_TRAIT) const;	// NO_TRAIT: of all the traits
	void updateTimeZones();
	void doTimeZones();
	int getTimeZoneRecord() const;		// Exposed to Python
	bool isConditionalFreeTraitActive(const ConditionalFreeTrait& kCondition) const;
	int countPrereqAndTraits(const ConditionalFreeTrait& kCondition) const;	// added by Trait Workshop
	void updateConditionalTraits(bool bNotify = false);								// Exposed to Python
	int getNumUnitsKilled() const;								// Exposed to Python: iMinUnitsKilled of ConditionalFreeTraits
	void changeNumUnitsKilled(int iChange);
	int getNumCitiesConquered() const;							// Exposed to Python: iMinCitiesConquered of ConditionalFreeTraits
	void changeNumCitiesConquered(int iChange);
	void doTraitPythonHook(TraitPythonHookTypes eHook);	// PyOnGameStart etc. of the traits, with no arguments after pPlayer and eTrait
	void doTraitPythonHook(TraitPythonHookTypes eHook, const CvTraitHookArgs& kArgs);	// the same with the arguments (cities, units, plots, ints)
	void doTechEvent(TechTypes eTech, bool bFirst);	// added by Trait Workshop: OnDiscovered of the tech (CvInfoEvents.h)
	void doCivicEvent(CivicTypes eCivic, CivicEventTypes eEvent);	// added by Trait Workshop: OnAdopt / OnRevoke / OnBeginTurn of the civic
	void doCivicBeginTurnEvents();	// added by Trait Workshop: OnBeginTurn of each civic of the player
	void doBuildingCityEvents(CvCity* pNewCity, PlayerTypes eOldOwner, const int* paiOldBuildings, bool bConquest, bool bTrade);	// added by Trait Workshop: OnCityAcquired / OnCityLost of the buildings
	void doReligionEvent(ReligionTypes eReligion, ReligionEventTypes eEvent, CvCity* pCity);	// added by Trait Workshop: OnFounded / OnSpread of the religion
	void doCorporationEvent(CorporationTypes eCorporation, CorporationEventTypes eEvent, CvCity* pCity);	// added by Trait Workshop: OnFounded / OnSpread of the corporation
	void doProjectEvent(ProjectTypes eProject, CvCity* pCity);	// added by Trait Workshop: OnBuilt of the project
	void doImprovementEvent(ImprovementTypes eImprovement, ImprovementEventTypes eEvent, CvUnit* pUnit, CvPlot* pPlot, PlayerTypes eOther);	// added by Trait Workshop: OnBuilt / OnPillage / OnPillaged of the improvement
	DllExport bool isHuman() const;																																							// Exposed to Python						
	DllExport void updateHuman();
	DllExport bool isBarbarian() const;																																					// Exposed to Python						

	DllExport const wchar* getName(uint uiForm = 0) const;																											// Exposed to Python
	DllExport const wchar* getNameKey() const;																																	// Exposed to Python
	DllExport const wchar* getCivilizationDescription(uint uiForm = 0) const;																		// Exposed to Python
	DllExport const wchar* getCivilizationDescriptionKey() const;																								// Exposed to Python
	DllExport const wchar* getCivilizationShortDescription(uint uiForm = 0) const;															// Exposed to Python 
	DllExport const wchar* getCivilizationShortDescriptionKey() const;																					// Exposed to Python 
	DllExport const wchar* getCivilizationAdjective(uint uiForm = 0) const;																			// Exposed to Python
	DllExport const wchar* getCivilizationAdjectiveKey() const;																									// Exposed to Python
	DllExport CvWString getFlagDecal() const;																																		// Exposed to Python
	DllExport bool isWhiteFlag() const;																																					// Exposed to Python
	DllExport const wchar* getStateReligionName(uint uiForm = 0) const;																					// Exposed to Python
	DllExport const wchar* getStateReligionKey() const;																													// Exposed to Python
	DllExport const CvWString getBestAttackUnitName(uint uiForm = 0) const;																								// Exposed to Python
	DllExport const CvWString getWorstEnemyName() const;																																	// Exposed to Python
	const wchar* getBestAttackUnitKey() const;																																	// Exposed to Python
	DllExport ArtStyleTypes getArtStyleType() const;																														// Exposed to Python
	DllExport const TCHAR* getUnitButton(UnitTypes eUnit) const;																														// Exposed to Python

	void doTurn();
	void doTurnUnits();

	void verifyCivics();

	void updatePlotGroups();

	void updateYield();
	void updateMaintenance();
	void updatePowerHealth();
	void updateExtraBuildingHappiness();
	void updateExtraBuildingHealth();
	void updateFeatureHappiness();
	void updateReligionHappiness();
	void updateExtraSpecialistYield();
	void updateCommerce(CommerceTypes eCommerce);
	void updateCommerce();
	void updateBuildingCommerce();
	void updateReligionCommerce();
	void updateCorporation();
	void updateCityPlotYield();
	void updateCitySight(bool bIncrement, bool bUpdatePlotGroups);
	void updateTradeRoutes();
	void updatePlunder(int iChange, bool bUpdatePlotGroups);

	void updateTimers();

	DllExport bool hasReadyUnit(bool bAny = false) const;
	DllExport bool hasAutoUnit() const;
	DllExport bool hasBusyUnit() const;

/************************************************************************************************/
/* UNOFFICIAL_PATCH                       12/07/09                            Emperor Fool      */
/*                                                                                              */
/* Bugfix                                                                                       */
/************************************************************************************************/
	// Free Tech Popup Fix
	bool isChoosingFreeTech() const;
	void setChoosingFreeTech(bool bValue);
/************************************************************************************************/
/* UNOFFICIAL_PATCH                        END                                                  */
/************************************************************************************************/

	DllExport void chooseTech(int iDiscover = 0, CvWString szText = "", bool bFront = false);				// Exposed to Python

	int calculateScore(bool bFinal = false, bool bVictory = false);

	int findBestFoundValue() const;																																				// Exposed to Python

	int upgradeAllPrice(UnitTypes eUpgradeUnit, UnitTypes eFromUnit);

	int countReligionSpreadUnits(CvArea* pArea, ReligionTypes eReligion) const;														// Exposed to Python
	int countCorporationSpreadUnits(CvArea* pArea, CorporationTypes eCorporation) const;														// Exposed to Python
	int countNumCoastalCities() const;																																		// Exposed to Python
	int countNumCoastalCitiesByArea(CvArea* pArea) const;																									// Exposed to Python
	int countTotalCulture() const;																																				// Exposed to Python
	int countOwnedBonuses(BonusTypes eBonus) const;																												// Exposed to Python
	int countUnimprovedBonuses(CvArea* pArea, CvPlot* pFromPlot = NULL) const;														// Exposed to Python
	int countCityFeatures(FeatureTypes eFeature) const;																										// Exposed to Python
	int countNumBuildings(BuildingTypes eBuilding) const;																									// Exposed to Python
	DllExport int countNumCitiesConnectedToCapital() const;																								// Exposed to Python
	int countPotentialForeignTradeCities(CvArea* pIgnoreArea = NULL) const;																// Exposed to Python
	int countPotentialForeignTradeCitiesConnected() const;																								// Exposed to Python

	DllExport bool canContact(PlayerTypes ePlayer) const;																									// Exposed to Python
	void contact(PlayerTypes ePlayer);																															// Exposed to Python
	DllExport void handleDiploEvent(DiploEventTypes eDiploEvent, PlayerTypes ePlayer, int iData1, int iData2);
	bool canTradeWith(PlayerTypes eWhoTo) const;																													// Exposed to Python
	bool canReceiveTradeCity() const;
	DllExport bool canTradeItem(PlayerTypes eWhoTo, TradeData item, bool bTestDenial = false) const;			// Exposed to Python
	DllExport DenialTypes getTradeDenial(PlayerTypes eWhoTo, TradeData item) const;												// Exposed to Python
	bool canTradeNetworkWith(PlayerTypes ePlayer) const;																									// Exposed to Python
	int getNumAvailableBonuses(BonusTypes eBonus) const;																									// Exposed to Python
	DllExport int getNumTradeableBonuses(BonusTypes eBonus) const;																				// Exposed to Python
	int getNumTradeBonusImports(PlayerTypes ePlayer) const;																								// Exposed to Python
	bool hasBonus(BonusTypes eBonus) const;									// Exposed to Python

	bool isTradingWithTeam(TeamTypes eTeam, bool bIncludeCancelable) const;
	bool canStopTradingWithTeam(TeamTypes eTeam, bool bContinueNotTrading = false) const;																										// Exposed to Python
	void stopTradingWithTeam(TeamTypes eTeam);																											// Exposed to Python
	void killAllDeals();																																						// Exposed to Python

	void findNewCapital();																																					// Exposed to Python 
	DllExport int getNumGovernmentCenters() const;																												// Exposed to Python 

	DllExport bool canRaze(CvCity* pCity) const;																													// Exposed to Python 
	void raze(CvCity* pCity);																																				// Exposed to Python  
	void disband(CvCity* pCity);																																		// Exposed to Python

	bool canReceiveGoody(CvPlot* pPlot, GoodyTypes eGoody, CvUnit* pUnit) const;													// Exposed to Python
	void receiveGoody(CvPlot* pPlot, GoodyTypes eGoody, CvUnit* pUnit);															// Exposed to Python
	void doRandomGoody(CvPlot* pPlot, CvUnit* pUnit);												// added by Trait Workshop
	bool launchChooseGoodyPopup(CvPlot* pPlot, CvUnit* pUnit);									// added by Trait Workshop: bChooseGoody
	void receiveChosenGoody(int iPlotIndex, int iUnitID, GoodyTypes eGoody);					// added by Trait Workshop: bChooseGoody
	void doGoody(CvPlot* pPlot, CvUnit* pUnit);																											// Exposed to Python

	DllExport bool canFound(int iX, int iY, bool bTestVisible = false) const;															// Exposed to Python			
	bool canFoundPlot(int iX, int iY, bool bTestVisible, const CvCity* pIgnoreCity) const;	// added by Trait Workshop: canFound without the city count limits
	// SeaCities of the traits (added by Trait Workshop, CvSeaCities.cpp)
	bool isFoundInOcean() const;		// Exposed to Python
	bool isNoInlandCities() const;		// Exposed to Python
	bool isOceanCityPlot(const CvPlot* pPlot) const;
	bool isInlandCityForbidden(const CvPlot* pPlot) const;
	void removeOutpostsNear(int iX, int iY);	// added by Trait Workshop: Outpost of the improvements (CvOutposts.cpp)
	CvCity* initFoundedCity(int iX, int iY);
	void found(int iX, int iY);																																			// Exposed to Python			

	DllExport bool canTrain(UnitTypes eUnit, bool bContinue = false, bool bTestVisible = false, bool bIgnoreCost = false) const;										// Exposed to Python
	bool canConstruct(BuildingTypes eBuilding, bool bContinue = false, bool bTestVisible = false, bool bIgnoreCost = false) const;	// Exposed to Python
	bool canCreate(ProjectTypes eProject, bool bContinue = false, bool bTestVisible = false) const;							// Exposed to Python
	bool canMaintain(ProcessTypes eProcess, bool bContinue = false) const;																			// Exposed to Python
	bool isProductionMaxedUnitClass(UnitClassTypes eUnitClass) const;																						// Exposed to Python
	bool isProductionMaxedBuildingClass(BuildingClassTypes eBuildingClass, bool bAcquireCity = false) const;		// Exposed to Python
	bool isProductionMaxedProject(ProjectTypes eProject) const;																									// Exposed to Python
	DllExport int getProductionNeeded(UnitTypes eUnit) const;																										// Exposed to Python
	DllExport int getProductionNeeded(BuildingTypes eBuilding) const;																						// Exposed to Python
	DllExport int getProductionNeeded(ProjectTypes eProject) const;																							// Exposed to Python
	int getProductionModifier(UnitTypes eUnit) const;
	// Sum of the trait and current civic UnitCombat* values, computed on each call (nothing is saved)
	int getUnitCombatFreeExperience(UnitCombatTypes eUnitCombat) const;
	int getUnitCombatProductionModifier(UnitCombatTypes eUnitCombat) const;
	int getUnitCombatUpgradeDiscount(UnitCombatTypes eUnitCombat) const;
	bool isUpgradeAnywhere(UnitCombatTypes eUnitCombat, bool bEnemyTerritory) const;
	// Sum of the trait TerrainYieldChanges / FeatureYieldChanges / ImprovementYieldChanges / RiverPlotYieldChanges,
	// computed on each call (nothing is saved)
	int getTraitTerrainYieldChange(TerrainTypes eTerrain, YieldTypes eYield) const;
	int getTraitTerrainYieldChangePerEra(TerrainTypes eTerrain, YieldTypes eYield) const;	// TerrainYieldChangesPerEra, before times the era
	int getTraitFeatureYieldChange(FeatureTypes eFeature, YieldTypes eYield) const;
	int getTraitImprovementYieldChange(ImprovementTypes eImprovement, YieldTypes eYield) const;
	int getTraitRiverPlotYieldChange(YieldTypes eYield) const;
	int getTraitRiverEdgeYieldPercent(YieldTypes eYield) const;	// Exposed to Python (added by Trait Workshop)
	int getTraitLakePlotYieldChange(YieldTypes eYield) const;
	int getTraitLakePlotYieldChangePerEra(YieldTypes eYield) const;	// before times the era (added by Trait Workshop)
	bool isTraitPassableInBorders(const CvPlot* pPlot) const;	// PassableTerrainsInBorders / PassableFeaturesInBorders for this impassable plot (added by Trait Workshop)
	// City plot radius from the traits of this player for a city with the culture level (added by Trait Workshop)
	int getCityRadius(CultureLevelTypes eCultureLevel) const;
	// City plot radius the AI plans new cities with: all the traits, as if the city had every culture level (added by Trait Workshop)
	int getNextCityRadius() const;
	// Extra turns of the summoned units of this player (added by Trait Workshop, traits only, computed on each call)
	int getSummonDuration() const;																								// Exposed to Python
	// New and conquered cities (added by Trait Workshop): traits, and buildings in any city of this player (not obsolete, each
	// building type once), computed on each call
	bool hasActiveBuilding(BuildingTypes eBuilding) const;
	int countCitiesWithActiveBuilding(BuildingTypes eBuilding) const;	// added by Trait Workshop
	int getNewCityPopulation() const;				// Exposed to Python
	bool isNewCityStateReligion() const;				// Exposed to Python
	int getOccupationTimeModifier() const;				// Exposed to Python
	int getConquestCulturePercent() const;				// Exposed to Python (added by Trait Workshop)
	int getConquestBuildingSurviveModifier() const;		// Exposed to Python (added by Trait Workshop)
	bool isNoConquestPopulationLoss() const;			// Exposed to Python (added by Trait Workshop)
	bool isNoAutoRaze() const;				// Exposed to Python (added by Trait Workshop)
	int getNewWorldCityPopulation() const;			// Exposed to Python (added by Trait Workshop)
	int getOverseasCityPopulation() const;			// Exposed to Python (added by Trait Workshop)
	int getOverseasMaintenanceModifier() const;			// Exposed to Python (added by Trait Workshop)
	int getDistantTradeRouteModifier() const;			// Exposed to Python (added by Trait Workshop)
	int getEnemyAttritionInBorders() const;			// Exposed to Python (added by Trait Workshop)
	int getEnemyAttritionLimit() const;			// Exposed to Python (added by Trait Workshop)
	int getAnarchyGoldenAgePercent() const;			// Exposed to Python (added by Trait Workshop)
	int getTechCostModifier() const;			// Exposed to Python (added by Trait Workshop)
	int getAttitudeChange() const;			// Exposed to Python (added by Trait Workshop)
	int getDenounceAttitudeChange() const;	// Exposed to Python (added by Trait Workshop)
	int getLiberationGreatGenerals() const;	// Exposed to Python (added by Trait Workshop)
	int getLiberationAttitudeChange() const;	// Exposed to Python (added by Trait Workshop)
	void doLiberationTraits(PlayerTypes eLiberatedPlayer);	// added by Trait Workshop
	int getLiberationAttitude(PlayerTypes ePlayer) const;	// Exposed to Python (added by Trait Workshop)
	void changeLiberationAttitude(PlayerTypes ePlayer, int iChange);	// added by Trait Workshop
	// Liberation and occupation, for the traits and Agendas of the leaders (CvLiberation.cpp, added by Trait Workshop)
	void doCityLiberated(CvCity* pCity, PlayerTypes eLiberatedPlayer, bool bConquest);
	int getNumLiberations() const;			// Exposed to Python
	void getAgendaCityNames(AgendaTypes eAgenda, std::vector<CvWString>& aszNames) const;	// Agendas of the leaders
	void getOccupiedCityNames(std::vector<CvWString>& aszNames) const;
	int getNumOccupiedCities() const;		// Exposed to Python
	AttitudeTypes getExcommunicationAttitude() const;	// Exposed to Python (added by Trait Workshop)
	bool canExcommunicate(PlayerTypes eTarget) const;	// Exposed to Python (added by Trait Workshop)
	AttitudeTypes getExcommunicationJudgeAttitude(PlayerTypes eTarget) const;	// Exposed to Python (added by Trait Workshop)
	void excommunicate(VoteTypes eVote, VoteSourceTypes eVoteSource, bool bMessage = false);	// Exposed to Python (added by Trait Workshop)
	bool liftExcommunication();	// Exposed to Python (added by Trait Workshop)
	bool isAlwaysSecretaryGeneral(VoteSourceTypes eVoteSource) const;	// Exposed to Python (added by Trait Workshop)
	int getVoteSourceExtraVotesPercent(VoteSourceTypes eVoteSource) const;	// Exposed to Python (added by Trait Workshop)
	int getVoteSourceIntervalPercent(VoteSourceTypes eVoteSource) const;	// Exposed to Python (added by Trait Workshop)
	void doExcommunicationDecay();	// added by Trait Workshop
	ReligionTypes getExcommunicationReligion() const;	// Exposed to Python (added by Trait Workshop)
	int getExcommunicationUnhappiness() const;	// Exposed to Python (added by Trait Workshop)
	int getExcommunicatedAttitude(PlayerTypes eFromPlayer) const;	// Exposed to Python (added by Trait Workshop)
	bool isExcommunicated(VoteSourceTypes eVoteSource) const;	// Exposed to Python (added by Trait Workshop)
	bool isExcommunicationTradeBanned(PlayerTypes eOther) const;	// Exposed to Python (added by Trait Workshop)
	int getExcommunicationTurnsLeft() const;	// Exposed to Python (added by Trait Workshop)
	void startCrusade(const VoteTriggeredData& kData);	// added by Trait Workshop
	bool startCrusade(VoteTypes eVote, PlayerTypes eLeader, VoteSourceTypes eVoteSource, ReligionTypes eReligion, bool bAtWar, bool bDeclareWar, int iTurns, bool bCheckCooldown, const char* szMessageKey);	// Exposed to Python (added by Trait Workshop)
	bool beginCrusade(VoteTypes eVote, VoteSourceTypes eVoteSource, ReligionTypes eReligion, const bool* abCandidates, bool bDeclareWar, int iTurns);	// added by Trait Workshop
	ReligionTypes getCrusadeReligion() const;	// Exposed to Python (added by Trait Workshop)
	void endCrusade();	// added by Trait Workshop
	void doCrusade();	// added by Trait Workshop
	VoteTypes getCrusadeVote() const;	// Exposed to Python (added by Trait Workshop)
	int getCrusadeTurns() const;	// Exposed to Python (added by Trait Workshop)
	int getCrusadeCooldown() const;	// Exposed to Python (added by Trait Workshop)
	bool isCrusader(PlayerTypes ePlayer) const;	// Exposed to Python (added by Trait Workshop)
	int getCrusadeAttitude(PlayerTypes eFromPlayer) const;	// Exposed to Python (added by Trait Workshop)
	bool isCrusadeNoPeace(PlayerTypes ePlayer) const;	// added by Trait Workshop
	bool hasCrusadePromotion(PromotionTypes ePromotion) const;	// added by Trait Workshop
	void setCrusadePromotion(PromotionTypes ePromotion, bool bNewValue);	// added by Trait Workshop
	void applyCrusadePromotions(CvUnit* pUnit) const;	// added by Trait Workshop
	int getNationalWonderMaxChange(BuildingClassTypes eBuildingClass) const;	// Exposed to Python (added by Trait Workshop)
	int getMaxPlayerBuildingClassInstances(BuildingClassTypes eBuildingClass) const;	// Exposed to Python (added by Trait Workshop)
	int getRouteMovementModifierInBorders() const;	// Exposed to Python (added by Trait Workshop)
	void updateAttitudeCombatCounts();			// AttitudeCombatPercents of the promotions (added by Trait Workshop)
	int getAttitudeCombatCount(AttitudeTypes eAttitude) const;	// Exposed to Python (added by Trait Workshop)
	int getHappinessPerReligion() const;	// Exposed to Python (added by Trait Workshop)
	int getCommercePerReligion(CommerceTypes eCommerce) const;	// Exposed to Python (added by Trait Workshop)
	int getCommercePercentPerReligion(CommerceTypes eCommerce) const;	// Exposed to Python (added by Trait Workshop)
	int getExperiencePerReligion() const;	// Exposed to Python (added by Trait Workshop)
	int getGreatPeopleRatePerReligion() const;	// Exposed to Python (added by Trait Workshop)
	bool isNoCorporationCompetition() const;	// added by Trait Workshop
	bool isOtherReligionsToCapital() const;	// Exposed to Python (added by Trait Workshop)
	bool isNoForeignCultureAnger() const;	// Exposed to Python (added by Trait Workshop)
	bool isNoStateReligion() const;	// Exposed to Python (added by Trait Workshop)
	int getWonderGreatPeopleTurns() const;	// added by Trait Workshop
	int getWonderProductionCulturePercent() const;	// added by Trait Workshop
	int getFeatureConversionChance(FeatureTypes eFrom, FeatureTypes eTo) const;	// added by Trait Workshop: FeatureConversions of the traits
	int getTraitWorldWonderCommerce(CommerceTypes eCommerce) const;	// Exposed to Python (added by Trait Workshop)
	int getTraitGlobalWorldWonderCommerce(CommerceTypes eCommerce) const;	// Exposed to Python (added by Trait Workshop)
	int getNearbyCityCommerce(const CvCity* pCity, CommerceTypes eCommerce) const;	// added by Trait Workshop: NearbyCityCommerce of the traits
	int countNearbyCities(const CvCity* pCity, int iRange) const;	// added by Trait Workshop: NearbyCityCommerce of the traits
	void updateNearbyCityCommerce();	// added by Trait Workshop: NearbyCityCommerce of the traits
	void updateCityEffects();	// added by Trait Workshop: CityEffects of the traits
	int getLongAqueductRange() const;	// added by Trait Workshop: LongAqueduct of the traits (CvAqueduct.cpp)
	// Labyrinth (added by Trait Workshop): walls on the edges of the plots of the player, see CvLabyrinth.cpp
	bool makeLabyrinth(int iOpenPercent, int iGateEdges);	// Exposed to Python
	bool hasLabyrinth() const;	// Exposed to Python
	void clearLabyrinth();
	int getBorderWallGateEdges() const;	// Exposed to Python (added by Trait Workshop): Borders/Wall of the traits, -1 without it
	bool hasBorderWalls() const;	// added by Trait Workshop
	void updateBorderWalls();	// added by Trait Workshop: puts the walls on the border as it is now
	bool isOccupation() const;	// added by Trait Workshop: Borders/Occupation of the traits (CvOccupation.cpp)
	int getOccupationKeepTurns() const;	// added by Trait Workshop: Borders/Occupation/iTurnsAfterPeace, -1 for ever, 0 without it
	int getOccupationUnheldTurns() const;	// added by Trait Workshop: Borders/Occupation/iTurnsWithoutUnit, 0 never
	bool isOccupationRetakeOnEnter() const;	// added by Trait Workshop: Borders/Occupation/bRetakeOnEnter
	bool isBorderFollower() const;	// added by Trait Workshop: Borders/Follow of the traits (CvBorderFollow.cpp)
	bool isFollowedByBorders(FeatureTypes eFeature, RouteTypes eRoute) const;	// added by Trait Workshop
	int getFollowBorderSteps(int iCultureRange) const;	// added by Trait Workshop: the plots beyond the culture range
	// Siege of the traits (added by Trait Workshop): see CvSiege.cpp
	const CvTraitInfo* getSiegeTrait() const;
	bool isTakingSurrenderedCity() const;
	void takeSurrenderedCity(CvCity* pCity);
	// Conquest/Knowledge of the traits (added by Trait Workshop): see CvConquestKnowledge.cpp
	bool isConquestKnowledge() const;
	bool canTakeTechFrom(TechTypes eTech, PlayerTypes ePlayer) const;
	int countTechsToTake(PlayerTypes ePlayer) const;
	TechTypes getBestTechToTake(PlayerTypes ePlayer) const;
	int getConquestResearch(const CvCity* pCity, int iPopulation) const;
	void takeConquestKnowledge(const CvCity* pCity, PlayerTypes eOldOwner, int iPopulation);
	void receiveConquestKnowledge(TechTypes eTech, PlayerTypes eOldOwner, int iResearch);
	bool launchConquestTechPopup(CvPopup* pPopup, const CvPopupInfo& kInfo) const;
	void sendConquestTech(const CvPopupInfo& kInfo, TechTypes eTech) const;

	// Commander of the traits (added by Trait Workshop, CvCommander.cpp)
	const CvTraitInfo* getCommanderTrait() const;
	int getCommanderRights() const;					// Exposed to Python
	int countCommanderTacticsLeft() const;			// Exposed to Python
	int countCommanderTacticsReady() const;			// Exposed to Python
	bool isCommanderTacticReady(TraitTypes eTactic) const;
	bool takeGreatGeneral(UnitTypes eGreatPerson, bool bIncrementExperience);
	bool countGreatGeneralCombatLevel(bool bRight);		// CombatLevel
	void changeActionCombatLevel(int iChange);
	int getTraitCombatLevel(TraitTypes eTrait) const;
	int getCombatLevel() const;				// Exposed to Python
	int getCombatLevelPercent() const;	// Exposed to Python
	void checkCommanderRights();
	void showCommanderPopup();						// Exposed to Python
	bool launchCommanderPopup(CvPopup* pPopup) const;
	void sendSpreadTactic(int iTactic) const;
	void spreadCommanderTactic(TraitTypes eTactic);
	void applyTraitPromotionsToUnits(TraitTypes eTrait);
	bool isTraitPromotion(const CvUnit* pUnit, PromotionTypes ePromotion) const;
	bool isStackSourceUnitClass(UnitClassTypes eUnitClass, bool bHeldOnly = true) const;
	int getStartBiasFeature(FeatureTypes eFeature) const;	// added by Trait Workshop: StartBiasFeatures of the civilization and the traits
	int getStartBiasTerrain(TerrainTypes eTerrain) const;	// added by Trait Workshop: StartBiasTerrains of the civilization and the traits
	bool hasStartBias() const;	// Exposed to Python (added by Trait Workshop)
	int getStartBiasValue(const CvPlot* pPlot, int iFoundValue) const;	// Exposed to Python (added by Trait Workshop)
	int getStartBiasAreaValue(const CvArea* pArea, int iValue) const;	// (added by Trait Workshop)

	// Parts of the functions of BtS moved to the files of the mod (added by Trait Workshop)
	void getPassedOnCityValues(CvCity* pOldCity, PlayerTypes eOldOwner, bool bTrade, std::vector<int>& aiAbsorbedBonus, std::vector<bool>& abCededBy) const;
	void setPassedOnCityValues(CvCity* pNewCity, const std::vector<int>& aiAbsorbedBonus, const std::vector<bool>& abCededBy) const;
	void takeConquestCulture(CvCity* pNewCity, PlayerTypes eOldOwner);
	void doCityAcquiredTraits(CvCity* pNewCity, PlayerTypes eOldOwner, bool bConquest, bool bCapitalConquest, bool bEverOwned, int iPopulation);
	void doTurnTraitWorkshop();
	void doCityFoundedTraits(CvCity* pCity);
	void doReligionFoundedTraits(ReligionTypes eReligion, CvCity* pBestCity);
	void doAnarchyGoldenAge();
	void doEliminationTraits();
	void doEraChangedTraits(EraTypes eOldEra);
	void doDelayedSpells();
	void addFreeSummonedUnits(int& iFreeUnits, int& iFreeMilitaryUnits) const;
	void adoptReplacingCivic(CivicOptionTypes eCivicOption);
	void moveCivicToFirstSlot(CivicOptionTypes eCivicOption);
	void verifyOtherCivicSlots();
	bool canAdoptCivicEntries(const CivicTypes* paeNewCivics) const;
	bool hasNoForcedCivics(const CivicTypes* paeNewCivics) const;
	void rememberDemand(PlayerTypes ePlayer, DiploEventTypes eDiploEvent);
	bool hasProjectPrereqs(ProjectTypes eProject) const;
	int getGrownUnitCost(UnitTypes eUnit, int iProductionNeeded) const;
	int getGreatPersonMissionCost(EspionageMissionTypes eMission, const CvCity* pCity, int iExtraData, int iBaseMissionCost) const;
	bool doGreatPersonMission(EspionageMissionTypes eMission, CvPlot* pPlot, int iExtraData, CvWString& szBuffer);

	bool isSeaStart() const;	// SeaStart of the traits (added by Trait Workshop)
	UnitTypes getSeaStartShip() const;
	CvPlot* findSeaStartingPlot() const;
	void moveStartingPlotToSea();
	void loadSeaStartUnits();
	HandicapTypes getAIHandicapType() const;	// Exposed to Python (added by Trait Workshop): the difficulty of the AI modifiers
	bool isFoundingVassal() const;				// Exposed to Python (added by Trait Workshop): joined the team by FoundingVassal
	void doFoundingVassal(CvCity* pCity);		// FoundingVassal of the traits (added by Trait Workshop)
	// PersonalUnion of the traits (added by Trait Workshop, CvPersonalUnion.cpp)
	void doPersonalUnion(CvCity* pCity);
	void endPersonalUnion();
	void endUnionHuman();
	PlayerTypes getUnionPlayer() const;			// Exposed to Python: the other civilization of the union, or NO_PLAYER
	bool isUnionHead() const;					// Exposed to Python: the one with the trait
	bool isUnionHuman() const;					// Exposed to Python: a human plays both
	bool isUnionLinked() const;					// Exposed to Python: a trade network connects the two capitals
	bool isUnionSecondTurn() const;
	bool isUnionWaiting() const;
	int getNextTurnPlayer() const;
	void startPersonalUnionTurn(bool bDoTurn);
	void updatePersonalUnion();
	bool hasUnionFlag(bool (CvTraitInfo::*pGetter)() const) const;
	int getUnionGold() const;
	void payFromUnionGold();
	int getUnionBonus(BonusTypes eBonus) const;	// Exposed to Python
	void setUnionBonuses(const std::vector<int>& aiBonuses);
	void updateUnionBonuses(bool bShare);
	CvPlot* findFoundingVassalPlot(const CvCity* pCity, int iRange, PlayerTypes eNewPlayer, int iMinRange = 3) const;
	PlayerTypes findJoiningPlayerSlot() const;	// FoundingVassal and FoundingOverlord (added by Trait Workshop)
	bool chooseJoiningCivAndLeader(CivilizationTypes eTagCiv, const std::vector<int>& aiCandidates, LeaderHeadTypes eTagLeader, CivilizationTypes& eCiv, LeaderHeadTypes& eLeader, bool bAllowUsedCiv = false) const;
	void initJoiningPlayer(PlayerTypes eNewPlayer, CivilizationTypes eCiv, LeaderHeadTypes eLeader, HandicapTypes eAIHandicap);
	static bool isReservedLeader(LeaderHeadTypes eLeader);	// added by Trait Workshop: a leader of no playable civilization
	static bool isLeaderInGame(LeaderHeadTypes eLeader);	// added by Trait Workshop: used by a player that has ever been alive
	static bool isCivilizationInGame(CivilizationTypes eCiv);	// added by Trait Workshop
	void replaceReservedLeader();	// added by Trait Workshop: Lead Any Civ gave a reserved leader to an AI at the start
	bool replaceByStartLeader(bool bSkipTaken);	// added by Trait Workshop: StartLeader of the leader, at the start (CvLeaderChange.cpp)
	void setLeaderAndName(LeaderHeadTypes eNewLeader);	// added by Trait Workshop (CvLeaderChange.cpp)
	void changeLeader(LeaderHeadTypes eNewLeader);	// Exposed to Python (added by Trait Workshop): a new leader during the game
	// FoundingOverlord of the traits (added by Trait Workshop, CvPlayerTraits.cpp)
	void doFoundingOverlord(CvCity* pCity);
	CvPlot* findFoundingOverlordPlot(const CvCity* pCity, PlayerTypes eNewPlayer) const;
	PlayerTypes getFoundingOverlord() const;	// Exposed to Python: the master made by FoundingOverlord, or NO_PLAYER
	int getIndependenceState() const;			// Exposed to Python: 0 none, 1 vassal, 2 war of independence, 3 over
	void checkIndependenceWar();				// the master declares war when the vassal state is over
	bool canDeclareIndependenceWar() const;		// Exposed to Python: the vassal may declare war on its master now
	void startIndependenceWar(TeamTypes eOtherTeam);	// from CvTeam::declareWar
	void endIndependenceWar(TeamTypes eOtherTeam, bool bEliminated);	// from CvTeam::makePeace and CvPlayer::setAlive
	bool setIndependenceMaster(PlayerTypes eMaster, int iPeacePercent, int iCityPercent, int iEliminatePercent);	// Exposed to Python
	bool declareIndependence();	// Exposed to Python: the war of independence now
	// iTributeDemandTurns of the traits (added by Trait Workshop)
	int getTributeDemandTurns() const;			// Exposed to Python: scaled by the game speed
	bool isTributeDemandWaiting() const;		// Exposed to Python
	void setTributeDemanded();
	// MultipleMasters and CapitalBuildingEffects of the traits (added by Trait Workshop, CvMultipleMasters.cpp)
	bool isNoMasterUnhappiness() const;
	int getMasterHappiness() const;				// Exposed to Python
	int getMasterHealth() const;				// Exposed to Python
	int getMasterTradeCommerce() const;			// Exposed to Python
	void updateMasterEffects();
	void updateCapitalBuildingEffects(BuildingClassTypes eBuildingClass);
	// iNonAggressionTurns and ProvokeWar of the traits (added by Trait Workshop, CvWarDiplomacy.cpp)
	int getNonAggressionTurns(PlayerTypes ePlayer) const;	// Exposed to Python: of a pact made now, scaled by the game speed
	bool canSignNonAggression(PlayerTypes ePlayer) const;
	bool canProvokeWar(PlayerTypes eTarget) const;			// Exposed to Python
	void provokeWar(PlayerTypes eTarget);					// Exposed to Python
	const TCHAR* getProvokeWarText(bool bMessage) const;	// Exposed to Python: a text key
	// HireWar of the traits (added by Trait Workshop, CvWarDiplomacy.cpp)
	TraitTypes getHireWarTrait() const;		// the trait whose cities count, NO_TRAIT if none
	int getHireWarPriceModifier() const;	// Exposed to Python
	WarPlanTypes getHireWarPlan(PlayerTypes eHired) const;
	void startHireWar(PlayerTypes eHired, TeamTypes eTarget);
	void doHireWars();
	bool isHireWarCity(const CvHireWar& kHireWar, const CvCity* pCity) const;
	bool isPromisedCity(const CvCity* pCity) const;
	int getHireWarCitiesLeft(TeamTypes eHired, TeamTypes eTarget) const;	// Exposed to Python: 0 without a contract, -1 all
	const std::vector<CvHireWar>& getHireWars() const;
	// Marriage of the traits (added by Trait Workshop, CvMarriage.cpp)
	TraitTypes getMarriageTrait() const;	// NO_TRAIT if none
	const CvMarriage* getMarriage(PlayerTypes eSpouse) const;	// the one that lets this player inherit, NULL if none
	bool canInheritByMarriage(PlayerTypes ePlayer) const;
	bool canMarry(PlayerTypes ePlayer) const;				// Exposed to Python
	bool isMarried(PlayerTypes ePlayer) const;				// Exposed to Python
	int getMarriageTurns(PlayerTypes ePlayer) const;		// Exposed to Python: left, or of a marriage made now
	int getMarriageAttitude(PlayerTypes ePlayer) const;
	CvCity* getMarriageCity(PlayerTypes eSpouse, bool bCapital) const;
	void startMarriage(PlayerTypes eSpouse);
	void endMarriages(TeamTypes eTeam);
	void startExtinctions();
	void inheritCities(const CvMarriage& kMarriage, bool bAll);
	void doMarriages();
	// PeaceTribute of the traits (added by Trait Workshop, CvTribute.cpp)
	TraitTypes getTributeTrait() const;	// NO_TRAIT if none
	int getTributeWarSuccessLeft(TeamTypes eTeam) const;	// Exposed to Python: 0: enough for a tribute, -1: no trait or no war
	const CvTribute* getTribute(PlayerTypes ePayer) const;	// NULL if none
	int getTributePaymentsLeft(PlayerTypes ePayer) const;	// Exposed to Python
	int getTributeTurnsLeft(PlayerTypes ePayer) const;		// Exposed to Python
	void startTributes(TeamTypes eTeam);
	void endTributes(TeamTypes eTeam);
	void collectTribute(const CvTribute& kTribute);
	void doTributes();
	// JustWar of the traits (added by Trait Workshop, CvJustWar.cpp)
	int calculateJustWarCauses(TeamTypes eTeam) const;		// Exposed to Python: the bits of JustWarTypes, also before a war
	int getJustWarCauses(TeamTypes eTeam) const;			// of the war that goes on
	bool isJustWar(TeamTypes eTeam) const;					// Exposed to Python: a war that goes on
	int getJustWarCombatPercent(TeamTypes eTeam) const;	// Exposed to Python
	CvWString getJustWarCausesText(TeamTypes eTeam) const;	// Exposed to Python
	bool isNoWarWeariness(TeamTypes eTeam) const;
	bool isNoWarDeclarationPenalty(TeamTypes eTeam) const;
	void updateJustWars();
	// FoodSharing of the traits (added by Trait Workshop, CvFoodSharing.cpp)
	int getFoodSharingPercent() const;
	int getFoodSharingCappedPercent() const;
	int calculateSharedFood(const CvCity* pCity) const;
	bool isSharedFoodWanted(const CvCity* pCity) const;
	void fixSharedFood(bool bFixed);
	// Religion/NaturalSpread and bKeepTradeRoutesDuringWar of the traits (added by Trait Workshop, CvReligionSpread.cpp, CvTradeRoutes.cpp)
	int getNaturalSpreadPercent(const CvCity* pCity, ReligionTypes eReligion) const;
	void noteWarTradeCities(TeamTypes eEnemy);
	void dropWarTradeCities();
	bool isWarTradeCity(const CvCity* pCity) const;
	// Presences of the promotions (added by Trait Workshop, CvPresences.cpp): the units of the other player in the cities of this one
	bool hasPresenceOf(PlayerTypes eOwner, bool CvPresence::*pbFlag) const;
	int getPresenceAttitude(PlayerTypes ePlayer) const;	// Exposed to Python
	void updatePresenceAttitudes();
	// TransitTrade of the traits (added by Trait Workshop, CvTradeRoutes.cpp)
	bool isTransitTradePartner(PlayerTypes ePlayer) const;
	int countTransitCommerce(bool bIncoming) const;
	void updateTransitTrade();
	int getTransitTradeGold() const;	// Exposed to Python
	int getTransitBonus(BonusTypes eBonus) const;	// Exposed to Python
	// IncomingTradeRoutes of the traits (added by Trait Workshop, CvTradeRoutes.cpp)
	bool isPreferredTradePartner(PlayerTypes ePlayer) const;
	int getIncomingTradeGold() const;	// Exposed to Python
	void setCapitalBonuses(int* paiBonuses, const std::vector<int>& aiNewBonuses);
	bool isConquestStateReligion() const;		// Exposed to Python (added by Trait Workshop)
	bool isConquestReligionBuilding(SpecialBuildingTypes eSpecialBuilding) const;	// Exposed to Python (added by Trait Workshop)
	bool isNoTechCivic(CivicTypes eCivic) const;	// Exposed to Python (added by Trait Workshop)
	bool isNoAnarchyCivic(CivicTypes eCivic) const;	// Exposed to Python (added by Trait Workshop)
	bool isNoAnarchyCivicOptionChange(CivicTypes* paeNewCivics, CivicOptionTypes eCivicOption) const;	// added by Trait Workshop
	int getMaxNationalWondersPerCity() const;	// Exposed to Python (added by Trait Workshop)
	bool isOneCityChallenge() const;	// Exposed to Python (added by Trait Workshop)
	int getBonusStackLimit() const;	// Exposed to Python (added by Trait Workshop)
	int getBonusCountYield(BonusTypes eBonus, YieldTypes eYield) const;	// added by Trait Workshop: BonusCountYields of the traits
	int getRelocateWaterPlots() const;	// added by Trait Workshop: RelocateWaterRanges of the traits
	bool isHumanCanBeVassal() const;	// Exposed to Python (added by Trait Workshop)
	// Batch of 2026-11-18 (added by Trait Workshop)
	int getMaxExperienceAfterUpgrade() const;	// Exposed to Python: -1 = keeps all
	bool isUpgradeKeepMoves() const;			// added by Trait Workshop
	bool isUpgradeWithoutMoves() const;			// added by Trait Workshop
	int getExpOutsideBordersChange() const;		// Exposed to Python
	int getWeLoveTheKingChance() const;			// Exposed to Python
	int getTraitSpecialistSlotChange(SpecialistTypes eSpecialist) const;	// Exposed to Python: -1 = no limit
	int getTraitImprovedBonusYieldChange(BonusTypes eBonus, YieldTypes eYield) const;
	// Batch of 2026-11-19 (added by Trait Workshop)
	bool isTraitRevealBonus(BonusTypes eBonus) const;	// Exposed to Python
	bool isLockedImprovement(ImprovementTypes eImprovement) const;	// Exposed to Python: LockedImprovements of the traits (added by Trait Workshop)
	void doImprovementChangedPythonHook(const CvPlot* pPlot, ImprovementTypes eOldImprovement, ImprovementTypes eNewImprovement);	// PyOnImprovementChanged (added by Trait Workshop)
	bool isNoTechProcess(ProcessTypes eProcess) const;	// Exposed to Python
	bool isNoConscriptExperiencePenalty() const;		// Exposed to Python
	void initTraitFreeTechs();
	int getTraitYieldChange(YieldTypes eYield) const;		// Exposed to Python
	int getHealthPerReligion() const;						// Exposed to Python
	int getYieldPerReligion(YieldTypes eYield) const;		// Exposed to Python
	int getYieldPercentPerReligion(YieldTypes eYield) const;	// Religion/YieldPercents of the traits
	int getTraitWorldWonderYield(YieldTypes eYield) const;	// Exposed to Python
	int getTraitGlobalWorldWonderYield(YieldTypes eYield) const;	// Exposed to Python
	int getTraitBonusHappiness(BonusTypes eBonus) const;		// Exposed to Python
	int getTraitBonusHealth(BonusTypes eBonus) const;		// Exposed to Python
	bool isAnyTraitBonusHappinessOrHealth() const;
	int getTraitTradeRouteModifier() const;			// Exposed to Python
	int getTraitForeignTradeRouteModifier() const;	// Exposed to Python
	int getTraitBombardDefense() const;				// Exposed to Python
	int getTraitEspionageDefense() const;			// Exposed to Python
	int getTraitFoodKept() const;	// Exposed to Python
	int getTraitMaintenanceModifier() const;	// Exposed to Python
	bool isTraitHurry(HurryTypes eHurry, UnitTypes eUnit, BuildingTypes eBuilding) const;	// Exposed to Python
	int getTraitHurryCostModifier(HurryTypes eHurry, UnitTypes eUnit, BuildingTypes eBuilding) const;	// Exposed to Python
	bool isTraitHurryIgnoreCostModifier(HurryTypes eHurry, UnitTypes eUnit, BuildingTypes eBuilding) const;
	int getTraitHurryExperience(HurryTypes eHurry, UnitTypes eUnit) const;	// Exposed to Python
	int getTraitFreeBonus(BonusTypes eBonus) const;	// Exposed to Python
	int getTraitBonusProductionModifier(BonusTypes eBonus, bool bWorldWonder) const;
	int getTraitCommerceHappiness(CommerceTypes eCommerce) const;	// Exposed to Python
	int getTraitCommerceHealth(CommerceTypes eCommerce) const;	// Exposed to Python
	int getTraitHealRateChange() const;	// Exposed to Python
	int getTraitDomainFreeExperience(DomainTypes eDomain) const;	// Exposed to Python
	int getTraitDomainProductionModifier(DomainTypes eDomain) const;	// Exposed to Python
	void doEnemyAttrition();	// added by Trait Workshop
	void doHiddenTerritory();	// added by Trait Workshop
	ExplorePlotTypes getExplorePlotType(const CvPlot* pPlot) const;	// added by Trait Workshop: ExplorationRewards of the traits
	int getExploredPlotCount(ExplorePlotTypes eExplorePlot) const;	// Exposed to Python (added by Trait Workshop)
	void onPlotExplored(const CvPlot* pPlot);	// added by Trait Workshop: called by CvPlot::setRevealed
	void doExplorationRewards();	// added by Trait Workshop
	int getFeatureProductionChange(FeatureTypes eFeature) const;	// Exposed to Python (added by Trait Workshop)
	int getFeatureGrowthChange(FeatureTypes eFeature) const;	// Exposed to Python (added by Trait Workshop)
	int getFeatureHealthChange(FeatureTypes eFeature) const;	// Exposed to Python (added by Trait Workshop)
	// Builds with an improvement keep the feature on the plots of this player (traits, added by Trait Workshop)
	bool isMaintainFeatures(FeatureTypes eFeature) const;				// Exposed to Python
	int getMaxCities() const;											// Exposed to Python
	int getNumWorldWonders() const;									// Exposed to Python: in all the cities (added by Trait Workshop)
	int getNumActiveBuildingsForCombat(BuildingClassTypes eBuildingClass, SpecialBuildingTypes eSpecialBuilding, bool bStateReligion) const;	// added by Trait Workshop: BuildingCombatPercents
	void updateWorldWonderEffects();									// added by Trait Workshop
	void updateBuildingChangeEffects();									// added by Trait Workshop
	int getBuildingClassExtraCommerce(BuildingClassTypes eBuildingClass, CommerceTypes eCommerce) const;	// added by Trait Workshop
	void changeBuildingClassExtraCommerce(BuildingClassTypes eBuildingClass, CommerceTypes eCommerce, int iChange);	// added by Trait Workshop
	void recordEraYears(EraTypes eOldEra);								// added by Trait Workshop: BuildingEraChanges of the traits
	int countErasSince(int iYear) const;									// added by Trait Workshop: the eras entered after the game year
	int getSpecialistTypeExtraCommerce(SpecialistTypes eSpecialist, CommerceTypes eCommerce) const;	// Exposed to Python (added by Trait Workshop)
	int getCapitalBonusEffect(int (CvBonusInfo::*pGetter)() const) const;	// added by Trait Workshop
	int getBonusHealChange() const;			// Exposed to Python (added by Trait Workshop)
	int getBonusHealChangeEnemy() const;		// Exposed to Python (added by Trait Workshop)
	int getBonusDiscoverRandModifier() const;	// Exposed to Python (added by Trait Workshop)
	void changeSpecialistTypeExtraCommerce(SpecialistTypes eSpecialist, CommerceTypes eCommerce, int iChange);	// added by Trait Workshop
	bool isNoPillageInBorders() const;								// Exposed to Python
	int getMinCityRange() const;									// Exposed to Python: MIN_CITY_RANGE with iMinCityRangeChange of the traits
	bool isFoundInForeignTerritory() const;							// Exposed to Python: bFoundInForeignTerritory of the traits
	bool isNoGlobalWarmingInBorders() const;							// Exposed to Python: bNoGlobalWarmingInBorders of the traits
	int getTraitMovesChange(DomainTypes eDomain) const;					// added by Trait Workshop: iLandMovesChange / iSeaMovesChange of the traits
	int getGoldenAgeMovesChange(DomainTypes eDomain) const;				// Exposed to Python: iGoldenAgeLandMovesChange / iGoldenAgeSeaMovesChange of the traits
	bool isInlandCanals() const;										// Exposed to Python: bInlandCanals of the traits
	int getGoldInterest() const;									// Exposed to Python: gold of this turn from the traits
	int getDebtLimit() const;	// Exposed to Python: how far the treasury can go below 0 (iDebtTurns of the traits, added by Trait Workshop)
	int getMinGold(bool bPlanned) const;	// added by Trait Workshop: the lowest treasury at the end of a turn, 0 in BtS
	int getPeaceAngerPercentAnger() const;						// Exposed to Python: anger from PeaceAnger/iPerTurn of the traits
	void doPeaceAnger();										// added by Trait Workshop
	int sumTraitValues(int (CvTraitInfo::*pGetter)() const) const;								// added by Trait Workshop
	int sumTraitValues(int (CvTraitInfo::*pGetter)(int) const, int iArg) const;				// added by Trait Workshop
	int sumTraitValues(int (CvTraitInfo::*pGetter)(int, int) const, int iArg1, int iArg2) const;	// added by Trait Workshop
	// CityEffects of the traits (added by Trait Workshop): the sum of a value of the items whose CityCondition pCity meets
	int sumCityEffectValues(const CvCity* pCity, int (CityEffect::*pGetter)() const) const;
	int sumCityEffectValues(const CvCity* pCity, int (CityEffect::*pGetter)(int) const, int iArg, TraitTypes eTrait = NO_TRAIT) const;
	int sumCityEffectValues(const CvCity* pCity, int (CityEffect::*pGetter)(int, int) const, int iArg1, int iArg2) const;
	bool hasTraitFlag(bool (CvTraitInfo::*pGetter)() const) const;						// added by Trait Workshop
	TraitTypes findTraitWithFlag(bool (CvTraitInfo::*pGetter)() const) const;				// added by Trait Workshop: the first trait with the flag, or NO_TRAIT
	bool hasTraitFlag(bool (CvTraitInfo::*pGetter)(int) const, int iArg) const;			// added by Trait Workshop
	int getCultureRangeChange() const;							// Exposed to Python: iCultureRangeChange of the traits
	// CultureVictory and ExtraCultureLevels of the traits (added by Trait Workshop, CvCultureVictory.cpp)
	void applyCultureVictoryRule(int& iCities, int& iCulture) const;
	int getCultureVictoryCities(VictoryTypes eVictory) const;	// Exposed to Python
	int getCultureVictoryThreshold(VictoryTypes eVictory) const;	// Exposed to Python
	int getNumCultureVictoryCities() const;
	int getCultureVictoryGoal() const;
	bool isEasierCultureVictory() const;
	void getExtraCultureLevels(std::vector<int>& aiCultures) const;
	bool isObserver() const;										// added by Trait Workshop: the player watching in the AI observe mode
	void updateTraitBonusPlots(TraitTypes eTrait, bool bAdd);		// added by Trait Workshop: PrereqOrTraits of the bonuses
	int getCivilizationUnit(int iUnitClass) const;				// Exposed to Python: with UniqueUnits of the traits
	int getCivilizationBuilding(int iBuildingClass) const;		// Exposed to Python: with UniqueBuildings of the traits
	// Without the ones learned by conquest (added by Trait Workshop): UniqueUnits / UniqueBuildings of the traits, then the civilization
	int getNativeCivilizationUnit(int iUnitClass) const;
	int getNativeCivilizationBuilding(int iBuildingClass) const;
	// bConquestLearnUniqueUnits and bConquestLearnUniqueBuildings of the traits (added by Trait Workshop)
	bool isConquestLearnUniqueUnits() const;			// Exposed to Python
	bool isConquestLearnUniqueBuildings() const;		// Exposed to Python
	int getLearnedUnit(int iUnitClass) const;			// Exposed to Python: NO_UNIT if none
	int getLearnedBuilding(int iBuildingClass) const;	// Exposed to Python: NO_BUILDING if none
	void learnConquestUniques(PlayerTypes eOldOwner);
	// Conquest/bLearnFromVassals and bStackUniques of the traits (added by Trait Workshop)
	bool isLearnFromVassals() const;					// Exposed to Python
	bool isStackUniques() const;						// Exposed to Python
	bool isCivilizationUnit(UnitTypes eUnit) const;				// the player can train this unit of its class
	bool isCivilizationBuilding(BuildingTypes eBuilding) const;	// the same for buildings
	// What the player can train and construct: the index of a class gives its unit (getCivilizationUnit), the ones after the classes
	// are the learned uniques of bStackUniques
	int getNumTrainableUnits() const;					// Exposed to Python
	int getTrainableUnit(int iIndex) const;				// Exposed to Python: can be NO_UNIT
	int getNumConstructableBuildings() const;			// Exposed to Python
	int getConstructableBuilding(int iIndex) const;		// Exposed to Python: can be NO_BUILDING
	// CityFoundedTerrains of the traits (added by Trait Workshop)
	TerrainTypes getFoundedTerrain(const CvPlot* pCityPlot, const CvPlot* pPlot) const;
	void changeFoundedTerrains(const CvCity* pCity);
	// Barbarian/bHandOverCities of the traits (added by Trait Workshop)
	bool canHandOverToBarbarians(const CvCity* pCity) const;
	void handOverToBarbarians(CvCity* pCity);	// deletes pCity
	void initBarbarianDefenders(CvCity* pCity);	// the units the barbarians have in a new city
	void doBarbarianUnitsJoin();				// Barbarian/bUnitsJoin of the traits (added by Trait Workshop)
	int getBarbarianGatherRange() const;		// Barbarian/iGatherRange of the traits (added by Trait Workshop)
	void doBarbarianTechShare();				// Barbarian/bShareMilitaryTech of the traits (added by Trait Workshop)
	void updateBarbarianBonuses();				// Barbarian/bUseBonuses of the traits (added by Trait Workshop)
	int getBarbarianBonus(BonusTypes eBonus) const;	// added by Trait Workshop: counted by updateBarbarianBonuses
	int getNonMilitaryProductionModifier() const;	// Exposed to Python: iNonMilitaryProductionModifier of the traits (added by Trait Workshop)
	// FoodProduction of the traits and the civics (added by Trait Workshop): the cities build it with the surplus food, too
	bool isFoodProductionUnits() const;			// all the units
	bool isFoodProductionBuilding(BuildingTypes eBuilding) const;
	bool isFoodProductionProjects() const;
	int getUnitUpkeepModifier() const;			// iUnitUpkeepModifier of the traits (added by Trait Workshop)
	int getUnitSupplyModifier() const;			// iUnitSupplyModifier of the traits (added by Trait Workshop)
	void gainBasicTraitsOf(PlayerTypes eFrom, bool bAll, const char* szMessageKey);	// bGainTraitOnCapitalCapture / bGainTraitsOnElimination / GainTraitsOnFriendly (added by Trait Workshop)
	// Batch of 2026-11-17 of the traits (added by Trait Workshop)
	int getTraitStateReligionHealth() const;			// Exposed to Python
	int getGreatPeopleClassRateModifier(UnitClassTypes eUnitClass) const;	// Exposed to Python
	bool isAnyGreatPeopleClassRateModifier() const;
	bool isAnyImprovementSpecialistThreshold() const;	// added by Trait Workshop: ImprovementSpecialistThresholds of the traits
	int getSpecialistGreatPeoplePoints(SpecialistTypes eSpecialist) const;	// added by Trait Workshop: SpecialistGreatPeoplePoints of the traits
	int getEnemyMoveCostInBorders() const;			// Exposed to Python
	bool isCityConqueredBy(PlayerTypes ePlayer) const;	// Exposed to Python
	void setCityConqueredBy(PlayerTypes ePlayer, bool bNewValue);
	int getSpecialBuildingProductionModifier(SpecialBuildingTypes eSpecialBuilding) const;	// Exposed to Python
	int getKnownTechCostModifier() const;			// Exposed to Python
	int getKnownTechCostLimit() const;				// Exposed to Python
	int getKnownTechCostUnknownModifier() const;	// Exposed to Python (added by Trait Workshop)
	int getIgnoreTechPrereqEras() const;			// Exposed to Python (added by Trait Workshop)
	bool canIgnoreTechPrereqs(TechTypes eTech, bool bTrade = false) const;	// Exposed to Python (added by Trait Workshop)
	int getRivalTechCostModifier(TechTypes eTech) const;	// added by Trait Workshop: RivalTechCosts of the traits
	bool isTechPrereqsKnown(TechTypes eTech, bool bTrade) const;	// Exposed to Python (added by Trait Workshop)
	bool isConquestHeal() const;					// Exposed to Python
	bool isStackCityDefense() const;				// Exposed to Python
	bool isRevealWonderProduction() const;			// Exposed to Python
	bool isRevealWarPlans() const;					// Exposed to Python
	bool isRevealHiddenAttitude() const;			// Exposed to Python
	// Reveal of the traits or a passive espionage mission against eTarget (added by Trait Workshop; CvRevealedPlans.cpp)
	bool canSeeWonderProduction(PlayerTypes eTarget) const;	// Exposed to Python
	bool canSeeWarPlans(PlayerTypes eTarget) const;			// Exposed to Python
	bool canSeeHiddenAttitude(PlayerTypes eTarget) const;	// Exposed to Python
	bool isLongCountCalendar() const;				// Exposed to Python
	bool isImprovementUpgradeUnworked() const;		// Exposed to Python
	bool isUnsettleGreatPeople() const;				// Exposed to Python
	bool isClaimLastReligion() const;				// bClaimLastReligion of the traits (added by Trait Workshop)
	bool canClaimLastReligion() const;
	void claimLastReligion(ReligionTypes eSlotReligion);
	// RuleChanges of the traits (added by Trait Workshop, CvRuleChanges.cpp)
	int getRuleValue(TraitRuleTypes eRule) const;	// Exposed to Python
	void cacheRuleChanges() const;
	void updateTraitRules(TraitTypes eTrait, bool bAfter);
	// WonderReplica of the traits (added by Trait Workshop, CvWonderReplica.cpp)
	bool isWonderReplicaDefeatedOnly() const;
	bool hasDefeatedPlayer(PlayerTypes ePlayer) const;
	bool canReplicateWonder(BuildingClassTypes eBuildingClass) const;	// Exposed to Python
	bool isWorldWonderMaxedOut(BuildingClassTypes eBuildingClass, int iMaking) const;
	bool isWonderReplica(BuildingTypes eBuilding) const;	// Exposed to Python
	int getWonderReplicaCostModifier(BuildingTypes eBuilding) const;
	int getGreatPeoplePoolPercent() const;			// iGreatPeopleToCapitalPercent of the traits (added by Trait Workshop, CvGreatPeople.cpp)
	void doGreatPeoplePoolBirth();					// added by Trait Workshop
	int getGreatPeopleHurryGold() const;			// Exposed to Python
	UnitTypes getGreatPeopleHurryUnit() const;		// Exposed to Python: GreatPeopleHurry of the traits (added by Trait Workshop)
	int getCityRadiusGreatGeneralRateModifier(const CvPlot* pPlot) const;	// added by Trait Workshop
	bool isAnyStackPromotions() const;	// added by Trait Workshop
	void updateStackPromotions(CvPlot* pPlot);	// added by Trait Workshop
	void setStackPromotionsDeferred(bool bNewValue);	// added by Trait Workshop: during CvSelectionGroup::groupMove
	void updateAllStackPromotions(TraitTypes eTrait, int iChange);	// added by Trait Workshop
	bool canUnsettleSpecialist(SpecialistTypes eSpecialist) const;	// Exposed to Python (bUnsettleGreatPeople or UnsettleSpecialists of the traits, added by Trait Workshop)
	bool isIgnoreEvents() const;					// Exposed to Python
	bool isAvoidBadEvents() const;					// Exposed to Python
	bool isBadEventTriggered(const EventTriggeredData& kTriggeredData) const;	// added by Trait Workshop: Events/bAvoidBad of the traits
	bool isChainEventTriggered(const EventTriggeredData& kTriggeredData) const;	// added by Trait Workshop: bNoIgnore of the triggers
	int getEventChanceChange() const;				// Exposed to Python
	bool isNoFirstEventDelay() const;				// Exposed to Python
	int getEventChancePercent() const;				// Exposed to Python
	CvWString getIgnoreEventButtonText() const;		// added by Trait Workshop: Events/IgnoreButton of the traits
	bool isBuyCities() const;						// Exposed to Python
	int getDealCityValueModifier() const;			// Exposed to Python
	int getDealGoldLimitModifier() const;			// Exposed to Python
	int getDealGoldValueModifier() const;			// Exposed to Python
	bool isReexport() const;						// Exposed to Python: Deals/bReexport of the traits (added by Trait Workshop)
	bool isLendLease() const;						// Exposed to Python
	int getLendLeaseResearchPercent() const;		// Exposed to Python
	int getLendLeaseGoldPercent() const;			// Exposed to Python
	int getLendLeaseAttitudeChange() const;			// Exposed to Python
	int getLendLeaseAttitudeLimit() const;			// Exposed to Python
	bool isLendLeaseOpenBordersOnly() const;		// Exposed to Python
	bool isLendLeaseMilitaryOnly() const;			// Exposed to Python
	bool canLendLeaseTo(PlayerTypes eTarget) const;	// Exposed to Python: LendLease of the traits (added by Trait Workshop)
	void getLendLeaseUnits(const std::vector<CvUnit*>& apUnits, PlayerTypes eTarget, std::vector<CvUnit*>& apSent, int& iNumUnits, CvWString& szDenial) const;	// added by Trait Workshop
	void launchLendLeasePopup();					// added by Trait Workshop: LendLease of the traits
	void updateProductionTargets();					// added by Trait Workshop: ProductionTransfer of the processes (CvProductionTransfer.cpp)
	int getProductionTransferPercent(ProcessTypes eProcess) const;	// added by Trait Workshop; Exposed to Python
	bool isProcessTraitAllowed(ProcessTypes eProcess) const;	// added by Trait Workshop; Exposed to Python: PrereqOrTraits of the process
	int getProjectsCreated(ProjectTypes eProject) const;	// added by Trait Workshop; Exposed to Python: times that the cities of this player completed the project
	void changeProjectsCreated(ProjectTypes eProject, int iChange);	// added by Trait Workshop
	int getProjectStock(ProjectTypes eProject) const;	// added by Trait Workshop; Exposed to Python: iStockPerEra of the projects
	bool isProjectInStock(ProjectTypes eProject, bool bContinue, bool bTestVisible) const;	// added by Trait Workshop
	int growProjectCost(ProjectTypes eProject, int iCost) const;	// added by Trait Workshop: iCostGrowthPercent of the projects
	void launchProductionTargetPopup(ProcessTypes eProcess, int iCityID);	// added by Trait Workshop
	void sendProductionTarget(const CvPopupInfo& kInfo, int iButton) const;	// added by Trait Workshop
	void lendLease(PlayerTypes eTarget, int iUnitID);	// added by Trait Workshop: LendLease of the traits
	void changeLendLeaseAttitude(PlayerTypes eTarget);	// added by Trait Workshop: LendLease of the traits
	void receiveResearch(int iResearch);			// added by Trait Workshop: research for the current tech, or the overflow
	bool receiveEspionage(int iPoints);				// added by Trait Workshop: espionage points for the teams the player has met, or kept until then (traits). False if they are lost
	int getStockedEspionage() const;				// Exposed to Python: the points kept before the first contact (added by Trait Workshop)
	void ignoreEvent(int iEventTriggeredId);		// Exposed to Python: bIgnoreEvents of the traits (added by Trait Workshop)
	bool isNoCultureFlip() const;					// Exposed to Python: bNoCultureFlip or bNoRevoltAndNoCultureFlip of the traits
	bool isNoRevoltAndNoCultureFlip() const;		// Exposed to Python
	bool isInstantCultureFlip() const;				// Exposed to Python
	int getCultureRevoltChance() const;				// Exposed to Python: iCultureRevoltChance of the traits
	bool isCivicReplaced(CivicTypes eCivic) const;				// Exposed to Python: ReplacedCivic
	bool canDoCivicByTraits(CivicTypes eCivic) const;			// Exposed to Python: PrereqOrTraits, DisableTraits and ReplacedCivic, without the techs
	bool isCivicOrReplacing(CivicTypes eCivic) const;			// added by Trait Workshop
	void getFavoriteCivicTraits(CivicTypes eCivic, std::vector<TraitTypes>& aeTraits) const;	// added by Trait Workshop
	bool isFavoriteCivicWithTraits(CivicTypes eCivic) const;	// Exposed to Python: bFavoriteCivic
	CivicTypes getInitialCivic(CivicOptionTypes eCivicOption) const;	// added by Trait Workshop
	bool isMaxCitiesReached() const;									// Exposed to Python
	bool isIgnoreObsoleteBuilding(BuildingTypes eBuilding) const;		// Exposed to Python
	bool isIgnoreObsoleteSpecialBuilding(SpecialBuildingTypes eSpecialBuilding) const;	// Exposed to Python
	bool isObsoleteBuilding(BuildingTypes eBuilding) const;				// Exposed to Python
	// The route a feature counts as in the territory of this player (traits; the best one, added by Trait Workshop)
	RouteTypes getFeatureRouteType(FeatureTypes eFeature) const;		// Exposed to Python
	RouteTypes getTerritoryRouteType(const CvPlot* pPlot) const;		// added by Trait Workshop: TerritoryRoutes of the traits
	// Civ5 abilities (added by Trait Workshop): traits (and buildings in any city for NewCityCultureLevel), on each call
	int getGoldenAgeGreatPeopleRateModifier() const;		// Exposed to Python
	int getTraitBonusYieldChange(BonusTypes eBonus, YieldTypes eYield) const;
	int getCapitalBuildingProductionModifier() const;		// Exposed to Python
	int getPillageGoldModifier() const;					// Exposed to Python
	int getCityCaptureGoldModifier() const;				// Exposed to Python
	int getUnitCostModifier() const;				// Exposed to Python
	int getBuildingCostModifier() const;			// Exposed to Python
	int getBuildingProductionCost(BuildingTypes eBuilding) const;	// Exposed to Python: with BuildingCosts of the traits, -1 if it cannot be constructed (added by Trait Workshop)
	CultureLevelTypes getNewCityCultureLevel() const;		// Exposed to Python
	int getProductionModifier(BuildingTypes eBuilding) const;
	int getProductionModifier(ProjectTypes eProject) const;

	DllExport int getBuildingClassPrereqBuilding(BuildingTypes eBuilding, BuildingClassTypes ePrereqBuildingClass, int iExtra = 0) const;	// Exposed to Python
	void removeBuildingClass(BuildingClassTypes eBuildingClass);																		// Exposed to Python
	void processBuilding(BuildingTypes eBuilding, int iChange, CvArea* pArea);

	int getBuildCost(const CvPlot* pPlot, BuildTypes eBuild) const;
	bool canBuild(const CvPlot* pPlot, BuildTypes eBuild, bool bTestEra = false, bool bTestVisible = false) const;	// Exposed to Python
	bool hasBuildPrereq(BuildTypes eBuild) const;	// added by Trait Workshop: PrereqOrTraits of the build and UniqueBuilds of the civilization
	bool canBuildByTraits(BuildTypes eBuild) const;	// Exposed to Python: PrereqOrTraits and ReplacedBuild of the builds
	bool canBuildImprovementByTraits(ImprovementTypes eImprovement) const;	// added by Trait Workshop: the list of the advanced start
	RouteTypes getBestRoute(CvPlot* pPlot = NULL) const;																						// Exposed to Python
	int getImprovementUpgradeRate() const;																													// Exposed to Python

	int calculateTotalYield(YieldTypes eYield) const;																											// Exposed to Python
	int calculateTotalExports(YieldTypes eYield) const;																										// Exposed to Python
	int calculateTotalImports(YieldTypes eYield) const;																										// Exposed to Python

	int calculateTotalCityHappiness() const;																															// Exposed to Python
	int calculateTotalCityUnhappiness() const;																														// Exposed to Python

	int calculateTotalCityHealthiness() const;																														// Exposed to Python
	int calculateTotalCityUnhealthiness() const;																													// Exposed to Python

	int calculateUnitCost(int& iFreeUnits, int& iFreeMilitaryUnits, int& iPaidUnits, int& iPaidMilitaryUnits, int& iBaseUnitCost, int& iMilitaryCost, int& iExtraCost) const;
	int calculateUnitCost() const;																																				// Exposed to Python
	int calculateUnitSupply(int& iPaidUnits, int& iBaseSupplyCost) const;																	// Exposed to Python
	int calculateUnitSupply() const;																																			// Exposed to Python
	int calculatePreInflatedCosts() const;																																// Exposed to Python
	int calculateInflationRate() const;																																		// Exposed to Python
	int calculateInflatedCosts() const;																																		// Exposed to Python

	int calculateBaseNetGold() const;
	int calculateBaseNetResearch(TechTypes eTech = NO_TECH) const;   // Exposed to Python
	int calculateResearchModifier(TechTypes eTech) const;   // Exposed to Python
	int calculateGoldRate() const;																																				// Exposed to Python
	int calculateResearchRate(TechTypes eTech = NO_TECH) const;																						// Exposed to Python
	int calculateTotalCommerce() const;

	bool isResearch() const;																																							// Exposed to Python
	DllExport bool canEverResearch(TechTypes eTech) const;																								// Exposed to Python
	DllExport bool canResearch(TechTypes eTech, bool bTrade = false) const;																// Exposed to Python
	DllExport TechTypes getCurrentResearch() const;																												// Exposed to Python
	bool isCurrentResearchRepeat() const;																																	// Exposed to Python
	bool isNoResearchAvailable() const;																																		// Exposed to Python
	DllExport int getResearchTurnsLeft(TechTypes eTech, bool bOverflow) const;														// Exposed to Python

	bool isCivic(CivicTypes eCivic) const;																																// Exposed to Python
	bool isNoForcedCivics() const;	// Exposed to Python: bNoForcedCivics of a civic the player runs (added by Trait Workshop)
	bool hasCivicFlag(bool (CvCivicInfo::*pGetter)() const) const;	// added by Trait Workshop: a civic the player runs has the flag
	bool isForcedCivicOption(CivicOptionTypes eCivicOption) const;	// Exposed to Python: the resolutions force the civic option on this player (added by Trait Workshop)
	bool canDoCivics(CivicTypes eCivic) const;																														// Exposed to Python
	DllExport bool canRevolution(CivicTypes* paeNewCivics) const;																					// Exposed to Python
	DllExport void revolution(CivicTypes* paeNewCivics, bool bForce = false);												// Exposed to Python
	int getCivicPercentAnger(CivicTypes eCivic, bool bIgnore = false) const;																										// Exposed to Python

	bool canDoReligion(ReligionTypes eReligion) const;																										// Exposed to Python
	bool canChangeReligion() const;																																				// Exposed to Python
	DllExport bool canConvert(ReligionTypes eReligion) const;																							// Exposed to Python
	DllExport void convert(ReligionTypes eReligion);																								// Exposed to Python
	bool hasHolyCity(ReligionTypes eReligion) const;																											// Exposed to Python
	int countHolyCities() const;																																					// Exposed to Python
	DllExport void foundReligion(ReligionTypes eReligion, ReligionTypes eSlotReligion, bool bAward);																										// Exposed to Python

	bool hasHeadquarters(CorporationTypes eCorporation) const;																											// Exposed to Python
	int countHeadquarters() const;																																					// Exposed to Python
	int countCorporations(CorporationTypes eCorporation) const;																																					// Exposed to Python
	void foundCorporation(CorporationTypes eCorporation);																										// Exposed to Python

	DllExport int getCivicAnarchyLength(CivicTypes* paeNewCivics) const;																	// Exposed to Python
	DllExport int getReligionAnarchyLength() const;																												// Exposed to Python

	DllExport int unitsRequiredForGoldenAge() const;																											// Exposed to Python
	int unitsGoldenAgeCapable() const;																																		// Exposed to Python
	DllExport int unitsGoldenAgeReady() const;																														// Exposed to Python
	void killGoldenAgeUnits(CvUnit* pUnitAlive);

	DllExport int greatPeopleThreshold(bool bMilitary = false) const;																														// Exposed to Python
	int specialistYield(SpecialistTypes eSpecialist, YieldTypes eYield) const;														// Exposed to Python
	int specialistCommerce(SpecialistTypes eSpecialist, CommerceTypes eCommerce) const;										// Exposed to Python

	DllExport CvPlot* getStartingPlot() const;																																			// Exposed to Python
	CvPlot* getHomePlot() const;	// added by Trait Workshop: the capital, or the starting plot before the first city
	DllExport void setStartingPlot(CvPlot* pNewValue, bool bUpdateStartDist);												// Exposed to Python

	DllExport int getTotalPopulation() const;																															// Exposed to Python
	int getAveragePopulation() const;																																			// Exposed to Python
	void changeTotalPopulation(int iChange);
	long getRealPopulation() const;																																				// Exposed to Python
	int getReligionPopulation(ReligionTypes eReligion) const;

	int getTotalLand() const;																																							// Exposed to Python
	void changeTotalLand(int iChange);

	int getTotalLandScored() const;																																				// Exposed to Python
	void changeTotalLandScored(int iChange);

	DllExport int getGold() const;																																				// Exposed to Python
	DllExport void setGold(int iNewValue);																													// Exposed to Python
	DllExport void changeGold(int iChange);																													// Exposed to Python

	int getGoldPerTurn() const;																																						// Exposed to Python

	DllExport int getAdvancedStartPoints() const;																																				// Exposed to Python
	DllExport void setAdvancedStartPoints(int iNewValue);																													// Exposed to Python
	DllExport void changeAdvancedStartPoints(int iChange);																													// Exposed to Python

	int getEspionageSpending(TeamTypes eAgainstTeam, int iTotalPoints = -1) const;	// Exposed to Python. iTotalPoints: -1 = the espionage commerce rate (added by Trait Workshop)
	DllExport bool canDoEspionageMission(EspionageMissionTypes eMission, PlayerTypes eTargetPlayer, const CvPlot* pPlot, int iExtraData, const CvUnit* pUnit) const;		// Exposed to Python
	int getEspionageMissionBaseCost(EspionageMissionTypes eMission, PlayerTypes eTargetPlayer, const CvPlot* pPlot, int iExtraData, const CvUnit* pSpyUnit) const;
	int getEspionageMissionCost(EspionageMissionTypes eMission, PlayerTypes eTargetPlayer, const CvPlot* pPlot = NULL, int iExtraData = -1, const CvUnit* pSpyUnit = NULL) const;		// Exposed to Python
	int getEspionageMissionCostModifier(EspionageMissionTypes eMission, PlayerTypes eTargetPlayer, const CvPlot* pPlot = NULL, int iExtraData = -1, const CvUnit* pSpyUnit = NULL) const;
	bool doEspionageMission(EspionageMissionTypes eMission, PlayerTypes eTargetPlayer, CvPlot* pPlot, int iExtraData, CvUnit* pUnit);

	int getEspionageSpendingWeightAgainstTeam(TeamTypes eIndex) const;																							// Exposed to Python
	void setEspionageSpendingWeightAgainstTeam(TeamTypes eIndex, int iValue);																		// Exposed to Python
	DllExport void changeEspionageSpendingWeightAgainstTeam(TeamTypes eIndex, int iChange);																// Exposed to Python

	bool canStealTech(PlayerTypes eTarget, TechTypes eTech) const;
	bool canForceCivics(PlayerTypes eTarget, CivicTypes eCivic, bool bAnyCivic = false) const;	// bAnyCivic added by Trait Workshop
	bool canForceReligion(PlayerTypes eTarget, ReligionTypes eReligion, bool bAnyReligion = false) const;	// bAnyReligion added by Trait Workshop
	bool canSpyDestroyUnit(PlayerTypes eTarget, CvUnit& kUnit) const;
	bool canSpyBribeUnit(PlayerTypes eTarget, CvUnit& kUnit) const;
	bool canSpyDestroyBuilding(PlayerTypes eTarget, BuildingTypes eBuilding) const;
	bool canSpyDestroyProject(PlayerTypes eTarget, ProjectTypes eProject) const;
	// Espionage (added by Trait Workshop)
	bool isEspionageMissionAllowed(EspionageMissionTypes eMission) const;	// Exposed to Python
	SpecialistTypes getSpyGreatPersonTarget(const CvCity* pCity, int iExtraData) const;
	UnitTypes getGreatPersonUnit(SpecialistTypes eSpecialist) const;	// Exposed to Python
	// SmuggleBonuses of the espionage missions (added by Trait Workshop; CvSmuggling.cpp)
	bool hasSmuggleMission() const;
	BonusTypes getSmuggleBonus(EspionageMissionTypes eMission, PlayerTypes eTargetPlayer, const CvPlot* pPlot) const;
	bool doSmuggleMission(EspionageMissionTypes eMission, PlayerTypes eTargetPlayer, const CvPlot* pPlot, CvWString& szTargetMessage);
	// BuyCity of the espionage missions (added by Trait Workshop; CvBuyCity.cpp)
	bool isBuyCityMissionOpen(EspionageMissionTypes eMission) const;
	bool hasBuyCityMission() const;
	CvUnit* getBuyCityUnit(const CvCity* pCity) const;
	bool canBuyCity(EspionageMissionTypes eMission, const CvCity* pCity) const;
	int countBuyCityDefenders(const CvCity* pCity) const;
	int getBuyCityCostModifier(EspionageMissionTypes eMission, const CvCity* pCity) const;
	void buyCity(EspionageMissionTypes eMission, CvCity* pCity, CvWString& szTargetMessage);
	bool hasOwnBonus(BonusTypes eBonus) const;
	int getSmuggledBonus(BonusTypes eBonus) const;	// Exposed to Python
	void changeSmuggledBonus(BonusTypes eBonus, int iChange);

	DllExport void doAdvancedStartAction(AdvancedStartActionTypes eAction, int iX, int iY, int iData, bool bAdd);
	DllExport int getAdvancedStartUnitCost(UnitTypes eUnit, bool bAdd, CvPlot* pPlot = NULL) const;																													// Exposed to Python 
	DllExport int getAdvancedStartCityCost(bool bAdd, CvPlot* pPlot = NULL) const;																													// Exposed to Python 
	DllExport int getAdvancedStartPopCost(bool bAdd, CvCity* pCity = NULL) const;																													// Exposed to Python 
	DllExport int getAdvancedStartCultureCost(bool bAdd, CvCity* pCity = NULL) const;																													// Exposed to Python 
	DllExport int getAdvancedStartBuildingCost(BuildingTypes eBuilding, bool bAdd, CvCity* pCity = NULL) const;																													// Exposed to Python 
	DllExport int getAdvancedStartImprovementCost(ImprovementTypes eImprovement, bool bAdd, CvPlot* pPlot = NULL) const;																													// Exposed to Python 
	DllExport int getAdvancedStartRouteCost(RouteTypes eRoute, bool bAdd, CvPlot* pPlot = NULL) const;																													// Exposed to Python 
	DllExport int getAdvancedStartTechCost(TechTypes eTech, bool bAdd) const;																													// Exposed to Python 
	DllExport int getAdvancedStartVisibilityCost(bool bAdd, CvPlot* pPlot = NULL) const;																													// Exposed to Python 

	DllExport int getGoldenAgeTurns() const;																															// Exposed to Python  
	DllExport bool isGoldenAge() const;																																		// Exposed to Python 
	void changeGoldenAgeTurns(int iChange);																													// Exposed to Python 
	int getGoldenAgeLength() const;

	int getNumUnitGoldenAges() const;																																			// Exposed to Python 
	void changeNumUnitGoldenAges(int iChange);																											// Exposed to Python 

	int getAnarchyTurns() const;																																					// Exposed to Python
	DllExport bool isAnarchy() const;																																			// Exposed to Python
	void changeAnarchyTurns(int iChange);																														// Exposed to Python

	int getStrikeTurns() const;																																						// Exposed to Python
	void changeStrikeTurns(int iChange);

	int getMaxAnarchyTurns() const;																																				// Exposed to Python 
	void updateMaxAnarchyTurns();

	int getAnarchyModifier() const;																																				// Exposed to Python 
	void changeAnarchyModifier(int iChange);

	int getGoldenAgeModifier() const;																																				// Exposed to Python 
	void changeGoldenAgeModifier(int iChange);

	int getHurryModifier() const;																																					// Exposed to Python
	void changeHurryModifier(int iChange);

	void createGreatPeople(UnitTypes eGreatPersonUnit, bool bIncrementThreshold, bool bIncrementExperience, int iX, int iY);

	int getGreatPeopleCreated() const;																																		// Exposed to Python
	void incrementGreatPeopleCreated();

	int getGreatGeneralsCreated() const;																																		// Exposed to Python
	void incrementGreatGeneralsCreated();

	int getGreatPeopleThresholdModifier() const;																													// Exposed to Python
	void changeGreatPeopleThresholdModifier(int iChange);										

	int getGreatGeneralsThresholdModifier() const;																													// Exposed to Python
	void changeGreatGeneralsThresholdModifier(int iChange);										

	int getGreatPeopleRateModifier() const;																																// Exposed to Python
	void changeGreatPeopleRateModifier(int iChange);

	int getGreatGeneralRateModifier() const;																																// Exposed to Python
	void changeGreatGeneralRateModifier(int iChange);

	int getDomesticGreatGeneralRateModifier() const;																																// Exposed to Python
	void changeDomesticGreatGeneralRateModifier(int iChange);

	int getStateReligionGreatPeopleRateModifier() const;																									// Exposed to Python
	void changeStateReligionGreatPeopleRateModifier(int iChange);

	int getMaxGlobalBuildingProductionModifier() const;																										// Exposed to Python
	void changeMaxGlobalBuildingProductionModifier(int iChange);

	int getMaxTeamBuildingProductionModifier() const;																											// Exposed to Python 
	void changeMaxTeamBuildingProductionModifier(int iChange);

	int getMaxPlayerBuildingProductionModifier() const;																										// Exposed to Python
	void changeMaxPlayerBuildingProductionModifier(int iChange);

	int getFreeExperience() const;																																				// Exposed to Python
	void changeFreeExperience(int iChange);

	int getFeatureProductionModifier() const;																															// Exposed to Python
	void changeFeatureProductionModifier(int iChange);

	int getWorkerSpeedModifier() const;																																		// Exposed to Python
	void changeWorkerSpeedModifier(int iChange);

	int getImprovementUpgradeRateModifier() const;																									// Exposed to Python
	void changeImprovementUpgradeRateModifier(int iChange);

	int getMilitaryProductionModifier() const;																											// Exposed to Python
	void changeMilitaryProductionModifier(int iChange);

	int getSpaceProductionModifier() const;																																// Exposed to Python  
	void changeSpaceProductionModifier(int iChange);

	int getCityDefenseModifier() const;																																		// Exposed to Python
	void changeCityDefenseModifier(int iChange);

	int getNumNukeUnits() const;																																					// Exposed to Python
	void changeNumNukeUnits(int iChange);

	int getNumOutsideUnits() const;																																				// Exposed to Python
	void changeNumOutsideUnits(int iChange);

	int getBaseFreeUnits() const;																																					// Exposed to Python
	void changeBaseFreeUnits(int iChange);

	int getBaseFreeMilitaryUnits() const;																																	// Exposed to Python
	void changeBaseFreeMilitaryUnits(int iChange);

	int getFreeUnitsPopulationPercent() const;																														// Exposed to Python
	void changeFreeUnitsPopulationPercent(int iChange);

	int getFreeMilitaryUnitsPopulationPercent() const;																										// Exposed to Python
	void changeFreeMilitaryUnitsPopulationPercent(int iChange);											

	int getGoldPerUnit() const;																																								// Exposed to Python
	void changeGoldPerUnit(int iChange);															

	int getGoldPerMilitaryUnit() const;																																				// Exposed to Python
	void changeGoldPerMilitaryUnit(int iChange);

	int getExtraUnitCost() const;																																							// Exposed to Python 
	void changeExtraUnitCost(int iChange);

	int getNumMilitaryUnits() const;																																					// Exposed to Python
	void changeNumMilitaryUnits(int iChange);													

	int getHappyPerMilitaryUnit() const;																																			// Exposed to Python
	void changeHappyPerMilitaryUnit(int iChange);												

	int getMilitaryFoodProductionCount() const;														
	bool isMilitaryFoodProduction() const;																																		// Exposed to Python
	void changeMilitaryFoodProductionCount(int iChange);

	int getHighestUnitLevel() const;																																					// Exposed to Python
	void setHighestUnitLevel(int iNewValue);

	int getConscriptCount() const;																																						// Exposed to Python
	void setConscriptCount(int iNewValue);																															// Exposed to Python
	void changeConscriptCount(int iChange);																															// Exposed to Python

	DllExport int getMaxConscript() const;																																		// Exposed to Python
	void changeMaxConscript(int iChange);														

	DllExport int getOverflowResearch() const;																																// Exposed to Python
	void setOverflowResearch(int iNewValue);																														// Exposed to Python
	void changeOverflowResearch(int iChange);																														// Exposed to Python

	int getNoUnhealthyPopulationCount() const;
	bool isNoUnhealthyPopulation() const;																																			// Exposed to Python
	void changeNoUnhealthyPopulationCount(int iChange);

	int getExpInBorderModifier() const;
	void changeExpInBorderModifier(int iChange);

	int getBuildingOnlyHealthyCount() const;
	bool isBuildingOnlyHealthy() const;																																				// Exposed to Python
	void changeBuildingOnlyHealthyCount(int iChange);

	int getDistanceMaintenanceModifier() const;																																// Exposed to Python
	void changeDistanceMaintenanceModifier(int iChange);

	int getNumCitiesMaintenanceModifier() const;																															// Exposed to Python
	void changeNumCitiesMaintenanceModifier(int iChange);

	int getCorporationMaintenanceModifier() const;																															// Exposed to Python
	void changeCorporationMaintenanceModifier(int iChange);

	int getTotalMaintenance() const;																																					// Exposed to Python
	void changeTotalMaintenance(int iChange);

	int getUpkeepModifier() const;																																						// Exposed to Python
	void changeUpkeepModifier(int iChange);

	int getLevelExperienceModifier() const;																																						// Exposed to Python
	void changeLevelExperienceModifier(int iChange);

	DllExport int getExtraHealth() const;																																			// Exposed to Python
	void changeExtraHealth(int iChange);

	int getBuildingGoodHealth() const;																																				// Exposed to Python
	void changeBuildingGoodHealth(int iChange);

	int getBuildingBadHealth() const;																																					// Exposed to Python
	void changeBuildingBadHealth(int iChange);

	int getExtraHappiness() const;																																						// Exposed to Python
	void changeExtraHappiness(int iChange);

	int getBuildingHappiness() const;																																					// Exposed to Python
	void changeBuildingHappiness(int iChange);

	int getLargestCityHappiness() const;																																			// Exposed to Python
	void changeLargestCityHappiness(int iChange);

	int getWarWearinessPercentAnger() const;																																	// Exposed to Python 
	void updateWarWearinessPercentAnger();
	int getModifiedWarWearinessPercentAnger(int iWarWearinessPercentAnger) const;
	int getWarWearinessAngerPercentAgainst(PlayerTypes ePlayer) const;	// added by Trait Workshop. Exposed to Python

	int getWarWearinessModifier() const;																																			// Exposed to Python
	void changeWarWearinessModifier(int iChange);

	int getFreeSpecialist() const;																																						// Exposed to Python
	void changeFreeSpecialist(int iChange);

	int getNoForeignTradeCount() const;
	bool isNoForeignTrade() const;																																						// Exposed to Python
	void changeNoForeignTradeCount(int iChange);

	int getNoCorporationsCount() const;
	bool isNoCorporations() const;																																						// Exposed to Python
	void changeNoCorporationsCount(int iChange);

	int getNoForeignCorporationsCount() const;
	bool isNoForeignCorporations() const;																																						// Exposed to Python
	void changeNoForeignCorporationsCount(int iChange);

	int getCoastalTradeRoutes() const;																																				// Exposed to Python
	void changeCoastalTradeRoutes(int iChange);																													// Exposed to Python

	int getTradeRoutes() const;																																								// Exposed to Python
	void changeTradeRoutes(int iChange);																																// Exposed to Python

	DllExport int getRevolutionTimer() const;																																	// Exposed to Python
	void setRevolutionTimer(int iNewValue);
	void changeRevolutionTimer(int iChange);

	int getConversionTimer() const;																																						// Exposed to Python
	void setConversionTimer(int iNewValue);
	void changeConversionTimer(int iChange);

	int getStateReligionCount() const;
	bool isStateReligion() const;																																							// Exposed to Python
	void changeStateReligionCount(int iChange);

	int getNoNonStateReligionSpreadCount() const;
	DllExport bool isNoNonStateReligionSpread() const;																												// Exposed to Python
	void changeNoNonStateReligionSpreadCount(int iChange);

	DllExport int getStateReligionHappiness() const;																													// Exposed to Python
	void changeStateReligionHappiness(int iChange);

	int getNonStateReligionHappiness() const;																																	// Exposed to Python
	void changeNonStateReligionHappiness(int iChange);

	int getStateReligionUnitProductionModifier() const;																												// Exposed to Python 
	void changeStateReligionUnitProductionModifier(int iChange);

	int getStateReligionBuildingProductionModifier() const;																										// Exposed to Python
	void changeStateReligionBuildingProductionModifier(int iChange);																		// Exposed to Python

	int getStateReligionFreeExperience() const;																																// Exposed to Python
	void changeStateReligionFreeExperience(int iChange);

	DllExport CvCity* getCapitalCity() const;																																	// Exposed to Python
	void setCapitalCity(CvCity* pNewCapitalCity);

	int getCitiesLost() const;																																								// Exposed to Python
	void changeCitiesLost(int iChange);

	int getWinsVsBarbs() const;																																								// Exposed to Python
	void changeWinsVsBarbs(int iChange);

	DllExport int getAssets() const;																																					// Exposed to Python
	void changeAssets(int iChange);																																			// Exposed to Python  

	DllExport int getPower() const;																																						// Exposed to Python
	void changePower(int iChange);

	DllExport int getPopScore(bool bCheckVassal = true) const;																																				// Exposed to Python
	void changePopScore(int iChange);																																		// Exposed to Python  
	DllExport int getLandScore(bool bCheckVassal = true) const;																																				// Exposed to Python
	void changeLandScore(int iChange);																																	// Exposed to Python  
	DllExport int getTechScore() const;																																				// Exposed to Python
	void changeTechScore(int iChange);																																	// Exposed to Python  
	DllExport int getWondersScore() const;																																		// Exposed to Python
	void changeWondersScore(int iChange);	// Exposed to Python  

	int getCombatExperience() const; 	// Exposed to Python  
	void setCombatExperience(int iExperience);   // Exposed to Python
	void changeCombatExperience(int iChange);   // Exposed to Python

	DllExport bool isConnected() const;
	DllExport int getNetID() const;
	DllExport void setNetID(int iNetID);
	DllExport void sendReminder();

	uint getStartTime() const;
	DllExport void setStartTime(uint uiStartTime);
	DllExport uint getTotalTimePlayed() const;																																// Exposed to Python			  
																																																			
	bool isMinorCiv() const;																																									// Exposed to Python			
																																																			
	DllExport bool isAlive() const;																																						// Exposed to Python			
	DllExport bool isEverAlive() const;																																				// Exposed to Python			
	void setAlive(bool bNewValue);
	void verifyAlive();

	DllExport bool isTurnActive() const;																			
	DllExport void setTurnActive(bool bNewValue, bool bDoTurn = true);

	bool isAutoMoves() const;
	DllExport void setAutoMoves(bool bNewValue);
	DllExport void setTurnActiveForPbem(bool bActive);

	DllExport bool isPbemNewTurn() const;
	DllExport void setPbemNewTurn(bool bNew);

	bool isEndTurn() const;
	DllExport void setEndTurn(bool bNewValue);

	DllExport bool isTurnDone() const;

	bool isExtendedGame() const;																																			// Exposed to Python					
	DllExport void makeExtendedGame();																													
																																															
	bool isFoundedFirstCity() const;																																	// Exposed to Python					
	void setFoundedFirstCity(bool bNewValue);																										
																																															
	DllExport bool isStrike() const;																																	// Exposed to Python					
	void setStrike(bool bNewValue);																															

	DllExport PlayerTypes getID() const;																												// Exposed to Python					
																																															
	DllExport HandicapTypes getHandicapType() const;																									// Exposed to Python					
																																															
	DllExport CivilizationTypes getCivilizationType() const;																					// Exposed to Python					
																																															
	DllExport LeaderHeadTypes getLeaderType() const;																									// Exposed to Python					
																																															
	LeaderHeadTypes getPersonalityType() const;																												// Exposed to Python									
	void setPersonalityType(LeaderHeadTypes eNewValue);																					// Exposed to Python									
																																																				
	DllExport EraTypes getCurrentEra() const;																										// Exposed to Python									
	void setCurrentEra(EraTypes eNewValue);																											
																																															
	ReligionTypes getLastStateReligion() const;																												
	DllExport ReligionTypes getStateReligion() const;																									// Exposed to Python					
	void setLastStateReligion(ReligionTypes eNewValue);																					// Exposed to Python					
																																															
	PlayerTypes getParent() const;
	void setParent(PlayerTypes eParent);

	DllExport TeamTypes getTeam() const;																												// Exposed to Python					
	void setTeam(TeamTypes eTeam);		
	void updateTeamType();
																																																							
	DllExport PlayerColorTypes getPlayerColor() const;																								// Exposed to Python									
	DllExport int getPlayerTextColorR() const;																												// Exposed to Python								
	DllExport int getPlayerTextColorG() const;																												// Exposed to Python									
	DllExport int getPlayerTextColorB() const;																												// Exposed to Python									
	DllExport int getPlayerTextColorA() const;																												// Exposed to Python									
																																									
	int getSeaPlotYield(YieldTypes eIndex) const;																											// Exposed to Python
	void changeSeaPlotYield(YieldTypes eIndex, int iChange);

	int getYieldRateModifier(YieldTypes eIndex) const;																								// Exposed to Python
	void changeYieldRateModifier(YieldTypes eIndex, int iChange);

	int getCapitalYieldRateModifier(YieldTypes eIndex) const;																					// Exposed to Python
	void changeCapitalYieldRateModifier(YieldTypes eIndex, int iChange);

	int getExtraYieldThreshold(YieldTypes eIndex) const;																							// Exposed to Python
	void updateExtraYieldThreshold(YieldTypes eIndex);

	int getTradeYieldModifier(YieldTypes eIndex) const;																								// Exposed to Python
	void changeTradeYieldModifier(YieldTypes eIndex, int iChange);

	int getFreeCityCommerce(CommerceTypes eIndex) const;																							// Exposed to Python
	void changeFreeCityCommerce(CommerceTypes eIndex, int iChange);

	int getCommercePercent(CommerceTypes eIndex) const;																								// Exposed to Python
	void setCommercePercent(CommerceTypes eIndex, int iNewValue);																// Exposed to Python
	DllExport void changeCommercePercent(CommerceTypes eIndex, int iChange);										// Exposed to Python

	int getCommerceRate(CommerceTypes eIndex) const;																									// Exposed to Python
	void changeCommerceRate(CommerceTypes eIndex, int iChange);

	int getCommerceRateModifier(CommerceTypes eIndex) const;																					// Exposed to Python
	void changeCommerceRateModifier(CommerceTypes eIndex, int iChange);

	int getCapitalCommerceRateModifier(CommerceTypes eIndex) const;																		// Exposed to Python
	void changeCapitalCommerceRateModifier(CommerceTypes eIndex, int iChange);

	int getStateReligionBuildingCommerce(CommerceTypes eIndex) const;																	// Exposed to Python
	void changeStateReligionBuildingCommerce(CommerceTypes eIndex, int iChange);

	int getSpecialistExtraCommerce(CommerceTypes eIndex) const;																				// Exposed to Python
	void changeSpecialistExtraCommerce(CommerceTypes eIndex, int iChange);

	int getCommerceFlexibleCount(CommerceTypes eIndex) const;
	bool isCommerceFlexible(CommerceTypes eIndex) const;																							// Exposed to Python
	void changeCommerceFlexibleCount(CommerceTypes eIndex, int iChange);

	int getGoldPerTurnByPlayer(PlayerTypes eIndex) const;																							// Exposed to Python
	void changeGoldPerTurnByPlayer(PlayerTypes eIndex, int iChange);

	bool isFeatAccomplished(FeatTypes eIndex) const;																									// Exposed to Python
	void setFeatAccomplished(FeatTypes eIndex, bool bNewValue);																	// Exposed to Python

	DllExport bool isOption(PlayerOptionTypes eIndex) const;																		// Exposed to Python
	DllExport void setOption(PlayerOptionTypes eIndex, bool bNewValue);													// Exposed to Python

	DllExport bool isLoyalMember(VoteSourceTypes eVoteSource) const;																		// Exposed to Python
	DllExport void setLoyalMember(VoteSourceTypes eVoteSource, bool bNewValue);													// Exposed to Python

	DllExport bool isPlayable() const;
	DllExport void setPlayable(bool bNewValue);

	int getBonusExport(BonusTypes eIndex) const;																											// Exposed to Python
	void changeBonusExport(BonusTypes eIndex, int iChange);

	int getBonusImport(BonusTypes eIndex) const;																											// Exposed to Python
	void changeBonusImport(BonusTypes eIndex, int iChange);

	int getImprovementCount(ImprovementTypes eIndex) const;																						// Exposed to Python
	void changeImprovementCount(ImprovementTypes eIndex, int iChange);

	int getFreeBuildingCount(BuildingTypes eIndex) const;
	bool isBuildingFree(BuildingTypes eIndex) const;																									// Exposed to Python
	void changeFreeBuildingCount(BuildingTypes eIndex, int iChange);

	int getExtraBuildingHappiness(BuildingTypes eIndex) const;																				// Exposed to Python
	void changeExtraBuildingHappiness(BuildingTypes eIndex, int iChange);
	int getExtraBuildingHealth(BuildingTypes eIndex) const;																				// Exposed to Python
	void changeExtraBuildingHealth(BuildingTypes eIndex, int iChange);

	int getFeatureHappiness(FeatureTypes eIndex) const;																								// Exposed to Python
	void changeFeatureHappiness(FeatureTypes eIndex, int iChange);

	int getUnitClassCount(UnitClassTypes eIndex) const;																								// Exposed to Python
	bool isUnitClassMaxedOut(UnitClassTypes eIndex, int iExtra = 0) const;														// Exposed to Python
	void changeUnitClassCount(UnitClassTypes eIndex, int iChange);
	int getUnitClassTrained(UnitClassTypes eIndex) const;	// units of the class completed in the cities (added by Trait Workshop)
	void changeUnitClassTrained(UnitClassTypes eIndex, int iChange);
	int getUnitClassMaking(UnitClassTypes eIndex) const;																							// Exposed to Python
	void changeUnitClassMaking(UnitClassTypes eIndex, int iChange);
	int getUnitClassCountPlusMaking(UnitClassTypes eIndex) const;																			// Exposed to Python

	int getBuildingClassCount(BuildingClassTypes eIndex) const;																				// Exposed to Python
	bool isBuildingClassMaxedOut(BuildingClassTypes eIndex, int iExtra = 0) const;										// Exposed to Python
	void changeBuildingClassCount(BuildingClassTypes eIndex, int iChange);
	int getBuildingClassMaking(BuildingClassTypes eIndex) const;																			// Exposed to Python 
	void changeBuildingClassMaking(BuildingClassTypes eIndex, int iChange);
	int getBuildingClassCountPlusMaking(BuildingClassTypes eIndex) const;															// Exposed to Python

	int getHurryCount(HurryTypes eIndex) const;																												// Exposed to Python
	DllExport bool canHurry(HurryTypes eIndex) const;																									// Exposed to Python
	bool canPopRush();
	void changeHurryCount(HurryTypes eIndex, int iChange);

	int getSpecialBuildingNotRequiredCount(SpecialBuildingTypes eIndex) const;												// Exposed to Python
	bool isSpecialBuildingNotRequired(SpecialBuildingTypes eIndex) const;															// Exposed to Python
	void changeSpecialBuildingNotRequiredCount(SpecialBuildingTypes eIndex, int iChange);

	int getHasCivicOptionCount(CivicOptionTypes eIndex) const;
	bool isHasCivicOption(CivicOptionTypes eIndex) const;																							// Exposed to Python
	void changeHasCivicOptionCount(CivicOptionTypes eIndex, int iChange);

	int getNoCivicUpkeepCount(CivicOptionTypes eIndex) const;
	bool isNoCivicUpkeep(CivicOptionTypes eIndex) const;																							// Exposed to Python
	void changeNoCivicUpkeepCount(CivicOptionTypes eIndex, int iChange);

	int getHasReligionCount(ReligionTypes eIndex) const;																							// Exposed to Python
	int countTotalHasReligion() const;																																// Exposed to Python
	int findHighestHasReligionCount() const;																													// Exposed to Python
	void changeHasReligionCount(ReligionTypes eIndex, int iChange);

	int getHasCorporationCount(CorporationTypes eIndex) const;																							// Exposed to Python
	int countTotalHasCorporation() const;																																// Exposed to Python
	void changeHasCorporationCount(CorporationTypes eIndex, int iChange);
	bool isActiveCorporation(CorporationTypes eIndex) const;

	int getUpkeepCount(UpkeepTypes eIndex) const;																											// Exposed to Python
	void changeUpkeepCount(UpkeepTypes eIndex, int iChange);

	int getSpecialistValidCount(SpecialistTypes eIndex) const;
	DllExport bool isSpecialistValid(SpecialistTypes eIndex) const;																		// Exposed to Python					
	void changeSpecialistValidCount(SpecialistTypes eIndex, int iChange);												
																																															
	DllExport bool isResearchingTech(TechTypes eIndex) const;																					// Exposed to Python					
	void setResearchingTech(TechTypes eIndex, bool bNewValue);																	
																																															
	DllExport CivicTypes getCivics(CivicOptionTypes eIndex) const;																		// Exposed to Python					
	int getSingleCivicUpkeep(CivicTypes eCivic, bool bIgnoreAnarchy = false) const;										// Exposed to Python					
	int getCivicUpkeep(CivicTypes* paeCivics = NULL, bool bIgnoreAnarchy = false) const;							// Exposed to Python					
	void setCivics(CivicOptionTypes eIndex, CivicTypes eNewValue);															// Exposed to Python					
	// Civic slots (added by Trait Workshop): CivicOptionExtraSlots of the traits let a player adopt more than one civic of a civic
	// option. Every civic array of the player (m_paeCivics, the arrays of revolution, canRevolution, getCivicAnarchyLength
	// and getCivicUpkeep) has getNumCivicEntries() entries: entry iSlot * GC.getNumCivicOptionInfos() + iCivicOption, so
	// the first GC.getNumCivicOptionInfos() entries are slot 0, the civics of BtS (getCivics). An unused slot is NO_CIVIC.
	static int getNumCivicEntries();
	static int getCivicEntry(CivicOptionTypes eCivicOption, int iSlot);
	CivicTypes getCivicByEntry(int iEntry) const;
	int getNumCivicSlots(CivicOptionTypes eCivicOption) const;		// Exposed to Python: 1 + the traits, up to MAX_CIVIC_SLOTS
	CivicTypes getCivicSlot(CivicOptionTypes eCivicOption, int iSlot) const;	// Exposed to Python
	void setCivicSlot(CivicOptionTypes eCivicOption, int iSlot, CivicTypes eNewValue);
	void getCivicsArray(CivicTypes* paeCivics) const;		// the current civics in an array of getNumCivicEntries()
	void verifyCivicSlots();	// empties the slots the traits no longer give
	static void addCivicToArray(CivicTypes* paeCivics, CivicTypes eCivic);	// slot 0 of its option, unless it is in the array
	static bool isCivicInArray(const CivicTypes* paeCivics, CivicTypes eCivic);
	bool isCivicOptionChanged(const CivicTypes* paeNewCivics, CivicOptionTypes eCivicOption) const;

	int getSpecialistExtraYield(SpecialistTypes eIndex1, YieldTypes eIndex2) const;										// Exposed to Python
	void changeSpecialistExtraYield(SpecialistTypes eIndex1, YieldTypes eIndex2, int iChange);

	int getImprovementYieldChange(ImprovementTypes eIndex1, YieldTypes eIndex2) const;								// Exposed to Python
	void changeImprovementYieldChange(ImprovementTypes eIndex1, YieldTypes eIndex2, int iChange);

	void updateGroupCycle(CvUnit* pUnit);
	void removeGroupCycle(int iID);
	CLLNode<int>* deleteGroupCycleNode(CLLNode<int>* pNode);
	CLLNode<int>* nextGroupCycleNode(CLLNode<int>* pNode) const;
	CLLNode<int>* previousGroupCycleNode(CLLNode<int>* pNode) const;
	CLLNode<int>* headGroupCycleNode() const;
	CLLNode<int>* tailGroupCycleNode() const;

	int findPathLength(TechTypes eTech, bool bCost = true) const;																			// Exposed to Python
	int getQueuePosition(TechTypes eTech) const;																											// Exposed to Python
	DllExport void clearResearchQueue();																												// Exposed to Python
	DllExport bool pushResearch(TechTypes eTech, bool bClear = false);													// Exposed to Python
	void popResearch(TechTypes eTech);																													// Exposed to Python
	int getLengthResearchQueue() const;																																// Exposed to Python
	CLLNode<TechTypes>* nextResearchQueueNode(CLLNode<TechTypes>* pNode) const;
	CLLNode<TechTypes>* headResearchQueueNode() const;
	CLLNode<TechTypes>* tailResearchQueueNode() const;

	void addCityName(const CvWString& szName);																									// Exposed to Python
	int getNumCityNames() const;																																// Exposed to Python
	CvWString getCityName(int iIndex) const;																										// Exposed to Python
	CLLNode<CvWString>* nextCityNameNode(CLLNode<CvWString>* pNode) const;
	CLLNode<CvWString>* headCityNameNode() const;

	// plot groups iteration
	CvPlotGroup* firstPlotGroup(int *pIterIdx, bool bRev=false) const;
	CvPlotGroup* nextPlotGroup(int *pIterIdx, bool bRev=false) const;
	int getNumPlotGroups() const;
	CvPlotGroup* getPlotGroup(int iID) const;
	CvPlotGroup* addPlotGroup();
	void deletePlotGroup(int iID);

	// city iteration
	DllExport CvCity* firstCity(int *pIterIdx, bool bRev=false) const;																// Exposed to Python					
	DllExport CvCity* nextCity(int *pIterIdx, bool bRev=false) const;																	// Exposed to Python					
	DllExport int getNumCities() const;																																// Exposed to Python					
	DllExport CvCity* getCity(int iID) const;																													// Exposed to Python					
	CvCity* addCity();																																					
	void deleteCity(int iID);																																		
																																															
	// unit iteration																																						
	DllExport CvUnit* firstUnit(int *pIterIdx, bool bRev=false) const;																// Exposed to Python					
	DllExport CvUnit* nextUnit(int *pIterIdx, bool bRev=false) const;																	// Exposed to Python					
	DllExport int getNumUnits() const;																																// Exposed to Python					
	DllExport CvUnit* getUnit(int iID) const;																													// Exposed to Python					
	CvUnit* addUnit();																																					
	void deleteUnit(int iID);
																																															
	// selection groups iteration																																
	DllExport CvSelectionGroup* firstSelectionGroup(int *pIterIdx, bool bRev=false) const;						// Exposed to Python					
	DllExport CvSelectionGroup* nextSelectionGroup(int *pIterIdx, bool bRev=false) const;							// Exposed to Python					
	int getNumSelectionGroups() const;																																// Exposed to Python
	CvSelectionGroup* getSelectionGroup(int iID) const;																								// Exposed to Python
	CvSelectionGroup* addSelectionGroup();
	void deleteSelectionGroup(int iID);

	// pending triggers iteration																																
	EventTriggeredData* firstEventTriggered(int *pIterIdx, bool bRev=false) const;
	EventTriggeredData* nextEventTriggered(int *pIterIdx, bool bRev=false) const;
	int getNumEventsTriggered() const;
	EventTriggeredData* getEventTriggered(int iID) const;   // Exposed to Python
	EventTriggeredData* addEventTriggered();
	void deleteEventTriggered(int iID);
	EventTriggeredData* initTriggeredData(EventTriggerTypes eEventTrigger, bool bFire = false, int iCityId = -1, int iPlotX = INVALID_PLOT_COORD, int iPlotY = INVALID_PLOT_COORD, PlayerTypes eOtherPlayer = NO_PLAYER, int iOtherPlayerCityId = -1, ReligionTypes eReligion = NO_RELIGION, CorporationTypes eCorporation = NO_CORPORATION, int iUnitId = -1, BuildingTypes eBuilding = NO_BUILDING);   // Exposed to Python
	int getEventTriggerWeight(EventTriggerTypes eTrigger) const;    // Exposed to python

	DllExport void addMessage(const CvTalkingHeadMessage& message);
	void showMissedMessages();
	void clearMessages();
	DllExport const CvMessageQueue& getGameMessages() const;
	DllExport void expireMessages();
	DllExport void addPopup(CvPopupInfo* pInfo, bool bFront = false);
	void clearPopups();
	DllExport CvPopupInfo* popFrontPopup();
	DllExport const CvPopupQueue& getPopups() const;
	DllExport void addDiplomacy(CvDiploParameters* pDiplo);
	void clearDiplomacy();
	DllExport const CvDiploQueue& getDiplomacy() const;
	DllExport CvDiploParameters* popFrontDiplomacy();
	DllExport void showSpaceShip();
	DllExport void clearSpaceShipPopups();

	int getScoreHistory(int iTurn) const;																								// Exposed to Python
	void updateScoreHistory(int iTurn, int iBestScore);

	int getEconomyHistory(int iTurn) const;																							// Exposed to Python
	void updateEconomyHistory(int iTurn, int iBestEconomy);
	int getIndustryHistory(int iTurn) const;																						// Exposed to Python
	void updateIndustryHistory(int iTurn, int iBestIndustry);
	int getAgricultureHistory(int iTurn) const;																					// Exposed to Python
	void updateAgricultureHistory(int iTurn, int iBestAgriculture);
	int getPowerHistory(int iTurn) const;																								// Exposed to Python
	void updatePowerHistory(int iTurn, int iBestPower);
	int getCultureHistory(int iTurn) const;																							// Exposed to Python
	void updateCultureHistory(int iTurn, int iBestCulture);
	int getEspionageHistory(int iTurn) const;																							// Exposed to Python
	void updateEspionageHistory(int iTurn, int iBestEspionage);

	// Script data needs to be a narrow string for pickling in Python
	std::string getScriptData() const;																									// Exposed to Python
	void setScriptData(std::string szNewValue);																					// Exposed to Python

	DllExport const CvString getPbemEmailAddress() const;
	DllExport void setPbemEmailAddress(const char* szAddress);
	DllExport const CvString getSmtpHost() const;
	DllExport void setSmtpHost(const char* szHost);

	const EventTriggeredData* getEventOccured(EventTypes eEvent) const;			// Exposed to python
	bool isTriggerFired(EventTriggerTypes eEventTrigger) const;
	void setEventOccured(EventTypes eEvent, const EventTriggeredData& kEventTriggered, bool bOthers = true);
	void resetEventOccured(EventTypes eEvent, bool bAnnounce = true);													// Exposed to Python
	void setTriggerFired(const EventTriggeredData& kTriggeredData, bool bOthers = true, bool bAnnounce = true);	
	void resetTriggerFired(EventTriggerTypes eEventTrigger);
	void trigger(EventTriggerTypes eEventTrigger);													// Exposed to Python
	void trigger(const EventTriggeredData& kData);
	DllExport void applyEvent(EventTypes eEvent, int iTriggeredId, bool bUpdateTrigger = true);
	bool canDoEvent(EventTypes eEvent, const EventTriggeredData& kTriggeredData) const;
	TechTypes getBestEventTech(EventTypes eEvent, PlayerTypes eOtherPlayer) const;
	int getEventCost(EventTypes eEvent, PlayerTypes eOtherPlayer, bool bRandom) const;
	bool canTrigger(EventTriggerTypes eTrigger, PlayerTypes ePlayer, ReligionTypes eReligion) const;
	const EventTriggeredData* getEventCountdown(EventTypes eEvent) const;
	void setEventCountdown(EventTypes eEvent, const EventTriggeredData& kEventTriggered);
	void resetEventCountdown(EventTypes eEvent);

	bool isFreePromotion(UnitCombatTypes eUnitCombat, PromotionTypes ePromotion) const;
	void setFreePromotion(UnitCombatTypes eUnitCombat, PromotionTypes ePromotion, bool bFree);
	bool isFreePromotion(UnitClassTypes eUnitCombat, PromotionTypes ePromotion) const;
	void setFreePromotion(UnitClassTypes eUnitCombat, PromotionTypes ePromotion, bool bFree);

	PlayerVoteTypes getVote(int iId) const;
	void setVote(int iId, PlayerVoteTypes ePlayerVote);

	int getUnitExtraCost(UnitClassTypes eUnitClass) const;
	void setUnitExtraCost(UnitClassTypes eUnitClass, int iCost);

	DllExport bool splitEmpire(int iAreaId);
	bool canSplitEmpire() const;
	bool canSplitArea(int iAreaId) const;
	PlayerTypes getSplitEmpirePlayer(int iAreaId) const;
	bool getSplitEmpireLeaders(CivLeaderArray& aLeaders) const;
	// SplitEmpire and VassalLoyalty of the traits (added by Trait Workshop, CvSplitEmpire.cpp). splitEmpire and the network message
	// take the negative id of a city for a city the player chose
	bool isSplitSameArea() const;				// Exposed to Python
	bool isSplitColonyArea() const;				// Exposed to Python
	int getSplitRange() const;
	int getSplitMinCities(int iDefault) const;
	int getSplitMaxColonies() const;			// Exposed to Python
	bool getSplitCivLeaders(CivLeaderArray& aLeaders) const;	// the civilizations of SplitEmpire/CivilizationTypes, or those of BtS
	int getNumColonies() const;					// Exposed to Python
	bool isSplitLimitReached() const;
	void getSplitCities(const CvCity* pCity, std::vector<int>& aiCities) const;
	bool canSplitCity(const CvCity* pCity) const;	// Exposed to Python
	bool canSplitAnyCity() const;
	bool isSplitPlot(const CvPlot* pPlot, const std::vector<int>& aiCities) const;
	void giveSplitCities(PlayerTypes eNewPlayer, const std::vector<int>& aiCities);
	bool isVassalNoIndependence(bool bColony) const;
	int getVassalLoyaltyAttitude(PlayerTypes ePlayer) const;

	DllExport void launch(VictoryTypes victoryType);

	bool hasShrine(ReligionTypes eReligion);
	int getVotes(VoteTypes eVote, VoteSourceTypes eVoteSource) const;   // Exposed to Python
	int getBaseVotes(VoteTypes eVote, VoteSourceTypes eVoteSource) const;	// added by Trait Workshop: without VoteSources/ExtraVotes
	void processVoteSourceBonus(VoteSourceTypes eVoteSource, bool bActive);
	bool canDoResolution(VoteSourceTypes eVoteSource, const VoteSelectionSubData& kData) const;
	bool canDefyResolution(VoteSourceTypes eVoteSource, const VoteSelectionSubData& kData) const;
	int countHidingUnits() const;	// the units that hide their nationality or can do so by a spell (added by Trait Workshop, CvLaws.cpp)
	void setDefiedResolution(VoteSourceTypes eVoteSource, const VoteSelectionSubData& kData);
	void setEndorsedResolution(VoteSourceTypes eVoteSource, const VoteSelectionSubData& kData);
	bool isFullMember(VoteSourceTypes eVoteSource) const;    // Exposed to Python
	bool isVotingMember(VoteSourceTypes eVoteSource) const;    // Exposed to Python

	void invalidatePopulationRankCache();
	void invalidateYieldRankCache(YieldTypes eYield = NO_YIELD);
	void invalidateCommerceRankCache(CommerceTypes eCommerce = NO_COMMERCE);

	PlayerTypes pickConqueredCityOwner(const CvCity& kCity) const;
	bool canHaveTradeRoutesWith(PlayerTypes ePlayer) const;

	void forcePeace(PlayerTypes ePlayer);    // exposed to Python

	bool canSpiesEnterBorders(PlayerTypes ePlayer) const;
	int getNewCityProductionValue() const;

	int getGrowthThreshold(int iPopulation) const;

	void verifyUnitStacksValid();
	UnitTypes getTechFreeUnit(TechTypes eTech) const;

	DllExport void buildTradeTable(PlayerTypes eOtherPlayer, CLinkList<TradeData>& ourList) const;
	DllExport bool getHeadingTradeString(PlayerTypes eOtherPlayer, TradeableItems eItem, CvWString& szString, CvString& szIcon) const;
	DllExport bool getItemTradeString(PlayerTypes eOtherPlayer, bool bOffer, bool bShowingCurrent, const TradeData& zTradeData, CvWString& szString, CvString& szIcon) const;
	DllExport void updateTradeList(PlayerTypes eOtherPlayer, CLinkList<TradeData>& ourInventory, const CLinkList<TradeData>& ourOffer, const CLinkList<TradeData>& theirOffer) const;
	DllExport int getIntroMusicScriptId(PlayerTypes eForPlayer) const;
	DllExport int getMusicScriptId(PlayerTypes eForPlayer) const;
	DllExport void getGlobeLayerColors(GlobeLayerTypes eGlobeLayerType, int iOption, std::vector<NiColorA>& aColors, std::vector<CvPlotIndicatorData>& aIndicators) const;
	DllExport void cheat(bool bCtrl, bool bAlt, bool bShift);

	DllExport const CvArtInfoUnit* getUnitArtInfo(UnitTypes eUnit, int iMeshGroup = 0) const;
	DllExport bool hasSpaceshipArrived() const;

	virtual void AI_init() = 0;
	virtual void AI_reset(bool bConstructor) = 0;
	virtual void AI_doTurnPre() = 0;
	virtual void AI_doTurnPost() = 0;
	virtual void AI_doTurnUnitsPre() = 0;
	virtual void AI_doTurnUnitsPost() = 0;
	virtual void AI_updateFoundValues(bool bStartingLoc = false) const = 0;
	virtual void AI_unitUpdate() = 0;
	virtual void AI_makeAssignWorkDirty() = 0;
	virtual void AI_assignWorkingPlots() = 0;
	virtual void AI_updateAssignWork() = 0;
	virtual void AI_makeProductionDirty() = 0;
	virtual void AI_conquerCity(CvCity* pCity) = 0;
	virtual int AI_foundValue(int iX, int iY, int iMinUnitRange = -1, bool bStartingLoc = false) const = 0; // Exposed to Python
	virtual bool AI_isCommercePlot(CvPlot* pPlot) const = 0;
	virtual int AI_getPlotDanger(CvPlot* pPlot, int iRange = -1, bool bTestMoves = true) const = 0;
	virtual bool AI_isFinancialTrouble() const = 0;																											// Exposed to Python
	virtual TechTypes AI_bestTech(int iMaxPathLength = 1, bool bIgnoreCost = false, bool bAsync = false, TechTypes eIgnoreTech = NO_TECH, AdvisorTypes eIgnoreAdvisor = NO_ADVISOR) const = 0;
	virtual void AI_chooseFreeTech() = 0;
	virtual void AI_chooseResearch() = 0;
	virtual bool AI_isWillingToTalk(PlayerTypes ePlayer) const = 0;
	virtual bool AI_demandRebukedSneak(PlayerTypes ePlayer) const = 0;
	virtual bool AI_demandRebukedWar(PlayerTypes ePlayer) const = 0;																		// Exposed to Python
	virtual AttitudeTypes AI_getAttitude(PlayerTypes ePlayer, bool bForced = true) const = 0;																// Exposed to Python
	virtual PlayerVoteTypes AI_diploVote(const VoteSelectionSubData& kVoteData, VoteSourceTypes eVoteSource, bool bPropose) = 0;
	virtual int AI_dealVal(PlayerTypes ePlayer, const CLinkList<TradeData>* pList, bool bIgnoreAnnual = false, int iExtra = 0) const = 0;
	virtual bool AI_considerOffer(PlayerTypes ePlayer, const CLinkList<TradeData>* pTheirList, const CLinkList<TradeData>* pOurList, int iChange = 1) const = 0;
	virtual bool AI_counterPropose(PlayerTypes ePlayer, const CLinkList<TradeData>* pTheirList, const CLinkList<TradeData>* pOurList, CLinkList<TradeData>* pTheirInventory, CLinkList<TradeData>* pOurInventory, CLinkList<TradeData>* pTheirCounter, CLinkList<TradeData>* pOurCounter) const = 0;
	virtual int AI_bonusVal(BonusTypes eBonus, int iChange = 0) const = 0;
	virtual int AI_bonusTradeVal(BonusTypes eBonus, PlayerTypes ePlayer, int iChange = 0) const = 0;
	virtual DenialTypes AI_bonusTrade(BonusTypes eBonus, PlayerTypes ePlayer) const = 0;
	virtual int AI_cityTradeVal(CvCity* pCity) const = 0;
	virtual DenialTypes AI_cityTrade(CvCity* pCity, PlayerTypes ePlayer) const = 0;
	virtual DenialTypes AI_stopTradingTrade(TeamTypes eTradeTeam, PlayerTypes ePlayer) const = 0;
	virtual DenialTypes AI_civicTrade(CivicTypes eCivic, PlayerTypes ePlayer) const = 0;
	virtual DenialTypes AI_religionTrade(ReligionTypes eReligion, PlayerTypes ePlayer) const = 0;
	virtual int AI_unitValue(UnitTypes eUnit, UnitAITypes eUnitAI, CvArea* pArea) const = 0;						// Exposed to Python
	virtual int AI_totalUnitAIs(UnitAITypes eUnitAI) const = 0;																					// Exposed to Python
	virtual int AI_totalAreaUnitAIs(CvArea* pArea, UnitAITypes eUnitAI) const = 0;											// Exposed to Python
	virtual int AI_totalWaterAreaUnitAIs(CvArea* pArea, UnitAITypes eUnitAI) const = 0;									// Exposed to Python
	virtual int AI_plotTargetMissionAIs(CvPlot* pPlot, MissionAITypes eMissionAI, CvSelectionGroup* pSkipSelectionGroup = NULL, int iRange = 0) const = 0;
	virtual int AI_unitTargetMissionAIs(CvUnit* pUnit, MissionAITypes eMissionAI, CvSelectionGroup* pSkipSelectionGroup = NULL) const = 0;
	virtual int AI_civicValue(CivicTypes eCivic) const = 0;   // Exposed to Python
	virtual int AI_getNumAIUnits(UnitAITypes eIndex) const = 0;																					// Exposed to Python
	virtual void AI_changePeacetimeTradeValue(PlayerTypes eIndex, int iChange) = 0;
	virtual void AI_changePeacetimeGrantValue(PlayerTypes eIndex, int iChange) = 0;
	virtual int AI_getAttitudeExtra(PlayerTypes eIndex) const = 0;																			// Exposed to Python
	virtual void AI_setAttitudeExtra(PlayerTypes eIndex, int iNewValue) = 0;											// Exposed to Python
	virtual void AI_changeAttitudeExtra(PlayerTypes eIndex, int iChange) = 0;											// Exposed to Python
	virtual void AI_setFirstContact(PlayerTypes eIndex, bool bNewValue) = 0;
	virtual int AI_getMemoryCount(PlayerTypes eIndex1, MemoryTypes eIndex2) const = 0;
	virtual void AI_changeMemoryCount(PlayerTypes eIndex1, MemoryTypes eIndex2, int iChange) = 0;
	virtual void AI_doCommerce() = 0;
	virtual EventTypes AI_chooseEvent(int iTriggeredId) const = 0;
	virtual void AI_launch(VictoryTypes eVictory) = 0;
	virtual void AI_doAdvancedStart(bool bNoExit = false) = 0;
	virtual void AI_updateBonusValue() = 0;
	virtual void AI_updateBonusValue(BonusTypes eBonus) = 0;
	virtual ReligionTypes AI_chooseReligion() = 0;
	virtual int AI_getExtraGoldTarget() const = 0;
	virtual void AI_setExtraGoldTarget(int iNewValue) = 0;
	virtual int AI_maxGoldPerTurnTrade(PlayerTypes ePlayer) const = 0;
	virtual int AI_maxGoldTrade(PlayerTypes ePlayer) const = 0;

protected:

	int m_iStartingX;
	int m_iStartingY;
	int m_iTotalPopulation;
	int m_iTotalLand;
	int m_iTotalLandScored;
	int m_iGold;
	int m_iGoldPerTurn;
	int m_iAdvancedStartPoints;
	int m_iGoldenAgeTurns;
	int m_iNumUnitGoldenAges;
	int m_iStrikeTurns;
	int m_iAnarchyTurns;
	int m_iMaxAnarchyTurns;
	int m_iAnarchyModifier;
	int m_iGoldenAgeModifier;
	int m_iGlobalHurryModifier;
	int m_iGreatPeopleCreated;
	int m_iGreatGeneralsCreated;
	int m_iGreatPeopleThresholdModifier;
	int m_iGreatGeneralsThresholdModifier;
	int m_iGreatPeopleRateModifier;
	int m_iGreatGeneralRateModifier;
	int m_iDomesticGreatGeneralRateModifier;
	int m_iStateReligionGreatPeopleRateModifier;
	int m_iMaxGlobalBuildingProductionModifier;
	int m_iMaxTeamBuildingProductionModifier;
	int m_iMaxPlayerBuildingProductionModifier;
	int m_iFreeExperience;
	int m_iFeatureProductionModifier;
	int m_iWorkerSpeedModifier;
	int m_iImprovementUpgradeRateModifier;
	int m_iMilitaryProductionModifier;
	int m_iSpaceProductionModifier;
	int m_iCityDefenseModifier;
	int m_iNumNukeUnits;
	int m_iNumOutsideUnits;
	int m_iBaseFreeUnits;
	int m_iBaseFreeMilitaryUnits;
	int m_iFreeUnitsPopulationPercent;
	int m_iFreeMilitaryUnitsPopulationPercent;
	int m_iGoldPerUnit;
	int m_iGoldPerMilitaryUnit;
	int m_iExtraUnitCost;
	int m_iNumMilitaryUnits;
	int m_iHappyPerMilitaryUnit;
	int m_iMilitaryFoodProductionCount;
	int m_iConscriptCount;
	int m_iMaxConscript;
	int m_iHighestUnitLevel;
	int m_iOverflowResearch;
	int m_iNoUnhealthyPopulationCount;
	int m_iExpInBorderModifier;
	int m_iBuildingOnlyHealthyCount;
	int m_iDistanceMaintenanceModifier;
	int m_iNumCitiesMaintenanceModifier;
	int m_iCorporationMaintenanceModifier;
	int m_iTotalMaintenance;
	int m_iUpkeepModifier;
	int m_iLevelExperienceModifier;
	int m_iExtraHealth;
	int m_iBuildingGoodHealth;
	int m_iBuildingBadHealth;
	int m_iExtraHappiness;
	int m_iBuildingHappiness;
	int m_iLargestCityHappiness;
	int m_iWarWearinessPercentAnger;
	int m_iPeaceAngerTimes100;
	bool m_bTakingSurrenderedCity;	// added by Trait Workshop: isTakingSurrenderedCity(), not saved
	std::vector<IDInfo> m_aWarTradeCities;	// added by Trait Workshop: the foreign cities on the trade routes when a war began (CvTradeRoutes.cpp)
	CvActionRecordList m_kActionRecords;	// added by Trait Workshop: the counts of the Actions (CvActions.cpp)
	int m_iFarthestVoyage;	// added by Trait Workshop: getFarthestVoyage()
	int m_iTimeZoneRecord;	// added by Trait Workshop: getTimeZoneRecord()
	// getNumCityTimeZones (added by Trait Workshop, not saved): the number, and of how many zones
	mutable int m_iNumCityTimeZones;
	mutable int m_iCountedTimeZones;
	mutable bool m_bCityTimeZonesDirty;
	int m_iSeaZonesVisited;	// added by Trait Workshop: the sea zones a ship has been in, a bit for each
	mutable std::vector<int> m_aiTimeZoneLand;	// added by Trait Workshop, not saved: land plots of each zone (never changes in a game)
	// PersonalUnion of the traits (added by Trait Workshop)
	bool m_bPersonalUnionDone;
	bool m_bUnionHead;
	bool m_bUnionHuman;
	bool m_bUnionLinked;		// at the start of the last turn, for the message
	PlayerTypes m_eUnionPlayer;
	std::vector<CvHireWar> m_aHireWars;	// added by Trait Workshop: the contracts of HireWar of the traits (CvWarDiplomacy.cpp)
	std::vector<CvMarriage> m_aMarriages;	// added by Trait Workshop: Marriage of the traits (CvMarriage.cpp)
	std::vector<CvTribute> m_aTributes;	// added by Trait Workshop: PeaceTribute of the traits (CvTribute.cpp)
	int m_aiJustWarCauses[MAX_TEAMS];	// added by Trait Workshop: JustWar of the traits, the causes of the wars that go on (CvJustWar.cpp)
	int m_iNumUnitsKilled;		// added by Trait Workshop: iMinUnitsKilled of ConditionalFreeTraits
	int m_iNumCitiesConquered;	// added by Trait Workshop: iMinCitiesConquered of ConditionalFreeTraits
	int m_iRevolutionAnarchyTurns;	// added by Trait Workshop: anarchy turns from changes of civics or religion in this anarchy (iAnarchyGoldenAgePercent)
	int m_iAnarchyTurnsSpent;	// added by Trait Workshop: turns spent in this anarchy (iAnarchyGoldenAgePercent)
	int m_iWarWearinessModifier;
	int m_iFreeSpecialist;
	int m_iNoForeignTradeCount;
	int m_iNoCorporationsCount;
	int m_iNoForeignCorporationsCount;
	int m_iCoastalTradeRoutes;
	int m_iTradeRoutes;
	int m_iRevolutionTimer;
	int m_iConversionTimer;
	int m_iStateReligionCount;
	int m_iNoNonStateReligionSpreadCount;
	int m_iStateReligionHappiness;
	int m_iNonStateReligionHappiness;
	int m_iStateReligionUnitProductionModifier;
	int m_iStateReligionBuildingProductionModifier;
	int m_iStateReligionFreeExperience;
	int m_iCapitalCityID;
	int m_iCitiesLost;
	int m_iWinsVsBarbs;
	int m_iAssets;
	int m_iPower;
	int m_iPopulationScore;
	int m_iLandScore;
	int m_iTechScore;
	int m_iWondersScore;
	int m_iCombatExperience;
	int m_iPopRushHurryCount;
	int m_iInflationModifier;

	uint m_uiStartTime;  // XXX save these?

	bool m_bAlive;
	bool m_bEverAlive;
	bool m_bTurnActive;
	bool m_bAutoMoves;
	bool m_bEndTurn;
	bool m_bPbemNewTurn;
	bool m_bExtendedGame;
	bool m_bFoundedFirstCity;
	bool m_bStackPromotionsDeferred;	// StackPromotions are not updated while a group moves (not saved, added by Trait Workshop)
	int m_iCommanderRights;	// Commander of the traits: the rights to spread a tactic (added by Trait Workshop)
	int m_iCombatLevelGenerals;	// CombatLevel of the traits: the great generals that have counted (added by Trait Workshop)
	int m_iActionCombatLevel;	// CombatLevel: the levels from Do/iCombatLevel of the Actions
	int m_iCombatLevelGeneralsNoRight;	// and those of them that did not become a right of Commander, for bAfterTactics
	std::vector<CvWString> m_aszLiberatedCities;	// the name keys of the cities taken by conquest that were given back (added by Trait Workshop)
	bool m_bDebt;	// the treasury went below 0 by iDebtTurns of the traits and is not paid back yet (added by Trait Workshop)
	bool m_bFoundingVassalDone;	// FoundingVassal of the traits was tried (added by Trait Workshop)
	bool m_bFoundingVassal;		// this player joined the team of another one by FoundingVassal (added by Trait Workshop)
	HandicapTypes m_eAIHandicap;	// the difficulty of the AI modifiers, NO_HANDICAP = the difficulty of the game (added by Trait Workshop)
	bool m_bFoundingOverlordDone;	// FoundingOverlord of the traits was tried (added by Trait Workshop)
	PlayerTypes m_eFoundingOverlord;	// the master made by FoundingOverlord (added by Trait Workshop)
	int m_iIndependenceState;		// 0 none, 1 vassal of m_eFoundingOverlord, 2 war of independence, 3 over (added by Trait Workshop)
	int m_iIndependenceWarTurn;		// the turn the war of independence began, -1 before (added by Trait Workshop)
	int m_iIndependencePeacePercent;	// the golden ages of setIndependenceMaster, -1 for the trait with FoundingOverlord (added by Trait Workshop)
	int m_iIndependenceCityPercent;
	int m_iIndependenceEliminatePercent;
	int m_iLastTributeDemandTurn;	// the last turn an AI master demanded a resource, -1 never (iTributeDemandTurns, added by Trait Workshop)

	bool m_bStrike;
	bool m_bUpdatingTraitDependents;		// CvPlayer::updateTraitDependents is running (not saved; added by Trait Workshop)
	bool m_bUpdatingConditionalTraits;		// CvPlayer::updateConditionalTraits is running (not saved; added by Trait Workshop)
	bool m_bHuman;


/************************************************************************************************/
/* UNOFFICIAL_PATCH                       12/07/09                            Emperor Fool      */
/*                                                                                              */
/* Bugfix                                                                                       */
/************************************************************************************************/
	// Free Tech Popup Fix
	bool m_bChoosingFreeTech;
/************************************************************************************************/
/* UNOFFICIAL_PATCH                        END                                                  */
/************************************************************************************************/

	PlayerTypes m_eID;
	LeaderHeadTypes m_ePersonalityType;
	EraTypes m_eCurrentEra;
	ReligionTypes m_eLastStateReligion;
	PlayerTypes m_eParent;
	TeamTypes m_eTeamType;

	int* m_aiSeaPlotYield;
	int* m_aiYieldRateModifier;
	int* m_aiCapitalYieldRateModifier;
	int* m_aiExtraYieldThreshold;
	int* m_aiTradeYieldModifier;
	int* m_aiFreeCityCommerce;
	int* m_aiCommercePercent;
	int* m_aiCommerceRate;
	int* m_aiCommerceRateModifier;
	int* m_aiCapitalCommerceRateModifier;
	int* m_aiStateReligionBuildingCommerce;
	int* m_aiSpecialistExtraCommerce;
	int* m_aiCommerceFlexibleCount;
	int* m_aiGoldPerTurnByPlayer;
	int* m_aiEspionageSpendingWeightAgainstTeam;

	bool* m_abFeatAccomplished;
	bool* m_abOptions;

	CvString m_szScriptData;

	int* m_paiBonusExport;
	int* m_paiBonusImport;
	int* m_paiBarbarianBonus;	// the resources of the barbarian cities (Barbarian/bUseBonuses; added by Trait Workshop)
	int* m_paiSmuggledBonus;	// the resources brought home by the missions with SmuggleBonuses (added by Trait Workshop)
	int* m_paiUnionBonus;		// the resources of the other civilization of a personal union (PersonalUnion; added by Trait Workshop)
	int* m_paiTransitBonus;		// the resources that two other civilizations trade with each other (TransitTrade; added by Trait Workshop)
	int m_iTransitTradeGold;	// gold a turn from the trade routes between two other civilizations (TransitTrade; added by Trait Workshop)
	int m_iIncomingTradeGold;	// gold a turn from the trade routes of the others to our cities (IncomingTradeRoutes; added by Trait Workshop)
	int m_aiPresenceAttitude[MAX_PLAYERS];	// what we think of each player for its units in our cities, in parts of a point (Presences; added by Trait Workshop)
	int m_aiPresenceAttitudeDecay[MAX_PLAYERS];	// how much of it goes away a turn when they are gone
	int* m_paiEraYear;			// the game year in which the player entered each era, MIN_INT when not yet (added by Trait Workshop)
	int* m_paiImprovementCount;
	int* m_paiFreeTraitCount;				// traits given during the game (added by Trait Workshop)
	// getHeldTraits (added by Trait Workshop, not saved): the list, and what it was made from. Made again when the traits given
	// during the game change (m_bHeldTraitsDirty), or the leader, the civilization or a trait option is not the same
	mutable std::vector<TraitTypes> m_aeHeldTraits;
	mutable bool m_bHeldTraitsDirty;
	mutable LeaderHeadTypes m_eHeldTraitsLeader;
	mutable CivilizationTypes m_eHeldTraitsCivilization;
	mutable bool m_bHeldTraitsNoCivTraits;
	mutable bool m_bHeldTraitsNoLeaderTraits;
	mutable int m_iHeldTraitsLandMoves;	// getTraitMovesChange
	mutable int m_iHeldTraitsSeaMoves;
	mutable int m_aiRuleChanges[NUM_TRAIT_RULE_TYPES];	// RuleChanges of the held traits (added by Trait Workshop, made with the list)
	int* m_paiBuildingClassExtraCommerce;	// GlobalBuildingExtraCommerces of the buildings the player has, per building class and commerce (added by Trait Workshop)
	int* m_paiSpecialistTypeExtraCommerce;	// SpecialistCommerceChanges of the traits, per specialist type and commerce (added by Trait Workshop)
	int* m_paiConditionalTraitCount;		// the part of m_paiFreeTraitCount given by ConditionalFreeTraits (added by Trait Workshop)
	int* m_paiLearnedUnit;					// the unit learned by conquest per unit class, NO_UNIT if none (added by Trait Workshop)
	int* m_paiLearnedBuilding;				// the building learned by conquest per building class, NO_BUILDING if none (added by Trait Workshop)
	std::vector<int> m_aiStackedUnits;		// the units learned beside another one of their class (bStackUniques, added by Trait Workshop)
	std::vector<int> m_aiStackedBuildings;	// the same for buildings
	PlayerTypes m_eLastConqueror;			// the player that conquered the last city of this player (bGainTraitsOnElimination, added by Trait Workshop)
	bool* m_abCityConqueredBy;				// the players that have conquered a city of this player (ConditionalCombat/iRevenge of the promotions, added by Trait Workshop)
	bool* m_abFriendlyTraitGainedFrom;		// the AI players whose traits were checked when they became friendly (GainTraitsOnFriendly, added by Trait Workshop)
	int* m_paiRandomBasicTrait;				// 1 for the traits given by RandomBasicTraits now (added by Trait Workshop)
	int m_iRandomBasicTraitTurn;			// game turn of the last change of RandomBasicTraits, -1 if none (added by Trait Workshop)
	int m_aiAttitudeCombatCount[NUM_ATTITUDE_TYPES];	// AI players with each attitude toward this player (AttitudeCombatPercents, added by Trait Workshop)
	int m_aiLiberationAttitude[MAX_PLAYERS];	// lasting attitude of this player toward each player for the cities it liberated to this player (Liberation of the traits, added by Trait Workshop)
	int m_aiExploredPlotCount[NUM_EXPLORE_PLOT_TYPES];	// plots revealed during this turn, per kind (ExplorationRewards, added by Trait Workshop)
	int m_aiExplorationRemainder[NUM_EXPLORE_PLOT_TYPES * NUM_COMMERCE_TYPES];	// 1/100 of the rewards carried to the next turn
	int* m_paiTraitTurns;					// turns left of the temporary traits, 0 if not temporary (added by Trait Workshop)
	int* m_paiTraitCounter;					// the counters of the traits for their Python hooks (added by Trait Workshop)
	int* m_paiFreeBuildingCount;
	int* m_paiExtraBuildingHappiness;
	int* m_paiExtraBuildingHealth;
	int** m_paiExtraBuildingYield;
	int** m_paiExtraBuildingCommerce;
	int* m_paiFeatureHappiness;
	int* m_paiUnitClassCount;
	int* m_paiUnitClassMaking;
	int* m_paiUnitClassTrained;	// added by Trait Workshop
	int* m_paiProjectsCreated;	// added by Trait Workshop
	// Excommunication (added by Trait Workshop): the religion this player is excommunicated from (NO_RELIGION: none), the
	// unhappiness in its cities with it, the attitude of the players with it as state religion, and their decay
	ReligionTypes m_eExcommunicationReligion;
	int m_iExcommunicationUnhappiness;
	int m_iExcommunicationAttitude;
	int m_iExcommunicationDecayTurns;
	int m_iExcommunicationDecayTimer;
	VoteTypes m_eExcommunicationVote;	// the vote and the vote source that passed it (uiFlag 29)
	VoteSourceTypes m_eExcommunicationVoteSource;
	// Crusade (added by Trait Workshop): the crusade vote against this player (NO_VOTE: none), the turns left, the crusaders
	VoteTypes m_eCrusadeVote;
	int m_iCrusadeTurns;
	int m_iCrusadeCooldown;
	ReligionTypes m_eCrusadeReligion;	// the religion of the crusade, NO_RELIGION if none (Crusade/bEndOnConversion)
	int m_iStockedEspionage;				// espionage points kept until the first contact (bStockEspionageBeforeContact of the traits, added by Trait Workshop)
	bool m_abCrusader[MAX_PLAYERS];
	int* m_paiBuildingClassCount;
	int* m_paiBuildingClassMaking;
	int* m_paiHurryCount;
	int* m_paiSpecialBuildingNotRequiredCount;
	int* m_paiHasCivicOptionCount;
	int* m_paiNoCivicUpkeepCount;
	int* m_paiHasReligionCount;
	int* m_paiHasCorporationCount;
	int* m_paiUpkeepCount;
	int* m_paiSpecialistValidCount;

	bool* m_pabResearchingTech;
	bool* m_pabLoyalMember;

	std::vector<EventTriggerTypes> m_triggersFired;

	CivicTypes* m_paeCivics;	// getNumCivicEntries() entries (civic slots, changed by Trait Workshop)
	int m_iCivicChangeDepth;	// added by Trait Workshop, not saved: setCivicSlot calls in progress (verifyCivicSlots waits for them)

	int** m_ppaaiSpecialistExtraYield;
	int** m_ppaaiImprovementYieldChange;

	CLinkList<int> m_groupCycle;

	CLinkList<TechTypes> m_researchQueue;

	CLinkList<CvWString> m_cityNames;

	FFreeListTrashArray<CvPlotGroup> m_plotGroups;

	FFreeListTrashArray<CvCityAI> m_cities;

	FFreeListTrashArray<CvUnitAI> m_units;

	FFreeListTrashArray<CvSelectionGroupAI> m_selectionGroups;

	FFreeListTrashArray<EventTriggeredData> m_eventsTriggered;
	CvEventMap m_mapEventsOccured;
	CvEventMap m_mapEventCountdown;
	UnitCombatPromotionArray m_aFreeUnitCombatPromotions;
	UnitClassPromotionArray m_aFreeUnitClassPromotions;

	std::vector< std::pair<int, PlayerVoteTypes> > m_aVote;
	std::vector< std::pair<UnitClassTypes, int> > m_aUnitExtraCosts;

	CvMessageQueue m_listGameMessages; 
	CvPopupQueue m_listPopups;
	CvDiploQueue m_listDiplomacy; 

	CvTurnScoreMap m_mapScoreHistory;
	CvTurnScoreMap m_mapEconomyHistory;
	CvTurnScoreMap m_mapIndustryHistory;
	CvTurnScoreMap m_mapAgricultureHistory;
	CvTurnScoreMap m_mapPowerHistory;
	CvTurnScoreMap m_mapCultureHistory;
	CvTurnScoreMap m_mapEspionageHistory;

	void doGold();
	void doResearch();
	void doEspionagePoints();
	bool divideEspionage(int iPoints);	// added by Trait Workshop
	void doWarnings();
	void doEvents();

	bool checkExpireEvent(EventTypes eEvent, const EventTriggeredData& kTriggeredData) const;
	void expireEvent(EventTypes eEvent, const EventTriggeredData& kTriggeredData, bool bFail);
	bool isValidTriggerReligion(const CvEventTriggerInfo& kTrigger, CvCity* pCity, ReligionTypes eReligion) const;
	bool isValidTriggerCorporation(const CvEventTriggerInfo& kTrigger, CvCity* pCity, CorporationTypes eCorporation) const;
	CvCity* pickTriggerCity(EventTriggerTypes eTrigger) const;
	CvUnit* pickTriggerUnit(EventTriggerTypes eTrigger, CvPlot* pPlot, bool bPickPlot) const;
	bool isValidEventTech(TechTypes eTech, EventTypes eEvent, PlayerTypes eOtherPlayer) const;

	void verifyGoldCommercePercent();

	void processCivics(CivicTypes eCivic, int iChange);
	void arrangeCivicSlots(CivicTypes* paeNewCivics) const;	// added by Trait Workshop: kept civics stay in their slots
	void processTrait(TraitTypes eTrait, int iChange);
	void processTraitBuildingEffects(const CvTraitInfo& kTrait, int iChange);	// added by Trait Workshop: BuildingEffects of the traits (what the buildings do to all the cities)
	void processTraitCivicRules(const CvTraitInfo& kTrait, int iChange);	// added by Trait Workshop: CivicRules of the traits (what the civics do to the player)
	void processTraitGreatPeoplePoints(const CvTraitInfo& kTrait, int iChange);	// added by Trait Workshop: SpecialistGreatPeoplePoints of the traits
	void processTraitTeamEffects(const CvTraitInfo& kTrait, int iChange);	// added by Trait Workshop: the effects of a trait on the team (TerrainTrades, Abilities)
	void moveTraitTeamEffects(int iChange);	// added by Trait Workshop: all of them for the traits of the player, for CvPlayer::setTeam
	void processTraitAbilities(const CvTraitInfo& kTrait, int iChange);	// added by Trait Workshop: Abilities of the traits (what the techs do to the team)
	void updateTraitDependents(std::vector<bool>& abObsoleteBuilding);

	// for serialization
	virtual void read(FDataStreamBase* pStream);
	virtual void write(FDataStreamBase* pStream);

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
	
	void doUpdateCacheOnTurn();	
	int getResearchTurnsLeftTimes100(TechTypes eTech, bool bOverflow) const;

	void getTradeLayerColors(std::vector<NiColorA>& aColors, std::vector<CvPlotIndicatorData>& aIndicators) const;  // used by Globeview trade layer
	void getUnitLayerColors(GlobeLayerUnitOptionTypes eOption, std::vector<NiColorA>& aColors, std::vector<CvPlotIndicatorData>& aIndicators) const;  // used by Globeview unit layer
	void getResourceLayerColors(GlobeLayerResourceOptionTypes eOption, std::vector<NiColorA>& aColors, std::vector<CvPlotIndicatorData>& aIndicators) const;  // used by Globeview resource layer
	void getReligionLayerColors(ReligionTypes eSelectedReligion, std::vector<NiColorA>& aColors, std::vector<CvPlotIndicatorData>& aIndicators) const;  // used by Globeview religion layer
	void getCultureLayerColors(std::vector<NiColorA>& aColors, std::vector<CvPlotIndicatorData>& aIndicators) const;  // used by Globeview culture layer
	void getRegionLayerColors(GlobeLayerRegionOptionTypes eOption, std::vector<NiColorA>& aColors, std::vector<CvPlotIndicatorData>& aIndicators) const;  // added by Trait Workshop
};

#endif
