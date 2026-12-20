// CvActions.cpp (added by Trait Workshop)
//
// Actions: effects of the XML at an event of the game, without Python (see CvActions.h). To add
//   an event     a line in g_aActionEvents (the name, the text, and what the arguments of its Python hook are)
//   a condition  about what the event is about: a line in g_aActionLists (a list of types) or g_aActionFlags (yes or no).
//                About the player: ConditionalFreeTrait (CvInfos.h), about the city: CityCondition
//   an effect    with a number: a line in ACTION_EFFECT_LIST and its case in doPlayerEffects or doCityEffects
// and then the element in the Schema, the texts in CIV4GameText_TraitWorkshop_Actions.xml and the docs. tools\check_hooks.py
// reads the tables of this file to check the XML, so keep one entry on each line.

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
	ACTION_ARG_UNIT,
	ACTION_ARG_ENEMY,			// a unit of another player, who is the opponent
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
	ACTION_ARG_PROMOTION,
	ACTION_ARG_CONQUEST,
	ACTION_ARG_TRADE,
	ACTION_ARG_FIRST,
	ACTION_ARG_ORDER,			// 1 for the first
	ACTION_ARG_AGGRESSOR,
	ACTION_ARG_ATTACKER,
	ACTION_ARG_CAPITULATED,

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

// One line for each event, with the arguments of its Python hook in the order of HOOK_ARGUMENTS
static const ActionEventInfo g_aActionEvents[] =
{
	{ "OnGameStart", "TXT_KEY_ACTION_ON_GAME_START", NO_ACTION_ARG, "", { NO_ACTION_ARG } },
	{ "OnBeginTurn", "TXT_KEY_ACTION_ON_BEGIN_TURN", NO_ACTION_ARG, "", { NO_ACTION_ARG } },
	{ "OnEndTurn", "TXT_KEY_ACTION_ON_END_TURN", NO_ACTION_ARG, "", { NO_ACTION_ARG } },
	{ "OnGained", "TXT_KEY_ACTION_ON_GAINED", NO_ACTION_ARG, "", { NO_ACTION_ARG } },
	{ "OnLost", "TXT_KEY_ACTION_ON_LOST", NO_ACTION_ARG, "", { NO_ACTION_ARG } },
	{ "OnCityFounded", "TXT_KEY_ACTION_ON_CITY_FOUNDED", NO_ACTION_ARG, "", { ACTION_ARG_CITY } },
	{ "OnCityAcquired", "TXT_KEY_ACTION_ON_CITY_ACQUIRED", NO_ACTION_ARG, "", { ACTION_ARG_CITY, ACTION_ARG_PLAYER, ACTION_ARG_CONQUEST, ACTION_ARG_TRADE } },
	{ "OnCityLost", "TXT_KEY_ACTION_ON_CITY_LOST", NO_ACTION_ARG, "", { ACTION_ARG_FOREIGN_CITY, ACTION_ARG_PLAYER, ACTION_ARG_CONQUEST, ACTION_ARG_TRADE, ACTION_ARG_IGNORED, ACTION_ARG_IGNORED } },
	{ "OnCityRazed", "TXT_KEY_ACTION_ON_CITY_RAZED", NO_ACTION_ARG, "", { ACTION_ARG_CITY, ACTION_ARG_PLAYER } },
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
	{ "OnUnitKilled", "TXT_KEY_ACTION_ON_UNIT_KILLED", ACTION_ARG_UNIT, "TXT_KEY_ACTION_ANY_ENEMY_UNIT", { ACTION_ARG_UNIT, ACTION_ARG_PLAYER } },
	{ "OnUnitLost", "TXT_KEY_ACTION_ON_UNIT_LOST", ACTION_ARG_UNIT, "TXT_KEY_ACTION_ANY_UNIT", { ACTION_ARG_UNIT, ACTION_ARG_PLAYER } },
	{ "OnCombatWon", "TXT_KEY_ACTION_ON_COMBAT_WON", NO_ACTION_ARG, "", { ACTION_ARG_UNIT, ACTION_ARG_ENEMY, ACTION_ARG_ATTACKER } },
	{ "OnCombatLost", "TXT_KEY_ACTION_ON_COMBAT_LOST", NO_ACTION_ARG, "", { ACTION_ARG_UNIT, ACTION_ARG_ENEMY, ACTION_ARG_ATTACKER } },
	{ "OnPillage", "TXT_KEY_ACTION_ON_PILLAGE", NO_ACTION_ARG, "", { ACTION_ARG_UNIT, ACTION_ARG_IMPROVEMENT, ACTION_ARG_IGNORED, ACTION_ARG_PLAYER } },
	{ "OnPillaged", "TXT_KEY_ACTION_ON_PILLAGED", NO_ACTION_ARG, "", { ACTION_ARG_PLOT, ACTION_ARG_IMPROVEMENT, ACTION_ARG_IGNORED, ACTION_ARG_PLAYER } },
	{ "OnGoodyReceived", "TXT_KEY_ACTION_ON_GOODY_RECEIVED", NO_ACTION_ARG, "", { ACTION_ARG_PLOT, ACTION_ARG_IGNORED } },
	{ "OnCircumnavigated", "TXT_KEY_ACTION_ON_CIRCUMNAVIGATED", NO_ACTION_ARG, "", { ACTION_ARG_ORDER } },
	{ "OnFirstContact", "TXT_KEY_ACTION_ON_FIRST_CONTACT", NO_ACTION_ARG, "", { ACTION_ARG_TEAM } },
	{ "OnWarDeclared", "TXT_KEY_ACTION_ON_WAR_DECLARED", NO_ACTION_ARG, "", { ACTION_ARG_TEAM, ACTION_ARG_AGGRESSOR } },
	{ "OnPeaceMade", "TXT_KEY_ACTION_ON_PEACE_MADE", NO_ACTION_ARG, "", { ACTION_ARG_TEAM } },
	{ "OnVassalGained", "TXT_KEY_ACTION_ON_VASSAL_GAINED", NO_ACTION_ARG, "", { ACTION_ARG_TEAM, ACTION_ARG_CAPITULATED } },
	{ "OnVassalLost", "TXT_KEY_ACTION_ON_VASSAL_LOST", NO_ACTION_ARG, "", { ACTION_ARG_TEAM } },
	{ "OnBecameVassal", "TXT_KEY_ACTION_ON_BECAME_VASSAL", NO_ACTION_ARG, "", { ACTION_ARG_TEAM, ACTION_ARG_CAPITULATED } },
	{ "OnFreedFromMaster", "TXT_KEY_ACTION_ON_FREED_FROM_MASTER", NO_ACTION_ARG, "", { ACTION_ARG_TEAM } },
	{ "OnPlayerEliminated", "TXT_KEY_ACTION_ON_PLAYER_ELIMINATED", NO_ACTION_ARG, "", { ACTION_ARG_PLAYER } },
};

const int NUM_ACTION_EVENTS = sizeof(g_aActionEvents) / sizeof(g_aActionEvents[0]);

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
	ACTION_INFO_PROMOTION,
	ACTION_INFO_TRAIT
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
};

const int NUM_ACTION_FLAGS = sizeof(g_aActionFlags) / sizeof(g_aActionFlags[0]);

// The numbers of Do: the end of the name ACTION_EFFECT_, the XML tag, the text key, whether SpeedScale changes it and whether the
// city gets it (else the player)
#define ACTION_EFFECT_LIST(X) \
	X(GOLD, "iGold", "TXT_KEY_ACTION_DO_GOLD", true, false) \
	X(RESEARCH, "iResearch", "TXT_KEY_ACTION_DO_RESEARCH", true, false) \
	X(GOLDEN_AGE_PERCENT, "iGoldenAgePercent", "TXT_KEY_ACTION_DO_GOLDEN_AGE_PERCENT", false, false) \
	X(GREAT_GENERAL_POINTS, "iGreatGeneralPoints", "TXT_KEY_ACTION_DO_GREAT_GENERAL_POINTS", true, false) \
	X(TRAIT_TURNS, "iTraitTurns", "TXT_KEY_ACTION_DO_TRAIT_TURNS", true, false) \
	X(GREAT_PEOPLE_POINTS, "iGreatPeoplePoints", "TXT_KEY_ACTION_DO_GREAT_PEOPLE_POINTS", true, true) \
	X(POPULATION, "iPopulation", "TXT_KEY_ACTION_DO_POPULATION", false, true) \
	X(PRODUCTION, "iProduction", "TXT_KEY_ACTION_DO_PRODUCTION", true, true) \
	X(FOOD, "iFood", "TXT_KEY_ACTION_DO_FOOD", true, true) \
	X(CULTURE, "iCulture", "TXT_KEY_ACTION_DO_CULTURE", true, true) \
	X(HAPPY_TURNS, "iHappyTurns", "TXT_KEY_ACTION_DO_HAPPY_TURNS", true, true) \
	X(ANGER_TURNS, "iAngerTurns", "TXT_KEY_ACTION_DO_ANGER_TURNS", true, true) \
	X(NUM_UNITS, "iNumUnits", "TXT_KEY_ACTION_DO_UNITS", false, true) \
	X(MISSIONARIES, "iMissionaries", "TXT_KEY_ACTION_DO_MISSIONARIES", false, true) \
	X(EXECUTIVES, "iExecutives", "TXT_KEY_ACTION_DO_EXECUTIVES", false, true)

enum ActionEffectTypes
{
#define ACTION_EFFECT_ENUM(eName, szTag, szTextKey, bScaled, bCity) ACTION_EFFECT_##eName,
	ACTION_EFFECT_LIST(ACTION_EFFECT_ENUM)
#undef ACTION_EFFECT_ENUM

	NUM_ACTION_EFFECT_TYPES
};

struct ActionEffectInfo
{
	const char* szTag;
	const char* szTextKey;
	bool bScaled;
	bool bCity;
};

static const ActionEffectInfo g_aActionEffects[NUM_ACTION_EFFECT_TYPES] =
{
#define ACTION_EFFECT_INFO(eName, szTag, szTextKey, bScaled, bCity) { szTag, szTextKey, bScaled, bCity },
	ACTION_EFFECT_LIST(ACTION_EFFECT_INFO)
#undef ACTION_EFFECT_INFO
};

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

struct CvAction
{
	// When
	CvString szWhen;
	int iEvent;				// in g_aActionEvents, -1 when the Action cannot run (a mistake in the XML)
	bool bHidden;			// no line in the help

	// If
	ActionTypeList aLists[NUM_ACTION_LISTS];
	int aiFlags[NUM_ACTION_FLAGS];		// -1 when not set
	ConditionalFreeTrait kPlayerCondition;
	std::vector<CvString> aszPlayerConditionTypes;
	CityCondition kCityCondition;		// the city of the event, or the capital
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
	ActionTypeList kTraits;
	ActionTypeList kBuildingClasses;
	ActionTypeList kUnitClasses;
	ActionTypeList kGreatPersonClass;	// of iGreatPeoplePoints: one unit class or none
	CvString szPython;
	CvString szPythonText;	// a text key for the help
	CvString szMessage;		// a text key, empty for the standard message, NONE for no message

	CvAction() : iEvent(-1), bHidden(false), iChance(0), iEveryTurns(0), iEveryTimes(0), iMaxTimes(0), bOncePerTurn(false), eTarget(ACTION_TARGET_EVENT), iSpeedScale(-1)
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
	}

	const ActionEventInfo& getEvent() const { return g_aActionEvents[iEvent]; }
	bool isRecorded() const { return (iEveryTimes > 1 || iMaxTimes > 0 || bOncePerTurn); }	// the player needs a CvActionRecord
};

// What happened: the arguments of the hook by their meaning
struct CvActionEvent
{
	CvCity* pCity;
	PlayerTypes eOpponent;
	int aiValues[NUM_ACTION_ARG_TYPES];		// -1 when the event does not have it. Buildings and units by their class
};

// --- Helpers

static int findActionEvent(const char* szWhen)
{
	int iI;

	// The names of the hooks of the promotions
	if (strcmp(szWhen, "OnCombatWin") == 0)
	{
		szWhen = "OnCombatWon";
	}
	else if (strcmp(szWhen, "OnCombatLoss") == 0)
	{
		szWhen = "OnCombatLost";
	}

	for (iI = 0; iI < NUM_ACTION_EVENTS; iI++)
	{
		if (strcmp(szWhen, g_aActionEvents[iI].szWhen) == 0)
		{
			return iI;
		}
	}

	return -1;
}

// The event has the argument. ACTION_ARG_PLAYER: another player, however the event gives it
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
		if (eArg == ACTION_ARG_PLAYER && (eEventArg == ACTION_ARG_TEAM || eEventArg == ACTION_ARG_ENEMY || eEventArg == ACTION_ARG_FOREIGN_CITY))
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
	case ACTION_INFO_PROMOTION:
		return GC.getNumPromotionInfos();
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
	case ACTION_INFO_PROMOTION:
		return GC.getPromotionInfo((PromotionTypes)iType);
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
	kAction.kPlayerCondition.readConditions(pXML, kAction.aszPlayerConditionTypes);
	kAction.kCityCondition.read(pXML);
	pXML->GetChildXmlValByName(&kAction.iChance, "iChance");
	pXML->GetChildXmlValByName(&kAction.iEveryTurns, "iEveryTurns");
	pXML->GetChildXmlValByName(&kAction.iEveryTimes, "iEveryTimes");
	pXML->GetChildXmlValByName(&kAction.iMaxTimes, "iMaxTimes");
	pXML->GetChildXmlValByName(&kAction.bOncePerTurn, "bOncePerTurn");

	gDLL->getXMLIFace()->SetToParent(pXML->GetXML());
}

static void readActionDo(CvXMLLoadUtility* pXML, CvAction& kAction)
{
	CvString szTextVal;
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
	readTypeList(pXML, "FreeTraits", kAction.kTraits.aszTypes);
	readTypeList(pXML, "BuildingClasses", kAction.kBuildingClasses.aszTypes);
	readTypeList(pXML, "UnitClasses", kAction.kUnitClasses.aszTypes);
	pXML->GetChildXmlValByName(szTextVal, "GreatPersonClassType");
	if (!szTextVal.empty() && szTextVal != "NONE")
	{
		kAction.kGreatPersonClass.aszTypes.push_back(szTextVal);
	}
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
				pXML->GetChildXmlValByName(&pAction->bHidden, "bHidden");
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

// What the event does not have, and effects that miss something. The Action does not run then
static bool checkAction(const char* szOwner, const CvAction& kAction)
{
	const ActionEventInfo& kEvent = kAction.getEvent();
	bool bValid = true;
	bool bEffect = false;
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

	for (iI = 0; iI < NUM_ACTION_EFFECT_TYPES; iI++)
	{
		bEffect = (bEffect || kAction.aiEffects[iI] != 0);
	}
	// A message alone is fine
	if (!bEffect && !kAction.kTraits.isSet() && !kAction.kBuildingClasses.isSet() && kAction.szPython.empty() && (kAction.szMessage.empty() || kAction.szMessage == "NONE"))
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

		kAction.iEvent = findActionEvent(kAction.szWhen.GetCString());
		if (kAction.iEvent == -1)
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
		kAction.kPlayerCondition.resolveConditions(kAction.aszPlayerConditionTypes, 0, CvString::format("Actions of %s", szOwner).GetCString());
		// PyCondition gets the trait of the Action as eTrait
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
			kAction.iEvent = -1;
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
	return ((m_apActions[i]->iEvent != -1) ? m_apActions[i]->getEvent().szWhen : "");
}

const char* CvActionList::getPython(int i) const
{
	FAssertMsg(i >= 0 && i < getNumActions(), "Index out of bounds");
	return m_apActions[i]->szPython.GetCString();
}

const char* CvActionList::getPyCondition(int i) const
{
	FAssertMsg(i >= 0 && i < getNumActions(), "Index out of bounds");
	return m_apActions[i]->kPlayerCondition.szPyCondition.GetCString();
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
	if (kAction.kBuildingClasses.isSet())
	{
		szNames = getActionTypeNames(kAction.kBuildingClasses, ACTION_INFO_BUILDING_CLASS, "TXT_KEY_CONDITION_SEPARATOR", bLink);
		appendActionText(szList, gDLL->getText("TXT_KEY_ACTION_DO_BUILDINGS", szNames.GetCString()));
	}
	if (!kAction.szPython.empty() && !kAction.szPythonText.empty())
	{
		appendActionText(szList, gDLL->getText(kAction.szPythonText.GetCString()));
	}

	return szList;
}

// A city gets an effect
static bool isActionCityEffect(const CvAction& kAction)
{
	int iI;

	for (iI = 0; iI < NUM_ACTION_EFFECT_TYPES; iI++)
	{
		if (g_aActionEffects[iI].bCity && kAction.aiEffects[iI] != 0)
		{
			return true;
		}
	}

	return kAction.kBuildingClasses.isSet();
}

// The conditions as a list: "Capital, at war, 20% chance"
static CvWString getActionConditionText(const CvAction& kAction, bool bShowRecord)
{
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
	if (!kAction.kCityCondition.isEmpty())
	{
		appendActionText(szList, getCityConditionNames(kAction.kCityCondition));
	}
	szText = getConditionalFreeTraitConditions(kAction.kPlayerCondition, bShowRecord, GC.getGameINLINE().getActivePlayer(), NO_CIVIC);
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
		appendActionText(szList, gDLL->getText("TXT_KEY_ACTION_IF_EVERY_TIMES", kAction.iEveryTimes));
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
		appendActionText(szList, gDLL->getText("TXT_KEY_ACTION_IF_MAX_TIMES", kAction.iMaxTimes));
	}

	return szList;
}

// "When you build Granary or Aqueduct"
static CvWString getActionWhenText(const CvAction& kAction)
{
	const ActionEventInfo& kEvent = kAction.getEvent();
	CvWString szObject;
	int iI;

	if (kEvent.eObject == NO_ACTION_ARG)
	{
		return gDLL->getText(kEvent.szTextKey);
	}

	szObject = gDLL->getText(kEvent.szAnyKey);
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

	if (kAction.bHidden || kAction.iEvent == -1)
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
	szConditions = getActionConditionText(kAction, bShowRecord);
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
	const CvUnit* pUnit;
	int iI;

	kEvent.pCity = NULL;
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
			pUnit = kArgs.getUnit(iI);
			iValue = ((pUnit != NULL) ? (int)pUnit->getUnitClassType() : -1);
			break;
		case ACTION_ARG_ENEMY:
			pUnit = kArgs.getUnit(iI);
			if (pUnit != NULL)
			{
				kEvent.eOpponent = pUnit->getOwnerINLINE();
			}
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

	// bBarbarian is about the other player
	kEvent.aiValues[ACTION_ARG_PLAYER] = ((kEvent.eOpponent != NO_PLAYER && GET_PLAYER(kEvent.eOpponent).isBarbarian()) ? 1 : 0);
}

// Everything of If but the counts and the chance
static bool isActionConditionMet(const CvPlayer& kPlayer, const CvAction& kAction, const CvActionEvent& kEvent)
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

	if (kAction.iEveryTurns > 1 && GC.getGameINLINE().getGameTurn() % kAction.iEveryTurns != 0)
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

	// Last, as PyCondition is the slowest
	return kPlayer.isConditionalFreeTraitActive(kAction.kPlayerCondition);
}

// The record of an Action (see CvActions.h), made when there is none
CvActionRecord& CvPlayer::getActionRecord(int iOwner, int iInfo, int iAction)
{
	CvActionRecord kRecord;
	int iI;

	for (iI = 0; iI < (int)m_aActionRecords.size(); iI++)
	{
		if (m_aActionRecords[iI].iOwner == iOwner && m_aActionRecords[iI].iInfo == iInfo && m_aActionRecords[iI].iAction == iAction)
		{
			return m_aActionRecords[iI];
		}
	}

	kRecord.iOwner = iOwner;
	kRecord.iInfo = iInfo;
	kRecord.iAction = iAction;
	kRecord.iMet = 0;
	kRecord.iDone = 0;
	kRecord.iLastTurn = -1;
	m_aActionRecords.push_back(kRecord);
	return m_aActionRecords.back();
}

// The counts and the chance. Called when all the other conditions hold, so the random number is drawn the same way on every computer
static bool isActionCountMet(CvPlayer& kPlayer, const CvAction& kAction, int iOwner, int iInfo, int iAction)
{
	CvActionRecord* pRecord = (kAction.isRecorded() ? &kPlayer.getActionRecord(iOwner, iInfo, iAction) : NULL);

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
}

// Units in the city, or at the starting plot of a player without a city. A ship needs a coastal city
static void createActionUnits(CvPlayer& kPlayer, const CvCity* pCity, int iUnit, int iNum)
{
	const CvPlot* pPlot = ((pCity != NULL) ? pCity->plot() : kPlayer.getStartingPlot());
	int iI;

	if (iUnit == NO_UNIT || pPlot == NULL)
	{
		return;
	}

	const CvUnitInfo& kUnit = GC.getUnitInfo((UnitTypes)iUnit);
	if (kUnit.getDomainType() == DOMAIN_SEA && pCity != NULL && !pCity->isCoastal(kUnit.getMinAreaSize()))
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

// The units of Do in the city (NULL for a player without a city)
static void doUnitEffects(CvPlayer& kPlayer, const CvCity* pCity, const CvAction& kAction, const CvActionEvent& kEvent)
{
	int iReligion = kEvent.aiValues[ACTION_ARG_RELIGION];
	int iI;

	for (iI = 0; iI < (int)kAction.kUnitClasses.aiTypes.size(); iI++)
	{
		createActionUnits(kPlayer, pCity, kPlayer.getCivilizationUnit(kAction.kUnitClasses.aiTypes[iI]), getActionEffect(kAction, ACTION_EFFECT_NUM_UNITS));
	}
	if (kAction.aiEffects[ACTION_EFFECT_MISSIONARIES] != 0)
	{
		// The religion of the event, else the state religion
		iReligion = ((iReligion != NO_RELIGION) ? iReligion : (int)kPlayer.getStateReligion());
		createActionUnits(kPlayer, pCity, getActionSpreadUnit(kPlayer, iReligion, NO_CORPORATION), kAction.aiEffects[ACTION_EFFECT_MISSIONARIES]);
	}
	if (kAction.aiEffects[ACTION_EFFECT_EXECUTIVES] != 0)
	{
		createActionUnits(kPlayer, pCity, getActionSpreadUnit(kPlayer, NO_RELIGION, kEvent.aiValues[ACTION_ARG_CORPORATION]), kAction.aiEffects[ACTION_EFFECT_EXECUTIVES]);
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

	// Not every turn
	if (szEffects.empty() || ((strcmp(szWhen, "OnBeginTurn") == 0 || strcmp(szWhen, "OnEndTurn") == 0) && kAction.iEveryTurns <= 1 && kAction.iChance <= 0 && !kAction.isRecorded()))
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

static void doActionEffects(CvPlayer& kPlayer, const CvAction& kAction, const CvActionEvent& kEvent, const wchar* szOwner)
{
	PlayerTypes eTarget = ((kAction.eTarget == ACTION_TARGET_OPPONENT) ? kEvent.eOpponent : kPlayer.getID());
	std::vector<IDInfo> aCities;
	CvCity* pCity = NULL;
	int iLoop;
	int iI;

	// The opponent may be the barbarians, or just eliminated
	if (eTarget == NO_PLAYER || (eTarget != kPlayer.getID() && (GET_PLAYER(eTarget).isBarbarian() || !GET_PLAYER(eTarget).isAlive())))
	{
		return;
	}

	CvPlayer& kTarget = GET_PLAYER(eTarget);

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
				doUnitEffects(kTarget, pTargetCity, kAction, kEvent);
			}
		}
	}
	else
	{
		if (pCity != NULL)
		{
			doCityEffects(kTarget, pCity, kAction);
		}
		doUnitEffects(kTarget, pCity, kAction, kEvent);
	}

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

void CvActionList::doActions(CvPlayer& kPlayer, ActionOwnerTypes eOwner, int iInfo, const char* szWhen, const CvTraitHookArgs& kArgs) const
{
	CvActionEvent kEvent;
	IDInfo kCityID;
	int iEvent;
	int iI;

	if (m_apActions.empty())
	{
		return;
	}

	iEvent = findActionEvent(szWhen);
	if (iEvent == -1)
	{
		FAssertMsg(false, "An event without its line in g_aActionEvents");
		return;
	}

	fillActionEvent(kEvent, g_aActionEvents[iEvent], kPlayer, kArgs);
	if (kEvent.pCity != NULL)
	{
		kCityID = kEvent.pCity->getIDInfo();
	}

	for (iI = 0; iI < (int)m_apActions.size(); iI++)
	{
		const CvAction& kAction = *m_apActions[iI];

		if (kAction.iEvent != iEvent || isActionRunning(&kAction, kPlayer.getID()))
		{
			continue;
		}

		// The Python of the Action before may have removed the city or given it away
		if (kEvent.pCity != NULL && getCity(kCityID) != kEvent.pCity)
		{
			return;
		}

		g_apRunningActions[g_iNumRunningActions] = &kAction;
		g_aeRunningPlayers[g_iNumRunningActions] = kPlayer.getID();
		g_iNumRunningActions++;

		if (isActionConditionMet(kPlayer, kAction, kEvent) && isActionCountMet(kPlayer, kAction, eOwner, iInfo, iI))
		{
			doActionEffects(kPlayer, kAction, kEvent, GC.getTraitInfo((TraitTypes)iInfo).getDescription());

			if (!kAction.szPython.empty())
			{
				kPlayer.evalTraitPython((TraitTypes)iInfo, kAction.getEvent().szWhen, kAction.szPython.GetCString(), kArgs);
			}
		}

		g_iNumRunningActions--;
	}
}
