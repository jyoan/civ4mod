// CvActions.cpp (added by Trait Workshop)
//
// Actions: effects of the XML at an event of the game, without Python (see CvActions.h). To add
//   an event     a line in g_aActionEvents (the traits) or g_aUnitActionEvents (the units and the promotions): the name, the text,
//                and what the arguments of its Python hook are
//   a condition  about what the event is about: a line in g_aActionLists (a list of types) or g_aActionFlags (yes or no).
//                About the player: ConditionalFreeTrait (CvInfos.h), about the city: CityCondition, about the unit:
//                ActionUnitCondition, about the tile: g_aActionPlotFlags and ActionPlotCondition
//   an effect    with a number: a line in ACTION_EFFECT_LIST and its case in doPlayerEffects, doCityEffects or doUnitEffects.
//                Yes or no: a line in ACTION_SWITCH_LIST
// and then the element in the Schema, the texts in CIV4GameText_TraitWorkshop_Actions.xml and the docs. tools\check_hooks.py
// reads the tables of this file to check the XML, so keep one entry on each line.
//
// resolveTraitWorkshopTypes, at the end, looks up the types of the Actions of every info after the XML is loaded.

#include "CvGameCoreDLL.h"
#include "CvActions.h"
#include "CvGlobals.h"
#include "CvGameCoreUtils.h"
#include "CvGameAI.h"
#include "CvPlayerAI.h"
#include "CvTeamAI.h"
#include "CvCity.h"
#include "CvUnit.h"
#include "CvPlot.h"
#include "CvMap.h"
#include "CvInfos.h"
#include "CvInfosReadUtils.h"
#include "CvXMLLoadUtility.h"
#include "CvGameTextMgrUtils.h"
#include "FDataStreamBase.h"
#include "CvDLLUtilityIFaceBase.h"
#include "CvDLLXMLIFaceBase.h"
#include "CvDLLInterfaceIFaceBase.h"

// --- The tables

// What an argument of a hook is (CvTraitHookArgs, HOOK_ARGUMENTS of CvTraitInterface.py)
enum ActionArgTypes
{
	NO_ACTION_ARG,				// the end of the arguments of an event
	ACTION_ARG_IGNORED,			// an argument that no condition uses
	ACTION_ARG_CITY,			// a city of the player (or none)
	ACTION_ARG_FOREIGN_CITY,	// a city of another player, who is the opponent
	ACTION_ARG_UNIT,			// a unit of the player
	ACTION_ARG_DYING_UNIT,		// the same, but it is dead after the event: nothing can change it
	ACTION_ARG_ENEMY,			// a unit of another player, who is the opponent
	ACTION_ARG_DYING_ENEMY,
	ACTION_ARG_VICTIM,			// a dying enemy that the event is about: UnitClasses is about this unit
	ACTION_ARG_PLOT,
	ACTION_ARG_PLAYER,			// another player, the opponent
	ACTION_ARG_TEAM,			// another team; its leader is the opponent
	ACTION_ARG_BUILDING,
	ACTION_ARG_TECH,
	ACTION_ARG_RELIGION,
	ACTION_ARG_CORPORATION,
	ACTION_ARG_PROJECT,
	ACTION_ARG_CIVIC,
	ACTION_ARG_IMPROVEMENT,
	ACTION_ARG_ROUTE,
	ACTION_ARG_PROMOTION,
	ACTION_ARG_CONQUEST,
	ACTION_ARG_TRADE,
	ACTION_ARG_FIRST,
	ACTION_ARG_ORDER,			// 1 for the first
	ACTION_ARG_AGGRESSOR,
	ACTION_ARG_ATTACKER,
	ACTION_ARG_CAPITULATED,
	ACTION_ARG_VOYAGE,			// how far the ship is, and the record before: in % of the largest distance on the map (iVoyagePercent)
	ACTION_ARG_OLD_VOYAGE,
	ACTION_ARG_TIME_ZONES,		// the time zones with a city of the player, and the record before (iTimeZones)
	ACTION_ARG_OLD_TIME_ZONES,
	ACTION_ARG_DEFENSIVE_PACT,

	NUM_ACTION_ARG_TYPES
};

const int MAX_ACTION_ARGS = 6;

struct ActionEventInfo
{
	const char* szWhen;			// the tag of the Python hook without "Py"
	const char* szTextKey;
	ActionArgTypes eObject;		// what %s1 of the text names ("When you build %s1"), NO_ACTION_ARG for none. Without it the Action does not run
	const char* szAnyKey;		// %s1 without a list of types: "a building"
	ActionArgTypes aeArgs[MAX_ACTION_ARGS + 1];
};

// The traits: one line for each event, with the arguments of its Python hook in the order of HOOK_ARGUMENTS
static const ActionEventInfo g_aActionEvents[] =
{
	{ "OnGameStart", "TXT_KEY_ACTION_ON_GAME_START", NO_ACTION_ARG, "", { NO_ACTION_ARG } },
	{ "OnTurnStart", "TXT_KEY_ACTION_ON_TURN_START", NO_ACTION_ARG, "", { NO_ACTION_ARG } },
	{ "OnBeginTurn", "TXT_KEY_ACTION_ON_BEGIN_TURN", NO_ACTION_ARG, "", { NO_ACTION_ARG } },
	{ "OnEndTurn", "TXT_KEY_ACTION_ON_END_TURN", NO_ACTION_ARG, "", { NO_ACTION_ARG } },
	{ "OnGained", "TXT_KEY_ACTION_ON_GAINED", NO_ACTION_ARG, "", { NO_ACTION_ARG } },
	{ "OnLost", "TXT_KEY_ACTION_ON_LOST", NO_ACTION_ARG, "", { NO_ACTION_ARG } },
	{ "OnCityFounded", "TXT_KEY_ACTION_ON_CITY_FOUNDED", NO_ACTION_ARG, "", { ACTION_ARG_CITY } },
	{ "OnCityAcquired", "TXT_KEY_ACTION_ON_CITY_ACQUIRED", NO_ACTION_ARG, "", { ACTION_ARG_CITY, ACTION_ARG_PLAYER, ACTION_ARG_CONQUEST, ACTION_ARG_TRADE } },
	{ "OnCityLost", "TXT_KEY_ACTION_ON_CITY_LOST", NO_ACTION_ARG, "", { ACTION_ARG_FOREIGN_CITY, ACTION_ARG_PLAYER, ACTION_ARG_CONQUEST, ACTION_ARG_TRADE, ACTION_ARG_IGNORED, ACTION_ARG_IGNORED } },
	{ "OnCityRazed", "TXT_KEY_ACTION_ON_CITY_RAZED", NO_ACTION_ARG, "", { ACTION_ARG_CITY, ACTION_ARG_PLAYER } },
	{ "OnCityLiberated", "TXT_KEY_ACTION_ON_CITY_LIBERATED", NO_ACTION_ARG, "", { ACTION_ARG_FOREIGN_CITY, ACTION_ARG_PLAYER, ACTION_ARG_CONQUEST } },
	{ "OnCityGrowth", "TXT_KEY_ACTION_ON_CITY_GROWTH", NO_ACTION_ARG, "", { ACTION_ARG_CITY } },
	{ "OnCultureExpansion", "TXT_KEY_ACTION_ON_CULTURE_EXPANSION", NO_ACTION_ARG, "", { ACTION_ARG_CITY, ACTION_ARG_IGNORED } },
	{ "OnCityHurry", "TXT_KEY_ACTION_ON_CITY_HURRY", NO_ACTION_ARG, "", { ACTION_ARG_CITY, ACTION_ARG_IGNORED } },
	{ "OnOtherCityFounded", "TXT_KEY_ACTION_ON_OTHER_CITY_FOUNDED", NO_ACTION_ARG, "", { ACTION_ARG_FOREIGN_CITY } },
	{ "OnBuildingBuilt", "TXT_KEY_ACTION_ON_BUILDING_BUILT", ACTION_ARG_BUILDING, "TXT_KEY_ACTION_ANY_BUILDING", { ACTION_ARG_CITY, ACTION_ARG_BUILDING } },
	{ "OnProjectBuilt", "TXT_KEY_ACTION_ON_PROJECT_BUILT", ACTION_ARG_PROJECT, "TXT_KEY_ACTION_ANY_PROJECT", { ACTION_ARG_CITY, ACTION_ARG_PROJECT } },
	{ "OnOtherWonderBuilt", "TXT_KEY_ACTION_ON_OTHER_WONDER_BUILT", ACTION_ARG_BUILDING, "TXT_KEY_ACTION_ANY_WONDER", { ACTION_ARG_FOREIGN_CITY, ACTION_ARG_BUILDING, ACTION_ARG_PLAYER } },
	{ "OnImprovementChanged", "TXT_KEY_ACTION_ON_IMPROVEMENT_CHANGED", ACTION_ARG_IMPROVEMENT, "TXT_KEY_ACTION_ANY_IMPROVEMENT", { ACTION_ARG_PLOT, ACTION_ARG_IGNORED, ACTION_ARG_IMPROVEMENT } },
	{ "OnReligionFounded", "TXT_KEY_ACTION_ON_RELIGION_FOUNDED", ACTION_ARG_RELIGION, "TXT_KEY_ACTION_ANY_RELIGION", { ACTION_ARG_CITY, ACTION_ARG_RELIGION } },
	{ "OnLastReligionClaimed", "TXT_KEY_ACTION_ON_LAST_RELIGION_CLAIMED", NO_ACTION_ARG, "", { ACTION_ARG_CITY, ACTION_ARG_RELIGION } },
	{ "OnOtherReligionFounded", "TXT_KEY_ACTION_ON_OTHER_RELIGION_FOUNDED", ACTION_ARG_RELIGION, "TXT_KEY_ACTION_ANY_RELIGION", { ACTION_ARG_FOREIGN_CITY, ACTION_ARG_RELIGION, ACTION_ARG_PLAYER } },
	{ "OnReligionSpread", "TXT_KEY_ACTION_ON_RELIGION_SPREAD", ACTION_ARG_RELIGION, "TXT_KEY_ACTION_ANY_RELIGION", { ACTION_ARG_CITY, ACTION_ARG_RELIGION } },
	{ "OnStateReligionChanged", "TXT_KEY_ACTION_ON_STATE_RELIGION_CHANGED", NO_ACTION_ARG, "", { ACTION_ARG_RELIGION, ACTION_ARG_IGNORED } },
	{ "OnCorporationFounded", "TXT_KEY_ACTION_ON_CORPORATION_FOUNDED", ACTION_ARG_CORPORATION, "TXT_KEY_ACTION_ANY_CORPORATION", { ACTION_ARG_CITY, ACTION_ARG_CORPORATION } },
	{ "OnCorporationSpread", "TXT_KEY_ACTION_ON_CORPORATION_SPREAD", ACTION_ARG_CORPORATION, "TXT_KEY_ACTION_ANY_CORPORATION", { ACTION_ARG_CITY, ACTION_ARG_CORPORATION } },
	{ "OnTechAcquired", "TXT_KEY_ACTION_ON_TECH_ACQUIRED", ACTION_ARG_TECH, "TXT_KEY_ACTION_ANY_TECH", { ACTION_ARG_TECH, ACTION_ARG_FIRST } },
	{ "OnEraChanged", "TXT_KEY_ACTION_ON_ERA_CHANGED", NO_ACTION_ARG, "", { ACTION_ARG_IGNORED, ACTION_ARG_IGNORED } },
	{ "OnCivicChanged", "TXT_KEY_ACTION_ON_CIVIC_CHANGED", ACTION_ARG_CIVIC, "TXT_KEY_ACTION_ANY_CIVIC", { ACTION_ARG_CIVIC, ACTION_ARG_IGNORED } },
	{ "OnAnarchyStart", "TXT_KEY_ACTION_ON_ANARCHY_START", NO_ACTION_ARG, "", { NO_ACTION_ARG } },
	{ "OnAnarchyEnd", "TXT_KEY_ACTION_ON_ANARCHY_END", NO_ACTION_ARG, "", { NO_ACTION_ARG } },
	{ "OnGoldenAgeStart", "TXT_KEY_ACTION_ON_GOLDEN_AGE_START", NO_ACTION_ARG, "", { NO_ACTION_ARG } },
	{ "OnGoldenAgeEnd", "TXT_KEY_ACTION_ON_GOLDEN_AGE_END", NO_ACTION_ARG, "", { NO_ACTION_ARG } },
	{ "OnGreatPersonBorn", "TXT_KEY_ACTION_ON_GREAT_PERSON_BORN", ACTION_ARG_UNIT, "TXT_KEY_ACTION_ANY_GREAT_PERSON", { ACTION_ARG_UNIT, ACTION_ARG_CITY } },
	{ "OnUnitBuilt", "TXT_KEY_ACTION_ON_UNIT_BUILT", ACTION_ARG_UNIT, "TXT_KEY_ACTION_ANY_UNIT", { ACTION_ARG_CITY, ACTION_ARG_UNIT } },
	{ "OnUnitPromoted", "TXT_KEY_ACTION_ON_UNIT_PROMOTED", ACTION_ARG_PROMOTION, "TXT_KEY_ACTION_ANY_PROMOTION", { ACTION_ARG_UNIT, ACTION_ARG_PROMOTION } },
	{ "OnUnitKilled", "TXT_KEY_ACTION_ON_UNIT_KILLED", ACTION_ARG_UNIT, "TXT_KEY_ACTION_ANY_ENEMY_UNIT", { ACTION_ARG_VICTIM, ACTION_ARG_PLAYER } },
	{ "OnUnitLost", "TXT_KEY_ACTION_ON_UNIT_LOST", ACTION_ARG_UNIT, "TXT_KEY_ACTION_ANY_UNIT", { ACTION_ARG_DYING_UNIT, ACTION_ARG_PLAYER } },
	{ "OnCombatWon", "TXT_KEY_ACTION_ON_COMBAT_WON", NO_ACTION_ARG, "", { ACTION_ARG_UNIT, ACTION_ARG_DYING_ENEMY, ACTION_ARG_ATTACKER } },
	{ "OnCombatLost", "TXT_KEY_ACTION_ON_COMBAT_LOST", NO_ACTION_ARG, "", { ACTION_ARG_DYING_UNIT, ACTION_ARG_ENEMY, ACTION_ARG_ATTACKER } },
	{ "OnPillage", "TXT_KEY_ACTION_ON_PILLAGE", NO_ACTION_ARG, "", { ACTION_ARG_UNIT, ACTION_ARG_IMPROVEMENT, ACTION_ARG_ROUTE, ACTION_ARG_PLAYER } },
	{ "OnPillaged", "TXT_KEY_ACTION_ON_PILLAGED", NO_ACTION_ARG, "", { ACTION_ARG_PLOT, ACTION_ARG_IMPROVEMENT, ACTION_ARG_ROUTE, ACTION_ARG_PLAYER } },
	{ "OnGoodyReceived", "TXT_KEY_ACTION_ON_GOODY_RECEIVED", NO_ACTION_ARG, "", { ACTION_ARG_PLOT, ACTION_ARG_IGNORED } },
	{ "OnCircumnavigated", "TXT_KEY_ACTION_ON_CIRCUMNAVIGATED", NO_ACTION_ARG, "", { ACTION_ARG_ORDER } },
	{ "OnFarthestVoyage", "TXT_KEY_ACTION_ON_FARTHEST_VOYAGE", NO_ACTION_ARG, "", { ACTION_ARG_UNIT, ACTION_ARG_PLOT, ACTION_ARG_VOYAGE, ACTION_ARG_OLD_VOYAGE } },
	{ "OnTimeZones", "TXT_KEY_ACTION_ON_TIME_ZONES", NO_ACTION_ARG, "", { ACTION_ARG_TIME_ZONES, ACTION_ARG_OLD_TIME_ZONES } },
	{ "OnFirstContact", "TXT_KEY_ACTION_ON_FIRST_CONTACT", NO_ACTION_ARG, "", { ACTION_ARG_TEAM } },
	{ "OnWarDeclared", "TXT_KEY_ACTION_ON_WAR_DECLARED", NO_ACTION_ARG, "", { ACTION_ARG_TEAM, ACTION_ARG_AGGRESSOR, ACTION_ARG_DEFENSIVE_PACT } },
	{ "OnPeaceMade", "TXT_KEY_ACTION_ON_PEACE_MADE", NO_ACTION_ARG, "", { ACTION_ARG_TEAM } },
	{ "OnVassalGained", "TXT_KEY_ACTION_ON_VASSAL_GAINED", NO_ACTION_ARG, "", { ACTION_ARG_TEAM, ACTION_ARG_CAPITULATED } },
	{ "OnVassalLost", "TXT_KEY_ACTION_ON_VASSAL_LOST", NO_ACTION_ARG, "", { ACTION_ARG_TEAM } },
	{ "OnBecameVassal", "TXT_KEY_ACTION_ON_BECAME_VASSAL", NO_ACTION_ARG, "", { ACTION_ARG_TEAM, ACTION_ARG_CAPITULATED } },
	{ "OnFreedFromMaster", "TXT_KEY_ACTION_ON_FREED_FROM_MASTER", NO_ACTION_ARG, "", { ACTION_ARG_TEAM } },
	{ "OnPlayerEliminated", "TXT_KEY_ACTION_ON_PLAYER_ELIMINATED", NO_ACTION_ARG, "", { ACTION_ARG_PLAYER } },
};

const int NUM_ACTION_EVENTS = sizeof(g_aActionEvents) / sizeof(g_aActionEvents[0]);

// The units and the promotions: the same events for both (UNIT_EVENT_LIST of CvUnitEvents.h). The first argument is the unit, then
// those of UNIT_HOOK_ARGUMENTS of CvHookInterface.py
static const ActionEventInfo g_aUnitActionEvents[] =
{
	{ "OnCreated", "TXT_KEY_ACTION_UNIT_CREATED", NO_ACTION_ARG, "", { ACTION_ARG_UNIT } },
	{ "OnDeath", "TXT_KEY_ACTION_UNIT_DEATH", NO_ACTION_ARG, "", { ACTION_ARG_DYING_UNIT, ACTION_ARG_PLAYER } },
	{ "OnCombatWin", "TXT_KEY_ACTION_UNIT_COMBAT_WIN", NO_ACTION_ARG, "", { ACTION_ARG_UNIT, ACTION_ARG_DYING_ENEMY, ACTION_ARG_ATTACKER } },
	{ "OnCombatLoss", "TXT_KEY_ACTION_UNIT_COMBAT_LOSS", NO_ACTION_ARG, "", { ACTION_ARG_DYING_UNIT, ACTION_ARG_ENEMY, ACTION_ARG_ATTACKER } },
	{ "OnWithdraw", "TXT_KEY_ACTION_UNIT_WITHDRAW", NO_ACTION_ARG, "", { ACTION_ARG_UNIT, ACTION_ARG_ENEMY } },
	{ "OnBeginTurn", "TXT_KEY_ACTION_UNIT_BEGIN_TURN", NO_ACTION_ARG, "", { ACTION_ARG_UNIT } },
	{ "OnMove", "TXT_KEY_ACTION_UNIT_MOVE", NO_ACTION_ARG, "", { ACTION_ARG_UNIT, ACTION_ARG_PLOT, ACTION_ARG_IGNORED } },
	{ "OnImprovementBuilt", "TXT_KEY_ACTION_UNIT_IMPROVEMENT_BUILT", NO_ACTION_ARG, "", { ACTION_ARG_UNIT, ACTION_ARG_PLOT, ACTION_ARG_IMPROVEMENT, ACTION_ARG_ROUTE } },
	{ "OnPillage", "TXT_KEY_ACTION_UNIT_PILLAGE", NO_ACTION_ARG, "", { ACTION_ARG_UNIT, ACTION_ARG_PLOT, ACTION_ARG_IMPROVEMENT, ACTION_ARG_ROUTE, ACTION_ARG_PLAYER } },
	{ "OnCityCaptured", "TXT_KEY_ACTION_UNIT_CITY_CAPTURED", NO_ACTION_ARG, "", { ACTION_ARG_UNIT, ACTION_ARG_CITY, ACTION_ARG_PLAYER } },
	{ "OnPromoted", "TXT_KEY_ACTION_UNIT_PROMOTED", ACTION_ARG_PROMOTION, "TXT_KEY_ACTION_ANY_PROMOTION", { ACTION_ARG_UNIT, ACTION_ARG_PROMOTION } },
	{ "OnSpreadReligion", "TXT_KEY_ACTION_UNIT_SPREAD_RELIGION", ACTION_ARG_RELIGION, "TXT_KEY_ACTION_ANY_RELIGION", { ACTION_ARG_UNIT, ACTION_ARG_CITY, ACTION_ARG_RELIGION } },
	{ "OnSpreadCorporation", "TXT_KEY_ACTION_UNIT_SPREAD_CORPORATION", ACTION_ARG_CORPORATION, "TXT_KEY_ACTION_ANY_CORPORATION", { ACTION_ARG_UNIT, ACTION_ARG_CITY, ACTION_ARG_CORPORATION } },
};

const int NUM_UNIT_ACTION_EVENTS = sizeof(g_aUnitActionEvents) / sizeof(g_aUnitActionEvents[0]);

// The buildings, techs, civics, religions, corporations, projects and improvements (CvInfoEvents.h): in the order of the events of their kind, with the arguments of their hook
// after the info itself (INFO_HOOK_ARGUMENTS of CvHookInterface.py). The info is not an argument, so BuildingClasses and the other
// lists that name it do not fit these events
static const ActionEventInfo g_aBuildingActionEvents[] =
{
	{ "OnBuilt", "TXT_KEY_ACTION_BUILDING_BUILT", NO_ACTION_ARG, "", { ACTION_ARG_CITY } },
	{ "OnBeginTurn", "TXT_KEY_ACTION_BUILDING_BEGIN_TURN", NO_ACTION_ARG, "", { ACTION_ARG_CITY } },
	{ "OnCityAcquired", "TXT_KEY_ACTION_BUILDING_CITY_ACQUIRED", NO_ACTION_ARG, "", { ACTION_ARG_CITY, ACTION_ARG_PLAYER, ACTION_ARG_CONQUEST, ACTION_ARG_TRADE } },
	{ "OnCityLost", "TXT_KEY_ACTION_BUILDING_CITY_LOST", NO_ACTION_ARG, "", { ACTION_ARG_FOREIGN_CITY, ACTION_ARG_PLAYER, ACTION_ARG_CONQUEST, ACTION_ARG_TRADE } },
};

static const ActionEventInfo g_aTechActionEvents[] =
{
	{ "OnDiscovered", "TXT_KEY_ACTION_TECH_DISCOVERED", NO_ACTION_ARG, "", { ACTION_ARG_FIRST } },
};

static const ActionEventInfo g_aCivicActionEvents[] =
{
	{ "OnAdopt", "TXT_KEY_ACTION_CIVIC_ADOPT", NO_ACTION_ARG, "", { NO_ACTION_ARG } },
	{ "OnRevoke", "TXT_KEY_ACTION_CIVIC_REVOKE", NO_ACTION_ARG, "", { NO_ACTION_ARG } },
	{ "OnBeginTurn", "TXT_KEY_ACTION_CIVIC_BEGIN_TURN", NO_ACTION_ARG, "", { NO_ACTION_ARG } },
};

static const ActionEventInfo g_aReligionActionEvents[] =
{
	{ "OnFounded", "TXT_KEY_ACTION_RELIGION_FOUNDED", NO_ACTION_ARG, "", { ACTION_ARG_CITY } },
	{ "OnSpread", "TXT_KEY_ACTION_RELIGION_SPREAD", NO_ACTION_ARG, "", { ACTION_ARG_CITY } },
};

static const ActionEventInfo g_aCorporationActionEvents[] =
{
	{ "OnFounded", "TXT_KEY_ACTION_CORPORATION_FOUNDED", NO_ACTION_ARG, "", { ACTION_ARG_CITY } },
	{ "OnSpread", "TXT_KEY_ACTION_CORPORATION_SPREAD", NO_ACTION_ARG, "", { ACTION_ARG_CITY } },
};

static const ActionEventInfo g_aProjectActionEvents[] =
{
	{ "OnBuilt", "TXT_KEY_ACTION_PROJECT_BUILT", NO_ACTION_ARG, "", { ACTION_ARG_CITY } },
};

// The unit that builds or pillages is among the arguments, so UnitCondition and the effects on the unit work. OnPillaged has none: the
// unit is of another player
static const ActionEventInfo g_aImprovementActionEvents[] =
{
	{ "OnBuilt", "TXT_KEY_ACTION_IMPROVEMENT_BUILT", NO_ACTION_ARG, "", { ACTION_ARG_UNIT, ACTION_ARG_PLOT } },
	{ "OnPillage", "TXT_KEY_ACTION_IMPROVEMENT_PILLAGE", NO_ACTION_ARG, "", { ACTION_ARG_UNIT, ACTION_ARG_PLOT, ACTION_ARG_PLAYER } },
	{ "OnPillaged", "TXT_KEY_ACTION_IMPROVEMENT_PILLAGED", NO_ACTION_ARG, "", { ACTION_ARG_PLOT, ACTION_ARG_PLAYER } },
};

// The kinds of the types named in the XML
enum ActionInfoTypes
{
	ACTION_INFO_BUILDING_CLASS,
	ACTION_INFO_UNIT_CLASS,
	ACTION_INFO_TECH,
	ACTION_INFO_RELIGION,
	ACTION_INFO_CORPORATION,
	ACTION_INFO_PROJECT,
	ACTION_INFO_CIVIC,
	ACTION_INFO_IMPROVEMENT,
	ACTION_INFO_ROUTE,
	ACTION_INFO_PROMOTION,
	ACTION_INFO_TRAIT,
	ACTION_INFO_UNIT_COMBAT,
	ACTION_INFO_DOMAIN,
	ACTION_INFO_TERRAIN,
	ACTION_INFO_FEATURE,
	ACTION_INFO_BONUS,
	ACTION_INFO_LEADER
};

// The lists of types of If: one of them must be the one of the event
struct ActionListInfo
{
	const char* szTag;
	ActionArgTypes eArg;
	ActionInfoTypes eInfo;
};

static const ActionListInfo g_aActionLists[] =
{
	{ "BuildingClasses", ACTION_ARG_BUILDING, ACTION_INFO_BUILDING_CLASS },
	{ "UnitClasses", ACTION_ARG_UNIT, ACTION_INFO_UNIT_CLASS },
	{ "Techs", ACTION_ARG_TECH, ACTION_INFO_TECH },
	{ "Religions", ACTION_ARG_RELIGION, ACTION_INFO_RELIGION },
	{ "Corporations", ACTION_ARG_CORPORATION, ACTION_INFO_CORPORATION },
	{ "Projects", ACTION_ARG_PROJECT, ACTION_INFO_PROJECT },
	{ "Civics", ACTION_ARG_CIVIC, ACTION_INFO_CIVIC },
	{ "Improvements", ACTION_ARG_IMPROVEMENT, ACTION_INFO_IMPROVEMENT },
	{ "Routes", ACTION_ARG_ROUTE, ACTION_INFO_ROUTE },
	{ "Promotions", ACTION_ARG_PROMOTION, ACTION_INFO_PROMOTION },
};

const int NUM_ACTION_LISTS = sizeof(g_aActionLists) / sizeof(g_aActionLists[0]);

// The yes or no conditions of If about the event: 1 must be so, 0 must not be so, no tag either way
struct ActionFlagInfo
{
	const char* szTag;
	ActionArgTypes eArg;
	const char* szTextKey;		// for 1
	const char* szNotTextKey;	// for 0
};

static const ActionFlagInfo g_aActionFlags[] =
{
	{ "bConquest", ACTION_ARG_CONQUEST, "TXT_KEY_ACTION_IF_CONQUEST", "TXT_KEY_ACTION_IF_NOT_CONQUEST" },
	{ "bTrade", ACTION_ARG_TRADE, "TXT_KEY_ACTION_IF_TRADE", "TXT_KEY_ACTION_IF_NOT_TRADE" },
	{ "bFirst", ACTION_ARG_FIRST, "TXT_KEY_ACTION_IF_FIRST", "TXT_KEY_ACTION_IF_NOT_FIRST" },
	{ "bAggressor", ACTION_ARG_AGGRESSOR, "TXT_KEY_ACTION_IF_AGGRESSOR", "TXT_KEY_ACTION_IF_NOT_AGGRESSOR" },
	{ "bAttacker", ACTION_ARG_ATTACKER, "TXT_KEY_ACTION_IF_ATTACKER", "TXT_KEY_ACTION_IF_NOT_ATTACKER" },
	{ "bCapitulated", ACTION_ARG_CAPITULATED, "TXT_KEY_ACTION_IF_CAPITULATED", "TXT_KEY_ACTION_IF_NOT_CAPITULATED" },
	{ "bBarbarian", ACTION_ARG_PLAYER, "TXT_KEY_ACTION_IF_BARBARIAN", "TXT_KEY_ACTION_IF_NOT_BARBARIAN" },
	{ "bDefensivePact", ACTION_ARG_DEFENSIVE_PACT, "TXT_KEY_ACTION_IF_DEFENSIVE_PACT", "TXT_KEY_ACTION_IF_NOT_DEFENSIVE_PACT" },	// keep last: see CvActionStream
};

const int NUM_ACTION_FLAGS = sizeof(g_aActionFlags) / sizeof(g_aActionFlags[0]);

// Who gets an effect
enum ActionScopeTypes
{
	ACTION_SCOPE_PLAYER,
	ACTION_SCOPE_CITY,
	ACTION_SCOPE_NEW_UNITS,		// units made in the city, or where the unit of the event is
	ACTION_SCOPE_UNIT,			// the unit of the event
	ACTION_SCOPE_PLOT			// the tile of the event, or where the unit is
};

// The numbers of Do: the end of the name ACTION_EFFECT_, the XML tag, the text key, whether SpeedScale changes it and who gets it.
// Keep COMBAT_LEVEL last: see CvActionStream
#define ACTION_EFFECT_LIST(X) \
	X(GOLD, "iGold", "TXT_KEY_ACTION_DO_GOLD", true, ACTION_SCOPE_PLAYER) \
	X(RESEARCH, "iResearch", "TXT_KEY_ACTION_DO_RESEARCH", true, ACTION_SCOPE_PLAYER) \
	X(GOLDEN_AGE_PERCENT, "iGoldenAgePercent", "TXT_KEY_ACTION_DO_GOLDEN_AGE_PERCENT", false, ACTION_SCOPE_PLAYER) \
	X(GREAT_GENERAL_POINTS, "iGreatGeneralPoints", "TXT_KEY_ACTION_DO_GREAT_GENERAL_POINTS", true, ACTION_SCOPE_PLAYER) \
	X(TRAIT_TURNS, "iTraitTurns", "TXT_KEY_ACTION_DO_TRAIT_TURNS", true, ACTION_SCOPE_PLAYER) \
	X(GREAT_PEOPLE_POINTS, "iGreatPeoplePoints", "TXT_KEY_ACTION_DO_GREAT_PEOPLE_POINTS", true, ACTION_SCOPE_CITY) \
	X(POPULATION, "iPopulation", "TXT_KEY_ACTION_DO_POPULATION", false, ACTION_SCOPE_CITY) \
	X(PRODUCTION, "iProduction", "TXT_KEY_ACTION_DO_PRODUCTION", true, ACTION_SCOPE_CITY) \
	X(FOOD, "iFood", "TXT_KEY_ACTION_DO_FOOD", true, ACTION_SCOPE_CITY) \
	X(CULTURE, "iCulture", "TXT_KEY_ACTION_DO_CULTURE", true, ACTION_SCOPE_CITY) \
	X(HAPPY_TURNS, "iHappyTurns", "TXT_KEY_ACTION_DO_HAPPY_TURNS", true, ACTION_SCOPE_CITY) \
	X(ANGER_TURNS, "iAngerTurns", "TXT_KEY_ACTION_DO_ANGER_TURNS", true, ACTION_SCOPE_CITY) \
	X(NUM_UNITS, "iNumUnits", "TXT_KEY_ACTION_DO_UNITS", false, ACTION_SCOPE_NEW_UNITS) \
	X(MISSIONARIES, "iMissionaries", "TXT_KEY_ACTION_DO_MISSIONARIES", false, ACTION_SCOPE_NEW_UNITS) \
	X(EXECUTIVES, "iExecutives", "TXT_KEY_ACTION_DO_EXECUTIVES", false, ACTION_SCOPE_NEW_UNITS) \
	X(EXPERIENCE, "iExperience", "TXT_KEY_ACTION_DO_EXPERIENCE", false, ACTION_SCOPE_UNIT) \
	X(HEAL, "iHeal", "TXT_KEY_ACTION_DO_HEAL", false, ACTION_SCOPE_UNIT) \
	X(MOVES, "iMoves", "TXT_KEY_ACTION_DO_MOVES", false, ACTION_SCOPE_UNIT) \
	X(COMBAT_LEVEL, "iCombatLevel", "TXT_KEY_ACTION_DO_COMBAT_LEVEL", false, ACTION_SCOPE_PLAYER)

enum ActionEffectTypes
{
#define ACTION_EFFECT_ENUM(eName, szTag, szTextKey, bScaled, eScope) ACTION_EFFECT_##eName,
	ACTION_EFFECT_LIST(ACTION_EFFECT_ENUM)
#undef ACTION_EFFECT_ENUM

	NUM_ACTION_EFFECT_TYPES
};

struct ActionEffectInfo
{
	const char* szTag;
	const char* szTextKey;
	bool bScaled;
	ActionScopeTypes eScope;
};

static const ActionEffectInfo g_aActionEffects[NUM_ACTION_EFFECT_TYPES] =
{
#define ACTION_EFFECT_INFO(eName, szTag, szTextKey, bScaled, eScope) { szTag, szTextKey, bScaled, eScope },
	ACTION_EFFECT_LIST(ACTION_EFFECT_INFO)
#undef ACTION_EFFECT_INFO
};

// The effects of Do that happen or do not: the end of the name ACTION_SWITCH_, the XML tag, the text key and who gets it
#define ACTION_SWITCH_LIST(X) \
	X(FINISH_MOVES, "bFinishMoves", "TXT_KEY_ACTION_DO_FINISH_MOVES", ACTION_SCOPE_UNIT) \
	X(KILL_UNIT, "bKillUnit", "TXT_KEY_ACTION_DO_KILL_UNIT", ACTION_SCOPE_UNIT) \
	X(REMOVE_IMPROVEMENT, "bRemoveImprovement", "TXT_KEY_ACTION_DO_REMOVE_IMPROVEMENT", ACTION_SCOPE_PLOT) \
	X(REMOVE_ROUTE, "bRemoveRoute", "TXT_KEY_ACTION_DO_REMOVE_ROUTE", ACTION_SCOPE_PLOT) \
	X(REMOVE_FEATURE, "bRemoveFeature", "TXT_KEY_ACTION_DO_REMOVE_FEATURE", ACTION_SCOPE_PLOT)

enum ActionSwitchTypes
{
#define ACTION_SWITCH_ENUM(eName, szTag, szTextKey, eScope) ACTION_SWITCH_##eName,
	ACTION_SWITCH_LIST(ACTION_SWITCH_ENUM)
#undef ACTION_SWITCH_ENUM

	NUM_ACTION_SWITCH_TYPES
};

struct ActionSwitchInfo
{
	const char* szTag;
	const char* szTextKey;
	ActionScopeTypes eScope;
};

static const ActionSwitchInfo g_aActionSwitches[NUM_ACTION_SWITCH_TYPES] =
{
#define ACTION_SWITCH_INFO(eName, szTag, szTextKey, eScope) { szTag, szTextKey, eScope },
	ACTION_SWITCH_LIST(ACTION_SWITCH_INFO)
#undef ACTION_SWITCH_INFO
};

// The yes or no conditions of PlotCondition, with three states as g_aActionFlags
static bool isActionPlotHills(const CvPlot* pPlot, TeamTypes eTeam) { return pPlot->isHills(); }
static bool isActionPlotRiver(const CvPlot* pPlot, TeamTypes eTeam) { return pPlot->isRiver(); }
static bool isActionPlotCoastal(const CvPlot* pPlot, TeamTypes eTeam) { return pPlot->isCoastalLand(GC.getMIN_WATER_SIZE_FOR_OCEAN()); }
static bool isActionPlotInCity(const CvPlot* pPlot, TeamTypes eTeam) { return (pPlot->getPlotCity() != NULL); }
static bool isActionPlotOwn(const CvPlot* pPlot, TeamTypes eTeam) { return (pPlot->getTeam() == eTeam); }
static bool isActionPlotRival(const CvPlot* pPlot, TeamTypes eTeam) { return (pPlot->getTeam() != NO_TEAM && pPlot->getTeam() != eTeam); }

struct ActionPlotFlagInfo
{
	const char* szTag;
	bool (*pIsMet)(const CvPlot* pPlot, TeamTypes eTeam);
	const char* szTextKey;		// for 1
	const char* szNotTextKey;	// for 0
};

static const ActionPlotFlagInfo g_aActionPlotFlags[] =
{
	{ "bHills", &isActionPlotHills, "TXT_KEY_ACTION_PLOT_HILLS", "TXT_KEY_ACTION_PLOT_NOT_HILLS" },
	{ "bRiver", &isActionPlotRiver, "TXT_KEY_ACTION_PLOT_RIVER", "TXT_KEY_ACTION_PLOT_NOT_RIVER" },
	{ "bCoastal", &isActionPlotCoastal, "TXT_KEY_ACTION_PLOT_COASTAL", "TXT_KEY_ACTION_PLOT_NOT_COASTAL" },
	{ "bInCity", &isActionPlotInCity, "TXT_KEY_ACTION_PLOT_IN_CITY", "TXT_KEY_ACTION_PLOT_NOT_IN_CITY" },
	{ "bOwnTerritory", &isActionPlotOwn, "TXT_KEY_ACTION_PLOT_OWN", "TXT_KEY_ACTION_PLOT_NOT_OWN" },
	{ "bRivalTerritory", &isActionPlotRival, "TXT_KEY_ACTION_PLOT_RIVAL", "TXT_KEY_ACTION_PLOT_NOT_RIVAL" },
};

const int NUM_ACTION_PLOT_FLAGS = sizeof(g_aActionPlotFlags) / sizeof(g_aActionPlotFlags[0]);

// Do/Target: who and which cities get the effects
enum ActionTargetTypes
{
	ACTION_TARGET_EVENT,		// no tag: the player, in the city of the event, or in the capital when it has none (or is of another player)
	ACTION_TARGET_CAPITAL,
	ACTION_TARGET_ALL_CITIES,
	ACTION_TARGET_OPPONENT,		// the other player of the event, in the city of the event if it is of that player, else in its capital

	NUM_ACTION_TARGET_TYPES
};

static const char* g_aszActionTargets[NUM_ACTION_TARGET_TYPES] = { "", "CAPITAL", "ALL_CITIES", "OPPONENT" };

// Do/SpeedScale: the percents of the game speed (the tag of CIV4GameSpeedInfo.xml without i and Percent, as scaleBySpeed)
struct ActionSpeedInfo
{
	const char* szName;
	int (CvGameSpeedInfo::*pGetPercent)() const;
};

static const ActionSpeedInfo g_aActionSpeeds[] =
{
	{ "Train", &CvGameSpeedInfo::getTrainPercent },
	{ "Construct", &CvGameSpeedInfo::getConstructPercent },
	{ "Create", &CvGameSpeedInfo::getCreatePercent },
	{ "Research", &CvGameSpeedInfo::getResearchPercent },
	{ "Growth", &CvGameSpeedInfo::getGrowthPercent },
	{ "Build", &CvGameSpeedInfo::getBuildPercent },
	{ "Improvement", &CvGameSpeedInfo::getImprovementPercent },
	{ "GreatPeople", &CvGameSpeedInfo::getGreatPeoplePercent },
	{ "Anarchy", &CvGameSpeedInfo::getAnarchyPercent },
	{ "GoldenAge", &CvGameSpeedInfo::getGoldenAgePercent },
	{ "Hurry", &CvGameSpeedInfo::getHurryPercent },
	{ "UnitTrade", &CvGameSpeedInfo::getUnitTradePercent },
	{ "UnitGreatWork", &CvGameSpeedInfo::getUnitGreatWorkPercent },
};

const int NUM_ACTION_SPEEDS = sizeof(g_aActionSpeeds) / sizeof(g_aActionSpeeds[0]);

// --- The parts of an Action

// A list of types: strings until resolveTypes()
struct ActionTypeList
{
	std::vector<CvString> aszTypes;
	std::vector<int> aiTypes;		// an unknown type is left out

	bool isSet() const { return !aszTypes.empty(); }
	bool has(int iType) const { return std::find(aiTypes.begin(), aiTypes.end(), iType) != aiTypes.end(); }
};

// UnitCondition and OpponentCondition of If: the unit must meet everything that is set (of a list: one of the types)
struct ActionUnitCondition
{
	ActionTypeList kUnitClasses;
	ActionTypeList kUnitCombats;
	ActionTypeList kDomains;
	ActionTypeList kPromotions;
	int iMinLevel;
	int iWounded;			// bWounded: 1 wounded, 0 unhurt, -1 not set

	ActionUnitCondition() : iMinLevel(0), iWounded(-1) {}
	bool isEmpty() const { return (!kUnitClasses.isSet() && !kUnitCombats.isSet() && !kDomains.isSet() && !kPromotions.isSet() && iMinLevel <= 0 && iWounded == -1); }
};

// PlotCondition of If: the tile must meet everything that is set (of a list: one of the types)
struct ActionPlotCondition
{
	ActionTypeList kTerrains;
	ActionTypeList kFeatures;
	ActionTypeList kImprovements;
	ActionTypeList kRoutes;
	ActionTypeList kBonuses;
	int iMinPlots;			// the player owns this many tiles or more that meet the condition, with that of the event; 0 when not set
	int aiFlags[NUM_ACTION_PLOT_FLAGS];		// -1 when not set

	ActionPlotCondition() : iMinPlots(0)
	{
		int iI;

		for (iI = 0; iI < NUM_ACTION_PLOT_FLAGS; iI++)
		{
			aiFlags[iI] = -1;
		}
	}

	bool isEmpty() const
	{
		int iI;

		for (iI = 0; iI < NUM_ACTION_PLOT_FLAGS; iI++)
		{
			if (aiFlags[iI] != -1)
			{
				return false;
			}
		}
		return (!kTerrains.isSet() && !kFeatures.isSet() && !kImprovements.isSet() && !kRoutes.isSet() && !kBonuses.isSet() && iMinPlots <= 0);
	}
};

struct CvAction
{
	// When
	CvString szWhen;
	ActionOwnerTypes eOwner;			// the kind of the info it belongs to
	CvString szDescription;				// a text key: the name of the Action in the help and the messages, empty for none
	const ActionEventInfo* pEvent;		// NULL when the Action cannot run (a mistake in the XML)
	bool bHidden;			// no line in the help
	int iAIValue;			// for AI_getValue()

	// If
	ActionTypeList aLists[NUM_ACTION_LISTS];
	int aiFlags[NUM_ACTION_FLAGS];		// -1 when not set
	int iVoyagePercent;		// OnFarthestVoyage: the record passes this %, 0 for every new record
	int iTimeZones;			// OnTimeZones: the record passes this number, 0 for every new record
	ConditionalFreeTrait kPlayerCondition;
	std::vector<CvString> aszPlayerConditionTypes;
	CvString szPyCondition;				// not in kPlayerCondition, as it can use the names of the event
	CityCondition kCityCondition;		// the city of the event, or the capital
	ActionUnitCondition kUnitCondition;			// the unit of the event
	ActionUnitCondition kOpponentCondition;		// the unit of the other player
	ActionPlotCondition kPlotCondition;			// the tile of the event, or where the unit or the city is
	int iChance;			// %
	int iEveryTurns;
	int iEveryTimes;
	int iMaxTimes;
	bool bOncePerTurn;

	// Do
	CvString szTarget;
	ActionTargetTypes eTarget;
	CityCondition kTargetCondition;		// which cities of ALL_CITIES
	CvString szSpeedScale;
	int iSpeedScale;		// in g_aActionSpeeds, -1 for none
	int aiEffects[NUM_ACTION_EFFECT_TYPES];
	bool abSwitches[NUM_ACTION_SWITCH_TYPES];
	ActionTypeList kTraits;
	ActionTypeList kBuildingClasses;
	ActionTypeList kUnitClasses;
	ActionTypeList kGainPromotions;
	ActionTypeList kLosePromotions;
	// One type or none
	ActionTypeList kGreatPersonClass;	// of iGreatPeoplePoints: a unit class
	ActionTypeList kImprovement;
	ActionTypeList kRoute;
	ActionTypeList kFeature;
	ActionTypeList kLeader;				// the new leader of the player
	CvString szPython;
	CvString szPythonText;	// a text key for the help
	CvString szMessage;		// a text key, empty for the standard message, NONE for no message

	CvAction() : eOwner(ACTION_OWNER_TRAIT), pEvent(NULL), bHidden(false), iAIValue(0), iVoyagePercent(0), iTimeZones(0), iChance(0), iEveryTurns(0), iEveryTimes(0), iMaxTimes(0), bOncePerTurn(false), eTarget(ACTION_TARGET_EVENT), iSpeedScale(-1)
	{
		int iI;

		for (iI = 0; iI < NUM_ACTION_FLAGS; iI++)
		{
			aiFlags[iI] = -1;
		}
		for (iI = 0; iI < NUM_ACTION_EFFECT_TYPES; iI++)
		{
			aiEffects[iI] = 0;
		}
		for (iI = 0; iI < NUM_ACTION_SWITCH_TYPES; iI++)
		{
			abSwitches[iI] = false;
		}
	}

	const ActionEventInfo& getEvent() const { return *pEvent; }
	bool isRecorded() const { return (iEveryTimes > 1 || iMaxTimes > 0 || bOncePerTurn); }	// the player or the unit needs a CvActionRecord
};

// What happened: the arguments of the hook by their meaning
struct CvActionEvent
{
	CvCity* pCity;
	CvUnit* pUnit;				// the unit of the player
	CvUnit* pOpponentUnit;
	CvPlot* pPlot;				// the tile of the event, or where the unit (else the city) is
	PlayerTypes eOpponent;
	int aiValues[NUM_ACTION_ARG_TYPES];		// -1 when the event does not have it. Buildings and units by their class
};

// --- Helpers

// The table of the events of a kind of info
static const ActionEventInfo* getActionEvents(ActionOwnerTypes eOwner, int& iNumEvents)
{
	switch (eOwner)
	{
	case ACTION_OWNER_TRAIT:
		iNumEvents = NUM_ACTION_EVENTS;
		return g_aActionEvents;
	case ACTION_OWNER_BUILDING:
		iNumEvents = sizeof(g_aBuildingActionEvents) / sizeof(g_aBuildingActionEvents[0]);
		return g_aBuildingActionEvents;
	case ACTION_OWNER_TECH:
		iNumEvents = sizeof(g_aTechActionEvents) / sizeof(g_aTechActionEvents[0]);
		return g_aTechActionEvents;
	case ACTION_OWNER_CIVIC:
		iNumEvents = sizeof(g_aCivicActionEvents) / sizeof(g_aCivicActionEvents[0]);
		return g_aCivicActionEvents;
	case ACTION_OWNER_RELIGION:
		iNumEvents = sizeof(g_aReligionActionEvents) / sizeof(g_aReligionActionEvents[0]);
		return g_aReligionActionEvents;
	case ACTION_OWNER_CORPORATION:
		iNumEvents = sizeof(g_aCorporationActionEvents) / sizeof(g_aCorporationActionEvents[0]);
		return g_aCorporationActionEvents;
	case ACTION_OWNER_PROJECT:
		iNumEvents = sizeof(g_aProjectActionEvents) / sizeof(g_aProjectActionEvents[0]);
		return g_aProjectActionEvents;
	case ACTION_OWNER_IMPROVEMENT:
		iNumEvents = sizeof(g_aImprovementActionEvents) / sizeof(g_aImprovementActionEvents[0]);
		return g_aImprovementActionEvents;
	default:
		iNumEvents = NUM_UNIT_ACTION_EVENTS;
		return g_aUnitActionEvents;
	}
}

static const ActionEventInfo* findActionEvent(ActionOwnerTypes eOwner, const char* szWhen)
{
	int iNumEvents;
	const ActionEventInfo* aEvents = getActionEvents(eOwner, iNumEvents);
	int iI;

	FAssertMsg(!isInfoEventOwner(eOwner) || iNumEvents == getNumInfoEvents(eOwner), "A table of the events of CvActions.cpp and the tags of CvInfoEvents.cpp differ");

	// The traits and the units have different names for a battle: both work
	if (strcmp(szWhen, "OnCombatWin") == 0 || strcmp(szWhen, "OnCombatWon") == 0)
	{
		szWhen = ((eOwner == ACTION_OWNER_TRAIT) ? "OnCombatWon" : "OnCombatWin");
	}
	else if (strcmp(szWhen, "OnCombatLoss") == 0 || strcmp(szWhen, "OnCombatLost") == 0)
	{
		szWhen = ((eOwner == ACTION_OWNER_TRAIT) ? "OnCombatLost" : "OnCombatLoss");
	}

	for (iI = 0; iI < iNumEvents; iI++)
	{
		if (strcmp(szWhen, aEvents[iI].szWhen) == 0)
		{
			return &(aEvents[iI]);
		}
	}

	return NULL;
}

// The counts of the Actions of a building are those of its city for the events of the city (when it is built, each turn), as the
// building is there. The other events (the city changes hands) count for the player: the city is a new one each time
static bool isActionCountedPerCity(const CvAction& kAction)
{
	return (kAction.eOwner == ACTION_OWNER_BUILDING && kAction.pEvent != NULL
		&& (strcmp(kAction.pEvent->szWhen, "OnBuilt") == 0 || strcmp(kAction.pEvent->szWhen, "OnBeginTurn") == 0));
}

// The event has the argument. ACTION_ARG_PLAYER: another player, however the event gives it. ACTION_ARG_UNIT: the unit that UnitClasses
// is about
static bool isActionEventArg(const ActionEventInfo& kEvent, ActionArgTypes eArg)
{
	int iI;

	for (iI = 0; iI < MAX_ACTION_ARGS && kEvent.aeArgs[iI] != NO_ACTION_ARG; iI++)
	{
		ActionArgTypes eEventArg = kEvent.aeArgs[iI];

		if (eEventArg == eArg)
		{
			return true;
		}
		if (eArg == ACTION_ARG_PLAYER && (eEventArg == ACTION_ARG_TEAM || eEventArg == ACTION_ARG_ENEMY || eEventArg == ACTION_ARG_DYING_ENEMY || eEventArg == ACTION_ARG_VICTIM || eEventArg == ACTION_ARG_FOREIGN_CITY))
		{
			return true;
		}
		if (eArg == ACTION_ARG_UNIT && (eEventArg == ACTION_ARG_DYING_UNIT || eEventArg == ACTION_ARG_VICTIM))
		{
			return true;
		}
		if (eArg == ACTION_ARG_FIRST && eEventArg == ACTION_ARG_ORDER)
		{
			return true;
		}
	}

	return false;
}

// The unit of the player (bOpponent: of the other player) in the event. bAlive: not one that dies
static bool isActionUnitArg(const ActionEventInfo& kEvent, bool bOpponent, bool bAlive)
{
	int iI;

	for (iI = 0; iI < MAX_ACTION_ARGS && kEvent.aeArgs[iI] != NO_ACTION_ARG; iI++)
	{
		ActionArgTypes eEventArg = kEvent.aeArgs[iI];

		if (eEventArg == (bOpponent ? ACTION_ARG_ENEMY : ACTION_ARG_UNIT))
		{
			return true;
		}
		if (!bAlive && (bOpponent ? (eEventArg == ACTION_ARG_DYING_ENEMY || eEventArg == ACTION_ARG_VICTIM) : (eEventArg == ACTION_ARG_DYING_UNIT)))
		{
			return true;
		}
	}

	return false;
}

// The event is at a tile outside a city
static bool isActionPlotArg(const ActionEventInfo& kEvent)
{
	return (isActionEventArg(kEvent, ACTION_ARG_PLOT) || isActionUnitArg(kEvent, false, false) || isActionUnitArg(kEvent, true, false));
}

static int getNumActionInfos(ActionInfoTypes eInfo)
{
	switch (eInfo)
	{
	case ACTION_INFO_BUILDING_CLASS:
		return GC.getNumBuildingClassInfos();
	case ACTION_INFO_UNIT_CLASS:
		return GC.getNumUnitClassInfos();
	case ACTION_INFO_TECH:
		return GC.getNumTechInfos();
	case ACTION_INFO_RELIGION:
		return GC.getNumReligionInfos();
	case ACTION_INFO_CORPORATION:
		return GC.getNumCorporationInfos();
	case ACTION_INFO_PROJECT:
		return GC.getNumProjectInfos();
	case ACTION_INFO_CIVIC:
		return GC.getNumCivicInfos();
	case ACTION_INFO_IMPROVEMENT:
		return GC.getNumImprovementInfos();
	case ACTION_INFO_ROUTE:
		return GC.getNumRouteInfos();
	case ACTION_INFO_PROMOTION:
		return GC.getNumPromotionInfos();
	case ACTION_INFO_UNIT_COMBAT:
		return GC.getNumUnitCombatInfos();
	case ACTION_INFO_DOMAIN:
		return NUM_DOMAIN_TYPES;
	case ACTION_INFO_TERRAIN:
		return GC.getNumTerrainInfos();
	case ACTION_INFO_FEATURE:
		return GC.getNumFeatureInfos();
	case ACTION_INFO_BONUS:
		return GC.getNumBonusInfos();
	case ACTION_INFO_LEADER:
		return GC.getNumLeaderHeadInfos();
	default:
		return GC.getNumTraitInfos();
	}
}

static CvInfoBase& getActionInfo(ActionInfoTypes eInfo, int iType)
{
	switch (eInfo)
	{
	case ACTION_INFO_BUILDING_CLASS:
		return GC.getBuildingClassInfo((BuildingClassTypes)iType);
	case ACTION_INFO_UNIT_CLASS:
		return GC.getUnitClassInfo((UnitClassTypes)iType);
	case ACTION_INFO_TECH:
		return GC.getTechInfo((TechTypes)iType);
	case ACTION_INFO_RELIGION:
		return GC.getReligionInfo((ReligionTypes)iType);
	case ACTION_INFO_CORPORATION:
		return GC.getCorporationInfo((CorporationTypes)iType);
	case ACTION_INFO_PROJECT:
		return GC.getProjectInfo((ProjectTypes)iType);
	case ACTION_INFO_CIVIC:
		return GC.getCivicInfo((CivicTypes)iType);
	case ACTION_INFO_IMPROVEMENT:
		return GC.getImprovementInfo((ImprovementTypes)iType);
	case ACTION_INFO_ROUTE:
		return GC.getRouteInfo((RouteTypes)iType);
	case ACTION_INFO_PROMOTION:
		return GC.getPromotionInfo((PromotionTypes)iType);
	case ACTION_INFO_UNIT_COMBAT:
		return GC.getUnitCombatInfo((UnitCombatTypes)iType);
	case ACTION_INFO_DOMAIN:
		return GC.getDomainInfo((DomainTypes)iType);
	case ACTION_INFO_TERRAIN:
		return GC.getTerrainInfo((TerrainTypes)iType);
	case ACTION_INFO_FEATURE:
		return GC.getFeatureInfo((FeatureTypes)iType);
	case ACTION_INFO_BONUS:
		return GC.getBonusInfo((BonusTypes)iType);
	case ACTION_INFO_LEADER:
		return GC.getLeaderHeadInfo((LeaderHeadTypes)iType);
	default:
		return GC.getTraitInfo((TraitTypes)iType);
	}
}

// --- Reading

// A yes or no tag: 1, 0, or -1 when it is not there
static int readActionFlag(CvXMLLoadUtility* pXML, const char* szTag)
{
	bool bValue = false;

	if (!gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), szTag))
	{
		return -1;
	}
	gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	pXML->GetChildXmlValByName(&bValue, szTag);

	return (bValue ? 1 : 0);
}

// A tag with one type, as a list of one. Nothing for NONE
static void readActionType(CvXMLLoadUtility* pXML, const char* szTag, ActionTypeList& kList)
{
	CvString szTextVal;

	kList.aszTypes.clear();
	pXML->GetChildXmlValByName(szTextVal, szTag);
	if (!szTextVal.empty() && szTextVal != "NONE")
	{
		kList.aszTypes.push_back(szTextVal);
	}
}

static void readActionUnitCondition(CvXMLLoadUtility* pXML, const char* szTag, ActionUnitCondition& kCondition)
{
	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), szTag))
	{
		readTypeList(pXML, "UnitClasses", kCondition.kUnitClasses.aszTypes);
		readTypeList(pXML, "UnitCombats", kCondition.kUnitCombats.aszTypes);
		readTypeList(pXML, "Domains", kCondition.kDomains.aszTypes);
		readTypeList(pXML, "Promotions", kCondition.kPromotions.aszTypes);
		pXML->GetChildXmlValByName(&kCondition.iMinLevel, "iMinLevel");
		kCondition.iWounded = readActionFlag(pXML, "bWounded");

		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
}

static void readActionPlotCondition(CvXMLLoadUtility* pXML, ActionPlotCondition& kCondition)
{
	int iI;

	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "PlotCondition"))
	{
		readTypeList(pXML, "Terrains", kCondition.kTerrains.aszTypes);
		readTypeList(pXML, "Features", kCondition.kFeatures.aszTypes);
		readTypeList(pXML, "Improvements", kCondition.kImprovements.aszTypes);
		readTypeList(pXML, "Routes", kCondition.kRoutes.aszTypes);
		readTypeList(pXML, "Bonuses", kCondition.kBonuses.aszTypes);
		pXML->GetChildXmlValByName(&kCondition.iMinPlots, "iMinPlots");
		for (iI = 0; iI < NUM_ACTION_PLOT_FLAGS; iI++)
		{
			kCondition.aiFlags[iI] = readActionFlag(pXML, g_aActionPlotFlags[iI].szTag);
		}

		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
}

static void readActionIf(CvXMLLoadUtility* pXML, CvAction& kAction)
{
	int iI;

	if (!gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "If"))
	{
		return;
	}

	for (iI = 0; iI < NUM_ACTION_LISTS; iI++)
	{
		readTypeList(pXML, g_aActionLists[iI].szTag, kAction.aLists[iI].aszTypes);
	}
	for (iI = 0; iI < NUM_ACTION_FLAGS; iI++)
	{
		kAction.aiFlags[iI] = readActionFlag(pXML, g_aActionFlags[iI].szTag);
	}
	pXML->GetChildXmlValByName(&kAction.iVoyagePercent, "iVoyagePercent");
	pXML->GetChildXmlValByName(&kAction.iTimeZones, "iTimeZones");
	kAction.kPlayerCondition.readConditions(pXML, kAction.aszPlayerConditionTypes);
	kAction.szPyCondition = kAction.kPlayerCondition.szPyCondition;
	kAction.kPlayerCondition.szPyCondition = "";
	kAction.kCityCondition.read(pXML);
	readActionUnitCondition(pXML, "UnitCondition", kAction.kUnitCondition);
	readActionUnitCondition(pXML, "OpponentCondition", kAction.kOpponentCondition);
	readActionPlotCondition(pXML, kAction.kPlotCondition);
	pXML->GetChildXmlValByName(&kAction.iChance, "iChance");
	pXML->GetChildXmlValByName(&kAction.iEveryTurns, "iEveryTurns");
	pXML->GetChildXmlValByName(&kAction.iEveryTimes, "iEveryTimes");
	pXML->GetChildXmlValByName(&kAction.iMaxTimes, "iMaxTimes");
	pXML->GetChildXmlValByName(&kAction.bOncePerTurn, "bOncePerTurn");

	gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
}

static void readActionDo(CvXMLLoadUtility* pXML, CvAction& kAction)
{
	int iI;

	if (!gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "Do"))
	{
		return;
	}

	pXML->GetChildXmlValByName(kAction.szTarget, "Target");
	kAction.kTargetCondition.read(pXML);
	pXML->GetChildXmlValByName(kAction.szSpeedScale, "SpeedScale");
	for (iI = 0; iI < NUM_ACTION_EFFECT_TYPES; iI++)
	{
		pXML->GetChildXmlValByName(&kAction.aiEffects[iI], g_aActionEffects[iI].szTag);
	}
	for (iI = 0; iI < NUM_ACTION_SWITCH_TYPES; iI++)
	{
		pXML->GetChildXmlValByName(&kAction.abSwitches[iI], g_aActionSwitches[iI].szTag);
	}
	readTypeList(pXML, "FreeTraits", kAction.kTraits.aszTypes);
	readTypeList(pXML, "BuildingClasses", kAction.kBuildingClasses.aszTypes);
	readTypeList(pXML, "UnitClasses", kAction.kUnitClasses.aszTypes);
	readTypeList(pXML, "GainPromotions", kAction.kGainPromotions.aszTypes);
	readTypeList(pXML, "LosePromotions", kAction.kLosePromotions.aszTypes);
	readActionType(pXML, "GreatPersonClassType", kAction.kGreatPersonClass);
	readActionType(pXML, "ImprovementType", kAction.kImprovement);
	readActionType(pXML, "RouteType", kAction.kRoute);
	readActionType(pXML, "FeatureType", kAction.kFeature);
	readActionType(pXML, "LeaderType", kAction.kLeader);
	pXML->GetChildXmlValByName(kAction.szPython, "Python");
	pXML->GetChildXmlValByName(kAction.szPythonText, "PythonText");
	pXML->GetChildXmlValByName(kAction.szMessage, "Message");

	gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
}

void CvActionList::read(CvXMLLoadUtility* pXML)
{
	clear();

	if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "Actions"))
	{
		if (gDLL->getXMLIFace()->SetToChildByTagName(pXML->GetXML(), "Action"))
		{
			do
			{
				CvAction* pAction = new CvAction;

				pXML->GetChildXmlValByName(pAction->szWhen, "When");
				pXML->GetChildXmlValByName(pAction->szDescription, "Description");
				pXML->GetChildXmlValByName(&pAction->bHidden, "bHidden");
				pXML->GetChildXmlValByName(&pAction->iAIValue, "iAIValue");
				readActionIf(pXML, *pAction);
				readActionDo(pXML, *pAction);
				m_apActions.push_back(pAction);
			}
			while (gDLL->getXMLIFace()->LocateNextSiblingNodeByTagName(pXML->GetXML(), "Action"));

			gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
		}

		gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
	}
}

// The caches of the infos: reads or writes the parts of an Action, in the same order
struct ActionStream
{
	FDataStreamBase* pStream;
	bool bWrite;
	int iVersion;		// ACTION_STREAM_VERSION (CvActions.h), or an older one

	void value(int& iValue)
	{
		if (bWrite)
		{
			pStream->Write(iValue);
		}
		else
		{
			pStream->Read(&iValue);
		}
	}

	void value(bool& bValue)
	{
		if (bWrite)
		{
			pStream->Write(bValue);
		}
		else
		{
			pStream->Read(&bValue);
		}
	}

	void value(CvString& szValue)
	{
		if (bWrite)
		{
			pStream->WriteString(szValue);
		}
		else
		{
			pStream->ReadString(szValue);
		}
	}

	void value(std::vector<CvString>& aszValues)
	{
		int iNum = (int)aszValues.size();
		int iI;

		value(iNum);
		aszValues.resize(iNum);
		for (iI = 0; iI < iNum; iI++)
		{
			value(aszValues[iI]);
		}
	}

	void value(ActionTypeList& kList)
	{
		value(kList.aszTypes);
	}

	void value(CityCondition& kCondition)
	{
		value(kCondition.bCapital);
		value(kCondition.bCoastal);
		value(kCondition.bFreshWater);
		value(kCondition.bRiver);
		value(kCondition.bFormerCapital);
		value(kCondition.bHills);
		value(kCondition.bOverseas);
		value(kCondition.bConquered);
		value(kCondition.bStateReligion);
		value(kCondition.iMinPopulation);
		if (iVersion > 2)
		{
			value(kCondition.iMaxPopulation);
		}
		if (iVersion > 5)
		{
			value(kCondition.iMinReligions);
		}
	}

	void value(ActionUnitCondition& kCondition)
	{
		value(kCondition.kUnitClasses);
		value(kCondition.kUnitCombats);
		value(kCondition.kDomains);
		value(kCondition.kPromotions);
		value(kCondition.iMinLevel);
		value(kCondition.iWounded);
	}

	void value(ActionPlotCondition& kCondition)
	{
		int iI;

		value(kCondition.kTerrains);
		value(kCondition.kFeatures);
		value(kCondition.kImprovements);
		value(kCondition.kRoutes);
		for (iI = 0; iI < NUM_ACTION_PLOT_FLAGS; iI++)
		{
			value(kCondition.aiFlags[iI]);
		}
		if (iVersion > 5)
		{
			value(kCondition.kBonuses);
			value(kCondition.iMinPlots);
		}
	}

	// The types are in aszPlayerConditionTypes
	void value(ConditionalFreeTrait& kCondition)
	{
		value(kCondition.bAtWar);
		value(kCondition.bAtPeace);
		value(kCondition.bDefensiveWar);
		value(kCondition.bNoStateReligion);
		value(kCondition.bFavoriteCivic);
		value(kCondition.iMinUnitsKilled);
		value(kCondition.iMinCitiesConquered);
		value(kCondition.iPrereqTech);
		value(kCondition.bGoldenAge);
		value(kCondition.bNoGoldenAge);
		value(kCondition.bAnarchy);
		value(kCondition.bNoAnarchy);
		value(kCondition.iMinCities);
		value(kCondition.iMaxCities);
		value(kCondition.bVassal);
		value(kCondition.bHasVassal);
		value(kCondition.iMinScoreRank);
		value(kCondition.szPyConditionText);
		if (iVersion > 1)
		{
			value(kCondition.bOutmatched);
			value(kCondition.bInvaded);
		}
		if (iVersion > 5)
		{
			value(kCondition.aszPrereqAndTraitTypes);
		}
	}

	// iVoyagePercent and iTimeZones are not here: only events of the traits have them, and the traits have no cache
	void value(CvAction& kAction)
	{
		int iI;

		value(kAction.szWhen);
		value(kAction.bHidden);

		for (iI = 0; iI < NUM_ACTION_LISTS; iI++)
		{
			value(kAction.aLists[iI]);
		}
		for (iI = 0; iI < ((iVersion > 3) ? NUM_ACTION_FLAGS : NUM_ACTION_FLAGS - 1); iI++)	// bDefensivePact is the last one
		{
			value(kAction.aiFlags[iI]);
		}
		value(kAction.kPlayerCondition);
		value(kAction.aszPlayerConditionTypes);
		value(kAction.szPyCondition);
		value(kAction.kCityCondition);
		value(kAction.kUnitCondition);
		value(kAction.kOpponentCondition);
		value(kAction.kPlotCondition);
		value(kAction.iChance);
		value(kAction.iEveryTurns);
		value(kAction.iEveryTimes);
		value(kAction.iMaxTimes);
		value(kAction.bOncePerTurn);

		value(kAction.szTarget);
		value(kAction.kTargetCondition);
		value(kAction.szSpeedScale);
		for (iI = 0; iI < ((iVersion > 4) ? NUM_ACTION_EFFECT_TYPES : NUM_ACTION_EFFECT_TYPES - 1); iI++)	// iCombatLevel is the last one
		{
			value(kAction.aiEffects[iI]);
		}
		for (iI = 0; iI < NUM_ACTION_SWITCH_TYPES; iI++)
		{
			value(kAction.abSwitches[iI]);
		}
		value(kAction.kTraits);
		value(kAction.kBuildingClasses);
		value(kAction.kUnitClasses);
		value(kAction.kGainPromotions);
		value(kAction.kLosePromotions);
		value(kAction.kGreatPersonClass);
		value(kAction.kImprovement);
		value(kAction.kRoute);
		value(kAction.kFeature);
		value(kAction.szPython);
		value(kAction.szPythonText);
		value(kAction.szMessage);

		if (iVersion > 0)
		{
			value(kAction.iAIValue);
		}
		if (iVersion > 2)
		{
			value(kAction.kLeader);
		}
		if (iVersion > 5)
		{
			value(kAction.szDescription);
		}
	}
};

void CvActionList::read(FDataStreamBase* pStream, int iVersion)
{
	ActionStream kStream;
	int iNum = 0;
	int iI;

	clear();
	kStream.pStream = pStream;
	kStream.bWrite = false;
	kStream.iVersion = iVersion;
	kStream.value(iNum);
	for (iI = 0; iI < iNum; iI++)
	{
		m_apActions.push_back(new CvAction);
		kStream.value(*m_apActions[iI]);
	}
}

void CvActionList::write(FDataStreamBase* pStream) const
{
	ActionStream kStream;
	int iNum = (int)m_apActions.size();
	int iI;

	kStream.pStream = pStream;
	kStream.bWrite = true;
	kStream.iVersion = ACTION_STREAM_VERSION;
	kStream.value(iNum);
	for (iI = 0; iI < iNum; iI++)
	{
		kStream.value(*m_apActions[iI]);
	}
}

// --- The checks

// A mistake of an Action: a message box, as for the other mistakes of the XML, and a line in xml.log
static void showActionError(const char* szOwner, const CvAction& kAction, const CvString& szText)
{
	CvString szMessage;

	szMessage.Format("Actions of %s, %s: %s", szOwner, (kAction.szWhen.empty() ? "no When" : kAction.szWhen.GetCString()), szText.GetCString());
	gDLL->logMsg("xml.log", szMessage.GetCString());
	gDLL->MessageBox(szMessage.GetCString(), "XML Error");
}

// Finds the types of a list. False if one is unknown or of another kind
static bool resolveActionTypes(ActionTypeList& kList, ActionInfoTypes eInfo, const char* szTag, const char* szOwner, const CvAction& kAction)
{
	bool bValid = true;
	int iI;

	kList.aiTypes.clear();
	for (iI = 0; iI < (int)kList.aszTypes.size(); iI++)
	{
		int iType = GC.getInfoTypeForString(kList.aszTypes[iI].GetCString(), true);

		// The same number may be a type of another kind of info (UNIT_SCOUT in UnitClasses)
		if (iType < 0 || iType >= getNumActionInfos(eInfo) || kList.aszTypes[iI] != getActionInfo(eInfo, iType).getType())
		{
			showActionError(szOwner, kAction, CvString::format("%s in %s is not known there", kList.aszTypes[iI].GetCString(), szTag));
			bValid = false;
			continue;
		}
		kList.aiTypes.push_back(iType);
	}

	return bValid;
}

static bool resolveActionUnitCondition(ActionUnitCondition& kCondition, const char* szOwner, const CvAction& kAction)
{
	bool bValid = true;

	bValid = resolveActionTypes(kCondition.kUnitClasses, ACTION_INFO_UNIT_CLASS, "UnitClasses", szOwner, kAction) && bValid;
	bValid = resolveActionTypes(kCondition.kUnitCombats, ACTION_INFO_UNIT_COMBAT, "UnitCombats", szOwner, kAction) && bValid;
	bValid = resolveActionTypes(kCondition.kDomains, ACTION_INFO_DOMAIN, "Domains", szOwner, kAction) && bValid;
	bValid = resolveActionTypes(kCondition.kPromotions, ACTION_INFO_PROMOTION, "Promotions", szOwner, kAction) && bValid;

	return bValid;
}

// Do has an effect on the scope
static bool isActionScope(const CvAction& kAction, ActionScopeTypes eScope)
{
	int iI;

	for (iI = 0; iI < NUM_ACTION_EFFECT_TYPES; iI++)
	{
		if (g_aActionEffects[iI].eScope == eScope && kAction.aiEffects[iI] != 0)
		{
			return true;
		}
	}
	for (iI = 0; iI < NUM_ACTION_SWITCH_TYPES; iI++)
	{
		if (g_aActionSwitches[iI].eScope == eScope && kAction.abSwitches[iI])
		{
			return true;
		}
	}

	switch (eScope)
	{
	case ACTION_SCOPE_PLAYER:
		return (kAction.kTraits.isSet() || kAction.kLeader.isSet());
	case ACTION_SCOPE_CITY:
		return kAction.kBuildingClasses.isSet();
	case ACTION_SCOPE_NEW_UNITS:
		return kAction.kUnitClasses.isSet();
	case ACTION_SCOPE_UNIT:
		return (kAction.kGainPromotions.isSet() || kAction.kLosePromotions.isSet());
	default:
		return (kAction.kImprovement.isSet() || kAction.kRoute.isSet() || kAction.kFeature.isSet());
	}
}

// What the event does not have, and effects that miss something. The Action does not run then
static bool checkAction(const char* szOwner, const CvAction& kAction)
{
	const ActionEventInfo& kEvent = kAction.getEvent();
	bool bValid = true;
	int iI;

	for (iI = 0; iI < NUM_ACTION_LISTS; iI++)
	{
		if (kAction.aLists[iI].isSet() && !isActionEventArg(kEvent, g_aActionLists[iI].eArg))
		{
			showActionError(szOwner, kAction, CvString::format("If/%s does not fit this event", g_aActionLists[iI].szTag));
			bValid = false;
		}
	}
	for (iI = 0; iI < NUM_ACTION_FLAGS; iI++)
	{
		if (kAction.aiFlags[iI] != -1 && !isActionEventArg(kEvent, g_aActionFlags[iI].eArg))
		{
			showActionError(szOwner, kAction, CvString::format("If/%s does not fit this event", g_aActionFlags[iI].szTag));
			bValid = false;
		}
	}

	if (kAction.iVoyagePercent != 0 && !isActionEventArg(kEvent, ACTION_ARG_VOYAGE))
	{
		showActionError(szOwner, kAction, "If/iVoyagePercent does not fit this event");
		bValid = false;
	}
	else if (kAction.iVoyagePercent < 0 || kAction.iVoyagePercent > 100)
	{
		showActionError(szOwner, kAction, "If/iVoyagePercent is not 1 to 100");
		bValid = false;
	}
	if (kAction.iTimeZones != 0 && !isActionEventArg(kEvent, ACTION_ARG_TIME_ZONES))
	{
		showActionError(szOwner, kAction, "If/iTimeZones does not fit this event");
		bValid = false;
	}

	if (!kAction.kUnitCondition.isEmpty() && !isActionUnitArg(kEvent, false, false))
	{
		showActionError(szOwner, kAction, "UnitCondition: this event has no unit of the player");
		bValid = false;
	}
	if (!kAction.kOpponentCondition.isEmpty() && !isActionUnitArg(kEvent, true, false))
	{
		showActionError(szOwner, kAction, "OpponentCondition: this event has no unit of another player");
		bValid = false;
	}
	if (!kAction.kPlotCondition.isEmpty() && !isActionPlotArg(kEvent) && !isActionEventArg(kEvent, ACTION_ARG_CITY) && !isActionEventArg(kEvent, ACTION_ARG_FOREIGN_CITY))
	{
		showActionError(szOwner, kAction, "PlotCondition: this event has no tile");
		bValid = false;
	}

	if (kAction.eTarget == ACTION_TARGET_OPPONENT && !isActionEventArg(kEvent, ACTION_ARG_PLAYER))
	{
		showActionError(szOwner, kAction, "Target OPPONENT: this event has no other player");
		bValid = false;
	}
	if (!kAction.kTargetCondition.isEmpty() && kAction.eTarget != ACTION_TARGET_ALL_CITIES)
	{
		showActionError(szOwner, kAction, "Do/CityCondition is only for Target ALL_CITIES (If/CityCondition is the condition of the Action)");
		bValid = false;
	}
	if (kAction.aiEffects[ACTION_EFFECT_EXECUTIVES] != 0 && !isActionEventArg(kEvent, ACTION_ARG_CORPORATION))
	{
		showActionError(szOwner, kAction, "iExecutives: this event has no corporation");
		bValid = false;
	}
	if (kAction.aiEffects[ACTION_EFFECT_NUM_UNITS] != 0 && !kAction.kUnitClasses.isSet())
	{
		showActionError(szOwner, kAction, "iNumUnits without UnitClasses");
		bValid = false;
	}
	if (kAction.aiEffects[ACTION_EFFECT_TRAIT_TURNS] != 0 && !kAction.kTraits.isSet())
	{
		showActionError(szOwner, kAction, "iTraitTurns without FreeTraits");
		bValid = false;
	}

	if (isActionScope(kAction, ACTION_SCOPE_UNIT) && !isActionUnitArg(kEvent, (kAction.eTarget == ACTION_TARGET_OPPONENT), true))
	{
		showActionError(szOwner, kAction, "the effects on a unit (iExperience, iHeal, GainPromotions etc.) do not fit: this event has no unit, or the unit dies");
		bValid = false;
	}
	if (isActionScope(kAction, ACTION_SCOPE_PLOT) && !isActionPlotArg(kEvent))
	{
		showActionError(szOwner, kAction, "the effects on a tile (ImprovementType, RouteType, FeatureType etc.) do not fit: this event has no tile");
		bValid = false;
	}

	// A message alone is fine
	if (!isActionScope(kAction, ACTION_SCOPE_PLAYER) && !isActionScope(kAction, ACTION_SCOPE_CITY) && !isActionScope(kAction, ACTION_SCOPE_NEW_UNITS) && !isActionScope(kAction, ACTION_SCOPE_UNIT) && !isActionScope(kAction, ACTION_SCOPE_PLOT)
		&& kAction.szPython.empty() && (kAction.szMessage.empty() || kAction.szMessage == "NONE"))
	{
		showActionError(szOwner, kAction, "Do has no effect");
		bValid = false;
	}

	return bValid;
}

void CvActionList::resolveTypes(ActionOwnerTypes eOwner, int iInfo, const char* szOwner)
{
	int iI, iJ;

	for (iI = 0; iI < (int)m_apActions.size(); iI++)
	{
		CvAction& kAction = *m_apActions[iI];
		bool bValid = true;

		kAction.eOwner = eOwner;
		kAction.pEvent = findActionEvent(eOwner, kAction.szWhen.GetCString());
		if (kAction.pEvent == NULL)
		{
			showActionError(szOwner, kAction, "this event does not exist");
			continue;
		}

		for (iJ = 0; iJ < NUM_ACTION_LISTS; iJ++)
		{
			bValid = resolveActionTypes(kAction.aLists[iJ], g_aActionLists[iJ].eInfo, g_aActionLists[iJ].szTag, szOwner, kAction) && bValid;
		}
		bValid = resolveActionTypes(kAction.kTraits, ACTION_INFO_TRAIT, "FreeTraits", szOwner, kAction) && bValid;
		bValid = resolveActionTypes(kAction.kBuildingClasses, ACTION_INFO_BUILDING_CLASS, "BuildingClasses", szOwner, kAction) && bValid;
		bValid = resolveActionTypes(kAction.kUnitClasses, ACTION_INFO_UNIT_CLASS, "UnitClasses", szOwner, kAction) && bValid;
		bValid = resolveActionTypes(kAction.kGreatPersonClass, ACTION_INFO_UNIT_CLASS, "GreatPersonClassType", szOwner, kAction) && bValid;
		bValid = resolveActionTypes(kAction.kGainPromotions, ACTION_INFO_PROMOTION, "GainPromotions", szOwner, kAction) && bValid;
		bValid = resolveActionTypes(kAction.kLosePromotions, ACTION_INFO_PROMOTION, "LosePromotions", szOwner, kAction) && bValid;
		bValid = resolveActionTypes(kAction.kImprovement, ACTION_INFO_IMPROVEMENT, "ImprovementType", szOwner, kAction) && bValid;
		bValid = resolveActionTypes(kAction.kRoute, ACTION_INFO_ROUTE, "RouteType", szOwner, kAction) && bValid;
		bValid = resolveActionTypes(kAction.kFeature, ACTION_INFO_FEATURE, "FeatureType", szOwner, kAction) && bValid;
		bValid = resolveActionTypes(kAction.kLeader, ACTION_INFO_LEADER, "LeaderType", szOwner, kAction) && bValid;
		bValid = resolveActionUnitCondition(kAction.kUnitCondition, szOwner, kAction) && bValid;
		bValid = resolveActionUnitCondition(kAction.kOpponentCondition, szOwner, kAction) && bValid;
		bValid = resolveActionTypes(kAction.kPlotCondition.kTerrains, ACTION_INFO_TERRAIN, "Terrains", szOwner, kAction) && bValid;
		bValid = resolveActionTypes(kAction.kPlotCondition.kFeatures, ACTION_INFO_FEATURE, "Features", szOwner, kAction) && bValid;
		bValid = resolveActionTypes(kAction.kPlotCondition.kImprovements, ACTION_INFO_IMPROVEMENT, "Improvements", szOwner, kAction) && bValid;
		bValid = resolveActionTypes(kAction.kPlotCondition.kRoutes, ACTION_INFO_ROUTE, "Routes", szOwner, kAction) && bValid;
		bValid = resolveActionTypes(kAction.kPlotCondition.kBonuses, ACTION_INFO_BONUS, "Bonuses", szOwner, kAction) && bValid;
		kAction.kPlayerCondition.resolveConditions(kAction.aszPlayerConditionTypes, 0, CvString::format("Actions of %s", szOwner).GetCString());
		kAction.kPlayerCondition.iTrait = ((eOwner == ACTION_OWNER_TRAIT) ? iInfo : NO_TRAIT);

		// Target and SpeedScale
		for (iJ = 0; iJ < NUM_ACTION_TARGET_TYPES; iJ++)
		{
			if (kAction.szTarget == g_aszActionTargets[iJ])
			{
				break;
			}
		}
		if (iJ < NUM_ACTION_TARGET_TYPES)
		{
			kAction.eTarget = (ActionTargetTypes)iJ;
		}
		else
		{
			showActionError(szOwner, kAction, CvString::format("Target %s is not CAPITAL, ALL_CITIES or OPPONENT", kAction.szTarget.GetCString()));
			bValid = false;
		}
		kAction.iSpeedScale = -1;
		if (!kAction.szSpeedScale.empty() && kAction.szSpeedScale != "NONE")
		{
			for (iJ = 0; iJ < NUM_ACTION_SPEEDS; iJ++)
			{
				if (kAction.szSpeedScale == g_aActionSpeeds[iJ].szName)
				{
					kAction.iSpeedScale = iJ;
				}
			}
			if (kAction.iSpeedScale == -1)
			{
				showActionError(szOwner, kAction, CvString::format("SpeedScale %s is not Train, Construct, Research, Growth etc.", kAction.szSpeedScale.GetCString()));
				bValid = false;
			}
		}

		// UnitClasses without iNumUnits: one of each
		if (kAction.kUnitClasses.isSet() && kAction.aiEffects[ACTION_EFFECT_NUM_UNITS] == 0)
		{
			kAction.aiEffects[ACTION_EFFECT_NUM_UNITS] = 1;
		}

		if (!checkAction(szOwner, kAction) || !bValid)
		{
			kAction.pEvent = NULL;
		}
	}
}

// --- The list

CvActionList::CvActionList()
{
}

CvActionList::CvActionList(const CvActionList& kOther)
{
	*this = kOther;
}

CvActionList::~CvActionList()
{
	clear();
}

CvActionList& CvActionList::operator=(const CvActionList& kOther)
{
	int iI;

	if (this != &kOther)
	{
		clear();
		for (iI = 0; iI < (int)kOther.m_apActions.size(); iI++)
		{
			m_apActions.push_back(new CvAction(*kOther.m_apActions[iI]));
		}
	}

	return *this;
}

void CvActionList::clear()
{
	int iI;

	for (iI = 0; iI < (int)m_apActions.size(); iI++)
	{
		delete m_apActions[iI];
	}
	m_apActions.clear();
}

int CvActionList::getNumActions() const
{
	return (int)m_apActions.size();
}

const char* CvActionList::getWhen(int i) const
{
	FAssertMsg(i >= 0 && i < getNumActions(), "Index out of bounds");
	return ((m_apActions[i]->pEvent != NULL) ? m_apActions[i]->getEvent().szWhen : "");
}

bool CvActionList::hasEvent(const char* szWhen) const
{
	int iI;

	for (iI = 0; iI < getNumActions(); iI++)
	{
		if (strcmp(getWhen(iI), szWhen) == 0)
		{
			return true;
		}
	}

	return false;
}

const char* CvActionList::getPython(int i) const
{
	FAssertMsg(i >= 0 && i < getNumActions(), "Index out of bounds");
	return m_apActions[i]->szPython.GetCString();
}

const char* CvActionList::getPyCondition(int i) const
{
	FAssertMsg(i >= 0 && i < getNumActions(), "Index out of bounds");
	return m_apActions[i]->szPyCondition.GetCString();
}

// --- The help text

// The number of an effect with SpeedScale: of the game speed of the game, or as in the XML before the game starts
static int getActionEffect(const CvAction& kAction, int iEffect)
{
	int iValue = kAction.aiEffects[iEffect];
	GameSpeedTypes eSpeed = GC.getGameINLINE().getGameSpeedType();

	if (iValue != 0 && kAction.iSpeedScale != -1 && g_aActionEffects[iEffect].bScaled && GC.getGameINLINE().isFinalInitialized() && eSpeed != NO_GAMESPEED)
	{
		int iScaled = iValue * (GC.getGameSpeedInfo(eSpeed).*(g_aActionSpeeds[kAction.iSpeedScale].pGetPercent))() / 100;

		// At least 1, so a small number does not disappear at the quick speed
		return ((iScaled != 0) ? iScaled : ((iValue > 0) ? 1 : -1));
	}

	return iValue;
}

static void appendActionText(CvWString& szList, const CvWString& szText)
{
	if (!szList.empty())
	{
		szList += gDLL->getText("TXT_KEY_CONDITION_SEPARATOR");
	}
	szList += szText;
}

// "Granary or Aqueduct". A building class or a unit class by its default building or unit
static CvWString getActionTypeNames(const ActionTypeList& kList, ActionInfoTypes eInfo, const char* szSeparatorKey, bool bLink)
{
	CvWString szNames;
	int iI;

	for (iI = 0; iI < (int)kList.aiTypes.size(); iI++)
	{
		const wchar* szName = getActionInfo(eInfo, kList.aiTypes[iI]).getDescription();
		int iDefault;

		if (eInfo == ACTION_INFO_BUILDING_CLASS)
		{
			iDefault = GC.getBuildingClassInfo((BuildingClassTypes)kList.aiTypes[iI]).getDefaultBuildingIndex();
			if (iDefault != NO_BUILDING)
			{
				szName = GC.getBuildingInfo((BuildingTypes)iDefault).getDescription();
			}
		}
		else if (eInfo == ACTION_INFO_UNIT_CLASS)
		{
			iDefault = GC.getUnitClassInfo((UnitClassTypes)kList.aiTypes[iI]).getDefaultUnitIndex();
			if (iDefault != NO_UNIT)
			{
				szName = GC.getUnitInfo((UnitTypes)iDefault).getDescription();
			}
		}

		if (!szNames.empty())
		{
			szNames += gDLL->getText(szSeparatorKey);
		}
		szNames += (bLink ? getLinkText(szName) : CvWString(szName));
	}

	return szNames;
}

static void appendActionTypes(CvWString& szList, const ActionTypeList& kTypes, ActionInfoTypes eInfo, const char* szTextKey, const char* szSeparatorKey, bool bLink)
{
	if (kTypes.isSet())
	{
		appendActionText(szList, gDLL->getText(szTextKey, getActionTypeNames(kTypes, eInfo, szSeparatorKey, bLink).GetCString()));
	}
}

// The effects as a list: "+50[gold], free Walls". bLink: the names are links of the Civilopedia (not in the messages)
static CvWString getActionEffectText(const CvAction& kAction, bool bLink)
{
	CvWString szList;
	CvWString szNames;
	int iI;

	for (iI = 0; iI < NUM_ACTION_EFFECT_TYPES; iI++)
	{
		int iValue = getActionEffect(kAction, iI);
		const char* szTextKey = g_aActionEffects[iI].szTextKey;

		if (iValue == 0)
		{
			continue;
		}

		switch (iI)
		{
		case ACTION_EFFECT_GOLDEN_AGE_PERCENT:
			appendActionText(szList, gDLL->getText(((iValue == 100) ? "TXT_KEY_ACTION_DO_GOLDEN_AGE" : szTextKey), iValue));
			break;
		case ACTION_EFFECT_TRAIT_TURNS:
			szNames = getActionTypeNames(kAction.kTraits, ACTION_INFO_TRAIT, "TXT_KEY_CONDITION_SEPARATOR", bLink);
			appendActionText(szList, gDLL->getText(szTextKey, szNames.GetCString(), iValue));
			break;
		case ACTION_EFFECT_GREAT_PEOPLE_POINTS:
			if (kAction.kGreatPersonClass.isSet())
			{
				szNames = getActionTypeNames(kAction.kGreatPersonClass, ACTION_INFO_UNIT_CLASS, "TXT_KEY_CONDITION_SEPARATOR", bLink);
				appendActionText(szList, gDLL->getText("TXT_KEY_ACTION_DO_GREAT_PEOPLE_POINTS_TYPE", iValue, szNames.GetCString()));
			}
			else
			{
				appendActionText(szList, gDLL->getText(szTextKey, iValue));
			}
			break;
		case ACTION_EFFECT_HAPPY_TURNS:
			appendActionText(szList, gDLL->getText(szTextKey, GC.getDefineINT("TEMP_HAPPY"), iValue));
			break;
		case ACTION_EFFECT_NUM_UNITS:
			szNames = getActionTypeNames(kAction.kUnitClasses, ACTION_INFO_UNIT_CLASS, "TXT_KEY_CONDITION_SEPARATOR", bLink);
			appendActionText(szList, gDLL->getText(szTextKey, iValue, szNames.GetCString()));
			break;
		case ACTION_EFFECT_HEAL:
			appendActionText(szList, gDLL->getText(((iValue < 0) ? "TXT_KEY_ACTION_DO_DAMAGE" : szTextKey), abs(iValue)));
			break;
		default:
			appendActionText(szList, gDLL->getText(szTextKey, iValue));
			break;
		}
	}

	if (kAction.kTraits.isSet() && kAction.aiEffects[ACTION_EFFECT_TRAIT_TURNS] == 0)
	{
		szNames = getActionTypeNames(kAction.kTraits, ACTION_INFO_TRAIT, "TXT_KEY_CONDITION_SEPARATOR", bLink);
		appendActionText(szList, gDLL->getText("TXT_KEY_ACTION_DO_TRAITS", szNames.GetCString()));
	}
	appendActionTypes(szList, kAction.kLeader, ACTION_INFO_LEADER, "TXT_KEY_ACTION_DO_LEADER", "TXT_KEY_CONDITION_SEPARATOR", bLink);
	appendActionTypes(szList, kAction.kBuildingClasses, ACTION_INFO_BUILDING_CLASS, "TXT_KEY_ACTION_DO_BUILDINGS", "TXT_KEY_CONDITION_SEPARATOR", bLink);
	appendActionTypes(szList, kAction.kGainPromotions, ACTION_INFO_PROMOTION, "TXT_KEY_ACTION_DO_GAIN_PROMOTIONS", "TXT_KEY_CONDITION_SEPARATOR", bLink);
	appendActionTypes(szList, kAction.kLosePromotions, ACTION_INFO_PROMOTION, "TXT_KEY_ACTION_DO_LOSE_PROMOTIONS", "TXT_KEY_CONDITION_SEPARATOR", bLink);
	for (iI = 0; iI < NUM_ACTION_SWITCH_TYPES; iI++)
	{
		if (kAction.abSwitches[iI])
		{
			appendActionText(szList, gDLL->getText(g_aActionSwitches[iI].szTextKey));
		}
	}
	appendActionTypes(szList, kAction.kImprovement, ACTION_INFO_IMPROVEMENT, "TXT_KEY_ACTION_DO_PLACE", "TXT_KEY_CONDITION_SEPARATOR", bLink);
	appendActionTypes(szList, kAction.kRoute, ACTION_INFO_ROUTE, "TXT_KEY_ACTION_DO_PLACE", "TXT_KEY_CONDITION_SEPARATOR", bLink);
	appendActionTypes(szList, kAction.kFeature, ACTION_INFO_FEATURE, "TXT_KEY_ACTION_DO_PLACE", "TXT_KEY_CONDITION_SEPARATOR", bLink);
	if (!kAction.szPython.empty() && !kAction.szPythonText.empty())
	{
		appendActionText(szList, gDLL->getText(kAction.szPythonText.GetCString()));
	}

	return szList;
}

// Without Target, the new units are where the unit of the event is (not in the city of the event or in the capital)
static bool isActionUnitsAtUnit(const CvAction& kAction)
{
	return (kAction.eTarget == ACTION_TARGET_EVENT && !isActionEventArg(kAction.getEvent(), ACTION_ARG_CITY) && isActionUnitArg(kAction.getEvent(), false, false));
}

// A city gets an effect
static bool isActionCityEffect(const CvAction& kAction)
{
	return (isActionScope(kAction, ACTION_SCOPE_CITY) || (isActionScope(kAction, ACTION_SCOPE_NEW_UNITS) && !isActionUnitsAtUnit(kAction)));
}

static bool isActionPlotConditionMet(const CvPlot* pPlot, TeamTypes eTeam, const ActionPlotCondition& kCondition);

// "Mounted Units, Combat I, wounded"
static CvWString getActionUnitConditionText(const ActionUnitCondition& kCondition)
{
	CvWString szList;

	appendActionTypes(szList, kCondition.kUnitClasses, ACTION_INFO_UNIT_CLASS, "TXT_KEY_ACTION_UNIT_IS", "TXT_KEY_ACTION_OR", true);
	appendActionTypes(szList, kCondition.kUnitCombats, ACTION_INFO_UNIT_COMBAT, "TXT_KEY_ACTION_UNIT_IS", "TXT_KEY_ACTION_OR", false);
	appendActionTypes(szList, kCondition.kDomains, ACTION_INFO_DOMAIN, "TXT_KEY_ACTION_UNIT_IS", "TXT_KEY_ACTION_OR", false);
	appendActionTypes(szList, kCondition.kPromotions, ACTION_INFO_PROMOTION, "TXT_KEY_ACTION_UNIT_HAS", "TXT_KEY_ACTION_OR", true);
	if (kCondition.iMinLevel > 0)
	{
		appendActionText(szList, gDLL->getText("TXT_KEY_ACTION_UNIT_MIN_LEVEL", kCondition.iMinLevel));
	}
	if (kCondition.iWounded != -1)
	{
		appendActionText(szList, gDLL->getText((kCondition.iWounded == 1) ? "TXT_KEY_ACTION_UNIT_WOUNDED" : "TXT_KEY_ACTION_UNIT_NOT_WOUNDED"));
	}

	return szList;
}

// "Forest or Jungle, in rival territory"
static CvWString getActionPlotConditionText(const ActionPlotCondition& kCondition)
{
	CvWString szList;
	int iI;

	appendActionTypes(szList, kCondition.kTerrains, ACTION_INFO_TERRAIN, "TXT_KEY_ACTION_PLOT_IS", "TXT_KEY_ACTION_OR", true);
	appendActionTypes(szList, kCondition.kFeatures, ACTION_INFO_FEATURE, "TXT_KEY_ACTION_PLOT_IS", "TXT_KEY_ACTION_OR", true);
	appendActionTypes(szList, kCondition.kImprovements, ACTION_INFO_IMPROVEMENT, "TXT_KEY_ACTION_PLOT_IS", "TXT_KEY_ACTION_OR", true);
	appendActionTypes(szList, kCondition.kRoutes, ACTION_INFO_ROUTE, "TXT_KEY_ACTION_PLOT_IS", "TXT_KEY_ACTION_OR", false);
	appendActionTypes(szList, kCondition.kBonuses, ACTION_INFO_BONUS, "TXT_KEY_ACTION_PLOT_IS", "TXT_KEY_ACTION_OR", true);
	for (iI = 0; iI < NUM_ACTION_PLOT_FLAGS; iI++)
	{
		if (kCondition.aiFlags[iI] != -1)
		{
			appendActionText(szList, gDLL->getText((kCondition.aiFlags[iI] == 1) ? g_aActionPlotFlags[iI].szTextKey : g_aActionPlotFlags[iI].szNotTextKey));
		}
	}

	return szList;
}

// The tiles of the player that meet a PlotCondition, for iMinPlots
static int countActionPlots(const CvPlayer& kPlayer, const ActionPlotCondition& kCondition)
{
	int iCount = 0;
	int iI;

	for (iI = 0; iI < GC.getMapINLINE().numPlotsINLINE(); iI++)
	{
		const CvPlot* pLoopPlot = GC.getMapINLINE().plotByIndexINLINE(iI);

		if (pLoopPlot->getOwnerINLINE() == kPlayer.getID() && isActionPlotConditionMet(pLoopPlot, kPlayer.getTeam(), kCondition))
		{
			iCount++;
		}
	}

	return iCount;
}

// What kPlayer has done for an Action of a trait, in the help of the trait and on the screen of the goals: true when it has happened
// as often as it can. iCount and iNeeded: the times or the tiles on the way to the next one, iNeeded 0 when it does not count
static bool isActionDone(const CvPlayer& kPlayer, const CvAction& kAction, int iAction, int& iCount, int& iNeeded)
{
	const CvActionRecord* pRecord;

	iCount = 0;
	iNeeded = 0;
	if (kAction.eOwner != ACTION_OWNER_TRAIT || isActionCountedPerCity(kAction))
	{
		return false;
	}

	pRecord = kPlayer.getActionRecords().find(kAction.eOwner, kAction.kPlayerCondition.iTrait, iAction);
	if (kAction.iMaxTimes > 0 && pRecord != NULL && pRecord->iDone >= kAction.iMaxTimes)
	{
		return true;
	}

	if (kAction.iEveryTimes > 1)
	{
		iCount = ((pRecord != NULL) ? pRecord->iMet % kAction.iEveryTimes : 0);
		iNeeded = kAction.iEveryTimes;
	}
	else if (kAction.kPlotCondition.iMinPlots > 1)
	{
		iCount = std::min(countActionPlots(kPlayer, kAction.kPlotCondition), kAction.kPlotCondition.iMinPlots);
		iNeeded = kAction.kPlotCondition.iMinPlots;
	}

	return false;
}

// The conditions as a list: "Capital, at war, 20% chance". iAction: its index, for the records
static CvWString getActionConditionText(const CvAction& kAction, int iAction, bool bShowRecord)
{
	int iCount = 0;
	int iNeeded = 0;
	bool bDone = (bShowRecord && isActionDone(GET_PLAYER(GC.getGameINLINE().getActivePlayer()), kAction, iAction, iCount, iNeeded));
	const ActionEventInfo& kEvent = kAction.getEvent();
	CvWString szList;
	CvWString szText;
	int iI;

	for (iI = 0; iI < NUM_ACTION_LISTS; iI++)
	{
		// The types of the thing the event is about are in the text of the event
		if (kAction.aLists[iI].isSet() && g_aActionLists[iI].eArg != kEvent.eObject)
		{
			appendActionText(szList, getActionTypeNames(kAction.aLists[iI], g_aActionLists[iI].eInfo, "TXT_KEY_ACTION_OR", true));
		}
	}
	for (iI = 0; iI < NUM_ACTION_FLAGS; iI++)
	{
		if (kAction.aiFlags[iI] != -1)
		{
			appendActionText(szList, gDLL->getText((kAction.aiFlags[iI] == 1) ? g_aActionFlags[iI].szTextKey : g_aActionFlags[iI].szNotTextKey));
		}
	}
	if (kAction.iVoyagePercent > 0 && bShowRecord && !bDone)
	{
		int iRecord = GET_PLAYER(GC.getGameINLINE().getActivePlayer()).getFarthestVoyage();

		appendActionText(szList, (iRecord >= kAction.iVoyagePercent) ? gDLL->getText("TXT_KEY_ACTION_VOYAGE_DONE") : gDLL->getText("TXT_KEY_ACTION_VOYAGE_RECORD", iRecord));
	}
	if (kAction.iTimeZones > 0 && bShowRecord && !bDone && GET_PLAYER(GC.getGameINLINE().getActivePlayer()).getTimeZoneRecord() >= kAction.iTimeZones)
	{
		appendActionText(szList, gDLL->getText("TXT_KEY_ACTION_VOYAGE_DONE"));
	}
	if (!kAction.kUnitCondition.isEmpty())
	{
		appendActionText(szList, getActionUnitConditionText(kAction.kUnitCondition));
	}
	if (!kAction.kOpponentCondition.isEmpty())
	{
		appendActionText(szList, gDLL->getText("TXT_KEY_ACTION_IF_OPPONENT", getActionUnitConditionText(kAction.kOpponentCondition).GetCString()));
	}
	if (!kAction.kPlotCondition.isEmpty())
	{
		appendActionText(szList, getActionPlotConditionText(kAction.kPlotCondition));
		if (kAction.kPlotCondition.iMinPlots > 1)
		{
			appendActionText(szList, gDLL->getText("TXT_KEY_ACTION_PLOT_MIN_PLOTS", kAction.kPlotCondition.iMinPlots));
		}
	}
	if (!kAction.kCityCondition.isEmpty())
	{
		appendActionText(szList, getCityConditionNames(kAction.kCityCondition));
	}
	ConditionalFreeTrait kPlayerCondition = kAction.kPlayerCondition;
	kPlayerCondition.szPyCondition = kAction.szPyCondition;
	szText = getConditionalFreeTraitConditions(kPlayerCondition, bShowRecord && !bDone, GC.getGameINLINE().getActivePlayer(), NO_CIVIC);
	if (!szText.empty())
	{
		appendActionText(szList, szText);
	}
	if (kAction.iEveryTurns > 1)
	{
		appendActionText(szList, gDLL->getText("TXT_KEY_ACTION_IF_EVERY_TURNS", kAction.iEveryTurns));
	}
	if (kAction.iEveryTimes > 1)
	{
		appendActionText(szList, gDLL->getText((kAction.iMaxTimes == 1) ? "TXT_KEY_ACTION_IF_THIS_TIME" : "TXT_KEY_ACTION_IF_EVERY_TIMES", kAction.iEveryTimes));
	}
	if (kAction.iChance > 0)
	{
		appendActionText(szList, gDLL->getText("TXT_KEY_ACTION_IF_CHANCE", kAction.iChance));
	}
	if (kAction.bOncePerTurn)
	{
		appendActionText(szList, gDLL->getText("TXT_KEY_ACTION_IF_ONCE_PER_TURN"));
	}
	if (kAction.iMaxTimes > 0)
	{
		appendActionText(szList, gDLL->getText(isActionCountedPerCity(kAction) ? "TXT_KEY_ACTION_IF_MAX_TIMES_CITY" : ((kAction.eOwner == ACTION_OWNER_UNIT || kAction.eOwner == ACTION_OWNER_PROMOTION) ? "TXT_KEY_ACTION_IF_MAX_TIMES_UNIT" : "TXT_KEY_ACTION_IF_MAX_TIMES"), kAction.iMaxTimes));
	}
	// The way to it so far
	if (bDone)
	{
		appendActionText(szList, gDLL->getText("TXT_KEY_ACTION_VOYAGE_DONE"));
	}
	else if (iNeeded > 0)
	{
		appendActionText(szList, gDLL->getText("TXT_KEY_ACTION_PROGRESS", iCount, iNeeded));
	}

	return szList;
}

// "When you build Granary or Aqueduct"
static CvWString getActionWhenText(const CvAction& kAction)
{
	const ActionEventInfo& kEvent = kAction.getEvent();
	CvWString szObject;
	int iI;

	// "When one of your ships first gets 25% (18 tiles) of ...": the tiles only when there is a map
	if (kAction.iVoyagePercent > 0)
	{
		if (GC.getGameINLINE().isFinalInitialized())
		{
			return gDLL->getText("TXT_KEY_ACTION_ON_FARTHEST_VOYAGE_TILES", kAction.iVoyagePercent, (GC.getMapINLINE().maxPlotDistance() * kAction.iVoyagePercent + 99) / 100);
		}
		return gDLL->getText("TXT_KEY_ACTION_ON_FARTHEST_VOYAGE_PERCENT", kAction.iVoyagePercent);
	}
	if (kAction.iTimeZones > 0)
	{
		return gDLL->getText("TXT_KEY_ACTION_ON_TIME_ZONES_NUMBER", kAction.iTimeZones);
	}

	if (kEvent.eObject == NO_ACTION_ARG)
	{
		return gDLL->getText(kEvent.szTextKey);
	}

	// OnPromoted of a promotion is only about that promotion
	szObject = gDLL->getText((kAction.eOwner == ACTION_OWNER_PROMOTION && kEvent.eObject == ACTION_ARG_PROMOTION) ? "TXT_KEY_ACTION_THIS_PROMOTION" : kEvent.szAnyKey);
	for (iI = 0; iI < NUM_ACTION_LISTS; iI++)
	{
		if (g_aActionLists[iI].eArg == kEvent.eObject && kAction.aLists[iI].isSet())
		{
			szObject = getActionTypeNames(kAction.aLists[iI], g_aActionLists[iI].eInfo, "TXT_KEY_ACTION_OR", true);
		}
	}

	return gDLL->getText(kEvent.szTextKey, szObject.GetCString());
}

CvWString CvActionList::getHelpText(int i, bool bShowRecord) const
{
	FAssertMsg(i >= 0 && i < getNumActions(), "Index out of bounds");

	const CvAction& kAction = *m_apActions[i];
	CvWString szWhen;
	CvWString szConditions;
	CvWString szEffects;

	if (kAction.bHidden || kAction.pEvent == NULL)
	{
		return szEffects;
	}

	szEffects = getActionEffectText(kAction, true);
	if (szEffects.empty())
	{
		return szEffects;		// only Python or a message: the author describes it in Help
	}

	// Who and where
	if (kAction.eTarget == ACTION_TARGET_OPPONENT)
	{
		szEffects = gDLL->getText("TXT_KEY_ACTION_OPPONENT", szEffects.GetCString());
	}
	else if (kAction.eTarget == ACTION_TARGET_ALL_CITIES)
	{
		szEffects += getCityConditionText(kAction.kTargetCondition);
	}
	else if (isActionCityEffect(kAction) && (kAction.eTarget == ACTION_TARGET_CAPITAL || !isActionEventArg(kAction.getEvent(), ACTION_ARG_CITY)))
	{
		CityCondition kCapital;
		kCapital.bCapital = true;
		szEffects += getCityConditionText(kCapital);
	}

	szWhen = getActionWhenText(kAction);
	if (!kAction.szDescription.empty())
	{
		szWhen = gDLL->getText("TXT_KEY_ACTION_NAMED", gDLL->getText(kAction.szDescription).GetCString(), szWhen.GetCString());
	}
	szConditions = getActionConditionText(kAction, i, bShowRecord);
	if (szConditions.empty())
	{
		return gDLL->getText("TXT_KEY_ACTION_LINE", szWhen.GetCString(), szEffects.GetCString());
	}
	return gDLL->getText("TXT_KEY_ACTION_LINE_IF", szWhen.GetCString(), szEffects.GetCString(), szConditions.GetCString());
}

// --- The conditions

// The arguments of the hook by their meaning. The classes of the buildings and the units, so the unique ones count too
static void fillActionEvent(CvActionEvent& kEvent, const ActionEventInfo& kInfo, const CvPlayer& kPlayer, const CvTraitHookArgs& kArgs)
{
	CvUnit* pUnit;
	int iI;

	kEvent.pCity = NULL;
	kEvent.pUnit = NULL;
	kEvent.pOpponentUnit = NULL;
	kEvent.pPlot = NULL;
	kEvent.eOpponent = NO_PLAYER;
	for (iI = 0; iI < NUM_ACTION_ARG_TYPES; iI++)
	{
		kEvent.aiValues[iI] = -1;
	}

	for (iI = 0; iI < MAX_ACTION_ARGS && kInfo.aeArgs[iI] != NO_ACTION_ARG && iI < kArgs.getNumArgs(); iI++)
	{
		ActionArgTypes eArg = kInfo.aeArgs[iI];
		int iValue = kArgs.getInt(iI);

		switch (eArg)
		{
		case ACTION_ARG_CITY:
		case ACTION_ARG_FOREIGN_CITY:
			kEvent.pCity = kArgs.getCity(iI);
			if (eArg == ACTION_ARG_FOREIGN_CITY && kEvent.pCity != NULL && kEvent.pCity->getOwnerINLINE() != kPlayer.getID())
			{
				kEvent.eOpponent = kEvent.pCity->getOwnerINLINE();
			}
			break;
		case ACTION_ARG_UNIT:
		case ACTION_ARG_DYING_UNIT:
			pUnit = kArgs.getUnit(iI);
			kEvent.pUnit = pUnit;
			eArg = ACTION_ARG_UNIT;
			iValue = ((pUnit != NULL) ? (int)pUnit->getUnitClassType() : -1);
			break;
		case ACTION_ARG_ENEMY:
		case ACTION_ARG_DYING_ENEMY:
		case ACTION_ARG_VICTIM:
			pUnit = kArgs.getUnit(iI);
			kEvent.pOpponentUnit = pUnit;
			if (pUnit != NULL)
			{
				kEvent.eOpponent = pUnit->getOwnerINLINE();
				if (eArg == ACTION_ARG_VICTIM)
				{
					eArg = ACTION_ARG_UNIT;
					iValue = pUnit->getUnitClassType();
				}
			}
			break;
		case ACTION_ARG_PLOT:
			kEvent.pPlot = kArgs.getPlot(iI);
			break;
		case ACTION_ARG_PLAYER:
			if (iValue != NO_PLAYER && iValue != kPlayer.getID())
			{
				kEvent.eOpponent = (PlayerTypes)iValue;
			}
			break;
		case ACTION_ARG_TEAM:
			if (iValue != NO_TEAM)
			{
				kEvent.eOpponent = GET_TEAM((TeamTypes)iValue).getLeaderID();
			}
			break;
		case ACTION_ARG_BUILDING:
			iValue = ((iValue != NO_BUILDING) ? GC.getBuildingInfo((BuildingTypes)iValue).getBuildingClassType() : -1);
			break;
		case ACTION_ARG_ORDER:
			eArg = ACTION_ARG_FIRST;
			iValue = ((iValue == 1) ? 1 : 0);
			break;
		default:
			break;
		}
		kEvent.aiValues[eArg] = iValue;
	}

	if (kEvent.pPlot == NULL)
	{
		if (kEvent.pUnit != NULL || kEvent.pOpponentUnit != NULL)
		{
			kEvent.pPlot = ((kEvent.pUnit != NULL) ? kEvent.pUnit->plot() : kEvent.pOpponentUnit->plot());
		}
		else if (kEvent.pCity != NULL)
		{
			kEvent.pPlot = kEvent.pCity->plot();
		}
	}

	// bBarbarian is about the other player
	kEvent.aiValues[ACTION_ARG_PLAYER] = ((kEvent.eOpponent != NO_PLAYER && GET_PLAYER(kEvent.eOpponent).isBarbarian()) ? 1 : 0);
}

static bool isActionUnitConditionMet(const CvUnit* pUnit, const ActionUnitCondition& kCondition)
{
	int iI;

	if (kCondition.isEmpty())
	{
		return true;
	}
	if (pUnit == NULL)
	{
		return false;
	}

	if (kCondition.kUnitClasses.isSet() && !kCondition.kUnitClasses.has(pUnit->getUnitClassType()))
	{
		return false;
	}
	if (kCondition.kUnitCombats.isSet() && !kCondition.kUnitCombats.has(pUnit->getUnitCombatType()))
	{
		return false;
	}
	if (kCondition.kDomains.isSet() && !kCondition.kDomains.has(pUnit->getDomainType()))
	{
		return false;
	}
	if (kCondition.kPromotions.isSet())
	{
		for (iI = 0; iI < (int)kCondition.kPromotions.aiTypes.size(); iI++)
		{
			if (pUnit->isHasPromotion((PromotionTypes)kCondition.kPromotions.aiTypes[iI]))
			{
				break;
			}
		}
		if (iI == (int)kCondition.kPromotions.aiTypes.size())
		{
			return false;
		}
	}
	if (pUnit->getLevel() < kCondition.iMinLevel)
	{
		return false;
	}

	return (kCondition.iWounded == -1 || (pUnit->getDamage() > 0 ? 1 : 0) == kCondition.iWounded);
}

static bool isActionPlotConditionMet(const CvPlot* pPlot, TeamTypes eTeam, const ActionPlotCondition& kCondition)
{
	int iI;

	if (kCondition.isEmpty())
	{
		return true;
	}
	if (pPlot == NULL)
	{
		return false;
	}

	if ((kCondition.kTerrains.isSet() && !kCondition.kTerrains.has(pPlot->getTerrainType()))
		|| (kCondition.kFeatures.isSet() && !kCondition.kFeatures.has(pPlot->getFeatureType()))
		|| (kCondition.kImprovements.isSet() && !kCondition.kImprovements.has(pPlot->getImprovementType()))
		|| (kCondition.kRoutes.isSet() && !kCondition.kRoutes.has(pPlot->getRouteType()))
		|| (kCondition.kBonuses.isSet() && !kCondition.kBonuses.has(pPlot->getBonusType(eTeam))))
	{
		return false;
	}
	for (iI = 0; iI < NUM_ACTION_PLOT_FLAGS; iI++)
	{
		if (kCondition.aiFlags[iI] != -1 && (g_aActionPlotFlags[iI].pIsMet(pPlot, eTeam) ? 1 : 0) != kCondition.aiFlags[iI])
		{
			return false;
		}
	}

	return true;
}

// Everything of If but the counts and the chance
static bool isActionConditionMet(CvPlayer& kPlayer, const CvAction& kAction, int iInfo, const CvActionEvent& kEvent, const CvTraitHookArgs& kArgs)
{
	const ActionEventInfo& kInfo = kAction.getEvent();
	int iI;

	// The thing the event is about may be missing, e.g. no civic for a slot that becomes empty
	if (kInfo.eObject != NO_ACTION_ARG && kEvent.aiValues[kInfo.eObject] < 0)
	{
		return false;
	}

	for (iI = 0; iI < NUM_ACTION_LISTS; iI++)
	{
		if (kAction.aLists[iI].isSet() && !kAction.aLists[iI].has(kEvent.aiValues[g_aActionLists[iI].eArg]))
		{
			return false;
		}
	}
	for (iI = 0; iI < NUM_ACTION_FLAGS; iI++)
	{
		if (kAction.aiFlags[iI] != -1 && ((kEvent.aiValues[g_aActionFlags[iI].eArg] > 0) ? 1 : 0) != kAction.aiFlags[iI])
		{
			return false;
		}
	}

	// The record was below it before this event
	if (kAction.iVoyagePercent > 0 && (kEvent.aiValues[ACTION_ARG_VOYAGE] < kAction.iVoyagePercent || kEvent.aiValues[ACTION_ARG_OLD_VOYAGE] >= kAction.iVoyagePercent))
	{
		return false;
	}
	if (kAction.iTimeZones > 0 && (kEvent.aiValues[ACTION_ARG_TIME_ZONES] < kAction.iTimeZones || kEvent.aiValues[ACTION_ARG_OLD_TIME_ZONES] >= kAction.iTimeZones))
	{
		return false;
	}

	if (kAction.iEveryTurns > 1 && GC.getGameINLINE().getGameTurn() % kAction.iEveryTurns != 0)
	{
		return false;
	}

	if (!isActionUnitConditionMet(kEvent.pUnit, kAction.kUnitCondition) || !isActionUnitConditionMet(kEvent.pOpponentUnit, kAction.kOpponentCondition)
		|| !isActionPlotConditionMet(kEvent.pPlot, kPlayer.getTeam(), kAction.kPlotCondition))
	{
		return false;
	}
	if (kAction.kPlotCondition.iMinPlots > 1 && countActionPlots(kPlayer, kAction.kPlotCondition) < kAction.kPlotCondition.iMinPlots)
	{
		return false;
	}

	if (!kAction.kCityCondition.isEmpty())
	{
		const CvCity* pCity = ((kEvent.pCity != NULL) ? kEvent.pCity : kPlayer.getCapitalCity());

		if (pCity == NULL || !pCity->isCityConditionMet(kAction.kCityCondition))
		{
			return false;
		}
	}

	if (!kPlayer.isConditionalFreeTraitActive(kAction.kPlayerCondition))
	{
		return false;
	}

	// Last, as it is the slowest
	return (kAction.szPyCondition.empty() || kPlayer.evalHookPython(kAction.eOwner, iInfo, kAction.getEvent().szWhen, kAction.szPyCondition.GetCString(), kArgs, true) != 0);
}

// --- The goals (added by Trait Workshop), for the screen of bActionProgressScreen

// isActionDone, and what has no count of its own there: the record of a voyage or of time zones, the level of the best unit, the
// religions of the best city and the traits of PrereqAndTraits
static bool getActionGoalProgress(const CvPlayer& kPlayer, const CvAction& kAction, int iAction, int& iCount, int& iNeeded, bool& bPercent)
{
	const CvUnit* pLoopUnit;
	const CvCity* pLoopCity;
	int iLoop;
	int iI;

	bPercent = false;
	if (isActionDone(kPlayer, kAction, iAction, iCount, iNeeded))
	{
		return true;
	}
	if (iNeeded > 0)
	{
		return false;
	}

	if (kAction.iVoyagePercent > 0)
	{
		iCount = std::min(kPlayer.getFarthestVoyage(), kAction.iVoyagePercent);
		iNeeded = kAction.iVoyagePercent;
		bPercent = true;
	}
	else if (kAction.iTimeZones > 0)
	{
		iCount = std::min(kPlayer.getTimeZoneRecord(), kAction.iTimeZones);
		iNeeded = kAction.iTimeZones;
	}
	else if (kAction.kUnitCondition.iMinLevel > 0)
	{
		ActionUnitCondition kOthers = kAction.kUnitCondition;
		kOthers.iMinLevel = 0;
		iNeeded = kAction.kUnitCondition.iMinLevel;
		for (pLoopUnit = kPlayer.firstUnit(&iLoop); pLoopUnit != NULL; pLoopUnit = kPlayer.nextUnit(&iLoop))
		{
			if (isActionUnitConditionMet(pLoopUnit, kOthers))
			{
				iCount = std::max(iCount, std::min(pLoopUnit->getLevel(), iNeeded));
			}
		}
	}
	else if (kAction.kCityCondition.iMinReligions > 0)
	{
		CityCondition kOthers = kAction.kCityCondition;
		kOthers.iMinReligions = 0;
		iNeeded = kAction.kCityCondition.iMinReligions;
		for (pLoopCity = kPlayer.firstCity(&iLoop); pLoopCity != NULL; pLoopCity = kPlayer.nextCity(&iLoop))
		{
			if (pLoopCity->isCityConditionMet(kOthers))
			{
				iCount = std::max(iCount, std::min(pLoopCity->getReligionCount(), iNeeded));
			}
		}
	}
	else if (!kAction.kPlayerCondition.aiPrereqAndTraits.empty())
	{
		iNeeded = (int)kAction.kPlayerCondition.aiPrereqAndTraits.size();
		for (iI = 0; iI < iNeeded; iI++)
		{
			if (kPlayer.hasTrait((TraitTypes)kAction.kPlayerCondition.aiPrereqAndTraits[iI]))
			{
				iCount++;
			}
		}
	}

	return false;
}

void CvActionList::getGoals(const CvPlayer& kPlayer, std::vector<CvActionGoal>& aGoals, bool bDetails) const
{
	bool bShowRecord = (kPlayer.getID() == GC.getGameINLINE().getActivePlayer());
	int iI, iJ, iK;

	aGoals.clear();
	for (iI = 0; iI < getNumActions(); iI++)
	{
		const CvAction& kAction = *m_apActions[iI];
		int iCount = 0;
		int iNeeded = 0;
		bool bPercent = false;

		if (kAction.bHidden || kAction.pEvent == NULL || kAction.szDescription.empty())
		{
			continue;
		}

		for (iJ = 0; iJ < (int)aGoals.size(); iJ++)
		{
			if (aGoals[iJ].szName == kAction.szDescription)
			{
				break;
			}
		}
		if (iJ == (int)aGoals.size())
		{
			aGoals.push_back(CvActionGoal());
			aGoals[iJ].szName = kAction.szDescription;
		}
		CvActionGoal& kGoal = aGoals[iJ];

		if (!kAction.kPlayerCondition.aiPrereqAndTraits.empty())
		{
			kGoal.bFinal = true;
		}
		for (iK = 0; iK < (int)kAction.kTraits.aiTypes.size(); iK++)
		{
			if (std::find(kGoal.aiTraits.begin(), kGoal.aiTraits.end(), kAction.kTraits.aiTypes[iK]) == kGoal.aiTraits.end())
			{
				kGoal.aiTraits.push_back(kAction.kTraits.aiTypes[iK]);
			}
		}

		if (!bDetails)
		{
			// done or not is in the records
			if (isActionDone(kPlayer, kAction, iI, iCount, iNeeded))
			{
				kGoal.bDone = true;
			}
			continue;
		}

		if (getActionGoalProgress(kPlayer, kAction, iI, iCount, iNeeded, bPercent))
		{
			kGoal.bDone = true;
		}
		else if (iNeeded > 0 && kGoal.iNeeded == 0)
		{
			kGoal.iCount = iCount;
			kGoal.iNeeded = iNeeded;
			kGoal.bPercent = bPercent;
		}
		if (kGoal.szReward.empty())
		{
			kGoal.szReward = getActionEffectText(kAction, false);
		}
		if (!kGoal.szHelp.empty())
		{
			kGoal.szHelp += NEWLINE;
		}
		kGoal.szHelp += getHelpText(iI, bShowRecord);
	}
}

// --- The records

void CvActionRecordList::clear()
{
	m_aRecords.clear();
}

CvActionRecord& CvActionRecordList::get(int iOwner, int iInfo, int iAction)
{
	CvActionRecord kRecord;
	int iI;

	for (iI = 0; iI < (int)m_aRecords.size(); iI++)
	{
		if (m_aRecords[iI].iOwner == iOwner && m_aRecords[iI].iInfo == iInfo && m_aRecords[iI].iAction == iAction)
		{
			return m_aRecords[iI];
		}
	}

	kRecord.iOwner = iOwner;
	kRecord.iInfo = iInfo;
	kRecord.iAction = iAction;
	kRecord.iMet = 0;
	kRecord.iDone = 0;
	kRecord.iLastTurn = -1;
	m_aRecords.push_back(kRecord);
	return m_aRecords.back();
}

const CvActionRecord* CvActionRecordList::find(int iOwner, int iInfo, int iAction) const
{
	int iI;

	for (iI = 0; iI < (int)m_aRecords.size(); iI++)
	{
		if (m_aRecords[iI].iOwner == iOwner && m_aRecords[iI].iInfo == iInfo && m_aRecords[iI].iAction == iAction)
		{
			return &(m_aRecords[iI]);
		}
	}

	return NULL;
}

void CvActionRecordList::read(FDataStreamBase* pStream)
{
	int iNum = 0;
	int iI;

	pStream->Read(&iNum);
	m_aRecords.resize(iNum);
	for (iI = 0; iI < iNum; iI++)
	{
		pStream->Read(&m_aRecords[iI].iOwner);
		pStream->Read(&m_aRecords[iI].iInfo);
		pStream->Read(&m_aRecords[iI].iAction);
		pStream->Read(&m_aRecords[iI].iMet);
		pStream->Read(&m_aRecords[iI].iDone);
		pStream->Read(&m_aRecords[iI].iLastTurn);
	}
}

void CvActionRecordList::write(FDataStreamBase* pStream) const
{
	int iI;

	pStream->Write((int)m_aRecords.size());
	for (iI = 0; iI < (int)m_aRecords.size(); iI++)
	{
		pStream->Write(m_aRecords[iI].iOwner);
		pStream->Write(m_aRecords[iI].iInfo);
		pStream->Write(m_aRecords[iI].iAction);
		pStream->Write(m_aRecords[iI].iMet);
		pStream->Write(m_aRecords[iI].iDone);
		pStream->Write(m_aRecords[iI].iLastTurn);
	}
}

// Who counts for an Action: each unit for itself for those of its type and its promotions, each city for the buildings in it (when it
// is built, each turn), else the player
static CvActionRecordList& getActionRecordList(CvPlayer& kPlayer, const CvAction& kAction, const CvActionEvent& kEvent)
{
	if (kEvent.pUnit != NULL && (kAction.eOwner == ACTION_OWNER_UNIT || kAction.eOwner == ACTION_OWNER_PROMOTION))
	{
		return kEvent.pUnit->getActionRecords();
	}
	if (kEvent.pCity != NULL && isActionCountedPerCity(kAction))
	{
		return kEvent.pCity->getActionRecords();
	}

	return kPlayer.getActionRecords();
}

// The counts and the chance. Called when all the other conditions hold, so the random number is drawn the same way on every computer
static bool isActionCountMet(CvPlayer& kPlayer, const CvAction& kAction, const CvActionEvent& kEvent, int iInfo, int iAction)
{
	CvActionRecord* pRecord = NULL;

	if (kAction.isRecorded())
	{
		CvActionRecordList& kRecords = getActionRecordList(kPlayer, kAction, kEvent);

		pRecord = &kRecords.get(kAction.eOwner, iInfo, iAction);
	}

	if (pRecord != NULL)
	{
		if (kAction.iMaxTimes > 0 && pRecord->iDone >= kAction.iMaxTimes)
		{
			return false;
		}
		if (kAction.bOncePerTurn && pRecord->iLastTurn == GC.getGameINLINE().getGameTurn())
		{
			return false;
		}
		pRecord->iMet++;
		if (kAction.iEveryTimes > 1 && pRecord->iMet % kAction.iEveryTimes != 0)
		{
			return false;
		}
	}

	if (kAction.iChance > 0 && GC.getGameINLINE().getSorenRandNum(100, "Action chance") >= kAction.iChance)
	{
		return false;
	}

	if (pRecord != NULL)
	{
		pRecord->iDone++;
		pRecord->iLastTurn = GC.getGameINLINE().getGameTurn();
	}

	return true;
}

// --- The effects

// iChange, but a loss takes at most what is there
static int limitActionLoss(int iChange, int iNow)
{
	return std::max(iChange, std::min(0, -iNow));
}

static void doPlayerEffects(CvPlayer& kPlayer, const CvAction& kAction)
{
	int iI, iJ;

	for (iI = 0; iI < NUM_ACTION_EFFECT_TYPES; iI++)
	{
		int iValue = getActionEffect(kAction, iI);

		if (iValue == 0)
		{
			continue;
		}

		switch (iI)
		{
		case ACTION_EFFECT_GOLD:
			kPlayer.changeGold(limitActionLoss(iValue, kPlayer.getGold()));
			break;
		case ACTION_EFFECT_RESEARCH:
			// The current tech, or the overflow when there is none (a loss needs a current tech)
			if (kPlayer.getCurrentResearch() != NO_TECH)
			{
				iValue = limitActionLoss(iValue, GET_TEAM(kPlayer.getTeam()).getResearchProgress(kPlayer.getCurrentResearch()));
			}
			if (iValue > 0 || kPlayer.getCurrentResearch() != NO_TECH)
			{
				kPlayer.receiveResearch(iValue);
			}
			break;
		case ACTION_EFFECT_GOLDEN_AGE_PERCENT:
			// As startGoldenAge of CvHookUtils.py
			if (iValue > 0)
			{
				kPlayer.changeGoldenAgeTurns(std::max(1, kPlayer.getGoldenAgeLength() * iValue / 100));
			}
			break;
		case ACTION_EFFECT_GREAT_GENERAL_POINTS:
			kPlayer.changeCombatExperience(limitActionLoss(iValue, kPlayer.getCombatExperience()));
			break;
		case ACTION_EFFECT_COMBAT_LEVEL:
			kPlayer.changeActionCombatLevel(iValue);
			break;
		case ACTION_EFFECT_TRAIT_TURNS:
			// As gainTraitForTurns: the longer of the two counts
			for (iJ = 0; iJ < (int)kAction.kTraits.aiTypes.size(); iJ++)
			{
				TraitTypes eTrait = (TraitTypes)kAction.kTraits.aiTypes[iJ];

				kPlayer.setTraitTurns(eTrait, std::max(kPlayer.getTraitTurns(eTrait), iValue));
			}
			break;
		default:
			break;		// the cities
		}
	}

	// FreeTraits without iTraitTurns: for good, unless the player has it
	if (kAction.aiEffects[ACTION_EFFECT_TRAIT_TURNS] == 0)
	{
		for (iI = 0; iI < (int)kAction.kTraits.aiTypes.size(); iI++)
		{
			if (!kPlayer.hasTrait((TraitTypes)kAction.kTraits.aiTypes[iI]))
			{
				kPlayer.changeFreeTraitCount((TraitTypes)kAction.kTraits.aiTypes[iI], 1);
			}
		}
	}

	// LeaderType: the traits of the old leader go, those of the new one come
	if (!kAction.kLeader.aiTypes.empty())
	{
		kPlayer.changeLeader((LeaderHeadTypes)kAction.kLeader.aiTypes[0]);
	}
}

// Units on the plot, if they can be there: a ship at sea or in a coastal city, an aircraft in a city, the others on land
static void createActionUnits(CvPlayer& kPlayer, const CvPlot* pPlot, int iUnit, int iNum)
{
	int iI;

	if (iUnit == NO_UNIT || pPlot == NULL)
	{
		return;
	}

	const CvUnitInfo& kUnit = GC.getUnitInfo((UnitTypes)iUnit);
	const CvCity* pCity = pPlot->getPlotCity();
	if (kUnit.getDomainType() == DOMAIN_SEA)
	{
		if (!pPlot->isWater() && (pCity == NULL || !pCity->isCoastal(kUnit.getMinAreaSize())))
		{
			return;
		}
	}
	else if (pPlot->isWater() || (kUnit.getDomainType() == DOMAIN_AIR && pCity == NULL))
	{
		return;
	}

	for (iI = 0; iI < iNum; iI++)
	{
		kPlayer.initUnit((UnitTypes)iUnit, pPlot->getX_INLINE(), pPlot->getY_INLINE());
	}
}

// The unit of the civilization of the player that spreads the religion or the corporation, NO_UNIT if none (as createMissionaries
// and createExecutives of CvHookUtils.py)
static int getActionSpreadUnit(const CvPlayer& kPlayer, int iReligion, int iCorporation)
{
	int iI;

	for (iI = 0; iI < GC.getNumUnitClassInfos(); iI++)
	{
		int iUnit = kPlayer.getCivilizationUnit(iI);

		if (iUnit == NO_UNIT)
		{
			continue;
		}
		if (iReligion != NO_RELIGION && GC.getUnitInfo((UnitTypes)iUnit).getReligionSpreads(iReligion) > 0)
		{
			return iUnit;
		}
		if (iCorporation != NO_CORPORATION && GC.getUnitInfo((UnitTypes)iUnit).getCorporationSpreads(iCorporation) > 0)
		{
			return iUnit;
		}
	}

	return NO_UNIT;
}

// The new units of Do on the plot
static void doNewUnitEffects(CvPlayer& kPlayer, const CvPlot* pPlot, const CvAction& kAction, const CvActionEvent& kEvent)
{
	int iReligion = kEvent.aiValues[ACTION_ARG_RELIGION];
	int iI;

	for (iI = 0; iI < (int)kAction.kUnitClasses.aiTypes.size(); iI++)
	{
		createActionUnits(kPlayer, pPlot, kPlayer.getCivilizationUnit(kAction.kUnitClasses.aiTypes[iI]), getActionEffect(kAction, ACTION_EFFECT_NUM_UNITS));
	}
	if (kAction.aiEffects[ACTION_EFFECT_MISSIONARIES] != 0)
	{
		// The religion of the event, else the state religion
		iReligion = ((iReligion != NO_RELIGION) ? iReligion : (int)kPlayer.getStateReligion());
		createActionUnits(kPlayer, pPlot, getActionSpreadUnit(kPlayer, iReligion, NO_CORPORATION), kAction.aiEffects[ACTION_EFFECT_MISSIONARIES]);
	}
	if (kAction.aiEffects[ACTION_EFFECT_EXECUTIVES] != 0)
	{
		createActionUnits(kPlayer, pPlot, getActionSpreadUnit(kPlayer, NO_RELIGION, kEvent.aiValues[ACTION_ARG_CORPORATION]), kAction.aiEffects[ACTION_EFFECT_EXECUTIVES]);
	}
}

static void doCityEffects(CvPlayer& kPlayer, CvCity* pCity, const CvAction& kAction)
{
	int iI;

	for (iI = 0; iI < NUM_ACTION_EFFECT_TYPES; iI++)
	{
		int iValue = getActionEffect(kAction, iI);

		if (iValue == 0)
		{
			continue;
		}

		switch (iI)
		{
		case ACTION_EFFECT_GREAT_PEOPLE_POINTS:
			iValue = limitActionLoss(iValue, pCity->getGreatPeopleProgress());
			pCity->changeGreatPeopleProgress(iValue);
			if (iValue > 0 && !kAction.kGreatPersonClass.aiTypes.empty())
			{
				UnitTypes eGreatPerson = (UnitTypes)kPlayer.getCivilizationUnit(kAction.kGreatPersonClass.aiTypes[0]);

				if (eGreatPerson != NO_UNIT)
				{
					pCity->changeGreatPeopleUnitProgress(eGreatPerson, iValue);
				}
			}
			break;
		case ACTION_EFFECT_POPULATION:
			// At least 1 stays
			pCity->changePopulation(limitActionLoss(iValue, pCity->getPopulation() - 1));
			break;
		case ACTION_EFFECT_PRODUCTION:
			pCity->changeProduction(limitActionLoss(iValue, pCity->getProduction()));
			break;
		case ACTION_EFFECT_FOOD:
			pCity->changeFood(limitActionLoss(iValue, pCity->getFood()));
			break;
		case ACTION_EFFECT_CULTURE:
			pCity->changeCulture(pCity->getOwnerINLINE(), limitActionLoss(iValue, pCity->getCulture(pCity->getOwnerINLINE())), true, true);
			break;
		case ACTION_EFFECT_HAPPY_TURNS:
			pCity->changeHappinessTimer(limitActionLoss(iValue, pCity->getHappinessTimer()));
			break;
		case ACTION_EFFECT_ANGER_TURNS:
			pCity->changeHurryAngerTimer(limitActionLoss(iValue, pCity->getHurryAngerTimer()));
			break;
		default:
			break;		// the player, the units
		}
	}

	// BuildingClasses: the building of the civilization, where it can stand (a harbor needs the coast)
	for (iI = 0; iI < (int)kAction.kBuildingClasses.aiTypes.size(); iI++)
	{
		BuildingTypes eBuilding = (BuildingTypes)kPlayer.getCivilizationBuilding(kAction.kBuildingClasses.aiTypes[iI]);

		if (eBuilding != NO_BUILDING && pCity->getNumRealBuilding(eBuilding) == 0 && pCity->isValidBuildingLocation(eBuilding))
		{
			pCity->setNumRealBuilding(eBuilding, 1);
		}
	}
}

// The effects on the unit of the event. It may be in the middle of a group move or a combat: it never dies here at once
static void doUnitEffects(CvUnit* pUnit, const CvAction& kAction)
{
	int iMaxMoves = pUnit->maxMoves();
	int iI;

	for (iI = 0; iI < (int)kAction.kLosePromotions.aiTypes.size(); iI++)
	{
		pUnit->setHasPromotion((PromotionTypes)kAction.kLosePromotions.aiTypes[iI], false);
	}
	for (iI = 0; iI < (int)kAction.kGainPromotions.aiTypes.size(); iI++)
	{
		pUnit->setHasPromotion((PromotionTypes)kAction.kGainPromotions.aiTypes[iI], true);
	}

	for (iI = 0; iI < NUM_ACTION_EFFECT_TYPES; iI++)
	{
		int iValue = getActionEffect(kAction, iI);

		if (iValue == 0)
		{
			continue;
		}

		switch (iI)
		{
		case ACTION_EFFECT_EXPERIENCE:
			// As gainExperience of CvHookUtils.py: no modifiers and no great general points
			pUnit->changeExperience(limitActionLoss(iValue, pUnit->getExperience()));
			pUnit->testPromotionReady();
			break;
		case ACTION_EFFECT_HEAL:
			// % of the hit points. A loss leaves at least 1
			iValue = (pUnit->maxHitPoints() * iValue) / 100;
			pUnit->changeDamage(std::max(-pUnit->getDamage(), std::min(-iValue, pUnit->maxHitPoints() - 1 - pUnit->getDamage())));
			break;
		case ACTION_EFFECT_MOVES:
			// The moves of the unit are those it has used
			pUnit->setMoves(std::max(0, std::min(std::max(iMaxMoves, pUnit->getMoves()), pUnit->getMoves() - iValue * GC.getMOVE_DENOMINATOR())));
			break;
		default:
			break;
		}
	}

	if (kAction.abSwitches[ACTION_SWITCH_FINISH_MOVES])
	{
		pUnit->finishMoves();
	}
	if (kAction.abSwitches[ACTION_SWITCH_KILL_UNIT] && !pUnit->isDelayedDeath())
	{
		pUnit->kill(true);
	}
}

// The effects on the tile: first what goes, then what comes, where the rules of the game allow it. Not in a city
static void doPlotEffects(CvPlot* pPlot, TeamTypes eTeam, const CvAction& kAction)
{
	if (pPlot->isCity())
	{
		return;
	}

	if (kAction.abSwitches[ACTION_SWITCH_REMOVE_IMPROVEMENT] && pPlot->getImprovementType() != NO_IMPROVEMENT)
	{
		pPlot->setImprovementType(NO_IMPROVEMENT);
	}
	if (kAction.abSwitches[ACTION_SWITCH_REMOVE_ROUTE] && pPlot->getRouteType() != NO_ROUTE)
	{
		pPlot->setRouteType(NO_ROUTE, true);
	}
	if (kAction.abSwitches[ACTION_SWITCH_REMOVE_FEATURE] && pPlot->getFeatureType() != NO_FEATURE)
	{
		pPlot->setFeatureType(NO_FEATURE);
		pPlot->verifyUnitValidPlot();
	}

	if (!kAction.kFeature.aiTypes.empty())
	{
		FeatureTypes eFeature = (FeatureTypes)kAction.kFeature.aiTypes[0];

		// As the forests that grow: not on an improvement
		if (pPlot->getImprovementType() == NO_IMPROVEMENT && pPlot->canHaveFeature(eFeature))
		{
			pPlot->setFeatureType(eFeature);
		}
	}
	if (!kAction.kRoute.aiTypes.empty())
	{
		RouteTypes eRoute = (RouteTypes)kAction.kRoute.aiTypes[0];

		// Never a worse one in the place of a better one
		if (!pPlot->isWater() && !pPlot->isImpassable() && (pPlot->getRouteType() == NO_ROUTE || GC.getRouteInfo(pPlot->getRouteType()).getValue() < GC.getRouteInfo(eRoute).getValue()))
		{
			pPlot->setRouteType(eRoute, true);
		}
	}
	if (!kAction.kImprovement.aiTypes.empty())
	{
		ImprovementTypes eImprovement = (ImprovementTypes)kAction.kImprovement.aiTypes[0];

		if (pPlot->getImprovementType() != eImprovement && pPlot->canHaveImprovement(eImprovement, eTeam))
		{
			pPlot->setImprovementType(eImprovement);
		}
	}
}

static void addActionMessage(const CvPlayer& kPlayer, const CvWString& szText)
{
	gDLL->getInterfaceIFace()->addMessage(kPlayer.getID(), true, GC.getEVENT_MESSAGE_TIME(), szText, "", MESSAGE_TYPE_INFO, NULL, (ColorTypes)GC.getInfoTypeForString("COLOR_WHITE"));
}

// "Trait: +1 population (Kyoto)" for the player whose Action it is, and for the opponent who gets the effects. Message replaces the
// text: %s1 is the trait, %s2 the effects, %s3 the city
static void showActionMessage(const CvPlayer& kPlayer, const CvPlayer& kTarget, const CvAction& kAction, const CvCity* pCity, const wchar* szOwner)
{
	const char* szWhen = kAction.getEvent().szWhen;
	CvWString szEffects = getActionEffectText(kAction, false);
	CvWString szCity = L"-";
	CvWString szText;
	bool bCity = (pCity != NULL && isActionCityEffect(kAction));

	if (kAction.szMessage == "NONE")
	{
		return;
	}
	if (pCity != NULL)
	{
		szCity = pCity->getName();
	}

	if (!kAction.szMessage.empty())
	{
		szText = gDLL->getText(kAction.szMessage.GetCString(), szOwner, szEffects.GetCString(), szCity.GetCString());
		addActionMessage(kPlayer, szText);
		if (kTarget.getID() != kPlayer.getID())
		{
			addActionMessage(kTarget, szText);
		}
		return;
	}

	// Not every turn or at every step
	if (szEffects.empty() || ((strcmp(szWhen, "OnBeginTurn") == 0 || strcmp(szWhen, "OnEndTurn") == 0 || strcmp(szWhen, "OnTurnStart") == 0 || strcmp(szWhen, "OnMove") == 0)
		&& kAction.iEveryTurns <= 1 && kAction.iChance <= 0 && kAction.iEveryTimes <= 1 && kAction.iMaxTimes <= 0))
	{
		return;
	}

	szText = gDLL->getText((bCity ? "TXT_KEY_ACTION_MESSAGE_CITY" : "TXT_KEY_ACTION_MESSAGE"), szOwner, szEffects.GetCString(), szCity.GetCString());
	addActionMessage(kTarget, szText);
	if (kTarget.getID() != kPlayer.getID())
	{
		szEffects = gDLL->getText("TXT_KEY_ACTION_OPPONENT", szEffects.GetCString());
		szText = gDLL->getText((bCity ? "TXT_KEY_ACTION_MESSAGE_CITY" : "TXT_KEY_ACTION_MESSAGE"), szOwner, szEffects.GetCString(), szCity.GetCString());
		addActionMessage(kPlayer, szText);
	}
}

// The effects on the tile and on the unit (checkAction has made sure that it is not one that dies)
static void doActionMapEffects(const CvPlayer& kPlayer, const CvAction& kAction, const CvActionEvent& kEvent, CvUnit* pUnit)
{
	if (kEvent.pPlot != NULL && isActionScope(kAction, ACTION_SCOPE_PLOT))
	{
		doPlotEffects(kEvent.pPlot, kPlayer.getTeam(), kAction);
	}
	if (pUnit != NULL && isActionScope(kAction, ACTION_SCOPE_UNIT))
	{
		doUnitEffects(pUnit, kAction);
	}
}

static void doActionEffects(CvPlayer& kPlayer, const CvAction& kAction, const CvActionEvent& kEvent, const wchar* szOwner)
{
	PlayerTypes eTarget = ((kAction.eTarget == ACTION_TARGET_OPPONENT) ? kEvent.eOpponent : kPlayer.getID());
	CvUnit* pUnit = ((kAction.eTarget == ACTION_TARGET_OPPONENT) ? kEvent.pOpponentUnit : kEvent.pUnit);
	std::vector<IDInfo> aCities;
	CvCity* pCity = NULL;
	int iLoop;
	int iI;

	if (eTarget == NO_PLAYER)
	{
		return;
	}

	CvPlayer& kTarget = GET_PLAYER(eTarget);

	// The barbarians (the opponent, or the owner of the unit) or a player just eliminated: only the new units at their unit and the
	// effects on the unit and the tile
	if (kTarget.isBarbarian() || !kTarget.isAlive())
	{
		if (isActionUnitsAtUnit(kAction))
		{
			doNewUnitEffects(kTarget, kEvent.pUnit->plot(), kAction, kEvent);
		}
		doActionMapEffects(kPlayer, kAction, kEvent, pUnit);
		if (eTarget != kPlayer.getID() && !isActionScope(kAction, ACTION_SCOPE_PLAYER) && !isActionScope(kAction, ACTION_SCOPE_CITY) && !isActionScope(kAction, ACTION_SCOPE_NEW_UNITS))
		{
			showActionMessage(kPlayer, kTarget, kAction, NULL, szOwner);
		}
		return;
	}

	// The cities, before the effects of the player change anything
	if (kAction.eTarget == ACTION_TARGET_ALL_CITIES)
	{
		CvCity* pLoopCity;

		for (pLoopCity = kTarget.firstCity(&iLoop); pLoopCity != NULL; pLoopCity = kTarget.nextCity(&iLoop))
		{
			if (pLoopCity->isCityConditionMet(kAction.kTargetCondition))
			{
				aCities.push_back(pLoopCity->getIDInfo());
			}
		}
	}
	else
	{
		pCity = kEvent.pCity;
		if (pCity == NULL || pCity->getOwnerINLINE() != eTarget || kAction.eTarget == ACTION_TARGET_CAPITAL)
		{
			pCity = kTarget.getCapitalCity();
		}
	}

	doPlayerEffects(kTarget, kAction);

	if (kAction.eTarget == ACTION_TARGET_ALL_CITIES)
	{
		for (iI = 0; iI < (int)aCities.size(); iI++)
		{
			CvCity* pTargetCity = getCity(aCities[iI]);

			if (pTargetCity != NULL)
			{
				doCityEffects(kTarget, pTargetCity, kAction);
				doNewUnitEffects(kTarget, pTargetCity->plot(), kAction, kEvent);
			}
		}
	}
	else
	{
		const CvPlot* pNewUnitPlot = ((pCity != NULL) ? pCity->plot() : kTarget.getStartingPlot());

		if (isActionUnitsAtUnit(kAction))
		{
			pNewUnitPlot = kEvent.pUnit->plot();
		}
		if (pCity != NULL)
		{
			doCityEffects(kTarget, pCity, kAction);
		}
		doNewUnitEffects(kTarget, pNewUnitPlot, kAction, kEvent);
	}
	doActionMapEffects(kPlayer, kAction, kEvent, pUnit);

	showActionMessage(kPlayer, kTarget, kAction, pCity, szOwner);
}

// The Actions that are running, each with its player: an effect can cause the same event again (an Action of OnCultureExpansion that
// gives culture), which must not go on forever. No vector: it would be freed after the memory functions of the game are gone
const int MAX_RUNNING_ACTIONS = 16;
static const CvAction* g_apRunningActions[MAX_RUNNING_ACTIONS];
static PlayerTypes g_aeRunningPlayers[MAX_RUNNING_ACTIONS];
static int g_iNumRunningActions = 0;

static bool isActionRunning(const CvAction* pAction, PlayerTypes ePlayer)
{
	int iI;

	for (iI = 0; iI < g_iNumRunningActions; iI++)
	{
		if (g_apRunningActions[iI] == pAction && g_aeRunningPlayers[iI] == ePlayer)
		{
			return true;
		}
	}

	return (g_iNumRunningActions >= MAX_RUNNING_ACTIONS);
}

// The name in front of the messages: the trait, the unit, the promotion, or the info that has the Actions
static CvWString getActionOwnerName(ActionOwnerTypes eOwner, int iInfo, const CvActionEvent& kEvent)
{
	switch (eOwner)
	{
	case ACTION_OWNER_TRAIT:
		return GC.getTraitInfo((TraitTypes)iInfo).getDescription();
	case ACTION_OWNER_PROMOTION:
		return GC.getPromotionInfo((PromotionTypes)iInfo).getDescription();
	case ACTION_OWNER_BUILDING:
		return GC.getBuildingInfo((BuildingTypes)iInfo).getDescription();
	case ACTION_OWNER_TECH:
		return GC.getTechInfo((TechTypes)iInfo).getDescription();
	case ACTION_OWNER_CIVIC:
		return GC.getCivicInfo((CivicTypes)iInfo).getDescription();
	case ACTION_OWNER_RELIGION:
		return GC.getReligionInfo((ReligionTypes)iInfo).getDescription();
	case ACTION_OWNER_CORPORATION:
		return GC.getCorporationInfo((CorporationTypes)iInfo).getDescription();
	case ACTION_OWNER_PROJECT:
		return GC.getProjectInfo((ProjectTypes)iInfo).getDescription();
	case ACTION_OWNER_IMPROVEMENT:
		return GC.getImprovementInfo((ImprovementTypes)iInfo).getDescription();
	default:
		return kEvent.pUnit->getName();
	}
}

void CvActionList::doActions(CvPlayer& kPlayer, ActionOwnerTypes eOwner, int iInfo, const char* szWhen, const CvTraitHookArgs& kArgs) const
{
	CvActionEvent kEvent;
	const ActionEventInfo* pEvent;
	IDInfo kCityID;
	IDInfo kUnitID;
	IDInfo kOpponentUnitID;
	int iI;

	if (m_apActions.empty())
	{
		return;
	}

	pEvent = findActionEvent(eOwner, szWhen);
	if (pEvent == NULL)
	{
		FAssertMsg(false, "An event without its line in g_aActionEvents or g_aUnitActionEvents");
		return;
	}

	fillActionEvent(kEvent, *pEvent, kPlayer, kArgs);
	if (kEvent.pCity != NULL)
	{
		kCityID = kEvent.pCity->getIDInfo();
	}
	if (kEvent.pUnit != NULL)
	{
		kUnitID = kEvent.pUnit->getIDInfo();
	}
	if (kEvent.pOpponentUnit != NULL)
	{
		kOpponentUnitID = kEvent.pOpponentUnit->getIDInfo();
	}

	for (iI = 0; iI < (int)m_apActions.size(); iI++)
	{
		const CvAction& kAction = *m_apActions[iI];

		if (kAction.pEvent != pEvent || isActionRunning(&kAction, kPlayer.getID()))
		{
			continue;
		}

		// The Python of the Action before may have removed the city or the units, or given them away
		if ((kEvent.pCity != NULL && getCity(kCityID) != kEvent.pCity) || (kEvent.pUnit != NULL && getUnit(kUnitID) != kEvent.pUnit)
			|| (kEvent.pOpponentUnit != NULL && getUnit(kOpponentUnitID) != kEvent.pOpponentUnit))
		{
			return;
		}

		g_apRunningActions[g_iNumRunningActions] = &kAction;
		g_aeRunningPlayers[g_iNumRunningActions] = kPlayer.getID();
		g_iNumRunningActions++;

		if (isActionConditionMet(kPlayer, kAction, iInfo, kEvent, kArgs) && isActionCountMet(kPlayer, kAction, kEvent, iInfo, iI))
		{
			doActionEffects(kPlayer, kAction, kEvent, (kAction.szDescription.empty() ? getActionOwnerName(eOwner, iInfo, kEvent) : gDLL->getText(kAction.szDescription)).GetCString());

			if (!kAction.szPython.empty())
			{
				kPlayer.evalHookPython(eOwner, iInfo, pEvent->szWhen, kAction.szPython.GetCString(), kArgs, false);
			}
		}

		g_iNumRunningActions--;
	}
}

// --- The value for the AI

// The Action can still happen to kPlayer, by what is known before the event: the conditions about the player, the city, the kind of
// the unit and the tile of the improvement as they are now, and iMaxTimes. The types and the flags of the event, the opponent, the
// chance and Python count as met: iAIValue is smaller then. An unknown city, unit or tile (NULL) counts as met too
static bool isActionPossible(const CvAction& kAction, int iInfo, int iAction, const CvPlayer& kPlayer, const CvCity* pCity, const CvUnit* pUnit, const CvPlot* pPlot)
{
	const ActionEventInfo& kEvent = kAction.getEvent();
	bool bCityEvent = (isActionEventArg(kEvent, ACTION_ARG_CITY) || isActionEventArg(kEvent, ACTION_ARG_FOREIGN_CITY));

	if (!kPlayer.isConditionalFreeTraitActive(kAction.kPlayerCondition))
	{
		return false;
	}

	// The city of the event, else the capital, as in isActionConditionMet
	if (!kAction.kCityCondition.isEmpty())
	{
		const CvCity* pConditionCity = (bCityEvent ? pCity : kPlayer.getCapitalCity());

		if (pConditionCity == NULL)
		{
			if (!bCityEvent)
			{
				return false;
			}
		}
		else if (!pConditionCity->isCityConditionMet(kAction.kCityCondition))
		{
			return false;
		}
	}

	// The level and the wounds of the unit will be others at the event
	if (pUnit != NULL && !kAction.kUnitCondition.isEmpty())
	{
		ActionUnitCondition kCondition = kAction.kUnitCondition;

		kCondition.iMinLevel = 0;
		kCondition.iWounded = -1;
		if (!isActionUnitConditionMet(pUnit, kCondition))
		{
			return false;
		}
	}

	// The tile of an event of a city is that of the city. The improvement there now would be replaced
	if (pPlot == NULL && pCity != NULL && bCityEvent)
	{
		pPlot = pCity->plot();
	}
	if (pPlot != NULL && !kAction.kPlotCondition.isEmpty())
	{
		ActionPlotCondition kCondition = kAction.kPlotCondition;

		kCondition.kImprovements = ActionTypeList();
		if (!isActionPlotConditionMet(pPlot, kPlayer.getTeam(), kCondition))
		{
			return false;
		}
	}

	if (kAction.iMaxTimes > 0)
	{
		const CvActionRecord* pRecord = NULL;

		if (kAction.eOwner == ACTION_OWNER_UNIT || kAction.eOwner == ACTION_OWNER_PROMOTION)
		{
			pRecord = ((pUnit != NULL) ? pUnit->getActionRecords().find(kAction.eOwner, iInfo, iAction) : NULL);
		}
		else if (isActionCountedPerCity(kAction))
		{
			pRecord = ((pCity != NULL) ? pCity->getActionRecords().find(kAction.eOwner, iInfo, iAction) : NULL);
		}
		else
		{
			pRecord = kPlayer.getActionRecords().find(kAction.eOwner, iInfo, iAction);
		}
		if (pRecord != NULL && pRecord->iDone >= kAction.iMaxTimes)
		{
			return false;
		}
	}

	return true;
}

int CvActionList::AI_getValue(const CvPlayer& kPlayer, int iInfo, const CvCity* pCity, const CvUnit* pUnit, const CvPlot* pPlot) const
{
	int iValue = 0;
	int iI;

	for (iI = 0; iI < (int)m_apActions.size(); iI++)
	{
		const CvAction& kAction = *m_apActions[iI];

		if (kAction.iAIValue != 0 && kAction.pEvent != NULL && isActionPossible(kAction, iInfo, iI, kPlayer, pCity, pUnit, pPlot))
		{
			iValue += kAction.iAIValue;
		}
	}

	return iValue;
}

// --- Where a move ends

// An Action of OnMove that stops the unit whenever its conditions hold: bFinishMoves, and nothing that a count, a chance, the turn or
// Python decides, as those are not known before the unit moves
static bool isActionMoveStop(const CvAction& kAction)
{
	return (kAction.pEvent != NULL && (kAction.eOwner == ACTION_OWNER_UNIT || kAction.eOwner == ACTION_OWNER_PROMOTION) && strcmp(kAction.pEvent->szWhen, "OnMove") == 0
		&& kAction.abSwitches[ACTION_SWITCH_FINISH_MOVES] && kAction.iChance <= 0 && kAction.iEveryTurns <= 1 && !kAction.isRecorded()
		&& kAction.szPyCondition.empty());
}

bool CvActionList::hasMoveStop() const
{
	int iI;

	for (iI = 0; iI < (int)m_apActions.size(); iI++)
	{
		if (isActionMoveStop(*m_apActions[iI]))
		{
			return true;
		}
	}

	return false;
}

// The conditions are those of the event OnMove, with the unit as it is now
bool CvActionList::isMoveStop(CvUnit* pUnit, CvPlot* pPlot) const
{
	CvTraitHookArgs kArgs;
	CvActionEvent kEvent;
	int iI;

	if (pUnit->plot() == NULL)
	{
		return false;
	}

	// The arguments of PyOnMove: the tile that the unit enters and the tile that it leaves
	kArgs.addUnit(pUnit);
	kArgs.addPlot(pPlot);
	kArgs.addPlot(pUnit->plot());

	for (iI = 0; iI < (int)m_apActions.size(); iI++)
	{
		const CvAction& kAction = *m_apActions[iI];

		if (isActionMoveStop(kAction))
		{
			CvPlayer& kPlayer = GET_PLAYER(pUnit->getOwnerINLINE());

			fillActionEvent(kEvent, kAction.getEvent(), kPlayer, kArgs);
			if (isActionConditionMet(kPlayer, kAction, 0, kEvent, kArgs))
			{
				return true;
			}
		}
	}

	return false;
}

// FoundingVassal of the traits (added by Trait Workshop): the leaders and the civilizations are loaded after readPass3
void resolveTraitWorkshopTypes()
{
	resolveExtraTrainedUnits();	// CvExtraTrainedUnits.cpp
	for (int iVassalTrait = 0; iVassalTrait < GC.getNumTraitInfos(); ++iVassalTrait)
	{
		GC.getTraitInfo((TraitTypes)iVassalTrait).readFoundingVassalTypes();
		GC.getTraitInfo((TraitTypes)iVassalTrait).resolveActions(iVassalTrait);	// Actions (added by Trait Workshop): any type
	}
	// Actions of the units and the promotions (added by Trait Workshop)
	for (int iActionUnit = 0; iActionUnit < GC.getNumUnitInfos(); ++iActionUnit)
	{
		GC.getUnitInfo((UnitTypes)iActionUnit).resolveActions(iActionUnit);
	}
	for (int iActionPromotion = 0; iActionPromotion < GC.getNumPromotionInfos(); ++iActionPromotion)
	{
		GC.getPromotionInfo((PromotionTypes)iActionPromotion).resolveActions(iActionPromotion);
	}
	// Actions of the buildings, techs and civics (added by Trait Workshop)
	for (int iActionBuilding = 0; iActionBuilding < GC.getNumBuildingInfos(); ++iActionBuilding)
	{
		GC.getBuildingInfo((BuildingTypes)iActionBuilding).resolveActions(iActionBuilding);
	}
	for (int iActionTech = 0; iActionTech < GC.getNumTechInfos(); ++iActionTech)
	{
		GC.getTechInfo((TechTypes)iActionTech).resolveActions(iActionTech);
	}
	for (int iActionCivic = 0; iActionCivic < GC.getNumCivicInfos(); ++iActionCivic)
	{
		GC.getCivicInfo((CivicTypes)iActionCivic).resolveActions(iActionCivic);
	}
	// and of the religions, corporations, projects and improvements
	for (int iActionReligion = 0; iActionReligion < GC.getNumReligionInfos(); ++iActionReligion)
	{
		GC.getReligionInfo((ReligionTypes)iActionReligion).resolveActions(iActionReligion);
	}
	for (int iActionCorporation = 0; iActionCorporation < GC.getNumCorporationInfos(); ++iActionCorporation)
	{
		GC.getCorporationInfo((CorporationTypes)iActionCorporation).resolveActions(iActionCorporation);
	}
	for (int iActionProject = 0; iActionProject < GC.getNumProjectInfos(); ++iActionProject)
	{
		GC.getProjectInfo((ProjectTypes)iActionProject).resolveActions(iActionProject);
	}
	for (int iActionImprovement = 0; iActionImprovement < GC.getNumImprovementInfos(); ++iActionImprovement)
	{
		GC.getImprovementInfo((ImprovementTypes)iActionImprovement).resolveActions(iActionImprovement);
	}
}
