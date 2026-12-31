## Sid Meier's Civilization 4
## CvTraitInterface.py (added by Trait Workshop)
##
## The DLL calls onTraitHook below for the Python hooks of the traits (Assets/XML/Civilizations/CIV4TraitInfos.xml).
## A hook is a Python expression evaluated here, for each player that has the trait (traits given by civics, buildings
## and techs with FreeTraits count too). The names an expression can use:
##   PyOnGameStart     pPlayer (CyPlayer), eTrait: once at the start of the game, after the starting gold and units
##                     (not in scenarios, which do not give the starting items)
##   PyOnBeginTurn     pPlayer, eTrait: at the start of each turn of the player (with onBeginPlayerTurn of CvEventManager)
##   PyOnCityFounded   pPlayer, eTrait, pCity (CyCity): after the player founds the city
##   PyOnCityAcquired  pPlayer, eTrait, pCity, iOldOwner, bConquest, bTrade (1 or 0): after the player acquires the city
##                     by conquest, trade or culture. A conquered city can still be razed afterwards.
##   PyOnCorporationFounded  pPlayer, eTrait, pCity (the headquarters), eCorporation: after the player founds the
##                     corporation, e.g. createExecutives(pPlayer, eCorporation, 3, pCity)
##   PyOnCityLost      pPlayer, eTrait, pCity (now of the new owner), iNewOwner, bConquest, bTrade (1 or 0), iPopulation,
##                     iCultureLevel (the population and the culture level before the city was lost): after the player
##                     loses the city by conquest, trade or culture. A conquered city is razed, if it is, only afterwards,
##                     so this is also the hook for a razed city, e.g.
##                     bConquest and createPartisans(pPlayer, pCity, 2 + iPopulation, iCultureLevel)
##   PyOnBuildingBuilt pPlayer, eTrait, pCity, eBuilding: after a city of the player completes the building by production
##                     (the same buildings as PyOnBuilt of CIV4BuildingInfos.xml: not the free ones), e.g.
##                     isBuildingClassIn(eBuilding, ['BUILDINGCLASS_GRANARY']) and pCity.changePopulation(1)
##   PyOnReligionFounded  pPlayer, eTrait, pCity (the holy city), eReligion: after the player founds the religion (after
##                     the free missionary of the religion, if any), e.g. createMissionaries(pPlayer, eReligion, 2, pCity)
##   PyOnGained        pPlayer, eTrait: when the player gains this trait during the game (conditions of
##                     ConditionalFreeTraits, FreeTraits of civics, buildings and techs, temporary traits, Python).
##                     Not for the traits the player has when the game starts
##   PyOnLost          pPlayer, eTrait: when the player loses this trait (the player no longer has it)
##   PyOnTechAcquired  pPlayer, eTrait, eTech, bFirst (1 if the team of the player is the first to have it): after the team
##                     gets the tech, however it got it (research, trade, goody hut, espionage, Python). Not for the techs
##                     of the start of the game, e.g. bFirst and gainGold(pPlayer, 50)
##   PyOnGreatPersonBorn  pPlayer, eTrait, pUnit (CyUnit), pCity: after a great person of the player is born. A great
##                     general from combat has no city (pCity.isNone()), e.g.
##                     isUnitClassIn(pUnit, ['UNITCLASS_GREAT_GENERAL']) and gainTraitForTurns(pPlayer, 'TRAIT_X', 5)
##   PyOnGoldenAgeStart / PyOnGoldenAgeEnd  pPlayer, eTrait: when a golden age of the player starts / ends (not when a
##                     golden age only gets longer)
##   PyOnWarDeclared   pPlayer, eTrait, iOtherTeam, bAggressor (1 if the team of the player declared the war): after a war
##                     between the teams starts. A defensive pact or a vassal that joins a war declares it too
##   PyOnPeaceMade     pPlayer, eTrait, iOtherTeam: after the teams make peace
##   PyOnEraChanged    pPlayer, eTrait, eEra, iOldEra: after the player enters a new era (it can skip eras when it gets
##                     a tech of a later era). Not for the era of the start of the game
##   PyOnFirstContact  pPlayer, eTrait, iOtherTeam: after the team of the player meets another team (by units or a
##                     contact trade; not the barbarians)
##   PyOnProjectBuilt  pPlayer, eTrait, pCity, eProject: after a city of the player completes the project
##   PyOnVassalGained  pPlayer, eTrait, iVassalTeam, bCapitulated (1 if the vassal surrendered): after a team becomes a
##                     vassal of the team of the player
##   PyOnReligionSpread  pPlayer, eTrait, pCity, eReligion: after a religion spreads to a city of the player (natural
##                     spread, missionaries, the holy city, events). Not for the religions a city keeps when it changes hands
##   PyOnCivicChanged  pPlayer, eTrait, eCivic, iOldCivic: after the player changes the civic of a slot, once per slot
##                     (eCivic or iOldCivic is -1 for an empty extra slot of CivicOptionExtraSlots)
##   PyOnCircumnavigated  pPlayer, eTrait, iOrder (1 if the team of the player is the first to circumnavigate the globe,
##                     2 if the second...): after the team circumnavigates the globe (the first team has its bonus moves
##                     of the ships by then; a later team gets nothing else), e.g. iOrder == 1 and startGoldenAge(pPlayer),
##                     iOrder > 1 and gainCircumnavigationMoves(pPlayer)
##   PyOnFarthestVoyage  pPlayer, eTrait, pUnit (the ship), pPlot, iPercent, iOldPercent: after a ship of the player gets
##                     farther from the capital than any ship before. iPercent: the distance in % of the largest distance on
##                     the map, iOldPercent: the record before, e.g. iOldPercent < 25 <= iPercent and startGoldenAge(pPlayer)
##   PyOnTimeZones       pPlayer, eTrait, iZones, iOldZones: when the player has cities in more time zones (TimeZones of the
##                     traits) than ever before. iZones: how many zones, iOldZones: the record before, e.g.
##                     iOldZones < 12 <= iZones and startGoldenAge(pPlayer)
##   PyOnTurnStart       pPlayer, eTrait: at the start of the turn of the player, when the units can move again and before they
##                     do (PyOnBeginTurn is called at the end of the turn, with the income of the cities), e.g.
##                     summonAtEnemyFleet(pPlayer, eTrait, 'UNITCLASS_X', 3, 2, 3)
##   PyOnOtherCityFounded  pPlayer, eTrait, pCity (CyCity of the founder): after another player (any player alive but this
##                     one, the barbarians too) founds a city, e.g. offerTreatyTerms(pPlayer, eTrait, pCity, 100,
##                     'BUILDINGCLASS_X')
##   PyOnPlayerEliminated  pPlayer, eTrait, iEliminatedPlayer: after a player whose last city this player conquered is
##                     eliminated (not when the last city was razed by someone else or lost by culture), e.g.
##                     startGoldenAge(pPlayer)
##   PyOnImprovementChanged  pPlayer, eTrait, pPlot (CyPlot), eOld, eNew (improvement types, -1 for none): after the
##                     improvement of a plot of the player changes (built by workers, upgraded like a cottage, pillaged,
##                     events), e.g. replacing a farm by a workshop:
##                     gainProduction(pPlot.getWorkingCity(), improvementReplacedValue(eOld, eNew, 'IMPROVEMENT_WORKSHOP',
##                     {'IMPROVEMENT_FARM': scaleBySpeed(30, 'Train')}))
##   PyOnLastReligionClaimed  pPlayer, eTrait, pCity (the holy city), eReligion: after the player founds a religion by
##                     bClaimLastReligion (after PyOnReligionFounded), e.g.
##                     createUnits(pPlayer, 'UNITCLASS_PROPHET', 1, pCity.plot())
##   PyOnOtherReligionFounded  pPlayer, eTrait, pCity (the holy city, of the founder), eReligion, iFounder: after another
##                     player alive founds the religion (after its own PyOnReligionFounded and after bOtherReligionsToCapital
##                     spread it to our capital), e.g. createMissionaries(pPlayer, eReligion, 1, pPlayer.getCapitalCity())
## Counters: each player has a number per trait for the hooks (CyPlayer.getTraitCounter, saved with the game), e.g.
##   countEvery(pPlayer, eTrait, 3) and gainGold(pPlayer, 100)   (every third time)
## Temporary traits: gainTraitForTurns(pPlayer, 'TRAIT_X', iTurns) gives a trait for some turns, e.g. from a hook.
## To do two things in one hook, write a tuple: (addBuilding(pCity, 'BUILDINGCLASS_WALLS'), gainGold(pPlayer, 10))
## The common functions are in CvHookUtils.py (imported below), e.g.
##   <PyOnGameStart>gainGold(pPlayer, scaleBySpeed(100, 'Train'))</PyOnGameStart>
## The hooks change the game and are called on every computer of a multiplayer game: use CyGame().getSorenRandNum for
## random numbers. Describe the effects in the Help of the trait (the trait text shows it).
## The hooks of buildings, promotions, techs, civics and units are in CvHookInterface.py.
## Many effects need no Python: write them as Actions in the XML (CvActions.cpp of the DLL). Do/Python and If/PyCondition of an
## Action are also evaluated here, with the names of the hook of its event.

from CvPythonExtensions import *
from CvHookUtils import *

gc = CyGlobalContext()

# The names an expression can use after pPlayer and eTrait, in the order the DLL gives them (CvTraitHookArgs in CvPlayer.h),
# for each hook (the tags of TRAIT_PYHOOK_LIST in CvEnums.h). To add a hook, add its line here
HOOK_ARGUMENTS = {
	'PyOnGameStart': (),
	'PyOnBeginTurn': (),
	'PyOnCityFounded': ('pCity',),
	'PyOnCityAcquired': ('pCity', 'iOldOwner', 'bConquest', 'bTrade'),
	'PyOnCorporationFounded': ('pCity', 'eCorporation'),
	'PyOnCityLost': ('pCity', 'iNewOwner', 'bConquest', 'bTrade', 'iPopulation', 'iCultureLevel'),
	'PyOnBuildingBuilt': ('pCity', 'eBuilding'),
	'PyOnReligionFounded': ('pCity', 'eReligion'),
	'PyOnGained': (),
	'PyOnLost': (),
	'PyOnTechAcquired': ('eTech', 'bFirst'),
	'PyOnGreatPersonBorn': ('pUnit', 'pCity'),
	'PyOnGoldenAgeStart': (),
	'PyOnGoldenAgeEnd': (),
	'PyOnWarDeclared': ('iOtherTeam', 'bAggressor', 'bDefensivePact'),
	'PyOnPeaceMade': ('iOtherTeam',),
	'PyOnEraChanged': ('eEra', 'iOldEra'),
	'PyOnFirstContact': ('iOtherTeam',),
	'PyOnProjectBuilt': ('pCity', 'eProject'),
	'PyOnVassalGained': ('iVassalTeam', 'bCapitulated'),
	'PyOnReligionSpread': ('pCity', 'eReligion'),
	'PyOnCivicChanged': ('eCivic', 'iOldCivic'),
	'PyOnCircumnavigated': ('iOrder',),
	'PyOnOtherCityFounded': ('pCity',),
	'PyOnPlayerEliminated': ('iEliminatedPlayer',),
	'PyOnImprovementChanged': ('pPlot', 'eOld', 'eNew'),
	'PyOnLastReligionClaimed': ('pCity', 'eReligion'),
	'PyOnOtherReligionFounded': ('pCity', 'eReligion', 'iFounder'),
	'PyOnUnitBuilt': ('pCity', 'pUnit'),
	'PyOnUnitKilled': ('pUnit', 'iVictimOwner'),
	'PyOnUnitLost': ('pUnit', 'iKiller'),
	'PyOnUnitPromoted': ('pUnit', 'ePromotion'),
	'PyOnPillage': ('pUnit', 'eImprovement', 'eRoute', 'iPlotOwner'),
	'PyOnPillaged': ('pPlot', 'eImprovement', 'eRoute', 'iPillager'),
	'PyOnCombatWon': ('pUnit', 'pEnemy', 'bAttacker'),
	'PyOnCombatLost': ('pUnit', 'pEnemy', 'bAttacker'),
	'PyOnCityRazed': ('pCity', 'iPreviousOwner'),
	'PyOnCityLiberated': ('pCity', 'iNewOwner', 'bConquest'),
	'PyOnCityGrowth': ('pCity',),
	'PyOnCultureExpansion': ('pCity', 'iCultureLevel'),
	'PyOnCityHurry': ('pCity', 'eHurry'),
	'PyOnVassalLost': ('iVassalTeam',),
	'PyOnBecameVassal': ('iMasterTeam', 'bCapitulated'),
	'PyOnFreedFromMaster': ('iMasterTeam',),
	'PyOnStateReligionChanged': ('eReligion', 'iOldReligion'),
	'PyOnAnarchyStart': (),
	'PyOnAnarchyEnd': (),
	'PyOnEndTurn': (),
	'PyOnGoodyReceived': ('pPlot', 'eGoody'),
	'PyOnOtherWonderBuilt': ('pCity', 'eBuilding', 'iBuilder'),
	'PyOnCorporationSpread': ('pCity', 'eCorporation'),
	'PyOnFarthestVoyage': ('pUnit', 'pPlot', 'iPercent', 'iOldPercent'),
	'PyOnTimeZones': ('iZones', 'iOldZones'),
	'PyOnTurnStart': (),
}

# Called by the DLL (CvPlayer::evalHookPython) for each hook of each trait of the player: the tag of the hook, its
# expression, pPlayer, eTrait and the arguments of the hook. Also for Do/Python of an Action (CvActions.cpp): the tag is then
# the event ('OnCityFounded'), and the expression can use the names of the hook of the event
def onTraitHook(argsList):
	evalTraitHook(argsList, False)

# The same for If/PyCondition of an Action: 1 when it is true, else 0
def isTraitHookTrue(argsList):
	if evalTraitHook(argsList, True):
		return 1
	return 0

def evalTraitHook(argsList, bCondition):
	szTag = argsList[0]
	lszNames = ('pPlayer', 'eTrait') + HOOK_ARGUMENTS[hookTag(szTag)]
	dNames = {}
	for i in range(len(lszNames)):
		dNames[lszNames[i]] = argsList[2 + i]
	return evalHook(gc.getTraitInfo(argsList[3]).getType(), hookPlace(szTag, bCondition), argsList[1], globals(), dNames)
