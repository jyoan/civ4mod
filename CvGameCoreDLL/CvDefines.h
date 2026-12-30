#pragma once

#ifndef CVDEFINES_H
#define CVDEFINES_H

// defines.h

// The following #defines should not be moddable...

#define MOVE_IGNORE_DANGER										(0x00000001)
#define MOVE_SAFE_TERRITORY										(0x00000002)
#define MOVE_NO_ENEMY_TERRITORY								(0x00000004)
#define MOVE_DECLARE_WAR											(0x00000008)
#define MOVE_DIRECT_ATTACK										(0x00000010)
#define MOVE_THROUGH_ENEMY										(0x00000020)
#define MOVE_MAX_MOVES											(0x00000040)

#define RANDPLOT_LAND													(0x00000001)
#define RANDPLOT_UNOWNED											(0x00000002)
#define RANDPLOT_ADJACENT_UNOWNED							(0x00000004)
#define RANDPLOT_ADJACENT_LAND								(0x00000008)
#define RANDPLOT_PASSIBLE											(0x00000010)
#define RANDPLOT_NOT_VISIBLE_TO_CIV						(0x00000020)
#define RANDPLOT_NOT_CITY											(0x00000040)
// The spawn of barbarian units: RANDPLOT_NOT_VISIBLE_TO_CIV without the teams of Barbarian/bSpawnInSight (added by Trait Workshop)
#define RANDPLOT_BARBARIAN_SPAWN							(0x00000080)

#ifdef _USRDLL
#define MAX_CIV_PLAYERS												(18)
#else
#define MAX_CIV_PLAYERS												(CvGlobals::getInstance().getMaxCivPlayers())
#endif

#define MAX_CIV_TEAMS													(MAX_CIV_PLAYERS)
#define MAX_PLAYERS														(MAX_CIV_PLAYERS + 1)

// The ModNetMessage of bChooseGoody: the DLL handles it, Python does not see it (added by Trait Workshop)
#define MOD_NET_MESSAGE_CHOOSE_GOODY								(-20261110)
// The ModNetMessage of bUnsettleGreatPeople of the traits: the DLL handles it, Python does not see it (added by Trait Workshop)
#define MOD_NET_MESSAGE_UNSETTLE_GREAT_PERSON						(-20261125)
// The ModNetMessage of bIgnoreEvents of the traits: the DLL handles it, Python does not see it (added by Trait Workshop)
#define MOD_NET_MESSAGE_IGNORE_EVENT								(-20261126)
// The ModNetMessage of LendLease of the traits: the DLL handles it, Python does not see it (added by Trait Workshop)
#define MOD_NET_MESSAGE_LEND_LEASE									(-20261128)
// The ModNetMessage of GreatPeopleHurry of the traits: the DLL handles it, Python does not see it (added by Trait Workshop)
#define MOD_NET_MESSAGE_HURRY_GREAT_PEOPLE							(-20261129)
// The ModNetMessage of ProductionTransfer of the processes: the DLL handles it, Python does not see it (added by Trait Workshop)
#define MOD_NET_MESSAGE_PRODUCTION_TARGET							(-20261224)
// The ModNetMessage of Conquest/Knowledge of the traits: the DLL handles it, Python does not see it (added by Trait Workshop)
#define MOD_NET_MESSAGE_CONQUEST_TECH								(-20261225)
// The ModNetMessage of Commander of the traits: the DLL handles it, Python does not see it (added by Trait Workshop)
#define MOD_NET_MESSAGE_SPREAD_TACTIC								(-20261230)
// iData1 of WIDGET_GENERAL for the date at the top right of the main interface (CvMainInterface.py writes the same
// number): the help of CvDLLWidgetData::parseHelp (added by Trait Workshop)
#define WIDGET_DATA_INTERFACE_TIME								(-20261124)
#define MAX_TEAMS															(MAX_PLAYERS)

// The most civics of one civic option a player can adopt at the same time: 1 + CivicOptionExtraSlots of the traits, up to
// this (added by Trait Workshop). See CvPlayer::getNumCivicSlots
#define MAX_CIVIC_SLOTS												(3)
#define BARBARIAN_PLAYER											((PlayerTypes)MAX_CIV_PLAYERS)
#define BARBARIAN_TEAM												((TeamTypes)MAX_CIV_TEAMS)

// The longest aqueduct of Water/LongAqueduct of the traits, in plots. AQUEDUCT_PLOT_SEARCH_DIST of CIV4DetailManager.xml must be
// the same number, see CvPlot::getAqueductSourceWeight (added by Trait Workshop)
#define MAX_LONG_AQUEDUCT_RANGE								(4)

// The flag of the saved classes from Trait Workshop 3.0 on: the data of BtS is saved as in BtS and that of the mod in a block
// at the end (CvSaveBlocks.cpp). Smaller flags: the saves of BtS and of Trait Workshop before 3.0 (CvSaveLegacy.cpp). A mod
// that takes in Trait Workshop keeps its own flags instead (added by Trait Workshop)
#define SAVE_FLAG_TRAIT_WORKSHOP_BLOCK						(100)

// Char Count limit for edit boxes
#define PREFERRED_EDIT_CHAR_COUNT							(15)
#define MAX_GAMENAME_CHAR_COUNT								(32)
#define MAX_PLAYERINFO_CHAR_COUNT							(32)
#define MAX_PLAYEREMAIL_CHAR_COUNT						(64)
#define MAX_PASSWORD_CHAR_COUNT								(32)
#define MAX_GSLOGIN_CHAR_COUNT								(17)
#define MAX_GSEMAIL_CHAR_COUNT								(50)
#define MAX_GSPASSWORD_CHAR_COUNT							(30)
#define MAX_CHAT_CHAR_COUNT										(256)
#define MAX_ADDRESS_CHAR_COUNT								(64)

#define INVALID_PLOT_COORD										(-(MAX_INT))	// don't use -1 since that is a valid wrap coordinate
#define DIRECTION_RADIUS											(1)
#define DIRECTION_DIAMETER										((DIRECTION_RADIUS * 2) + 1)
#define CITY_HOME_PLOT												(0)
// City plot radius (changed by Trait Workshop): each city has its own radius (CvCity::getPlotRadius), up to
// CITY_PLOTS_MAX_RADIUS. City plot indexes go ring by ring (0, 1-8, 9-20, 21-36, 37-56), so a city with radius r
// uses the indexes below calculateNumCityPlots(r). The first 21 are the same as in BtS.
// NUM_CITY_PLOTS, CITY_PLOTS_RADIUS and CITY_PLOTS_DIAMETER were removed so that every use had to be revised.
#define CITY_PLOTS_DEFAULT_RADIUS								(2)
#define CITY_PLOTS_MAX_RADIUS									(4)
#define NUM_DEFAULT_CITY_PLOTS									(CITY_PLOTS_DEFAULT_RADIUS * (CITY_PLOTS_DEFAULT_RADIUS + 3) * 2 + 1)
// Saves made before the fourth ring existed have the plots of radius 3
#define NUM_RADIUS_3_CITY_PLOTS									(37)
#define NUM_MAX_CITY_PLOTS										(CITY_PLOTS_MAX_RADIUS * (CITY_PLOTS_MAX_RADIUS + 3) * 2 + 1)
#define CITY_PLOTS_MAX_DIAMETER								((CITY_PLOTS_MAX_RADIUS * 2) + 1)

#define GAME_NAME															("Game")

#define LANDSCAPE_FOW_RESOLUTION							(4)
															
#define Z_ORDER_LAYER													(-0.1f)
#define Z_ORDER_LEVEL													(-0.3f)

#ifdef CYBERFRONT // gamespy: lobby for jp
#define CIV4_GUID															"civ4btsjp"
#define CIV4_PRODUCT_ID												11276
#else
#define CIV4_GUID															"civ4bts"
#define CIV4_PRODUCT_ID												11081
#endif // CYBERFRONT
#define CIV4_NAMESPACE_ID											17
#define CIV4_NAMESPACE_EXT										"-tk"

#define MAP_TRANSFER_EXT											"_t"

#define USER_CHANNEL_PREFIX										"#civ4buser!"

#define SETCOLR																L"<color=%d,%d,%d,%d>"
#define ENDCOLR																L"</color>"
#define NEWLINE																L"\n"
#define SEPARATOR															L"\n-----------------------"
#define TEXT_COLOR(szColor)										((int)(GC.getColorInfo((ColorTypes)GC.getInfoTypeForString(szColor)).getColor().r * 255)), ((int)(GC.getColorInfo((ColorTypes)GC.getInfoTypeForString(szColor)).getColor().g * 255)), ((int)(GC.getColorInfo((ColorTypes)GC.getInfoTypeForString(szColor)).getColor().b * 255)), ((int)(GC.getColorInfo((ColorTypes)GC.getInfoTypeForString(szColor)).getColor().a * 255))

// Version Verification files and folders
#ifdef _DEBUG
#define CIV4_EXE_FILE													".\\Civ4BeyondSword_DEBUG.exe"
#define CIV4_DLL_FILE													".\\Assets\\CvGameCoreDLL_DEBUG.dll"
#else
#define CIV4_EXE_FILE													".\\Civ4BeyondSword.exe"
#define CIV4_DLL_FILE													".\\Assets\\CvGameCoreDLL.dll"
#endif
#define CIV4_SHADERS													".\\Shaders\\FXO"
#define CIV4_ASSETS_PYTHON										".\\Assets\\Python"
#define CIV4_ASSETS_XML												".\\Assets\\XML"

#define MAX_PLAYER_NAME_LEN										(64)
#define MAX_VOTE_CHOICES											(8)
#define VOTE_TIMEOUT													(600000)	// 10 minute vote timeout - temporary

#define ANIMATION_DEFAULT											(1)			// Default idle animation

// python module names
#define PYDebugToolModule			"CvDebugInterface"
#define PYScreensModule				"CvScreensInterface"
#define PYCivModule						"CvAppInterface"
#define PYWorldBuilderModule	"CvWBInterface"
#define PYPopupModule					"CvPopupInterface"
#define PYDiplomacyModule			"CvDiplomacyInterface"
#define PYUnitControlModule		"CvUnitControlInterface"
#define PYTextMgrModule				"CvTextMgrInterface"
#define PYPerfTestModule			"CvPerfTest"
#define PYDebugScriptsModule	"DebugScripts"
#define PYPitBossModule				"PbMain"
#define PYTranslatorModule		"CvTranslator"
#define PYGameModule					"CvGameInterface"
#define PYEventModule					"CvEventInterface"
#define PYRandomEventModule					"CvRandomEventInterface"
#define PYSpellModule					"CvSpellInterface"		// added by Trait Workshop (spells, same as FFH2)
#define PYTraitModule					"CvTraitInterface"		// added by Trait Workshop (Python hooks of traits)
#define PYHookModule					"CvHookInterface"		// added by Trait Workshop (Python hooks of buildings, promotions, techs, civics, units)

#endif	// CVDEFINES_H
