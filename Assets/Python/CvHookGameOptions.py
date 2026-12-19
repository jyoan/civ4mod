## Sid Meier's Civilization 4
## CvHookGameOptions.py (added by Trait Workshop)
##
## Game options turned on by a trait (forceGameOption)
##
## Split from CvHookUtils.py, which imports everything here (so the expressions of the XML can still call these functions,
## and the popup callbacks are still found in CvTraitInterface).
## Do not import this file directly: import CvHookUtils, which imports this file at its end (a direct import first would leave
## the names of CvHookUtils.py that need this file undefined).

from CvPythonExtensions import *
from CvHookUtils import *

gc = CyGlobalContext()

## Game options turned on by a trait (forceGameOption)

# The game options that forceGameOption turns on. The game checks them each time they matter, so they work when they are
# turned on at the start of the game (PyOnGameStart). ONE_CITY_CHALLENGE works only for the human players, as always
# (bOneCityChallenge of the traits makes one player, AI or human, play it).
# ALWAYS_WAR and ALWAYS_WAR_AI declare the wars when the teams meet (the wars of CvGame::initDiplomacy are already past).
FORCEABLE_GAME_OPTIONS = [
	'GAMEOPTION_NO_CITY_RAZING',
	'GAMEOPTION_NO_CITY_FLIPPING',
	'GAMEOPTION_FLIPPING_AFTER_CONQUEST',
	'GAMEOPTION_NO_BARBARIANS',
	'GAMEOPTION_RAGING_BARBARIANS',
	'GAMEOPTION_AGGRESSIVE_AI',
	'GAMEOPTION_PICK_RELIGION',
	'GAMEOPTION_NO_TECH_TRADING',
	'GAMEOPTION_NO_TECH_BROKERING',
	'GAMEOPTION_PERMANENT_ALLIANCES',
	'GAMEOPTION_ALWAYS_WAR',
	'GAMEOPTION_ALWAYS_PEACE',
	'GAMEOPTION_ONE_CITY_CHALLENGE',
	'GAMEOPTION_NO_CHANGING_WAR_PEACE',
	'GAMEOPTION_COMPLETE_KILLS',
	'GAMEOPTION_NO_VASSAL_STATES',
	'GAMEOPTION_NO_EVENTS',
	'GAMEOPTION_NO_ESPIONAGE',
	'GAMEOPTION_MULTIPLE_PRODUCTION',
	'GAMEOPTION_ALWAYS_WAR_AI',
]

# The game options used only before PyOnGameStart (the map, the leaders, the starting units, the loading of a save):
# turning them on does nothing, so forceGameOption refuses them
UNFORCEABLE_GAME_OPTIONS = [
	'GAMEOPTION_ADVANCED_START',
	'GAMEOPTION_LEAD_ANY_CIV',
	'GAMEOPTION_RANDOM_PERSONALITIES',
	'GAMEOPTION_NEW_RANDOM_SEED',
	'GAMEOPTION_LOCK_MODS',
	'GAMEOPTION_NO_GOODY_HUTS',
	# The trait options: the traits the players start with are processed before PyOnGameStart, so changing them later would
	# leave those effects behind
	'GAMEOPTION_NO_CIV_TRAITS',
	'GAMEOPTION_NO_LEADER_TRAITS',
]

# The pairs of game options that contradict each other. forceGameOption does not turn on one of them while the other is
# on: the options chosen for the game win, then the trait whose hook runs first. These lists are written by hand, as
# nothing can tell from the code whether two options contradict: when a game option is added (CIV4GameOptionInfos.xml
# and GameOptionTypes), read where the DLL and the Python check it, put it in FORCEABLE_GAME_OPTIONS or
# UNFORCEABLE_GAME_OPTIONS and add its pairs here. An option in neither list is refused.
CONFLICTING_GAME_OPTIONS = [
	('GAMEOPTION_NO_BARBARIANS', 'GAMEOPTION_RAGING_BARBARIANS'),
	('GAMEOPTION_ALWAYS_WAR', 'GAMEOPTION_ALWAYS_PEACE'),
	('GAMEOPTION_ALWAYS_WAR_AI', 'GAMEOPTION_ALWAYS_PEACE'),
	('GAMEOPTION_ALWAYS_WAR', 'GAMEOPTION_PERMANENT_ALLIANCES'),
	('GAMEOPTION_NO_CITY_FLIPPING', 'GAMEOPTION_FLIPPING_AFTER_CONQUEST'),
	('GAMEOPTION_ONE_CITY_CHALLENGE', 'GAMEOPTION_NO_CITY_RAZING'),
]

def gameOptionName(szOption):
	"The name of a game option for messages (the type itself if there is no such option)"
	eOption = gc.getInfoTypeForString(szOption)
	if eOption < 0:
		return szOption
	return gc.getGameOptionInfo(eOption).getDescription()

def notifyGameOption(pPlayer, eTrait, szKey, tArgs, szColor):
	"The message of forceGameOption, in the event log and in a popup, to every human player as a game option is for the whole game: %s1 the leader, %s2 the trait, then tArgs"
	szLeader = gc.getLeaderHeadInfo(pPlayer.getLeaderType()).getDescription()
	szText = CyTranslator().getText(szKey, (szLeader, gc.getTraitInfo(eTrait).getDescription()) + tArgs)
	for iPlayer in range(gc.getMAX_CIV_PLAYERS()):
		pHuman = gc.getPlayer(iPlayer)
		if pHuman.isAlive() and pHuman.isHuman():
			CyInterface().addMessage(iPlayer, True, gc.getEVENT_MESSAGE_TIME(), szText, "", InterfaceMessageTypes.MESSAGE_TYPE_MAJOR_EVENT, None, gc.getInfoTypeForString(szColor), -1, -1, False, False)
			# The messages of PyOnGameStart only go to the event log (the screen is not shown yet): also a popup with OK
			pPopupInfo = CyPopupInfo()
			pPopupInfo.setButtonPopupType(ButtonPopupTypes.BUTTONPOPUP_TEXT)
			pPopupInfo.setText(szText)
			pPopupInfo.addPopup(iPlayer)

def forceGameOption(pPlayer, eTrait, szOption):
	"""Turns on a game option for the whole game (all the players, not only this one), e.g.
	<PyOnGameStart>forceGameOption(pPlayer, eTrait, 'GAMEOPTION_RAGING_BARBARIANS')</PyOnGameStart>. The option stays on
	(it is saved with the game) even if the player loses the trait. Every human player gets a message: the option is
	turned on, or it was already on, or it is not turned on because an option that contradicts it is on
	(CONFLICTING_GAME_OPTIONS), or because it does nothing after the start of the game or has not been checked
	(FORCEABLE_GAME_OPTIONS). Returns True if the option is on afterwards"""
	if isinstance(eTrait, str):
		eTrait = gc.getInfoTypeForString(eTrait)
	eOption = gc.getInfoTypeForString(szOption)
	if eOption < 0 or szOption not in FORCEABLE_GAME_OPTIONS:
		if szOption in UNFORCEABLE_GAME_OPTIONS:
			notifyGameOption(pPlayer, eTrait, 'TXT_KEY_HOOK_GAME_OPTION_INEFFECTIVE', (gameOptionName(szOption), ), 'COLOR_RED')
		else:
			notifyGameOption(pPlayer, eTrait, 'TXT_KEY_HOOK_GAME_OPTION_UNCHECKED', (gameOptionName(szOption), ), 'COLOR_RED')
		return False
	pGame = CyGame()
	if pGame.isOption(eOption):
		notifyGameOption(pPlayer, eTrait, 'TXT_KEY_HOOK_GAME_OPTION_ALREADY_ON', (gameOptionName(szOption), ), 'COLOR_WHITE')
		return True
	for (szOption1, szOption2) in CONFLICTING_GAME_OPTIONS:
		if szOption == szOption1:
			szOther = szOption2
		elif szOption == szOption2:
			szOther = szOption1
		else:
			continue
		eOther = gc.getInfoTypeForString(szOther)
		if eOther >= 0 and pGame.isOption(eOther):
			notifyGameOption(pPlayer, eTrait, 'TXT_KEY_HOOK_GAME_OPTION_CONFLICT', (gameOptionName(szOption), gameOptionName(szOther)), 'COLOR_RED')
			return False
	pGame.setOption(eOption, True)
	notifyGameOption(pPlayer, eTrait, 'TXT_KEY_HOOK_GAME_OPTION_ON', (gameOptionName(szOption), ), 'COLOR_GREEN')
	return True
