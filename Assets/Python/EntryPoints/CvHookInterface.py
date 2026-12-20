## Sid Meier's Civilization 4
## CvHookInterface.py (added by Trait Workshop)
##
## The DLL calls the functions below for the Python hooks of buildings, promotions, techs, civics, religions, corporations, projects,
## improvements and units, and for
## PyCondition of ConditionalFreeTraits (traits). A hook is a Python expression written in the XML and evaluated here.
## The common functions of CvHookUtils.py (gainGold, createUnits, addPromotion, ...) can be used in it; add new ones there.
## (The hooks of the traits are in CvTraitInterface.py, the spells in CvSpellInterface.py.)
##
## Hook (where)                      Called when                                            Names it can use
## PyOnBuilt (BuildingInfo)          a city completes the building by production            pCity, pPlayer, eBuilding
##                                   (not a free building, an event or Python)
## PyOnBeginTurn (BuildingInfo)      each turn, for each city with the building (not        pCity, pPlayer, eBuilding
##                                   obsolete), before its growth and production
## PyOnCityAcquired (BuildingInfo)   the player gets a city (conquest, trade, culture)       pCity, pPlayer, eBuilding, iOldOwner,
##                                   that has the building (those that stay)                bConquest, bTrade
## PyOnCityLost (BuildingInfo)       the player loses a city that had the building          pCity (of the new owner), pPlayer, eBuilding,
##                                   (also when it is razed)                                iNewOwner, bConquest, bTrade
## PyOnDiscovered (TechInfo)         the team gets the tech (research, trade, hut, ...):    pPlayer, eTech, bFirst
##                                   once for each player of the team. bFirst: 1 when the
##                                   team is the first to have it, else 0 (0 by trade)
## PyOnAdopt (CivicInfo)             the player adopts the civic                            pPlayer, eCivic
## PyOnRevoke (CivicInfo)            the player stops the civic                             pPlayer, eCivic
## PyOnBeginTurn (CivicInfo)         each turn, for each player that has the civic          pPlayer, eCivic
## PyOnFounded (ReligionInfo)        the player founds the religion (its holy city)         pCity, pPlayer, eReligion
## PyOnSpread (ReligionInfo)         the religion spreads to a city (announced: not when    pCity, pPlayer, eReligion
##                                   a city keeps it when it changes hands)
## PyOnFounded (CorporationInfo)     the player founds the corporation (its headquarters)   pCity, pPlayer, eCorporation
## PyOnSpread (CorporationInfo)      the corporation spreads to a city                      pCity, pPlayer, eCorporation
## PyOnBuilt (ProjectInfo)           a city completes the project                           pCity, pPlayer, eProject
## PyOnBuilt (ImprovementInfo)       a unit finishes the improvement                        pUnit, pPlot, pPlayer, eImprovement
## PyOnPillage (ImprovementInfo)     a unit pillages the improvement                        pUnit, pPlot, iPlotOwner (-1: nobody), pPlayer,
##                                                                                            eImprovement
## PyOnPillaged (ImprovementInfo)    a unit of another player pillages it on a plot of      pPlot, iPillager, pPlayer (the owner of the
##                                   the player                                             plot), eImprovement
## Units (UnitInfo: the units of the type; PromotionInfo: the units with the promotion, with the name ePromotion too):
## PyOnCreated                       the unit is created (trained, from Python, great       pUnit, pPlayer
##                                   people, ...). Promotions: those it has then
## PyOnDeath                         the unit dies (killed, disbanded, used up, ...)        pUnit, pPlayer, iKiller
##                                   iKiller: the player who killed it, -1 if none
## PyOnCombatWin                     the unit won a normal combat                           pUnit, pPlayer, pOpponent, bAttacker
## PyOnCombatLoss                    the unit lost a normal combat (it dies right after)    pUnit, pPlayer, pOpponent, bAttacker
## PyOnWithdraw                      the unit attacked and both units survived              pUnit, pPlayer, pOpponent
## PyOnBeginTurn                     each turn, after the unit heals                        pUnit, pPlayer
## PyOnMove                          each step of a move by land or sea (not an air unit,   pUnit, pPlayer, pPlot, pOldPlot
##                                   the cargo of a ship or a teleport)
## PyOnImprovementBuilt              the unit finished an improvement or a route            pUnit, pPlayer, pPlot, eImprovement, eRoute
##                                   (the other one is -1)
## PyOnPillage                       the unit pillaged an improvement or a route            pUnit, pPlayer, pPlot, eImprovement, eRoute,
##                                                                                            iPlotOwner (-1: nobody)
## PyOnCityCaptured                  the unit moved into an enemy city and took it (not     pUnit, pPlayer, pCity, iOldOwner
##                                   when it is razed at once)
## PyOnPromoted                      the unit gains a promotion after it was created        pUnit, pPlayer, ePromotion
##                                   (PromotionInfo: this promotion)
## PyOnSpreadReligion                the unit spread a religion to the city it is in (the   pUnit, pPlayer, pCity, eReligion
##                                   attempt did not fail). The city has it now. Then the unit is used up
## PyOnSpreadCorporation             the same for a corporation                             pUnit, pPlayer, pCity, eCorporation
## PyCondition (ConditionalFreeTrait) the other conditions of the item hold: True gives    pPlayer, eTrait (the trait given)
##                                   the trait. PyConditionText: the text key of the help
##
## pPlayer is the owner of the city or the unit. A combat is the normal attack of a unit (not air strikes or bombing). None of the hooks runs in the world builder, for the techs and civics
## a game starts with, or for an upgrade, a gift or the ConvertUnit of a spell (the unit goes on as another unit).
## Promotions: the promotions the unit had in the combat count, also one the combat removes.
## PyCondition is evaluated when the conditions of ConditionalFreeTraits are (war and peace, civics, cities, ...) and at the
## start of each turn of the player, so a condition on gold or population follows the next turn.
##
## Samples in the test data of Trait Workshop:
##   <PyOnBuilt>gainGold(pPlayer, 30)</PyOnBuilt>                                    (BUILDING_TEST_GROWTH)
##   <PyOnBeginTurn>isEveryTurns(5) and addCulture(pCity, 10)</PyOnBeginTurn>         (BUILDING_TEST)
##   <PyOnCombatWin>gainGold(pPlayer, 10)</PyOnCombatWin>                             (PROMOTION_TEST_HIDDEN)
##   <PyOnCombatLoss>gainGold(pPlayer, 5)</PyOnCombatLoss>                            (PROMOTION_TEST_HIDDEN)
##   <PyOnBeginTurn>isOnFeature(pUnit, 'FEATURE_FOREST') and healUnit(pUnit, 10)</PyOnBeginTurn>  (PROMOTION_TEST_HIDDEN)
##   <PyOnDiscovered>gainGold(pPlayer, 20 + 30 * bFirst)</PyOnDiscovered>             (TECH_TEST)
##   <PyOnAdopt>createUnits(pPlayer, 'UNITCLASS_WORKER', 1, capitalPlot(pPlayer))</PyOnAdopt>      (CIVIC_TEST)
##   <PyOnRevoke>gainGold(pPlayer, 20)</PyOnRevoke>                                   (CIVIC_TEST)
##   <PyOnCreated>addPromotion(pUnit, 'PROMOTION_COMBAT1')</PyOnCreated>               (UNIT_TEST_B)
##   <PyOnDeath>createUnits(pPlayer, 'UNITCLASS_SCOUT', 1, capitalPlot(pPlayer))</PyOnDeath>       (UNIT_TEST_A)
##   <PyCondition>pPlayer.getGold() &gt;= 200</PyCondition>                           (TRAIT_TEST)
## More samples:
##   <PyOnBuilt>createUnits(pPlayer, 'UNITCLASS_WORKER', 1, pCity.plot())</PyOnBuilt>  (a worker in the city)
##   <PyOnCombatWin>CyGame().getSorenRandNum(100, 'Hook') &lt; 25 and addPromotion(pUnit, 'PROMOTION_COMBAT1')</PyOnCombatWin>
##                                                                                      (25% chance)
##   <PyOnDiscovered>bFirst and createUnits(pPlayer, 'UNITCLASS_SETTLER', 1, capitalPlot(pPlayer))</PyOnDiscovered>
##   <PyOnAdopt>pPlayer.changeGoldenAgeTurns(scaleBySpeed(2, 'GoldenAge'))</PyOnAdopt> (a short golden age)
##   <PyOnDeath>iKiller != -1 and gainGold(gc.getPlayer(iKiller), 10)</PyOnDeath>       (a bounty for the killer)
##   <PyCondition>pPlayer.getNumCities() &gt;= 2 and pPlayer.getTotalPopulation() &gt;= 10</PyCondition>
## Several effects: put them in a tuple, which evaluates all of them, e.g.
##   <PyOnAdopt>(gainGold(pPlayer, 20), createUnits(pPlayer, 'UNITCLASS_WORKER', 1, capitalPlot(pPlayer)))</PyOnAdopt>
## ("and" stops at the first function that returns None, as most do), or write a function in CvHookUtils.py.
## "condition and effect" runs the effect only when the condition is true, as in the samples.
##
## Rules:
## - The hooks (not PyCondition) change the game and run on every computer of a multiplayer game: use
##   CyGame().getSorenRandNum for random numbers, never the random module or CyGame().getASyncRand.
## - PyCondition must not change the game: it runs many times and only reads the state.
## - A hook must not remove a unit at once. To kill a unit in a hook, use the delayed kill: pUnit.kill(True, -1). A unit that
##   dies (PyOnDeath, the loser of a combat) cannot be saved by healing it. A hook of a building must not destroy its city.
## - In the XML, write < > & as &lt; &gt; &amp;
## - Describe the effects in the Help of the item: the help text does not show the hooks.
## Many effects of the units and the promotions need no Python: write them as Actions in the XML (CvActions.cpp of the DLL), with
## the same events. Do/Python and If/PyCondition of an Action are also evaluated here.

from CvPythonExtensions import *
from CvHookUtils import *

gc = CyGlobalContext()

# The names an expression of a unit or a promotion can use after pPlayer and pUnit (and ePromotion), in the order the DLL gives them,
# for each hook (the tags of UNIT_EVENT_LIST in CvUnitEvents.h). To add a hook, add its line here
UNIT_HOOK_ARGUMENTS = {
	'PyOnCreated': (),
	'PyOnDeath': ('iKiller',),
	'PyOnCombatWin': ('pOpponent', 'bAttacker'),
	'PyOnCombatLoss': ('pOpponent', 'bAttacker'),
	'PyOnWithdraw': ('pOpponent',),
	'PyOnBeginTurn': (),
	'PyOnMove': ('pPlot', 'pOldPlot'),
	'PyOnImprovementBuilt': ('pPlot', 'eImprovement', 'eRoute'),
	'PyOnPillage': ('pPlot', 'eImprovement', 'eRoute', 'iPlotOwner'),
	'PyOnCityCaptured': ('pCity', 'iOldOwner'),
	'PyOnPromoted': ('ePromotion',),
	'PyOnSpreadReligion': ('pCity', 'eReligion'),
	'PyOnSpreadCorporation': ('pCity', 'eCorporation'),
}

# The same for the buildings, techs, civics, religions, corporations, projects and improvements (the tags of CvInfoEvents.cpp): the names an expression can use after pPlayer and the
# info itself (eBuilding, eTech, eCivic ...), in the order the DLL gives them. To add a hook, add its line here
INFO_HOOK_ARGUMENTS = {
	'Building': {
		'PyOnBuilt': ('pCity',),
		'PyOnBeginTurn': ('pCity',),
		'PyOnCityAcquired': ('pCity', 'iOldOwner', 'bConquest', 'bTrade'),
		'PyOnCityLost': ('pCity', 'iNewOwner', 'bConquest', 'bTrade'),
	},
	'Tech': {
		'PyOnDiscovered': ('bFirst',),
	},
	'Civic': {
		'PyOnAdopt': (),
		'PyOnRevoke': (),
		'PyOnBeginTurn': (),
	},
	'Religion': {
		'PyOnFounded': ('pCity',),
		'PyOnSpread': ('pCity',),
	},
	'Corporation': {
		'PyOnFounded': ('pCity',),
		'PyOnSpread': ('pCity',),
	},
	'Project': {
		'PyOnBuilt': ('pCity',),
	},
	'Improvement': {
		'PyOnBuilt': ('pUnit', 'pPlot'),
		'PyOnPillage': ('pUnit', 'pPlot', 'iPlotOwner'),
		'PyOnPillaged': ('pPlot', 'iPillager'),
	},
}

# The name of the info itself in an expression, for each kind
INFO_OWN_NAMES = {'Building': 'eBuilding', 'Tech': 'eTech', 'Civic': 'eCivic', 'Religion': 'eReligion', 'Corporation': 'eCorporation',
	'Project': 'eProject', 'Improvement': 'eImprovement'}

## Buildings, techs, civics, religions, corporations, projects and improvements

# Called by the DLL (CvPlayer::evalHookPython) for a hook of one of these infos: the kind ('Building'), the tag of the hook,
# its expression, pPlayer, the number of the info and the arguments of the hook. Also for Do/Python of an Action: the tag is then
# the event ('OnBuilt')
def onInfoHook(argsList):
	evalInfoEvent(argsList, False)

# The same for If/PyCondition of an Action: 1 when it is true, else 0
def isInfoHookTrue(argsList):
	if evalInfoEvent(argsList, True):
		return 1
	return 0

def evalInfoEvent(argsList, bCondition):
	szKind, szTag, szExpression, pPlayer, iInfo = argsList[:5]
	kInfo = getattr(gc, 'get' + szKind + 'Info')(iInfo)
	dNames = {'pPlayer': pPlayer, INFO_OWN_NAMES[szKind]: iInfo}
	lszNames = INFO_HOOK_ARGUMENTS[szKind][hookTag(szTag)]
	for i in range(len(lszNames)):
		dNames[lszNames[i]] = argsList[5 + i]
	return evalHook(kInfo.getType(), hookPlace(szTag, bCondition), szExpression, globals(), dNames)

## Units and promotions

# Called by the DLL (CvPlayer::evalHookPython) for a hook of the type of a unit or of one of its promotions: the tag of the hook, its
# expression, pPlayer, ePromotion (-1: the unit type), pUnit and the arguments of the hook. Also for Do/Python of an Action: the
# tag is then the event ('OnMove')
def onUnitHook(argsList):
	evalUnitHook(argsList, False)

# The same for If/PyCondition of an Action: 1 when it is true, else 0
def isUnitHookTrue(argsList):
	if evalUnitHook(argsList, True):
		return 1
	return 0

def evalUnitHook(argsList, bCondition):
	szTag, szExpression, pPlayer, ePromotion, pUnit = argsList[:5]
	dNames = {'pPlayer': pPlayer, 'pUnit': pUnit}
	if ePromotion != -1:
		kInfo = gc.getPromotionInfo(ePromotion)
		dNames['ePromotion'] = ePromotion
	else:
		kInfo = gc.getUnitInfo(pUnit.getUnitType())
	lszNames = UNIT_HOOK_ARGUMENTS[hookTag(szTag)]
	for i in range(len(lszNames)):
		dNames[lszNames[i]] = argsList[5 + i]
	return evalHook(kInfo.getType(), hookPlace(szTag, bCondition), szExpression, globals(), dNames)

## ConditionalFreeTraits

def isConditionTrue(argsList):
	pPlayer, eTrait, szCondition = argsList
	if evalHook(gc.getTraitInfo(eTrait).getType(), 'PyCondition', szCondition, globals(), locals()):
		return 1
	return 0
