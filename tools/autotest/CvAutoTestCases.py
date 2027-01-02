# The cases of the automated tests (added by Trait Workshop), for the scenario Claude_Test_V3 (tools\make_v3_test_map.py). What the
# values should be is in docs/test-data.md, under the name of the trait or the civic, and for the steps under "Claude_Test_V3"; how a case
# is written is in docs/build-env.md and CvAutoTest.py. Python 2.4, ASCII.
#
# Every case compares the values before and after the change it tests, or with and without the tag, so that a value that is always
# the same does not pass.

import math
import re
import time
import CvCameraTurn
from CvPythonExtensions import *
from CvAutoTest import findType, RELOAD, RESTART

gc = CyGlobalContext()

# The players of the scenario
HUMAN = 0		# the test AI civilization of Tokugawa, with the capital at (5, 7)
INDIA = 1		# LEADER_TEST_NORMAL: likes and dislikes, TRAIT_TEST_TECH_SECRET
MANSA = 2		# the test AI civilization of Mansa Musa, who knows Compass


def countImprovements(iPlayer, szImprovement):
	'The plots of the improvement in the city radius of the capital of the player'
	eImprovement = findType(szImprovement)
	pCity = gc.getPlayer(iPlayer).getCapitalCity()
	iCount = 0
	for iI in range(gc.getNUM_CITY_PLOTS()):
		pPlot = pCity.getCityIndexPlot(iI)
		if pPlot and not pPlot.isNone() and pPlot.getImprovementType() == eImprovement:
			iCount += 1
	return iCount


def findUnit(iPlayer, szUnitClass):
	'The first unit of the class of the player'
	eClass = findType(szUnitClass)
	(pUnit, iIter) = gc.getPlayer(iPlayer).firstUnit(False)
	while pUnit:
		if pUnit.getUnitClassType() == eClass:
			return pUnit
		(pUnit, iIter) = gc.getPlayer(iPlayer).nextUnit(iIter, False)
	raise ValueError('player %d has no %s' % (iPlayer, szUnitClass))


def scenario(t):
	'The start of the scenario: without it the numbers of the other cases mean nothing'
	t.check('the human is player', gc.getGame().getActivePlayer(), HUMAN)
	pCity = gc.getPlayer(HUMAN).getCapitalCity()
	t.check('the capital stands at', (pCity.getX(), pCity.getY()), (5, 7))
	t.check('farms', countImprovements(HUMAN, 'IMPROVEMENT_FARM'), 3)
	t.check('mines', countImprovements(HUMAN, 'IMPROVEMENT_MINE'), 2)
	t.check('leader of player 1', gc.getLeaderHeadInfo(gc.getPlayer(INDIA).getLeaderType()).getType(), 'LEADER_TEST_NORMAL')
	yield 0


def attitude(t):
	'Step 1: the likes and dislikes of India (confirmed by hand on 2026-12-26: shows that the runner reads the right values)'
	szText = CyGameTextMgr().getAttitudeString(INDIA, HUMAN)
	for szLine in szText.split(u'\n'):
		if szLine != u'':
			t.note(szLine)
	aiValues = [int(szValue) for szValue in re.findall(u'([+-][0-9]+)[:\uff1a]', szText)]
	for szWhat, iValue in (('disliked civic', -3), ('disliked religion', -4), ('disliked resource', -5), ('liked resource', 6)):
		t.check('%s %+d' % (szWhat, iValue), iValue in aiValues, True)
	yield 0


def rivalTechCosts(t):
	'Step 2: Compass and Animal Husbandry cost more until India has them (RivalTechCosts)'
	pTeam = gc.getTeam(gc.getPlayer(HUMAN).getTeam())
	pHolder = gc.getTeam(gc.getPlayer(INDIA).getTeam())
	for szTech, iModifier in (('TECH_COMPASS', 150), ('TECH_ANIMAL_HUSBANDRY', 40), ('TECH_POTTERY', 0)):
		eTech = findType(szTech)
		iSecret = pTeam.getResearchCost(eTech)
		pHolder.setHasTech(eTech, True, INDIA, False, False)
		iOpen = pTeam.getResearchCost(eTech)
		pHolder.setHasTech(eTech, False, INDIA, False, False)
		t.check('%s, normally %d, +%d%%' % (szTech, iOpen, iModifier), iSecret, iOpen * (100 + iModifier) / 100)
		t.check('%s after India has lost it again' % szTech, pTeam.getResearchCost(eTech), iSecret)
	yield 0


def ignoreTechPrereqs(t):
	'Step 5: Compass and Philosophy without the technologies before them (IgnoreTechPrereqs/Techs)'
	pPlayer = gc.getPlayer(HUMAN)
	for szTech in ('TECH_COMPASS', 'TECH_PHILOSOPHY'):
		t.check('%s before the civic' % szTech, pPlayer.canResearch(findType(szTech), False), False)
	t.adopt(HUMAN, 'CIVIC_TEST_TECH_SECRET')
	for szTech in ('TECH_COMPASS', 'TECH_PHILOSOPHY'):
		t.check('%s with the civic' % szTech, pPlayer.canResearch(findType(szTech), False), True)
		t.check('%s in a trade' % szTech, pPlayer.canResearch(findType(szTech), True), True)
	t.check('TECH_MACHINERY, which is not in the list', pPlayer.canResearch(findType('TECH_MACHINERY'), False), False)
	yield 1
	t.check('TECH_COMPASS a turn later', pPlayer.canResearch(findType('TECH_COMPASS'), False), True)


def nonMilitaryProduction(t):
	'Step 4: +44% for the units that are not military (iNonMilitaryProductionModifier)'
	pCity = gc.getPlayer(HUMAN).getCapitalCity()
	aUnits = [('UNIT_WORKER', 44), ('UNIT_SETTLER', 44), ('UNIT_SPY', 44), ('UNIT_JEWISH_MISSIONARY', 44),
		('UNIT_WARRIOR', 0), ('UNIT_SCOUT', 0), ('UNIT_WORKBOAT', 0)]
	aiBefore = [pCity.getUnitProductionModifier(findType(szUnit)) for szUnit, iChange in aUnits]
	t.adopt(HUMAN, 'CIVIC_TEST_CIVILIAN')
	for iI in range(len(aUnits)):
		szUnit, iChange = aUnits[iI]
		t.check('%s, %d before' % (szUnit, aiBefore[iI]), pCity.getUnitProductionModifier(findType(szUnit)) - aiBefore[iI], iChange)
	yield 0


def improvementSpecialists(t):
	'Step 4: a free specialist for 3 farms and one for 2 mines (ImprovementSpecialistThresholds)'
	pCity = gc.getPlayer(HUMAN).getCapitalCity()
	iBefore = pCity.totalFreeSpecialists()
	t.adopt(HUMAN, 'CIVIC_TEST_CIVILIAN')
	t.check('free specialists more than the %d before' % iBefore, pCity.totalFreeSpecialists() - iBefore, 2)
	pFarm = CyMap().plot(5, 8)
	pFarm.setImprovementType(-1)
	t.check('with 2 farms and 2 mines', pCity.totalFreeSpecialists() - iBefore, 1)
	pFarm.setImprovementType(findType('IMPROVEMENT_FARM'))
	t.check('with the third farm again', pCity.totalFreeSpecialists() - iBefore, 2)
	yield 0


def settledScientist(t):
	'Step 4: a settled great scientist gives 5 points (confirmed by hand on 2026-12-26)'
	pCity = gc.getPlayer(HUMAN).getCapitalCity()
	eGreatScientist = findType('SPECIALIST_GREAT_SCIENTIST')
	iBefore = pCity.getBaseGreatPeopleRate()
	pCity.changeFreeSpecialistCount(eGreatScientist, 1)
	t.check('without the civic, points more than the %d before' % iBefore, pCity.getBaseGreatPeopleRate() - iBefore, 0)
	pCity.changeFreeSpecialistCount(eGreatScientist, -1)
	t.adopt(HUMAN, 'CIVIC_TEST_CIVILIAN')
	yield 0
	# At once, before the citizens change their work
	iBefore = pCity.getBaseGreatPeopleRate()
	pCity.changeFreeSpecialistCount(eGreatScientist, 1)
	t.check('with the civic, points more than the %d before' % iBefore, pCity.getBaseGreatPeopleRate() - iBefore, 5)
	pCity.changeFreeSpecialistCount(eGreatScientist, -1)
	t.check('points without the great scientist', pCity.getBaseGreatPeopleRate(), iBefore)
	# The unit of the scenario, by its mission
	pUnit = findUnit(HUMAN, 'UNITCLASS_SCIENTIST')
	pUnit.getGroup().pushMission(MissionTypes.MISSION_JOIN, eGreatScientist, 0, 0, False, True, MissionAITypes.NO_MISSIONAI, pUnit.plot(), pUnit)
	yield 0
	yield 0
	t.check('great scientists in the city after the mission', pCity.getFreeSpecialistCount(eGreatScientist), 1)


def improvementWeight(t):
	'Step 8: the automated worker builds the improvement for its iAIWeight, but not on the plains, where its Action has a bad iAIValue'
	eImprovement = findType('IMPROVEMENT_TEST_EVENTS')
	t.adopt(HUMAN, 'CIVIC_TEST_EVENTS')
	findUnit(HUMAN, 'UNITCLASS_WORKER').getGroup().setAutomateType(AutomateTypes.AUTOMATE_BUILD)
	iTurns = 0
	while iTurns < 15 and len([1 for eThis, iX, iY in t.aBuilt if eThis == eImprovement]) < 3:
		yield 1
		iTurns += 1
	aTerrains = []
	for eThis, iX, iY in t.aBuilt:
		szTerrain = gc.getTerrainInfo(CyMap().plot(iX, iY).getTerrainType()).getType()
		t.note('%s at (%d, %d), %s' % (gc.getImprovementInfo(eThis).getType(), iX, iY, szTerrain))
		if eThis == eImprovement:
			aTerrains.append(szTerrain)
	t.check('built within %d turns' % iTurns, len(aTerrains) > 0, True)
	t.check('built on the plains', aTerrains.count('TERRAIN_PLAINS'), 0)


def teamOf(iPlayer):
	return gc.getTeam(gc.getPlayer(iPlayer).getTeam())


def giveTrait(iPlayer, szTrait):
	'The trait alone, without the other values of its civic'
	gc.getPlayer(iPlayer).changeFreeTraitCount(findType(szTrait), 1)


def hasTrait(iPlayer, szTrait):
	return gc.getPlayer(iPlayer).hasTrait(findType(szTrait))


def giveTech(iPlayer, szTech):
	teamOf(iPlayer).setHasTech(findType(szTech), True, iPlayer, False, False)


def hasTech(iPlayer, szTech):
	return teamOf(iPlayer).isHasTech(findType(szTech))


def addUnit(iPlayer, szUnit, iX, iY):
	return gc.getPlayer(iPlayer).initUnit(findType(szUnit), iX, iY, UnitAITypes.NO_UNITAI, DirectionTypes.DIRECTION_SOUTH)


# The constants that TRAIT_TEST_RULE_CHANGES changes: normally, and with the trait
RULES = (('CITY_HEAL_RATE', 20, 50), ('FRIENDLY_HEAL_RATE', 15, 30), ('NEUTRAL_HEAL_RATE', 10, 20), ('ENEMY_HEAL_RATE', 5, 20),
	('MAX_FORTIFY_TURNS', 5, 8), ('FORTIFY_MODIFIER_PER_TURN', 5, 10), ('RIVER_ATTACK_MODIFIER', -25, 0),
	('AMPHIB_ATTACK_MODIFIER', -50, 0), ('MAX_WITHDRAWAL_PROBABILITY', 90, 100), ('MAX_EXPERIENCE_PER_COMBAT', 10, 20),
	('WARLORD_EXTRA_EXPERIENCE_PER_UNIT_PERCENT', 0, 10), ('SHIP_BLOCKADE_RANGE', 3, 5), ('MAX_CITY_DEFENSE_DAMAGE', 100, 50),
	('CITY_DEFENSE_DAMAGE_HEAL_RATE', 5, 10), ('GREAT_PEOPLE_THRESHOLD_INCREASE', 50, 25), ('GREAT_GENERALS_THRESHOLD', 30, 20),
	('GREAT_GENERALS_THRESHOLD_INCREASE', 50, 25), ('GOLDEN_AGE_UNITS_MULTIPLIER', 1, 0), ('FOOD_CONSUMPTION_PER_POPULATION', 2, 1),
	('CITY_GROWTH_MULTIPLIER', 2, 1), ('HURRY_POP_ANGER', 1, 0), ('HURRY_ANGER_DIVISOR', 10, 5), ('MAXED_BUILDING_GOLD_PERCENT', 100, 200),
	('UNIT_UPGRADE_COST_PER_PRODUCTION', 3, 2), ('OVERSEAS_TRADE_MODIFIER', 100, 200), ('TECH_COST_KNOWN_PREREQ_MODIFIER', 20, 40),
	('MIN_REVOLUTION_TURNS', 5, 1), ('MIN_CONVERSION_TURNS', 5, 1), ('VASSAL_HAPPINESS', 1, 2),
	('ESPIONAGE_EACH_TURN_UNIT_COST_DECREASE', 10, 15))


def ruleChanges(t):
	'RuleChanges: constants of GlobalDefines.xml with other values for one player, and some of what they do'
	pPlayer = gc.getPlayer(HUMAN)
	pCity = pPlayer.getCapitalCity()
	pWarrior = findUnit(HUMAN, 'UNITCLASS_WARRIOR')
	def values():
		return (pCity.foodConsumption(False, 0), pCity.growthThreshold(), pCity.flatHurryAngerLength(), pWarrior.upgradePrice(findType('UNIT_AXEMAN')))
	aiBefore = [pPlayer.getRuleValue(szRule) for szRule, iNormal, iChanged in RULES]
	tBefore = values()
	t.adopt(HUMAN, 'CIVIC_TEST_RULE_CHANGES')
	for iI in range(len(RULES)):
		szRule, iNormal, iChanged = RULES[iI]
		t.check('%s before and now' % szRule, (aiBefore[iI], pPlayer.getRuleValue(szRule)), (iNormal, iChanged))
	t.check('CITY_HEAL_RATE of India', gc.getPlayer(INDIA).getRuleValue('CITY_HEAL_RATE'), 20)
	tAfter = values()
	t.check('eaten food, food for growth, turns of the anger, price of an upgrade: more than before',
		[tAfter[iI] - tBefore[iI] for iI in range(4)], [-5, -5, -5, -20])
	aUnits = [addUnit(HUMAN, 'UNIT_WARRIOR', iX, iY) for iX, iY in ((5, 7), (3, 8), (9, 1))]
	t.check('owners of the plots', [pUnit.plot().getOwner() for pUnit in aUnits], [HUMAN, HUMAN, -1])
	for pUnit in aUnits + [pWarrior]:
		pUnit.getGroup().setActivityType(ActivityTypes.ACTIVITY_SLEEP)
	for pUnit in aUnits:
		pUnit.setDamage(90, -1)
	yield 1
	t.check('damage after a turn in the city, in the land of the player and outside', [pUnit.getDamage() for pUnit in aUnits], [40, 60, 70])
	t.check('fortified for a turn', (pWarrior.getFortifyTurns(), pWarrior.fortifyModifier()), (1, 10))
	yield 8
	t.check('fortified for 9 turns', (pWarrior.getFortifyTurns(), pWarrior.fortifyModifier()), (8, 80))


def isFoodProduction(pCity, szType):
	eType = findType(szType)
	if szType.startswith('UNIT_'):
		return pCity.isUnitFoodProduction(eType)
	if szType.startswith('BUILDING_'):
		return pCity.isBuildingFoodProduction(eType)
	return pCity.isProjectFoodProduction(eType)


def foodProduction(t):
	'FoodProduction: the surplus food goes into the production of units, wonders and projects, or only of buildings'
	pCity = gc.getPlayer(HUMAN).getCapitalCity()
	eWonder = findType('BUILDING_STONEHENGE')
	aTypes = ['UNIT_WARRIOR', 'UNIT_JEWISH_MISSIONARY', 'BUILDING_STONEHENGE', 'BUILDING_HEROIC_EPIC', 'PROJECT_MANHATTAN_PROJECT', 'BUILDING_BARRACKS']
	aExpected = ((None, [False] * 6), ('CIVIC_TEST_FOOD_PRODUCTION', [True, True, True, True, True, False]),
		('CIVIC_TEST_FOOD_BUILDINGS', [False, False, True, True, False, True]))
	for szCivic, abFood in aExpected:
		if szCivic is not None:
			t.adopt(HUMAN, szCivic)
		for iI in range(len(aTypes)):
			t.check('%s: %s' % (szCivic, aTypes[iI]), isFoodProduction(pCity, aTypes[iI]), abFood[iI])
	t.adopt(HUMAN, 'CIVIC_TEST_FOOD_PRODUCTION')
	pCity.clearOrderQueue()
	pCity.pushOrder(OrderTypes.ORDER_CONSTRUCT, eWonder, -1, False, False, True, True)
	yield 0
	iSurplus = pCity.getYieldRate(YieldTypes.YIELD_FOOD) - pCity.foodConsumption(False, 0)
	iProduction = pCity.getCurrentProductionDifference(True, False)
	t.check('the city has surplus food (%d)' % iSurplus, iSurplus > 0, True)
	t.check('production of the wonder, with the food', pCity.getCurrentProductionDifference(False, False), iProduction + iSurplus)
	t.check('the food of the city does not change', pCity.foodDifference(True), 0)
	pCity.setFood(7)
	(iFood, iDone) = (pCity.getFood(), pCity.getBuildingProduction(eWonder))
	yield 1
	t.check('production of the wonder a turn later', pCity.getBuildingProduction(eWonder) - iDone, iProduction + iSurplus)
	t.check('stored food a turn later', pCity.getFood(), iFood)
	pCity.clearOrderQueue()
	pCity.pushOrder(OrderTypes.ORDER_CONSTRUCT, findType('BUILDING_BARRACKS'), -1, False, False, True, True)
	yield 0
	t.check('barracks: production without the food', pCity.getCurrentProductionDifference(False, False), pCity.getCurrentProductionDifference(True, False))
	t.check('barracks: the city grows', pCity.foodDifference(True) > 0, True)


def techShare(t):
	'TechShare/iTeams 2: the technologies that two known civilizations have, at once and later; they stay without the trait'
	for iPlayer, szTech in ((INDIA, 'TECH_FISHING'), (MANSA, 'TECH_FISHING'), (INDIA, 'TECH_ARCHERY')):
		giveTech(iPlayer, szTech)
	t.check('Fishing, which both have, without the civic', hasTech(HUMAN, 'TECH_FISHING'), False)
	t.adopt(HUMAN, 'CIVIC_TEST_TECH_SHARE')
	t.check('Fishing with the civic', hasTech(HUMAN, 'TECH_FISHING'), True)
	t.check('Archery, which only India has', hasTech(HUMAN, 'TECH_ARCHERY'), False)
	t.check('Compass, which only Mansa has', hasTech(HUMAN, 'TECH_COMPASS'), False)
	giveTech(MANSA, 'TECH_ARCHERY')
	t.check('Archery when both have it', hasTech(HUMAN, 'TECH_ARCHERY'), True)
	t.restore()
	giveTech(INDIA, 'TECH_POTTERY')
	giveTech(MANSA, 'TECH_POTTERY')
	t.check('Fishing without the civic again', hasTech(HUMAN, 'TECH_FISHING'), True)
	t.check('Pottery, which both have, without the civic', hasTech(HUMAN, 'TECH_POTTERY'), False)
	yield 0


def techShareFriends(t):
	'TechShare with AttitudeThreshold and iMaxPerTurn: one technology a turn, the cheapest that a friendly civilization has'
	aTechs = ['TECH_FISHING', 'TECH_ARCHERY', 'TECH_POTTERY', 'TECH_COMPASS']		# 40, 60, 80, 400
	pPlayer = gc.getPlayer(HUMAN)
	pPlayer.pushResearch(findType('TECH_ANIMAL_HUSBANDRY'), True)		# its own research takes long enough
	giveTech(MANSA, 'TECH_ARCHERY')
	giveTech(MANSA, 'TECH_FISHING')
	giveTech(INDIA, 'TECH_POTTERY')
	gc.getPlayer(MANSA).AI_setAttitudeExtra(HUMAN, 10)
	gc.getPlayer(INDIA).AI_setAttitudeExtra(HUMAN, -20)
	t.check('India is worse than cautious, Mansa is not', [gc.getPlayer(iPlayer).AI_getAttitude(HUMAN) >= AttitudeTypes.ATTITUDE_CAUTIOUS for iPlayer in (INDIA, MANSA)], [False, True])
	yield 1
	t.check('%s a turn later without the civic' % aTechs, [hasTech(HUMAN, szTech) for szTech in aTechs], [False, False, False, False])
	t.adopt(HUMAN, 'CIVIC_TEST_TECH_SHARE_FRIENDS')
	t.check('at once with the civic', [hasTech(HUMAN, szTech) for szTech in aTechs], [False, False, False, False])
	yield 1
	t.check('a turn later', [hasTech(HUMAN, szTech) for szTech in aTechs], [True, False, False, False])
	yield 1
	t.check('two turns later', [hasTech(HUMAN, szTech) for szTech in aTechs], [True, True, False, False])
	gc.getPlayer(INDIA).AI_setAttitudeExtra(HUMAN, 30)
	yield 1
	t.check('a turn after India has become a friend', [hasTech(HUMAN, szTech) for szTech in aTechs], [True, True, True, False])


def moveCapital(pCity):
	'The palace goes to the city'
	pOld = gc.getPlayer(pCity.getOwner()).getCapitalCity()
	pCity.setNumRealBuilding(findType('BUILDING_PALACE'), 1)
	pOld.setNumRealBuilding(findType('BUILDING_PALACE'), 0)


def waterValues(pCity):
	'The plots with fresh water in and around the city, its happiness and its health'
	iPlots = 0
	for iX in range(pCity.getX() - 1, pCity.getX() + 2):
		for iY in range(pCity.getY() - 1, pCity.getY() + 2):
			if CyMap().plot(iX, iY).isFreshWater():
				iPlots += 1
	return (iPlots, pCity.happyLevel(), pCity.goodHealth())


def freshWater(t):
	'bFreshWater and bAddsFreshWater of the CityEffects: the capital has fresh water, a city with 3 citizens gives it to the plots around it'
	pPlayer = gc.getPlayer(HUMAN)
	t.check('the trait without the civic', hasTrait(HUMAN, 'TRAIT_TEST_FRESH_WATER'), False)
	t.adopt(HUMAN, 'CIVIC_TEST_FRESH_WATER')
	t.check('the trait with the civic', hasTrait(HUMAN, 'TRAIT_TEST_FRESH_WATER'), True)
	t.restore()
	t.check('the trait without the civic again', hasTrait(HUMAN, 'TRAIT_TEST_FRESH_WATER'), False)
	pCapital = pPlayer.getCapitalCity()
	pCity = pPlayer.initCity(9, 3)
	pFarm = CyMap().plot(10, 3)		# grassland
	eFarm = findType('BUILD_FARM')
	pCapital.setPopulation(2)
	tCapital = waterValues(pCapital)
	tCity = waterValues(pCity)
	t.check('plots with fresh water before', (tCapital[0], tCity[0]), (0, 0))
	t.check('a farm beside the city before', pFarm.canBuild(eFarm, HUMAN, False), False)
	giveTrait(HUMAN, 'TRAIT_TEST_FRESH_WATER')		# the trait alone: another civic of religion changes the happiness too
	t.check('the capital with 2 citizens', waterValues(pCapital), (1, tCapital[1] + 2, tCapital[2] + 2))
	t.check('another city with 1 citizen', waterValues(pCity), (0, tCity[1], tCity[2]))
	pCity.setPopulation(3)
	t.check('another city with 3 citizens', waterValues(pCity), (9, tCity[1] + 2, tCity[2] + 2))
	t.check('a farm beside the city', pFarm.canBuild(eFarm, HUMAN, False), True)
	pCapital.setPopulation(3)
	t.check('the capital with 3 citizens', waterValues(pCapital), (9, tCapital[1] + 2, tCapital[2] + 2))
	(iX, iY) = (pCity.getX(), pCity.getY())
	yield RELOAD
	pPlayer = gc.getPlayer(HUMAN)
	pCapital = pPlayer.getCapitalCity()
	pCity = CyMap().plot(iX, iY).getPlotCity()
	t.check('after a load', (waterValues(pCapital)[0], waterValues(pCity)[0]), (9, 9))
	pCity.setPopulation(2)
	t.check('another city with 2 citizens', waterValues(pCity)[0], 0)
	pCapital.setPopulation(2)
	t.check('the capital with 2 citizens again', waterValues(pCapital)[0], 1)
	moveCapital(pCity)
	t.check('the capital has moved to the other city: fresh water in the old one and in the new one', (waterValues(pCapital)[0], waterValues(pCity)[0]), (0, 1))
	pCity.setPopulation(3)
	pCity.kill()
	t.check('fresh water where the city was', CyMap().plot(iX, iY).isFreshWater(), False)
	pPlayer.changeFreeTraitCount(findType('TRAIT_TEST_FRESH_WATER'), -1)
	t.check('the capital without the trait', waterValues(pCapital)[0], 0)


def workedPlots(pCity):
	'(all, those that a free citizen can work) of the plots that the city works, without its own'
	iAll = 0
	iFree = 0
	for iI in range(1, gc.getNUM_CITY_PLOTS()):
		if pCity.isWorkingPlotByIndex(iI):
			iAll += 1
			if pCity.isFreeCitizenPlot(pCity.getCityIndexPlot(iI)):
				iFree += 1
	return (iAll, iFree)


def freeCitizens(t):
	'iFreeCitizen and FreeCitizenPlots of the CityEffects: 2 more citizens on plots without an improvement and on farms, a third from 4 citizens on'
	pPlayer = gc.getPlayer(HUMAN)
	pCapital = pPlayer.getCapitalCity()
	pCity = pPlayer.initCity(8, 3)
	pCity.changeExtraHappiness(5)
	(iX, iY) = (pCity.getX(), pCity.getY())
	def needs(pCity):
		return (pCity.foodConsumption(False, 0), pCity.unhappyLevel(0), pCity.badHealth(False))
	tNeeds = (needs(pCapital), needs(pCity))
	t.check('worked plots before', (workedPlots(pCapital)[0], workedPlots(pCity)[0]), (5, 1))
	t.adopt(HUMAN, 'CIVIC_TEST_FREE_CITIZEN')
	yield 0
	t.check('free citizens with 5 and with 1 citizen', (pCapital.getFreeCitizens(), pCity.getFreeCitizens()), (3, 2))
	t.check('worked plots', (workedPlots(pCapital)[0], workedPlots(pCity)[0]), (8, 3))
	t.check('eaten food, unhappiness and sickness as before', (needs(pCapital), needs(pCity)), tNeeds)
	aMines = [CyMap().plot(4, 6), CyMap().plot(5, 6)]
	t.check('the free citizens can work the mines', [pCapital.isFreeCitizenPlot(pPlot) for pPlot in aMines], [False, False])
	t.check('the capital works them all the same', [pPlot.isBeingWorked() for pPlot in aMines], [True, True])
	for iPopulation, iFree in ((4, 3), (3, 2)):
		pCity.setPopulation(iPopulation)
		yield 0
		t.check('worked plots and free citizens with %d citizens' % iPopulation, (workedPlots(pCity)[0], pCity.getFreeCitizens()), (iPopulation + iFree, iFree))
	yield RELOAD
	pCity = CyMap().plot(iX, iY).getPlotCity()
	t.check('worked plots after a load', workedPlots(pCity)[0], 5)
	pCity.changeExtraHappiness(-25)
	yield 0
	t.check('angry citizens', pCity.angryPopulation(0), 3)
	t.check('worked plots when all are angry: only those of the free citizens', workedPlots(pCity), (2, 2))
	pCity.changeExtraHappiness(25)
	t.restore()
	yield 0
	t.check('worked plots and free citizens without the civic', (workedPlots(pCity)[0], pCity.getFreeCitizens()), (3, 0))


def greatPeoplePool(t):
	"""iGreatPeopleToCapitalPercent 100: the points of all cities go to the bar of the capital, and the great people are born there, in the turn
	in which the points fill the bar: those of the capital, or those of the other city, which come after the turn of the capital"""
	pPlayer = gc.getPlayer(HUMAN)
	(eArtist, eScientist) = (findType('UNIT_ARTIST'), findType('UNIT_SCIENTIST'))
	pCapital = pPlayer.getCapitalCity()
	pCity = pPlayer.initCity(8, 3)
	pCity.changeFreeSpecialistCount(findType('SPECIALIST_ARTIST'), 2)
	pCapital.changeFreeSpecialistCount(findType('SPECIALIST_SCIENTIST'), 1)
	(iCapital, iCity) = (pCapital.getGreatPeopleRate(), pCity.getGreatPeopleRate())
	t.check('points of the capital and of the other city', (iCapital, iCity), (3, 6))
	yield 1
	t.check('bars after a turn without the civic', (pCapital.getGreatPeopleProgress(), pCity.getGreatPeopleProgress()), (iCapital, iCity))
	t.adopt(HUMAN, 'CIVIC_TEST_GREAT_PEOPLE_POOL')
	t.check('points for the bars with the civic', (pCapital.getGreatPeopleBarRate(), pCity.getGreatPeopleBarRate()), (iCapital + iCity, 0))
	yield 1
	iPool = 2 * (iCapital + iCity)
	t.check('bars a turn later: the old points of the other city have come too', (pCapital.getGreatPeopleProgress(), pCity.getGreatPeopleProgress()), (iPool, 0))
	t.check('the other city shows the bar of the capital', pCity.getGreatPeoplePoolProgress(), iPool)
	t.check('artist and scientist points in the capital', (pCapital.getGreatPeopleUnitProgress(eArtist), pCapital.getGreatPeopleUnitProgress(eScientist)), (2 * iCity, 2 * iCapital))
	def greatPeople():
		'Those that stand in the capital, and all'
		(iHere, iAll) = (0, 0)
		(pUnit, iIter) = pPlayer.firstUnit(False)
		while pUnit:
			if pUnit.getUnitType() in (eArtist, eScientist):
				iAll += 1
				if pUnit.getX() == pCapital.getX() and pUnit.getY() == pCapital.getY():
					iHere += 1
			(pUnit, iIter) = pPlayer.nextUnit(iIter, False)
		return (iHere, iAll)
	for (szPoints, iMissing) in (('of the capital', iCapital), ('of the other city', iCapital + 1), ('of both, to the last one,', iCapital + iCity), ('of both, but one,', iCapital + iCity + 1)):
		(iHere, iAll) = greatPeople()
		pCapital.changeGreatPeopleProgress(pPlayer.greatPeopleThreshold(False) - iMissing - pCapital.getGreatPeopleProgress())
		iThreshold = pPlayer.greatPeopleThreshold(False)
		iLeft = iCapital + iCity - iMissing
		(iBorn, iBar) = (1, iLeft)
		if iLeft < 0:
			(iBorn, iBar) = (0, iThreshold + iLeft)
		yield 1
		t.check('great people when the points %s fill the bar of %d: in the capital, everywhere' % (szPoints, iThreshold), greatPeople(), (iHere + iBorn, iAll + iBorn))
		t.check('the bars after that', (pCapital.getGreatPeopleProgress(), pCity.getGreatPeopleProgress()), (iBar, 0))
	iPool = pCapital.getGreatPeopleProgress()
	pCapital.changeGreatPeopleProgress(-iPool)
	t.restore()
	yield 1
	t.check('the bars a turn after the civic has ended', (pCapital.getGreatPeopleProgress(), pCity.getGreatPeopleProgress()), (iCapital, iCity))


def zoneValues(pCity = None):
	'Of the city, or of the capital of Mansa: production %, commerce % and research %'
	if pCity is None:
		pCity = gc.getPlayer(MANSA).getCapitalCity()
	return (pCity.getBaseYieldRateModifier(YieldTypes.YIELD_PRODUCTION, 0), pCity.getBaseYieldRateModifier(YieldTypes.YIELD_COMMERCE, 0),
		pCity.getTotalCommerceRateModifier(CommerceTypes.COMMERCE_RESEARCH))


def timeZones(t):
	"""TimeZones and OnTimeZones: 6 zones of the map from west to east, the capital gets % for each zone with a city, and new records give
	more. With Mansa: each city that the human founds asks what it shall produce"""
	t.check('the trait of the human without the civic', hasTrait(HUMAN, 'TRAIT_TEST_TIME_ZONES'), False)
	t.adopt(HUMAN, 'CIVIC_TEST_TIME_ZONES')
	t.check('the trait of the human with the civic', hasTrait(HUMAN, 'TRAIT_TEST_TIME_ZONES'), True)
	t.restore()
	pPlayer = gc.getPlayer(MANSA)
	(iProduction, iCommerce, iResearch) = zoneValues()
	def expected(iZones):
		return (iProduction + 7 * iZones, iCommerce + 11 * iZones, iResearch + 3 * iZones)
	giveTrait(MANSA, 'TRAIT_TEST_TIME_ZONES')
	t.check('zones and record at once', (pPlayer.getNumCityTimeZones(), pPlayer.getTimeZoneRecord()), (1, 0))
	t.check('the capital with 1 zone', zoneValues(), expected(1))
	yield 1
	t.check('zones and record a turn later', (pPlayer.getNumCityTimeZones(), pPlayer.getTimeZoneRecord()), (1, 1))
	t.check('messages of the hook', len(t.getMessages('0 -> 1')), 1)
	iGold = pPlayer.getGold()
	pPlayer.found(24, 1)
	t.check('2 zones: gold', pPlayer.getGold() - iGold, 13)
	t.check('messages of the hook', len(t.getMessages('1 -> 2')), 1)
	t.check('the capital with 2 zones', zoneValues(), expected(2))
	pPlayer.found(24, 12)
	t.check('a second city in the same zone', (pPlayer.getNumCityTimeZones(), zoneValues()), (2, expected(2)))
	iZones = 2
	for iX, iY in ((15, 1), (10, 2), (7, 1), (2, 1)):
		t.check('golden age before %d zones' % (iZones + 1), pPlayer.isGoldenAge(), False)
		pPlayer.found(iX, iY)
		iZones += 1
		t.check('zones and record', (pPlayer.getNumCityTimeZones(), pPlayer.getTimeZoneRecord()), (iZones, iZones))
	t.check('the capital with 6 zones', zoneValues(), expected(6))
	t.check('golden age with 6 zones', pPlayer.isGoldenAge(), True)
	iMessages = len(t.getMessages('PyOnTimeZones'))
	yield RELOAD
	pPlayer = gc.getPlayer(MANSA)
	t.check('the capital after a load', zoneValues(), expected(6))
	iAge = pPlayer.getGoldenAgeTurns()
	yield 1
	t.check('golden age a turn later: it does not start again', pPlayer.getGoldenAgeTurns(), iAge - 1)
	t.check('messages of the hook a turn later', len(t.getMessages('PyOnTimeZones')), iMessages)
	(pOld, pNew) = (pPlayer.getCapitalCity(), CyMap().plot(15, 1).getPlotCity())
	t.check('a city that is not the capital: production and commerce', zoneValues(pNew)[:2], (iProduction, iCommerce))
	moveCapital(pNew)
	t.check('the capital has moved to it: the old one, the new one', (zoneValues(pOld)[:2], zoneValues(pNew)), ((iProduction, iCommerce), expected(6)))
	CyMap().plot(2, 1).getPlotCity().kill()
	t.check('without the city of the last zone', (pPlayer.getNumCityTimeZones(), pPlayer.getTimeZoneRecord(), zoneValues()), (5, 6, expected(5)))


def seaZones(t):
	"""TimeZones/iMinLandPlots 10: a zone with fewer than 10 plots of land, mountains not counted, counts once a ship has been in it. The
	zone at the right edge becomes a sea for that; the players count the land of the zones when they get the trait"""
	(szTrait, iSea) = ('TRAIT_TEST_TIME_ZONES', 5)
	aPlots = [CyMap().plot(x, y) for x in range(22, 26) for y in range(14)]
	for pPlot in aPlots[10:]:
		pPlot.setPlotType(PlotTypes.PLOT_OCEAN, True, True)
	makeSea()
	def zones(iPlayer):
		return [iZone for iZone in range(6) if gc.getPlayer(iPlayer).isSeaTimeZone(iZone)]
	giveTrait(INDIA, szTrait)
	t.check('sea zones with 10 plots of land in the last one', zones(INDIA), [])
	aPlots[0].setPlotType(PlotTypes.PLOT_PEAK, True, True)
	pPlayer = gc.getPlayer(MANSA)
	(iProduction, iCommerce, iResearch) = zoneValues()
	def expected(iZones):
		return (iZones, (iProduction + 7 * iZones, iCommerce + 11 * iZones, iResearch + 3 * iZones))
	def values():
		return (gc.getPlayer(MANSA).getNumCityTimeZones(), zoneValues())
	giveTrait(MANSA, szTrait)
	t.check('sea zones with 9 and a mountain', zones(MANSA), [iSea])
	t.check('zones, and the capital: without a ship', values(), expected(1))
	pShip = addUnit(MANSA, 'UNIT_FRIGATE', 4, 12)
	t.check('with a ship in the sea of a zone with land', values(), expected(1))
	pShip.setXY(24, 5, False, True, False)
	t.check('with a ship in the sea zone', values(), expected(2))
	yield 1
	t.check('a turn later: record, messages of the hook', (pPlayer.getTimeZoneRecord(), len(t.getMessages('0 -> 2'))), (2, 1))
	pShip.kill(False, -1)
	t.check('after the ship has gone', values(), expected(2))
	yield RELOAD
	pPlayer = gc.getPlayer(MANSA)
	t.check('after a load', values(), expected(2))
	for iX, iY in ((15, 1), (10, 2), (7, 1)):
		pPlayer.found(iX, iY)
	t.check('with cities in all zones but one: golden age', (values(), pPlayer.isGoldenAge()), (expected(5), False))
	pPlayer.found(2, 1)
	t.check('with cities in all the zones with land: golden age', (values(), pPlayer.isGoldenAge()), (expected(6), True))


def buildingEras(t):
	"""BuildingEraChanges: the palace gives 5 gold and 7 culture more for every era since it was built, a library 3 research and 2 production.
	With India, who starts without a classical technology: the human entered the era of Alphabet in the year of the palace"""
	pPlayer = gc.getPlayer(INDIA)
	pCity = pPlayer.getCapitalCity()
	(ePalace, eLibrary) = (findType('BUILDING_PALACE'), findType('BUILDING_LIBRARY'))
	def palace():
		return (pCity.getBuildingCommerceByBuilding(CommerceTypes.COMMERCE_GOLD, ePalace), pCity.getBuildingCommerceByBuilding(CommerceTypes.COMMERCE_CULTURE, ePalace))
	def library():
		return (pCity.getBuildingCommerceByBuilding(CommerceTypes.COMMERCE_RESEARCH, eLibrary), pCity.getDynamicBuildingYieldByBuilding(YieldTypes.YIELD_PRODUCTION, eLibrary))
	(iGold, iCulture) = palace()
	giveTrait(INDIA, 'TRAIT_TEST_BUILDING_ERA')
	t.check('palace in the ancient era', palace(), (iGold, iCulture))
	yield 1
	pPlayer.setCurrentEra(1)
	pCity.setNumRealBuilding(eLibrary, 1)
	t.check('palace in the classical era', palace(), (iGold + 5, iCulture + 7))
	t.check('library built in the classical era', library(), (0, 0))
	yield 1
	pPlayer.setCurrentEra(2)
	t.check('palace in the medieval era', palace(), (iGold + 10, iCulture + 14))
	t.check('library in the medieval era', library(), (3, 2))
	pPlayer.changeFreeTraitCount(findType('TRAIT_TEST_BUILDING_ERA'), -1)
	t.check('without the trait', (palace(), library()), ((iGold, iCulture), (0, 0)))
	yield 1
	pPlayer.setCurrentEra(3)
	giveTrait(INDIA, 'TRAIT_TEST_BUILDING_ERA')
	t.check('with the trait again, an era later', (palace(), library()), ((iGold + 15, iCulture + 21), (6, 4)))
	yield RELOAD
	pPlayer = gc.getPlayer(INDIA)
	pCity = pPlayer.getCapitalCity()
	t.check('after a load', (palace(), library()), ((iGold + 15, iCulture + 21), (6, 4)))
	t.check('the trait of the human without the civic', hasTrait(HUMAN, 'TRAIT_TEST_BUILDING_ERA'), False)
	t.adopt(HUMAN, 'CIVIC_TEST_BUILDING_ERA')
	t.check('the trait of the human with the civic', hasTrait(HUMAN, 'TRAIT_TEST_BUILDING_ERA'), True)


def quickFights():
	'The fights with a unit of the human are over at once'
	pPlayer = gc.getPlayer(HUMAN)
	pPlayer.setOption(PlayerOptionTypes.PLAYEROPTION_QUICK_ATTACK, True)
	pPlayer.setOption(PlayerOptionTypes.PLAYEROPTION_QUICK_DEFENSE, True)


def attack(pUnit, pPlot):
	'The unit goes to the plot beside it, and fights the enemies there'
	pUnit.getGroup().pushMission(MissionTypes.MISSION_MOVE_TO, pPlot.getX(), pPlot.getY(), 0, False, True, MissionAITypes.NO_MISSIONAI, pUnit.plot(), pUnit)


def countUnits(iPlayer, szUnit):
	eUnit = findType(szUnit)
	iCount = 0
	(pUnit, iIter) = gc.getPlayer(iPlayer).firstUnit(False)
	while pUnit:
		if pUnit.getUnitType() == eUnit:
			iCount += 1
		(pUnit, iIter) = gc.getPlayer(iPlayer).nextUnit(iIter, False)
	return iCount


def declareWar(iPlayer, iOther):
	teamOf(iPlayer).declareWar(gc.getPlayer(iOther).getTeam(), False, WarPlanTypes.WARPLAN_LIMITED)


def makePeace(iPlayer, iOther):
	teamOf(iPlayer).makePeace(gc.getPlayer(iOther).getTeam())


def noOtherWars(*aFreePairs):
	"""From now on the only wars are those of the test, for a case with a war and turns: an AI at war pays another one to join it, mostly
	in the first turns. declareWar() and makePeace() work as before, but canDeclareWar() says no, except for the pairs of the arguments"""
	aiPlayers = [i for i in range(gc.getMAX_CIV_PLAYERS()) if gc.getPlayer(i).isAlive()]
	for iPlayer in aiPlayers:
		for iOther in aiPlayers:
			if iPlayer < iOther and (iPlayer, iOther) not in aFreePairs:
				teamOf(iPlayer).setPermanentWarPeace(gc.getPlayer(iOther).getTeam(), True)


def aroundPlots(pPlot):
	'The 8 plots around the plot, in the order of the directions: north, northeast, ...'
	return [CyMap().plot(pPlot.getX() + iX, pPlot.getY() + iY) for iX, iY in ((0, 1), (1, 1), (1, 0), (1, -1), (0, -1), (-1, -1), (-1, 0), (-1, 1))]


def facing(t):
	"""ConditionalCombat/Facing: +53 % against an attack from the front, +7 % from the side, -47 % from behind; the unit turns to its attacker.
	The promotions of a trait go to the units made after it"""
	aSides = [53, 53, 7, -47, -47, -47, 7, 53]		# for a unit that looks north
	quickFights()
	pField = CyMap().plot(10, 2)
	ePromotion = findType('PROMOTION_TEST_FACING')
	pOld = addUnit(HUMAN, 'UNIT_WARRIOR', 8, 1)
	t.adopt(HUMAN, 'CIVIC_TEST_FACING')
	pUnit = addUnit(HUMAN, 'UNIT_WARRIOR', 10, 2)
	t.check('the promotion of a unit from before the civic and of a new one', (pOld.isHasPromotion(ePromotion), pUnit.isHasPromotion(ePromotion)), (False, True))
	pUnit.turnTo(DirectionTypes.DIRECTION_NORTH)
	t.check('looking north', [pUnit.getFacingCombatPercent(pPlot) for pPlot in aroundPlots(pField)], aSides)
	t.check('moves after the turn', pUnit.movesLeft(), 0)
	pField.setImprovementType(findType('IMPROVEMENT_FORT'))
	t.check('in a fort', [pUnit.getFacingCombatPercent(pPlot) for pPlot in aroundPlots(pField)], aSides)
	pField.setImprovementType(-1)
	pCityUnit = addUnit(HUMAN, 'UNIT_WARRIOR', 5, 7)
	pCityUnit.turnTo(DirectionTypes.DIRECTION_NORTH)
	t.check('in a city', [pCityUnit.getFacingCombatPercent(pPlot) for pPlot in aroundPlots(CyMap().plot(5, 7))], [0] * 8)
	pUnit.kill(False, -1)
	# A tank of India between two warriors
	giveTrait(INDIA, 'TRAIT_TEST_FACING')
	declareWar(HUMAN, INDIA)
	pTank = addUnit(INDIA, 'UNIT_MODERN_ARMOR', 10, 2)
	(pWest, pEast) = (addUnit(HUMAN, 'UNIT_WARRIOR', 9, 2), addUnit(HUMAN, 'UNIT_WARRIOR', 11, 2))
	iStrength = pTank.baseCombatStr() * 100
	pTank.turnTo(DirectionTypes.DIRECTION_EAST)
	t.check('strength against the attack from the east and from the west', [pTank.maxCombatStr(pField, pUnit) for pUnit in (pEast, pWest)],
		[iStrength * 153 / 100, iStrength * 100 / 147])
	iWarriors = countUnits(HUMAN, 'UNIT_WARRIOR')
	attack(pWest, pField)
	yield 0
	t.check('the warrior from the west has lost', countUnits(HUMAN, 'UNIT_WARRIOR'), iWarriors - 1)
	t.check('the tank looks west', pTank.getFacingDirection(), int(DirectionTypes.DIRECTION_WEST))
	t.check('strength against the attack from the east now', pTank.maxCombatStr(pField, pEast), iStrength * 100 / 147)
	iTank = pTank.getID()
	yield RELOAD
	pTank = gc.getPlayer(INDIA).getUnit(iTank)
	t.check('the tank looks west after a load', pTank.getFacingDirection(), int(DirectionTypes.DIRECTION_WEST))
	t.check('attacks on it after a load', [pTank.getFacingCombatPercent(pPlot) for pPlot in aroundPlots(pTank.plot())], [7, -47, -47, -47, 7, 53, 53, 53])


def livingUnits(iPlayer, aiIDs):
	aUnits = [gc.getPlayer(iPlayer).getUnit(iID) for iID in aiIDs]
	return [pUnit for pUnit in aUnits if pUnit is not None and not pUnit.isNone() and not pUnit.isDead()]


def withdrawal(t):
	'ConditionalCombat/iFlatlandWithdrawal: warriors that attack a tank get away 6 times out of 10, but only on flat land without a forest'
	quickFights()
	declareWar(HUMAN, INDIA)
	pField = CyMap().plot(10, 2)
	pTank = addUnit(INDIA, 'UNIT_MODERN_ARMOR', 10, 2)
	def fight(iAttackers):
		'The warriors that are left, after as many as that have attacked'
		aiIDs = []
		for iI in range(iAttackers):
			if iI % 10 == 0:
				pTank.setDamage(0, -1)
			pUnit = addUnit(HUMAN, 'UNIT_WARRIOR', 9, 2)
			aiIDs.append(pUnit.getID())
			attack(pUnit, pField)
		return livingUnits(HUMAN, aiIDs)
	t.check('without the civic: warriors left of 20', len(fight(20)), 0)
	yield 0
	t.adopt(HUMAN, 'CIVIC_TEST_WITHDRAWAL')
	aUnits = fight(60)
	yield 0
	t.note('%d of 60 warriors have got away' % len(aUnits))
	t.check('24 to 48 of 60', 24 <= len(aUnits) <= 48, True)
	t.check('their experience', [pUnit.getExperience() for pUnit in aUnits], [5] * len(aUnits))
	for szWhat, ePlot, eFeature in (('hills', PlotTypes.PLOT_HILLS, -1), ('a forest', PlotTypes.PLOT_LAND, findType('FEATURE_FOREST')),
			('a jungle', PlotTypes.PLOT_LAND, findType('FEATURE_JUNGLE'))):
		pField.setPlotType(ePlot, True, True)
		pField.setFeatureType(eFeature, 0)
		t.check('%s: warriors left of 20' % szWhat, len(fight(20)), 0)
		yield 0
	t.check('the tank is still there', pField.getNumUnits(), 1)
	# The other way round: the warriors do not get away when they are attacked. A warrior that defends is alone on its plot
	pField.setFeatureType(-1, 0)
	pTank.kill(False, -1)
	declareWar(HUMAN, MANSA)
	giveTrait(MANSA, 'TRAIT_TEST_WITHDRAWAL')
	ePromotion = findType('PROMOTION_TEST_WITHDRAWAL')
	iKilled = 0
	for iI in range(20):
		pDefender = addUnit(MANSA, 'UNIT_WARRIOR', 10, 2)
		if iI == 0:
			t.check('the promotion of a warrior of Mansa', pDefender.isHasPromotion(ePromotion), True)
		pAttacker = addUnit(HUMAN, 'UNIT_MACEMAN', 9, 2)
		iDefender = pDefender.getID()
		attack(pAttacker, pField)
		if len(livingUnits(MANSA, [iDefender])) == 0:
			iKilled += 1
		for iMaceman in range(pField.getNumUnits()):
			pUnit = pField.getUnit(0)
			if pUnit and not pUnit.isNone():
				pUnit.kill(False, -1)
	t.check('warriors of Mansa that died as defenders, of 20', iKilled, 20)
	yield 0
	t.restore()
	pNew = addUnit(HUMAN, 'UNIT_WARRIOR', 8, 1)
	t.check('the promotion without the civic: a new unit, one from before', (pNew.isHasPromotion(ePromotion), aUnits[0].isHasPromotion(ePromotion)), (False, True))


def conditions():
	'If the human has the traits of an outmatched and of an invaded player, and the production % of the capital'
	return (hasTrait(HUMAN, 'TRAIT_TEST_COND_OUTMATCHED'), hasTrait(HUMAN, 'TRAIT_TEST_COND_INVADED'),
		gc.getPlayer(HUMAN).getCapitalCity().getBaseYieldRateModifier(YieldTypes.YIELD_PRODUCTION, 0))


def lastStand(t):
	"""ConditionalFreeTraits/bOutmatched and bInvaded: +20 % production in a war with enemies that are stronger together, +30 % with
	soldiers of an enemy in the land. BarbarianExperience and iBarbarianCapturePercent of the promotions"""
	(pHuman, pIndia, pMansa) = [teamOf(iPlayer) for iPlayer in (HUMAN, INDIA, MANSA)]
	iProduction = conditions()[2]
	noOtherWars()
	for iPlayer, iTanks in ((HUMAN, 3), (INDIA, 5), (MANSA, 2)):		# out of the way, and they stay there: those of India would attack
		for iI in range(iTanks):
			addUnit(iPlayer, 'UNIT_MODERN_ARMOR', 1 + iPlayer * 10, 13).setImmobileTimer(60)
	t.note('power of the human %d, India %d, Mansa %d' % (pHuman.getPower(True), pIndia.getPower(True), pMansa.getPower(True)))
	t.adopt(HUMAN, 'CIVIC_TEST_LAST_STAND')
	t.check('in peace', conditions(), (False, False, iProduction))
	declareWar(HUMAN, MANSA)
	t.check('at war with Mansa, who is weaker', conditions(), (False, False, iProduction))
	declareWar(HUMAN, INDIA)
	t.check('at war with India too, who is stronger', conditions(), (True, False, iProduction + 20))
	makePeace(HUMAN, INDIA)
	t.check('peace with India', conditions(), (False, False, iProduction))
	for iI in range(2):
		addUnit(MANSA, 'UNIT_MODERN_ARMOR', 21, 13)
	declareWar(HUMAN, INDIA)
	makePeace(HUMAN, MANSA)
	t.restore()
	t.check('without the civic', conditions(), (False, False, iProduction))
	t.adopt(HUMAN, 'CIVIC_TEST_LAST_STAND')
	t.check('with it again', conditions(), (True, False, iProduction + 20))
	addUnit(INDIA, 'UNIT_WORKER', 3, 9)
	addUnit(gc.getBARBARIAN_PLAYER(), 'UNIT_WARRIOR', 7, 9)
	yield 1
	t.check('a worker of India and a barbarian in the land', conditions()[1], False)
	pTank = addUnit(INDIA, 'UNIT_MODERN_ARMOR', 3, 5)
	pTank.setImmobileTimer(3)
	iTank = pTank.getID()
	yield 1
	t.check('a tank of India in the land', conditions()[1:], (True, iProduction + 50))
	gc.getPlayer(INDIA).getUnit(iTank).kill(False, -1)
	yield 1
	t.check('the tank is gone', conditions()[1], False)


def barbarianFights(t):
	'BarbarianExperience/bNoCap and bGreatGeneral, and CombatSpoils/iBarbarianCapturePercent, of the promotions of the last stand'
	quickFights()
	pPlayer = gc.getPlayer(HUMAN)
	eBarbarians = gc.getBARBARIAN_PLAYER()
	pField = CyMap().plot(10, 2)
	def fight(szAttacker, szDefender, iFights):
		'(experience of an attacker who had 20, points for the great general, new units like the enemy) after so many fights, each by another attacker'
		iPoints = pPlayer.getCombatExperience()
		iUnits = countUnits(HUMAN, szDefender)
		aiIDs = []
		for iI in range(iFights):
			addUnit(eBarbarians, szDefender, 10, 2)
			pUnit = addUnit(HUMAN, szAttacker, 9, 2)
			pUnit.setExperience(20, -1)
			aiIDs.append(pUnit.getID())
			attack(pUnit, pField)
		aUnits = livingUnits(HUMAN, aiIDs)
		iExperience = max([pUnit.getExperience() for pUnit in aUnits])
		iCaptured = countUnits(HUMAN, szDefender) - iUnits
		for pUnit in aUnits:
			pUnit.kill(False, -1)
		return (iExperience, pPlayer.getCombatExperience() - iPoints, iCaptured)
	t.check('without the civic: a maceman beats a barbarian warrior', fight('UNIT_MACEMAN', 'UNIT_WARRIOR', 4), (20, 0, 0))
	yield 0
	t.adopt(HUMAN, 'CIVIC_TEST_LAST_STAND')
	(iExperience, iPoints, iCaptured) = fight('UNIT_MACEMAN', 'UNIT_WARRIOR', 40)
	yield 0
	t.note('40 macemen: experience %d, points %d, captured %d' % (iExperience, iPoints, iCaptured))
	t.check('experience above 20', iExperience > 20, True)
	t.check('points for the great general', iPoints > 0, True)
	t.check('24 to 39 warriors captured of 40', 24 <= iCaptured <= 39, True)
	(iExperience, iPoints, iCaptured) = fight('UNIT_LONGBOWMAN', 'UNIT_WARRIOR', 4)
	yield 0
	t.check('a longbowman: experience above 20, but no points for the great general', (iExperience > 20, iPoints), (True, 0))
	(iExperience, iPoints, iCaptured) = fight('UNIT_MACEMAN', 'UNIT_WOLF', 4)
	t.check('a maceman against a wolf: experience, points, none captured', (iExperience > 20, iPoints > 0, iCaptured), (True, True, 0))
	yield 0


def justWar(t):
	"""JustWar: the causes of a war are defense (1), recovery (2) and punishment (4), and each gives the units of the trait 7 %. With Mansa:
	the human would be asked what to do with a conquered city"""
	pMansa = gc.getPlayer(MANSA)
	(eHuman, eIndia) = (gc.getPlayer(HUMAN).getTeam(), gc.getPlayer(INDIA).getTeam())
	giveTrait(MANSA, 'TRAIT_TEST_JUST_WAR')
	noOtherWars()
	pUnit = addUnit(MANSA, 'UNIT_WARRIOR', 21, 7)
	def values():
		'Causes against India, also before a war; the % of them; the % of a unit, only in a war'
		return (pMansa.getJustWarCauses(eIndia), pMansa.getJustWarCombatPercent(eIndia), pUnit.getJustWarCombatModifier(INDIA))
	t.check('in peace', values(), (0, 0, 0))
	declareWar(INDIA, HUMAN)
	t.check('India has attacked the human: punishment', values(), (4, 7, 0))
	t.check('causes against the human', pMansa.getJustWarCauses(eHuman), 0)
	declareWar(MANSA, INDIA)
	t.check('and Mansa has attacked India', values(), (4, 7, 7))
	makePeace(INDIA, HUMAN)
	t.check('peace of India with the human', values(), (0, 0, 0))
	makePeace(INDIA, MANSA)
	declareWar(INDIA, MANSA)
	t.check('India has attacked Mansa: defense', values(), (1, 7, 7))
	gc.getPlayer(INDIA).acquireCity(cityToTake(MANSA, INDIA, 18, 2), True, False)
	t.check('India has taken a city: recovery too', values(), (3, 14, 14))
	pCity = CyMap().plot(18, 2).getPlotCity()
	pCity.setCulture(MANSA, 1000000, True)
	pMansa.acquireCity(pCity, True, False)
	t.check('Mansa has taken it back', values(), (1, 7, 7))
	gc.getPlayer(INDIA).acquireCity(cityToTake(MANSA, INDIA, 24, 2), False, True)
	t.check('Mansa has given a city away', values(), (1, 7, 7))
	(iWeariness, iUnit) = (400000, pUnit.getID())
	teamOf(MANSA).setWarWeariness(eIndia, iWeariness)
	yield RELOAD
	pMansa = gc.getPlayer(MANSA)
	pUnit = pMansa.getUnit(iUnit)
	t.check('after a load', values(), (1, 7, 7))
	yield 1
	t.check('war weariness in a just war', pMansa.getWarWearinessPercentAnger(), 0)
	pMansa.changeFreeTraitCount(findType('TRAIT_TEST_JUST_WAR'), -1)
	teamOf(MANSA).setWarWeariness(eIndia, iWeariness)
	yield 1
	t.check('war weariness without the trait', pMansa.getWarWearinessPercentAnger() > 0, True)


def justWarAttitude(t):
	'JustWar/bNoAttitudePenalty: the friends of an enemy do not mind a war with a cause'
	eIndia = gc.getPlayer(INDIA).getTeam()
	pMansa = gc.getPlayer(MANSA)
	pMansa.AI_setAttitudeExtra(INDIA, 30)
	t.check('Mansa is a friend of India', pMansa.AI_getAttitude(INDIA) >= AttitudeTypes.ATTITUDE_PLEASED, True)
	def memory():
		return pMansa.AI_getMemoryCount(HUMAN, MemoryTypes.MEMORY_DECLARED_WAR_ON_FRIEND)
	declareWar(HUMAN, INDIA)
	t.check('what Mansa remembers of a war without the trait', memory(), 1)
	makePeace(HUMAN, INDIA)
	t.adopt(HUMAN, 'CIVIC_TEST_JUST_WAR')
	declareWar(HUMAN, INDIA)
	t.check('of a war without a cause', memory(), 2)
	makePeace(HUMAN, INDIA)
	gc.getPlayer(INDIA).acquireCity(cityToTake(HUMAN, INDIA, 9, 2), True, False)
	t.check('causes of the human against India: recovery', gc.getPlayer(HUMAN).getJustWarCauses(eIndia), 2)
	declareWar(HUMAN, INDIA)
	t.check('of a war with a cause', memory(), 2)
	t.check('the war is just', gc.getPlayer(HUMAN).isJustWar(eIndia), True)
	yield 0


def provokeWar(t):
	'ProvokeWar: an AI declares war on the player; not a vassal'
	pPlayer = gc.getPlayer(HUMAN)
	(eHuman, eIndia, eMansa) = [gc.getPlayer(iPlayer).getTeam() for iPlayer in (HUMAN, INDIA, MANSA)]
	t.check('without the civic', pPlayer.canProvokeWar(INDIA), False)
	t.adopt(HUMAN, 'CIVIC_TEST_WAR_DIPLOMACY')
	t.check('with it', pPlayer.canProvokeWar(INDIA), True)
	pPlayer.provokeWar(INDIA)
	t.check('at war, and India has declared it', (teamOf(HUMAN).isAtWar(eIndia), teamOf(INDIA).isWarDeclaredOn(eHuman), teamOf(HUMAN).isWarDeclaredOn(eIndia)), (True, True, False))
	t.check('during the war', pPlayer.canProvokeWar(INDIA), False)
	makePeace(HUMAN, INDIA)
	t.check('after it', pPlayer.canProvokeWar(INDIA), True)
	teamOf(MANSA).assignVassal(eIndia, False)
	t.check('India is a vassal of Mansa', teamOf(INDIA).isVassal(eMansa), True)
	t.check('a vassal', pPlayer.canProvokeWar(INDIA), False)
	t.check('its master', pPlayer.canProvokeWar(MANSA), True)
	yield 0


def nonAggression(t):
	'iNonAggressionTurns: two AI players make the pact (each asks once in 20 turns); no war for 7 turns, then the war is possible again'
	(eIndia, eMansa) = (gc.getPlayer(INDIA).getTeam(), gc.getPlayer(MANSA).getTeam())
	t.check('turns of a pact without the trait', gc.getPlayer(INDIA).getNonAggressionTurns(MANSA), 0)
	for iPlayer, iOther in ((INDIA, MANSA), (MANSA, INDIA)):
		gc.getPlayer(iPlayer).AI_setAttitudeExtra(iOther, 30)
		giveTrait(iPlayer, 'TRAIT_TEST_WAR_DIPLOMACY')
	t.check('turns of a pact', (gc.getPlayer(INDIA).getNonAggressionTurns(MANSA), gc.getPlayer(HUMAN).getNonAggressionTurns(INDIA)), (7, 7))
	t.check('war is possible before the pact', teamOf(MANSA).canDeclareWar(eIndia), True)
	iTurns = 0
	while iTurns < 60 and not teamOf(INDIA).isNonAggressionPact(eMansa):
		yield 1
		iTurns += 1
	t.note('the pact came after %d turns' % iTurns)
	t.check('the pact', teamOf(INDIA).isNonAggressionPact(eMansa), True)
	for iPlayer in (INDIA, MANSA):		# no other pact after this one
		gc.getPlayer(iPlayer).changeFreeTraitCount(findType('TRAIT_TEST_WAR_DIPLOMACY'), -1)
	iLeft = teamOf(INDIA).getNonAggressionTurnsLeft(eMansa)
	t.check('6 or 7 turns are left (%d)' % iLeft, iLeft in (6, 7), True)
	t.check('war during the pact', (teamOf(MANSA).canDeclareWar(eIndia), teamOf(INDIA).canDeclareWar(eMansa)), (False, False))
	yield RELOAD
	t.check('turns left after a load', teamOf(INDIA).getNonAggressionTurnsLeft(eMansa), iLeft)
	yield iLeft - 1
	t.check('the last turn of the pact', (teamOf(INDIA).getNonAggressionTurnsLeft(eMansa), teamOf(MANSA).canDeclareWar(eIndia)), (1, False))
	yield 2		# as the peace treaty of BtS: the deals are looked through before the number of the turn goes up
	t.check('after it', (teamOf(INDIA).getNonAggressionTurnsLeft(eMansa), teamOf(MANSA).canDeclareWar(eIndia)), (0, True))


def surrender(iPlayer, iMaster):
	'If the player can offer its capitulation to the other one, and why it does not want to'
	pItem = TradeData()
	pItem.ItemType = TradeableItems.TRADE_SURRENDER
	pItem.iData = 0
	return (gc.getPlayer(iPlayer).canTradeItem(iMaster, pItem, False), gc.getPlayer(iPlayer).getTradeDenial(iMaster, pItem))


def submission(t):
	'Submission: an AI can capitulate in peace, out of fear and not for its attitude; an AI with the trait asks for it when it plans a war'
	(eIndia, eMansa) = (gc.getPlayer(INDIA).getTeam(), gc.getPlayer(MANSA).getTeam())
	gc.getPlayer(INDIA).getCapitalCity().setPopulation(1)		# only those with less than half of the land or the citizens give in (BtS)
	gc.getPlayer(INDIA).AI_setAttitudeExtra(HUMAN, -30)
	t.check('without the civic', (teamOf(HUMAN).isSubmissionBeforeWar(), surrender(INDIA, HUMAN)[0]), (False, False))
	t.adopt(HUMAN, 'CIVIC_TEST_SUBMISSION')
	t.check('with it', (teamOf(HUMAN).isSubmissionBeforeWar(), surrender(INDIA, HUMAN)[0]), (True, True))
	for iI in range(3):
		addUnit(INDIA, 'UNIT_MODERN_ARMOR', 14, 7)
	t.check('India does not fear a weaker one', surrender(INDIA, HUMAN)[1], DenialTypes.DENIAL_POWER_US)
	for iI in range(16):
		addUnit(HUMAN, 'UNIT_MODERN_ARMOR', 1, 13)
	t.check('India is furious', gc.getPlayer(INDIA).AI_getAttitude(HUMAN), AttitudeTypes.ATTITUDE_FURIOUS)
	t.check('but gives in to a much stronger one', surrender(INDIA, HUMAN)[1], DenialTypes.NO_DENIAL)
	t.restore()
	t.check('without the civic again', surrender(INDIA, HUMAN)[0], False)
	yield 0


def buyCity(t):
	'BuyCity of the missions: the gates of a city that is not the capital open to the army beside it; and the points for it each turn'
	pPlayer = gc.getPlayer(HUMAN)
	eIndia = gc.getPlayer(INDIA).getTeam()
	eMission = findType('ESPIONAGEMISSION_TEST_BUY_CITY')
	def points():
		return teamOf(HUMAN).getEspionagePointsAgainstTeam(eIndia)
	iPoints = points()
	yield 1
	iNormal = points() - iPoints
	t.adopt(HUMAN, 'CIVIC_TEST_BUY_CITY')
	iPoints = points()
	yield 1
	t.check('points against India in a turn, more than the %d before' % iNormal, points() - iPoints - iNormal, 300)
	teamOf(HUMAN).setEspionagePointsAgainstTeam(eIndia, 20000)
	pPlot = CyMap().plot(14, 2)
	pCity = gc.getPlayer(INDIA).initCity(14, 2)
	pCity.setNumRealBuilding(findType('BUILDING_BARRACKS'), 1)
	aiDefenders = [addUnit(INDIA, 'UNIT_ARCHER', 14, 2).getID()]
	pSpy = addUnit(HUMAN, 'UNIT_SPY', 14, 2)
	(pMaceman, pWarrior) = (addUnit(HUMAN, 'UNIT_MACEMAN', 9, 1), addUnit(HUMAN, 'UNIT_WARRIOR', 9, 1))
	def can(pPlot):
		return pPlayer.canDoEspionageMission(eMission, INDIA, pPlot, -1)
	def cost():
		return pPlayer.getEspionageMissionCost(eMission, INDIA, pPlot, -1)
	t.check('in peace', can(pPlot), False)
	declareWar(HUMAN, INDIA)
	t.check('at war without an army', can(pPlot), False)
	pMaceman.setXY(14, 3, False, True, False)
	pWarrior.setXY(13, 2, False, True, False)
	t.check('with an army beside the city', can(pPlot), True)
	addUnit(HUMAN, 'UNIT_MACEMAN', 14, 8)
	t.check('the capital, with an army beside it', can(CyMap().plot(14, 7)), False)
	iCost = cost()
	aiDefenders.append(addUnit(INDIA, 'UNIT_ARCHER', 14, 2).getID())
	iDefended = cost()
	pCity.setPopulation(3)
	iPopulous = cost()
	iAll = gc.getDefineINT('ESPIONAGE_CITY_POP_EACH_MOD')		# for every mission
	t.note('cost %d, with a second defender %d, with 3 citizens %d' % (iCost, iDefended, iPopulous))
	t.check('% of the cost with a second defender: 150 / 125', abs(iDefended * 100 / iCost - 120) <= 1, True)
	t.check('% of the cost with 3 citizens', abs(iPopulous * 100 / iDefended - 120 * (100 + 2 * iAll) / 100) <= 1, True)
	iPoints = points()
	pPlayer.doEspionageMission(eMission, INDIA, pPlot, -1, pSpy)
	pCity = pPlot.getPlotCity()
	t.check('owner, citizens, turns of the revolt', (pCity.getOwner(), pCity.getPopulation(), pCity.getOccupationTimer()), (HUMAN, 3, 0))
	t.check('its barracks', pCity.getNumRealBuilding(findType('BUILDING_BARRACKS')), 1)
	t.check('the maceman, the strongest beside the city, is in it and has no moves left', (pMaceman.getX(), pMaceman.getY(), pMaceman.movesLeft()), (14, 2, 0))
	t.check('the warrior has not moved', (pWarrior.getX(), pWarrior.getY()), (13, 2))
	aDefenders = livingUnits(INDIA, aiDefenders)
	t.check('the defenders live, outside', (len(aDefenders), len([1 for pUnit in aDefenders if pUnit.getX() == 14 and pUnit.getY() == 2])), (2, 0))
	yield 0


def cityToTake(iPlayer, iTaker, x, y):
	'A new city of the player that the other one can conquer without razing it: more than one citizen, and the culture of the other one'
	pCity = gc.getPlayer(iPlayer).initCity(x, y)
	pCity.setPopulation(5)
	pCity.setCulture(iTaker, 100000, True)
	return pCity


def submissionDemand(t):
	'Submission: an AI with the trait asks for the capitulation instead of starting the war it has planned. Without the trait as the control'
	for bTrait in (False, True):
		if bTrait:
			yield RELOAD
		(eIndia, eMansa) = (gc.getPlayer(INDIA).getTeam(), gc.getPlayer(MANSA).getTeam())
		gc.getPlayer(INDIA).getCapitalCity().setPopulation(1)
		gc.getPlayer(INDIA).AI_setAttitudeExtra(MANSA, -30)		# or it could offer itself as a vassal
		if bTrait:
			giveTrait(MANSA, 'TRAIT_TEST_SUBMISSION')
		for iI in range(16):
			addUnit(MANSA, 'UNIT_MODERN_ARMOR', 21, 13)
		teamOf(MANSA).AI_setWarPlan(eIndia, WarPlanTypes.WARPLAN_PREPARING_LIMITED)
		yield 1
		t.check('Mansa has planned a war, trait %s: India is a vassal' % bTrait, teamOf(INDIA).isVassal(eMansa), bTrait)
	t.check('there was a war', teamOf(INDIA).isAtWar(eMansa), False)


def trainable(iPlayer):
	'The units the player can train, with the ones beside those of their class'
	pPlayer = gc.getPlayer(iPlayer)
	return [pPlayer.getTrainableUnit(i) for i in range(pPlayer.getNumTrainableUnits())]


def constructable(iPlayer):
	pPlayer = gc.getPlayer(iPlayer)
	return [pPlayer.getConstructableBuilding(i) for i in range(pPlayer.getNumConstructableBuildings())]


def learnUniques(t):
	'Conquest/bLearnUniqueUnits and bLearnUniqueBuildings: from a conquered city, in place of the normal ones; not from one that was given away'
	pMansa = gc.getPlayer(MANSA)
	(iWorker, iFast, iJail, iMausoleum) = [findType(szType) for szType in ('UNIT_WORKER', 'UNIT_INDIAN_FAST_WORKER', 'BUILDING_JAIL', 'BUILDING_INDIAN_MAUSOLEUM')]
	(iWorkerClass, iJailClass) = (findType('UNITCLASS_WORKER'), findType('BUILDINGCLASS_JAIL'))
	def learned():
		return (pMansa.getLearnedUnit(iWorkerClass), pMansa.getLearnedBuilding(iJailClass))
	pCapital = pMansa.getCapitalCity()
	pCapital.setNumRealBuilding(iJail, 1)
	giveTrait(MANSA, 'TRAIT_TEST_STACK')
	pMansa.acquireCity(cityToTake(INDIA, MANSA, 18, 12), False, True)
	t.check('nothing is learned from a city that India has given away', learned(), (-1, -1))
	pMansa.acquireCity(cityToTake(INDIA, MANSA, 18, 2), True, False)
	t.check('learned from a conquered city', learned(), (iFast, iMausoleum))
	t.check('the units in the list: the normal worker, the fast one', (iWorker in trainable(MANSA), iFast in trainable(MANSA)), (False, True))
	t.check('the buildings in the list: the jail, the mausoleum', (iJail in constructable(MANSA), iMausoleum in constructable(MANSA)), (False, True))
	t.check('the jail of the capital is a mausoleum', (pCapital.getNumRealBuilding(iJail), pCapital.getNumRealBuilding(iMausoleum)), (0, 1))
	yield RELOAD
	pMansa = gc.getPlayer(MANSA)
	t.check('after a load', learned(), (iFast, iMausoleum))


def stackUniques(t):
	'Conquest/bStackUniques and bLearnFromVassals: the uniques stand beside the own ones, also those of a vassal; only while a trait has the tag'
	iPlayer = 3
	(iOwn, iFast, iWorker) = [findType(szType) for szType in ('UNIT_TEST_WORKER', 'UNIT_INDIAN_FAST_WORKER', 'UNIT_WORKER')]
	(iJail, iMausoleum) = (findType('BUILDING_JAIL'), findType('BUILDING_INDIAN_MAUSOLEUM'))
	CyGame().addPlayer(iPlayer, findType('LEADER_TEST_NORMAL'), findType('CIVILIZATION_TEST'))
	pPlayer = gc.getPlayer(iPlayer)
	(eTeam, eIndia) = (pPlayer.getTeam(), gc.getPlayer(INDIA).getTeam())
	pPlayer.initCity(18, 12)
	teamOf(iPlayer).meet(eIndia, False)
	def workers():
		aiUnits = trainable(iPlayer)
		return [iUnit in aiUnits for iUnit in (iOwn, iFast, iWorker)]
	t.check('its worker, the fast one, the normal one', workers(), [True, False, False])
	giveTrait(iPlayer, 'TRAIT_TEST_STACK')
	teamOf(iPlayer).assignVassal(eIndia, False)
	t.check('India is its vassal', teamOf(INDIA).isVassal(eTeam), True)
	t.check('both workers now', workers(), [True, True, False])
	pCity = pPlayer.getCapitalCity()
	t.check('the city can train them', [pCity.canTrain(iUnit, False, False) for iUnit in (iOwn, iFast, iWorker)], [True, True, False])
	t.check('the mausoleum of India has replaced the jail', (iMausoleum in constructable(iPlayer), iJail in constructable(iPlayer)), (True, False))
	yield RELOAD
	pPlayer = gc.getPlayer(iPlayer)
	t.check('after a load', workers(), [True, True, False])
	teamOf(iPlayer).freeVassal(eIndia)
	t.check('India is free: what was learned stays', (teamOf(INDIA).isVassal(eTeam), workers()), (False, [True, True, False]))
	pPlayer.changeFreeTraitCount(findType('TRAIT_TEST_STACK'), -1)
	t.check('without the trait', workers(), [True, False, False])
	giveTrait(iPlayer, 'TRAIT_TEST_STACK')
	t.check('with the trait again', workers(), [True, True, False])


def stackBuildings(t):
	'Conquest/bStackUniques with buildings: two uniques of a class in one city, both with their effects; the normal building for another owner'
	(iGreece, iMaya) = (3, 4)
	(iOdeon, iBallCourt, iColosseum) = [findType(szType) for szType in ('BUILDING_GREEK_ODEON', 'BUILDING_MAYA_BALL_COURT', 'BUILDING_COLOSSEUM')]
	CyGame().addPlayer(iGreece, findType('LEADER_ALEXANDER'), findType('CIVILIZATION_GREECE'))
	CyGame().addPlayer(iMaya, findType('LEADER_PACAL'), findType('CIVILIZATION_MAYA'))
	pGreece = gc.getPlayer(iGreece)
	pCity = pGreece.initCity(18, 12)
	giveTech(iGreece, 'TECH_CONSTRUCTION')
	def buildings(pCity):
		return [pCity.getNumRealBuilding(iBuilding) for iBuilding in (iOdeon, iBallCourt, iColosseum)]
	def possible():
		aiBuildings = constructable(iGreece)
		return [iBuilding in aiBuildings and pGreece.getCity(iCity).canConstruct(iBuilding, False, False, False) for iBuilding in (iOdeon, iBallCourt, iColosseum)]
	iCity = pCity.getID()
	giveTrait(iGreece, 'TRAIT_TEST_STACK')
	t.check('to build: the odeon, the ball court, the colosseum', possible(), [True, False, False])
	pGreece.acquireCity(cityToTake(iMaya, iGreece, 18, 2), True, False)
	t.check('after the conquest of a city of the Maya', possible(), [True, True, False])
	iNone = pCity.getBuildingGoodHappiness()
	pCity.setNumRealBuilding(iOdeon, 1)
	iOne = pCity.getBuildingGoodHappiness() - iNone
	pCity.setNumRealBuilding(iBallCourt, 1)
	iBoth = pCity.getBuildingGoodHappiness() - iNone
	(iOdeonHappy, iBallHappy) = [gc.getBuildingInfo(iBuilding).getHappiness() for iBuilding in (iOdeon, iBallCourt)]
	t.check('both stand in one city', buildings(pCity), [1, 1, 0])
	t.check('happiness of the odeon, and of both', (iOne, iBoth), (iOdeonHappy, iOdeonHappy + iBallHappy))
	eArtist = findType('SPECIALIST_ARTIST')
	t.check('the places for artists of the odeon', pCity.getMaxSpecialistCount(eArtist), gc.getBuildingInfo(iOdeon).getSpecialistCount(eArtist))
	yield RELOAD
	pGreece = gc.getPlayer(iGreece)
	pCity = pGreece.getCity(iCity)
	t.check('after a load', (buildings(pCity), pCity.getBuildingGoodHappiness() - iNone), ([1, 1, 0], iBoth))
	gc.getPlayer(MANSA).acquireCity(pCity, False, True)
	pCity = CyMap().plot(18, 12).getPlotCity()
	t.check('Mansa has got the city: one normal colosseum', (pCity.getOwner(), buildings(pCity)), (MANSA, [0, 0, 1]))


def vassalState(t):
	'FoundingVassal/bVassalState: an AI civilization joins as the vassal of the player that founds its first city, with a team and techs of its own'
	iPlayer = 3
	CyGame().addPlayer(iPlayer, findType('LEADER_TEST_VASSAL_STATE'), findType('CIVILIZATION_TEST'))
	pPlayer = gc.getPlayer(iPlayer)
	giveTech(iPlayer, 'TECH_ASTRONOMY')
	pPlayer.found(18, 11)
	t.check('the first city', pPlayer.getNumCities(), 1)
	aiNew = [i for i in range(gc.getMAX_CIV_PLAYERS()) if i > iPlayer and gc.getPlayer(i).isAlive()]
	t.check('players that joined with it', len(aiNew), 1)
	pNew = gc.getPlayer(aiNew[0])
	t.note('joined: %s, %s' % (gc.getCivilizationInfo(pNew.getCivilizationType()).getType(), gc.getLeaderHeadInfo(pNew.getLeaderType()).getType()))
	t.check('its civilization is one of the two of the trait', gc.getCivilizationInfo(pNew.getCivilizationType()).getType() in ('CIVILIZATION_TEST_AI', 'CIVILIZATION_CELT'), True)
	pStart = pNew.getStartingPlot()
	t.check('its place is within 6 plots', plotDistance(18, 11, pStart.getX(), pStart.getY()) <= 6, True)
	t.check('a team of its own, and a vassal', (pNew.getTeam() != pPlayer.getTeam(), gc.getTeam(pNew.getTeam()).isVassal(pPlayer.getTeam())), (True, True))
	pCiv = gc.getCivilizationInfo(pNew.getCivilizationType())
	aeTechs = range(gc.getNumTechInfos())
	t.check('its techs are the first ones of its civilization', [e for e in aeTechs if gc.getTeam(pNew.getTeam()).isHasTech(e)],
		[e for e in aeTechs if pCiv.isCivilizationFreeTechs(e)])
	t.check('it has a settler', countUnits(aiNew[0], 'UNIT_SETTLER') > 0, True)
	iHappy = pPlayer.getCapitalCity().happyLevel()
	teamOf(iPlayer).freeVassal(pNew.getTeam())
	t.check('happiness of the city from the vassal', (gc.getTeam(pNew.getTeam()).isVassal(pPlayer.getTeam()), iHappy - pPlayer.getCapitalCity().happyLevel()), (False, 1))
	pPlayer.found(18, 2)
	t.check('the second city', pPlayer.getNumCities(), 2)
	t.check('nobody joins at the second city', len([i for i in range(gc.getMAX_CIV_PLAYERS()) if i > iPlayer and gc.getPlayer(i).isAlive()]), 1)
	yield 0


def pythonApi(t):
	'CyPlayer.gainBasicTraitsOf, CyUnit.joinPlayer'
	pPlayer = gc.getPlayer(HUMAN)
	def basic(iPlayer):
		return [i for i in range(gc.getNumTraitInfos()) if gc.getTraitInfo(i).isBasicTrait() and gc.getPlayer(iPlayer).hasTrait(i)]
	aiBefore = basic(HUMAN)
	aiOther = [i for i in basic(MANSA) if i not in aiBefore]
	t.note('basic traits of Mansa that the human has not: %s' % [gc.getTraitInfo(i).getType() for i in aiOther])
	pPlayer.gainBasicTraitsOf(MANSA, True, '')
	t.check('nothing without the key of a message', basic(HUMAN), aiBefore)
	pPlayer.gainBasicTraitsOf(MANSA, False, 'TXT_KEY_MISC_TRAIT_GAINED_BY_FRIENDLY')
	aiGained = [i for i in basic(HUMAN) if i not in aiBefore]
	t.check('one of them is gained', (len(aiGained), [i for i in aiGained if i not in aiOther]), (1, []))
	pPlayer.gainBasicTraitsOf(MANSA, True, 'TXT_KEY_MISC_TRAIT_GAINED_BY_FRIENDLY')
	t.check('all of them are gained', [i for i in basic(HUMAN) if i not in aiBefore], aiOther)
	pUnit = addUnit(INDIA, 'UNIT_ARCHER', 9, 2)
	pUnit.setExperience(17, -1)
	(eArcher, ePromotion) = (findType('UNIT_ARCHER'), findType('PROMOTION_COMBAT1'))
	pUnit.setHasPromotion(ePromotion, True)
	(iUnits, iIndia) = (pPlayer.getNumUnits(), countUnits(INDIA, 'UNIT_ARCHER'))
	pUnit.joinPlayer(HUMAN)
	yield 1
	pPlot = CyMap().plot(9, 2)
	aUnits = [pPlot.getUnit(i) for i in range(pPlot.getNumUnits())]
	t.check('on the plot: owner, type, experience, promotion',
		[(pLoop.getOwner(), pLoop.getUnitType(), pLoop.getExperience(), pLoop.isHasPromotion(ePromotion)) for pLoop in aUnits], [(HUMAN, eArcher, 17, True)])
	t.check('one more for the human, one less for India', (gc.getPlayer(HUMAN).getNumUnits() - iUnits, countUnits(INDIA, 'UNIT_ARCHER') - iIndia), (1, -1))


def makeSea(aiX = range(2, 9), aiY = range(10, 14)):
	'The scenario has no water: a sea at the top edge, partly within the borders of the human. Of 28 plots, as a lake has up to 9'
	for x in aiX:
		for y in aiY:
			CyMap().plot(x, y).setPlotType(PlotTypes.PLOT_OCEAN, True, True)


def coastalCombat(t):
	'ConditionalCombat/iCoastal of a promotion, which a trait gives to every unit made after it: 20 % of the strength of the unit'
	makeSea()
	CyMap().plot(11, 2).setPlotType(PlotTypes.PLOT_OCEAN, True, True)
	t.check('the sea and the lake', (CyMap().plot(5, 10).isLake(), CyMap().plot(11, 2).isLake()), (False, True))
	pEnemy = addUnit(INDIA, 'UNIT_WARRIOR', 13, 1)
	aUnits = []
	for bTrait in (False, True):
		if bTrait:
			t.adopt(HUMAN, 'CIVIC_TEST_STORM')
		aUnits.append((addUnit(HUMAN, 'UNIT_ARCHER', 9, 1), addUnit(HUMAN, 'UNIT_GALLEY', 4, 10)))
	def bonus(iUnit, x, y):
		'The strength on the plot, where the units have to stand, against that of the unit without the promotion, in % of the unit'
		aiStrengths = []
		for aPair in aUnits:
			aPair[iUnit].setXY(x, y, False, True, False)
			aiStrengths.append(aPair[iUnit].maxCombatStr(CyMap().plot(x, y), pEnemy))
		return (aiStrengths[1] - aiStrengths[0]) / gc.getUnitInfo(aUnits[0][iUnit].getUnitType()).getCombat()
	t.check('an archer inland, beside the sea, beside a lake', [bonus(0, x, y) for (x, y) in ((9, 1), (4, 9), (10, 2))], [0, 20, 0])
	t.check('a galley on the coast and on the ocean', [bonus(1, x, y) for (x, y) in ((4, 10), (5, 12))], [20, 0])
	yield 0


def civicCombat(t):
	"""ConditionalCombat/CivicCombatPercents of a promotion: +20 % against Hereditary Rule, not while the owner has it too, and +5 % against
	Theocracy"""
	ePromotion = findType('PROMOTION_TEST_CIVIC_COMBAT')
	pField = CyMap().plot(10, 2)
	pUnit = addUnit(MANSA, 'UNIT_AXEMAN', 10, 2)
	pEnemy = addUnit(INDIA, 'UNIT_AXEMAN', 11, 2)
	iBase = gc.getUnitInfo(pUnit.getUnitType()).getCombat() * 100
	for iPlayer in (MANSA, INDIA):
		t.adopt(iPlayer, 'CIVIC_DESPOTISM')
		t.adopt(iPlayer, 'CIVIC_PAGANISM')
	(iPlain, iEnemyPlain) = (pUnit.maxCombatStr(pField, pEnemy), pEnemy.maxCombatStr(pEnemy.plot(), pUnit))
	def values():
		return (pUnit.getCivicCombatModifier(INDIA), pEnemy.getCivicCombatModifier(MANSA))
	t.adopt(INDIA, 'CIVIC_HEREDITARY_RULE')
	t.check('without the promotion', values(), (0, 0))
	pUnit.setHasPromotion(ePromotion, True)
	t.check('against Hereditary Rule', values(), (20, 0))
	t.check('the strength of a defender with it and without it', (pUnit.maxCombatStr(pField, pEnemy), iPlain), (iPlain + iBase / 5, iPlain))
	t.check('the strength of a defender attacked by it', pEnemy.maxCombatStr(pEnemy.plot(), pUnit) < iEnemyPlain, True)
	t.adopt(MANSA, 'CIVIC_HEREDITARY_RULE')
	t.check('the owner has Hereditary Rule too', values(), (0, 0))
	t.check('the strength of the defender now', pUnit.maxCombatStr(pField, pEnemy), iPlain)
	t.adopt(MANSA, 'CIVIC_DESPOTISM')
	t.adopt(INDIA, 'CIVIC_THEOCRACY')
	t.check('against Hereditary Rule and Theocracy', values(), (25, 0))
	t.adopt(MANSA, 'CIVIC_THEOCRACY')
	t.check('the owner has Theocracy too, without bNotOwnCivic', values(), (25, 0))
	t.adopt(INDIA, 'CIVIC_TEST_HEREDITARY_RULE')
	eReplaced = gc.getCivicInfo(findType('CIVIC_TEST_HEREDITARY_RULE')).getReplacedCivic()
	t.check('against a civic that replaces Hereditary Rule', (eReplaced, values()), (findType('CIVIC_HEREDITARY_RULE'), (25, 0)))
	t.adopt(INDIA, 'CIVIC_DESPOTISM')
	t.check('India has left it', values(), (5, 0))
	t.adopt(INDIA, 'CIVIC_HEREDITARY_RULE')
	t.adopt(gc.getBARBARIAN_PLAYER(), 'CIVIC_HEREDITARY_RULE')
	t.check('the barbarians have no government', pUnit.getCivicCombatModifier(gc.getBARBARIAN_PLAYER()), 0)
	# A ship under no flag
	makeSea()
	pShip = addUnit(MANSA, 'UNIT_FRIGATE', 5, 12)
	aEnemies = [addUnit(INDIA, szUnit, x, 12) for (szUnit, x) in (('UNIT_FRIGATE', 4), ('UNIT_PRIVATEER', 6))]
	aiPlain = [pShip.maxCombatStr(pShip.plot(), pOther) for pOther in aEnemies]
	pShip.setHasPromotion(ePromotion, True)
	t.check('a ship against a frigate and against a privateer, in % of its strength',
		[(pShip.maxCombatStr(pShip.plot(), pOther) - iOther) / gc.getUnitInfo(pShip.getUnitType()).getCombat() for (pOther, iOther) in zip(aEnemies, aiPlain)], [25, 0])
	(iUnit, iEnemy) = (pUnit.getID(), pEnemy.getID())
	yield RELOAD
	(pUnit, pEnemy) = (gc.getPlayer(MANSA).getUnit(iUnit), gc.getPlayer(INDIA).getUnit(iEnemy))
	t.check('after a load', values(), (25, 0))
	pUnit.setHasPromotion(ePromotion, False)
	t.check('the promotion is gone', values(), (0, 0))


def shipwreck(t):
	"""Shipwreck of a promotion: the cargo of a lost ship washes ashore within 2 tiles with half of its health and no moves left, and dies on the
	ocean. Without the promotion it dies everywhere"""
	makeSea()
	def lost(y, bPromotion):
		'What becomes of a spearman whose ship is lost: how far from the ship, health, moves; None: dead'
		pShip = addUnit(HUMAN, 'UNIT_GALLEON', 4, y)
		pShip.setHasPromotion(findType('PROMOTION_TEST_SHIPWRECK'), bPromotion)
		pCargo = addUnit(HUMAN, 'UNIT_SPEARMAN', 4, y)
		pCargo.setTransportUnit(pShip)
		iCargo = pCargo.getID()
		pShip.kill(False, -1)
		pCargo = gc.getPlayer(HUMAN).getUnit(iCargo)
		if not pCargo or pCargo.isNone():
			return None
		return (max(abs(pCargo.getX() - 4), abs(pCargo.getY() - y)), pCargo.plot().isWater(), pCargo.currHitPoints(), pCargo.movesLeft())
	t.check('on the coast: 1 tile from the ship, on land, half of the health, no moves', lost(10, True), (1, False, 50, 0))
	t.check('on the ocean', lost(12, True), None)
	t.check('a ship without the promotion', lost(10, False), None)
	yield 0


def storm(t):
	"""summonAtEnemyFleet: in a war that others have declared, a storm appears beside an enemy fleet in the own waters, for 2 turns, 3 times in a war
	and one at a time. It moves by itself and hurts the enemies beside it, who cannot beat it"""
	iTrait = findType('TRAIT_TEST_STORM')
	eStorm = findType('UNIT_TEST_STORM')
	makeSea()
	noOtherWars()		# with Mansa in the war of India, the war of the others does not end with the peace
	t.adopt(HUMAN, 'CIVIC_TEST_STORM')
	addUnit(HUMAN, 'UNIT_WARRIOR', 4, 9)
	def newFleet():
		pShip = addUnit(INDIA, 'UNIT_GALLEON', 5, 10)
		pShip.setImmobileTimer(60)
		return pShip.getID()
	def storms():
		'ID, turns left and distance to the ship of the storms'
		aStorms = []
		(pLoopUnit, iIter) = gc.getPlayer(HUMAN).firstUnit(False)
		while pLoopUnit:
			if pLoopUnit.getUnitType() == eStorm:
				aStorms.append((pLoopUnit.getID(), pLoopUnit.getDuration(), plotDistance(pLoopUnit.getX(), pLoopUnit.getY(), 5, 10), pLoopUnit.isAIControl()))
			(pLoopUnit, iIter) = gc.getPlayer(HUMAN).nextUnit(iIter, False)
		return aStorms
	declareWar(HUMAN, INDIA)
	iShip = newFleet()
	yield 2
	t.check('a war of our own: no storm', (teamOf(HUMAN).isAtDefensiveWar(), storms()), (False, []))
	for iWar in (1, 2):
		makePeace(HUMAN, INDIA)
		pShip = gc.getPlayer(INDIA).getUnit(iShip)
		if pShip and not pShip.isNone():
			pShip.kill(False, -1)
		yield 1		# the number of the storms goes back to 0 at the start of a turn without such a war
		t.check('in peace: storms, counter', (storms(), gc.getPlayer(HUMAN).getTraitCounter(iTrait)), ([], 0))
		declareWar(INDIA, HUMAN)
		t.check('war %d: declared by India' % iWar, teamOf(HUMAN).isAtDefensiveWar(), True)
		iShip = newFleet()
		(aiSeen, iMost, iDamage) = ([], 0, 0)
		for iTurn in range((12, 2)[iWar - 1]):
			yield 1
			aStorms = storms()
			pShip = gc.getPlayer(INDIA).getUnit(iShip)
			t.note('war %d, turn %d: storms (ID, turns left, distance, AI) %s, damage of the ship %d' % (iWar, iTurn + 1, aStorms, pShip.getDamage()))
			iMost = max(iMost, len(aStorms))
			iDamage += pShip.getDamage()
			pShip.setDamage(0, -1)
			for aStorm in aStorms:
				if aStorm[0] not in aiSeen:
					aiSeen.append(aStorm[0])
					t.check('a new storm: turns left, beside the ship, moved by the AI', (aStorm[1] in (1, 2), aStorm[2], aStorm[3]), (True, 1, True))
					aFree = [pPlot for pPlot in aroundPlots(pShip.plot()) if pPlot.isWater() and pPlot.getNumUnits() == 0]
					pStorm = gc.getPlayer(HUMAN).getUnit(aStorm[0])
					t.check('the ship can go to the open sea, and to the storm', [pShip.canMoveInto(pPlot, False, False, False) for pPlot in (aFree[0], pStorm.plot())], [True, False])
					t.check('its odds if it attacks the storm, in 1/1000', getCombatOdds(pShip, pStorm), 0)
		t.check('war %d: number of storms, at most at a time' % iWar, (len(aiSeen), iMost), ((3, 1)[iWar - 1], 1))
		t.check('the ship was damaged', iDamage > 0, True)
	pUnit = [CyMap().plot(4, 9).getUnit(i) for i in range(CyMap().plot(4, 9).getNumUnits())][0]
	t.check('the own warrior beside the sea was not', pUnit.getDamage(), 0)


def congress(t):
	"""A congress: its building needs a meeting with everybody, its owner has the chair, and the interval is 3 turns instead of 10. An AI in the
	chair makes laws; without the building they end"""
	(eSource, iBuilding) = (findType('DIPLOVOTE_CONGRESS'), findType('BUILDING_TEST_CONGRESS'))
	(eIndia, eMansa) = (gc.getPlayer(INDIA).getTeam(), gc.getPlayer(MANSA).getTeam())
	pCapital = gc.getPlayer(MANSA).getCapitalCity()
	def canBuild():
		return (teamOf(MANSA).hasMetAllCivs(), pCapital.canConstruct(iBuilding, False, False, False))
	t.check('without the trait', canBuild()[1], False)
	giveTrait(MANSA, 'TRAIT_TEST_CONGRESS')
	t.check('with it, and Mansa has met everybody', canBuild(), (True, True))
	CyGame().addPlayer(3, findType('LEADER_PACAL'), findType('CIVILIZATION_MAYA'))
	gc.getPlayer(3).initCity(0, 13)
	t.check('but not a new civilization', canBuild(), (False, False))
	teamOf(MANSA).meet(gc.getPlayer(3).getTeam(), False)
	t.check('after a meeting', canBuild(), (True, True))
	noOtherWars()
	t.check('no congress and no laws', (CyGame().isDiploVote(eSource), lawsInForce()), (False, []))
	pCapital.setPopulation(20)		# enough votes for its laws
	pCapital.setNumRealBuilding(iBuilding, 1)
	t.check('the congress and its chair', (CyGame().isDiploVote(eSource), CyGame().getSecretaryGeneral(eSource)), (True, eMansa))
	aiTimers = []
	for iTurn in range(12):
		yield 1
		aiTimers.append(CyGame().getVoteTimer(eSource))
	t.check('turns to the next vote', aiTimers[:8], [3, 2, 1, 0, 3, 2, 1, 0])
	aLaws = lawsInForce()
	t.note('laws after 12 turns: %s' % aLaws)
	t.check('there are laws', len(aLaws) > 0, True)
	yield RELOAD
	t.check('after a load', lawsInForce(), aLaws)
	gc.getPlayer(MANSA).initCity(21, 2)		# Mansa lives on without the capital
	gc.getPlayer(INDIA).acquireCity(gc.getPlayer(MANSA).getCapitalCity(), True, False)
	pSeat = CyMap().plot(21, 7).getPlotCity()
	t.check('India has taken the city with the building', (pSeat.getOwner(), pSeat.getNumRealBuilding(iBuilding)), (INDIA, 1))
	t.check('the chair, and the laws', (CyGame().getSecretaryGeneral(eSource), lawsInForce()), (eIndia, aLaws))
	pSeat.setNumRealBuilding(iBuilding, 0)
	yield 1
	t.check('without the building', (lawsInForce(), CyGame().isDiploVote(eSource)), ([], False))


def lawsInForce():
	return [gc.getVoteInfo(i).getType()[9:] for i in range(gc.getNumVoteInfos()) if CyGame().isLaw(i) and CyGame().isVotePassed(i)]


def laws(t):
	"""The effects of the nine laws. An AI in the chair that likes all of them (weak, beside the sea, with friends, technologies and little
	culture) and has enough votes makes one after the other"""
	(eSource, iBuilding) = (findType('DIPLOVOTE_CONGRESS'), findType('BUILDING_TEST_CONGRESS'))
	(eHuman, eIndia, eMansa) = [gc.getPlayer(iPlayer).getTeam() for iPlayer in (HUMAN, INDIA, MANSA)]
	for x in range(18, 25):		# at the capital of Mansa
		for y in range(8, 14):
			CyMap().plot(x, y).setPlotType(PlotTypes.PLOT_OCEAN, True, True)
	(iShip, iPrivateer) = (addUnit(HUMAN, 'UNIT_GALLEON', 19, 13).getID(), addUnit(INDIA, 'UNIT_PRIVATEER', 23, 13).getID())
	gc.getPlayer(INDIA).getUnit(iPrivateer).setImmobileTimer(200)
	giveTrait(MANSA, 'TRAIT_TEST_CONGRESS')
	noOtherWars((HUMAN, MANSA))		# a law forbids a new war of these two
	giveTech(MANSA, 'TECH_PHILOSOPHY')
	gc.getPlayer(MANSA).getCapitalCity().setNumRealBuilding(iBuilding, 1)
	for iPlayer in (HUMAN, INDIA):
		gc.getPlayer(MANSA).AI_setAttitudeExtra(iPlayer, 60)
		gc.getPlayer(iPlayer).getCapitalCity().changeCulture(iPlayer, 20000, True)
		for iI in range(4):
			addUnit(iPlayer, 'UNIT_MODERN_ARMOR', gc.getPlayer(iPlayer).getCapitalCity().getX(), 7)
	pItem = TradeData()
	pItem.ItemType = TradeableItems.TRADE_VASSAL
	pItem.iData = 0
	giveTech(HUMAN, 'TECH_FEUDALISM')
	giveTech(INDIA, 'TECH_FEUDALISM')
	def option(eOption):
		return lambda: CyGame().isOption(eOption)
	def freeSeas():
		'In the waters of Mansa, without open borders'
		pPlot = CyMap().plot(20, 9)
		return (pPlot.getOwner(), gc.getPlayer(HUMAN).getUnit(iShip).canMoveInto(pPlot, False, False, False))
	def spyMission():
		'With a new spy, as India can catch it'
		pSpy = addUnit(HUMAN, 'UNIT_SPY', 14, 7)
		bMission = pSpy.canEspionage(CyMap().plot(14, 7))
		pSpy.kill(False, -1)
		return bMission
	dEffects = {
		'FREE_SEAS': (freeSeas, (MANSA, False), (MANSA, True)),
		'NO_RAZING': (option(GameOptionTypes.GAMEOPTION_NO_CITY_RAZING), False, True),
		'NO_TECH_BROKERING': (option(GameOptionTypes.GAMEOPTION_NO_TECH_BROKERING), False, True),
		'NO_CITY_FLIPPING': (option(GameOptionTypes.GAMEOPTION_NO_CITY_FLIPPING), False, True),
		'PERMANENT_ALLIANCES': (option(GameOptionTypes.GAMEOPTION_PERMANENT_ALLIANCES), False, True),
		'NO_NEW_WARS': (lambda: teamOf(HUMAN).canDeclareWar(eMansa), True, False),
		'NO_NEW_VASSALS': (lambda: gc.getPlayer(INDIA).canTradeItem(HUMAN, pItem, False), True, False),
		'NO_SPY_MISSIONS': (spyMission, True, False),
		'NO_HIDDEN_NATIONALITY': (lambda: gc.getPlayer(INDIA).getUnit(iPrivateer).getVisualOwner(), gc.getBARBARIAN_PLAYER(), INDIA),
	}
	def effects(aNames, iState):
		'The laws whose effect is not that state: 1 = without the law, 2 = with it'
		return [(szName, dEffects[szName][0]()) for szName in aNames if dEffects[szName][0]() != dEffects[szName][iState]]
	aLaws = [gc.getVoteInfo(i).getType()[9:] for i in range(gc.getNumVoteInfos()) if CyGame().isLaw(i)]
	t.check('the test knows every law', [szName for szName in aLaws if not dEffects.has_key(szName)], [])
	t.check('without laws', effects(dEffects.keys(), 1), [])
	aSeen = []
	for iTurn in range(60):
		if len(aSeen) == len(dEffects):
			break
		gc.getPlayer(MANSA).getCapitalCity().setPopulation(45)
		yield 1
		for szName in lawsInForce():
			if szName not in aSeen:
				aSeen.append(szName)
				t.check('turn %d, %s: the effect' % (iTurn + 1, szName), effects([szName], 2), [])
	t.check('laws that were not made', [szName for szName in dEffects.keys() if szName not in aSeen], [])
	t.check('all laws in force: their effects', effects(lawsInForce(), 2), [])
	says(t, 'over Mansa in the list of the scores', overWidget(WidgetTypes.WIDGET_CONTACT_CIV, MANSA), 'TXT_KEY_LAW_FORBIDS',
		[kInfo.getTextKey() for kInfo in (gc.getVoteSourceInfo(eSource), gc.getVoteInfo(findType('VOTE_LAW_NO_NEW_WARS')))])
	for iI in range(10):		# now one of the laws is against the chair, who has it repealed
		addUnit(MANSA, 'UNIT_PRIVATEER', 22, 9)
	for iTurn in range(8):
		if 'NO_HIDDEN_NATIONALITY' in lawsInForce():
			gc.getPlayer(MANSA).getCapitalCity().setPopulation(45)
			yield 1
	t.check('the law that is not in force any more, and its effect', ([szName for szName in dEffects.keys() if szName not in lawsInForce()],
		effects(['NO_HIDDEN_NATIONALITY'], 1)), (['NO_HIDDEN_NATIONALITY'], []))
	gc.getPlayer(MANSA).getCapitalCity().setNumRealBuilding(iBuilding, 0)
	yield 1
	t.check('without the building', (lawsInForce(), effects(dEffects.keys(), 1)), ([], []))


def ruleEffects(t):
	"""RuleChanges: what the constants do that ruleChanges does not look at, once without the trait and once with it, both from the start of the
	tests. A pair of expected values is (without, with)"""
	szTrait = 'TRAIT_TEST_RULE_CHANGES'
	for bTrait in (False, True):
		def check(szText, value, tExpected):
			t.check('trait %s, %s' % (bTrait, szText), value, tExpected[bTrait])
		if bTrait:
			yield RESTART
			giveTrait(HUMAN, szTrait)
		quickFights()
		(pPlayer, pIndia, pMansa) = [gc.getPlayer(iPlayer) for iPlayer in (HUMAN, INDIA, MANSA)]
		pCity = pPlayer.getCapitalCity()

		# Great people and generals: 50 % more come from the constant, and 50 % from the one of the team
		iBefore = pPlayer.getGreatPeopleThresholdModifier()
		pPlayer.createGreatPeople(findType('UNIT_ARTIST'), True, False, 5, 7)
		check('GREAT_PEOPLE_THRESHOLD_INCREASE: % more points after a great person', pPlayer.getGreatPeopleThresholdModifier() - iBefore, (100, 75))
		iBefore = pPlayer.getGreatGeneralsThresholdModifier()
		pPlayer.setCombatExperience(20)
		check('GREAT_GENERALS_THRESHOLD: generals with 20 points', pPlayer.getGreatGeneralsCreated(), (0, 1))
		pPlayer.setCombatExperience(30)
		check('GREAT_GENERALS_THRESHOLD_INCREASE: generals with 30 points then, and % more points after one',
			(pPlayer.getGreatGeneralsCreated(), pPlayer.getGreatGeneralsThresholdModifier() - iBefore), ((1, 100), (1, 75)))
		pPlayer.changeNumUnitGoldenAges(2)
		check('GOLDEN_AGE_UNITS_MULTIPLIER: great people for the third golden age', pPlayer.unitsRequiredForGoldenAge(), (3, 1))
		for iUnits, tExpected in ((2, (20, 22)), (10, (20, 30))):
			aUnits = [addUnit(HUMAN, 'UNIT_WARRIOR', 2, 3) for iI in range(iUnits)]
			pGeneral = addUnit(HUMAN, 'UNIT_GREAT_GENERAL', 2, 3)
			pGeneral.giveExperience()
			check('WARLORD_EXTRA_EXPERIENCE_PER_UNIT_PERCENT: experience of %d units from a great general' % iUnits,
				sum([pUnit.getExperience() for pUnit in aUnits]), tExpected)
			for pUnit in aUnits + [pGeneral]:
				pUnit.kill(False, -1)

		# Cities and technologies
		(iBefore, eTech) = (pPlayer.calculateResearchModifier(findType('TECH_POTTERY')), findType('TECH_POTTERY'))
		giveTech(HUMAN, 'TECH_FISHING')
		check('TECH_COST_KNOWN_PREREQ_MODIFIER: % more research with another prerequisite', pPlayer.calculateResearchModifier(eTech) - iBefore, (20, 40))
		iBefore = pCity.unhappyLevel(0)
		pCity.changeHurryAngerTimer(10)
		check('HURRY_POP_ANGER: more unhappy citizens after a hurry', pCity.unhappyLevel(0) - iBefore, (1, 0))
		(iHappy, iUnhappy) = (pCity.happyLevel(), pMansa.getCapitalCity().unhappyLevel(0))
		teamOf(HUMAN).assignVassal(pMansa.getTeam(), False)
		check('VASSAL_HAPPINESS: more happy citizens of the master, more unhappy ones of the vassal',
			(pCity.happyLevel() - iHappy, pMansa.getCapitalCity().unhappyLevel(0) - iUnhappy), ((1, 1), (2, 1)))

		# Units: 20 % of a horse archer, 50 % and 20 % of the promotions
		pHorse = addUnit(HUMAN, 'UNIT_HORSE_ARCHER', 2, 3)
		for szPromotion in ('PROMOTION_GUERILLA3', 'PROMOTION_FLANKING2'):
			pHorse.setHasPromotion(findType(szPromotion), True)
		check('MAX_WITHDRAWAL_PROBABILITY: withdrawal %, and 10 more are allowed',
			(pHorse.withdrawalProbability(), bool(pHorse.isPromotionValid(findType('PROMOTION_FLANKING1')))), ((90, False), (90, True)))
		declareWar(HUMAN, INDIA)
		def bonus(pDefender, pAttacker):
			'% that the defender has against the attacker, from where it stands'
			return pDefender.maxCombatStr(pDefender.plot(), pAttacker) / gc.getUnitInfo(pDefender.getUnitType()).getCombat() - 100
		(pOwn, pEnemy) = (addUnit(HUMAN, 'UNIT_WARRIOR', 9, 2), addUnit(INDIA, 'UNIT_WARRIOR', 10, 2))
		(iOwn, iEnemy) = (bonus(pOwn, pEnemy), bonus(pEnemy, pOwn))
		CyMap().plot(9, 2).setWOfRiver(True, CardinalDirectionTypes.CARDINALDIRECTION_SOUTH)
		check('RIVER_ATTACK_MODIFIER: % more for the enemy behind the river, and for the own unit behind it',
			(bonus(pEnemy, pOwn) - iEnemy, bonus(pOwn, pEnemy) - iOwn), ((25, 25), (0, 25)))
		makeSea()
		addUnit(HUMAN, 'UNIT_GALLEY', 4, 10)
		pEnemy.setXY(4, 9, False, True, False)
		pOwn.setXY(3, 9, False, True, False)
		iEnemy = bonus(pEnemy, pOwn)
		pOwn.setXY(4, 10, False, True, False)
		check('AMPHIB_ATTACK_MODIFIER: % more for the enemy against a unit on a ship', bonus(pEnemy, pOwn) - iEnemy, (50, 0))
		pEnemy.kill(False, -1)
		aiExperience = []
		for iI in range(60):		# a warrior wins one of five such fights, for 4 * 640 / 220 points
			(pOwn, pEnemy) = (addUnit(HUMAN, 'UNIT_WARRIOR', 9, 4), addUnit(INDIA, 'UNIT_MODERN_ARMOR', 10, 4))
			(iOwn, iEnemy) = (pOwn.getID(), pEnemy.getID())
			pEnemy.setDamage(84, -1)
			attack(pOwn, CyMap().plot(10, 4))
			aOwn = livingUnits(HUMAN, [iOwn])
			aiExperience += [pUnit.getExperience() for pUnit in aOwn]
			for pUnit in aOwn + livingUnits(INDIA, [iEnemy]):
				pUnit.kill(False, -1)
		t.note('%d of 60 warriors have won' % len(aiExperience))
		check('MAX_EXPERIENCE_PER_COMBAT: experience of such a victory', max(aiExperience), (10, 11))

		# The sea: a ship blockades the plots of the trade of India
		eIndia = pIndia.getTeam()
		for szTech in ('TECH_SAILING', 'TECH_ASTRONOMY'):
			giveTech(INDIA, szTech)
		def openSea():
			return [(x, y) for x in range(2, 9) for y in range(10, 14) if CyMap().plot(x, y).isTradeNetwork(eIndia)]
		for x in range(2, 9):
			for y in range(10, 14):
				CyMap().plot(x, y).setRevealed(eIndia, True, False, -1)
		aSea = openSea()
		pShip = addUnit(HUMAN, 'UNIT_FRIGATE', 8, 13)
		pShip.getGroup().pushMission(MissionTypes.MISSION_PLUNDER, -1, -1, 0, False, True, MissionAITypes.NO_MISSIONAI, pShip.plot(), pShip)
		(aNormal, aFar) = [[tPlot for tPlot in aSea if 8 - tPlot[0] > iRange] for iRange in (3, 5)]
		t.check('the ranges of the blockade differ here', len(aSea) > len(aNormal) > len(aFar) > 0, True)
		check('SHIP_BLOCKADE_RANGE: plots of the sea that are still open', openSea(), (aNormal, aFar))
		if bTrait:
			pPlayer.changeFreeTraitCount(findType(szTrait), -1)
			t.check('the ship is still there without the trait: open plots', openSea(), aNormal)
			giveTrait(HUMAN, szTrait)
		CyMap().plot(5, 12).setPlotType(PlotTypes.PLOT_LAND, True, True)
		check('OVERSEAS_TRADE_MODIFIER: trade with a city on an island, and with Delhi',
			(pCity.calculateTradeProfit(pIndia.initCity(5, 12)), pCity.calculateTradeProfit(pIndia.getCapitalCity())), ((2, 1), (3, 1)))

		# What a turn does
		pCity.changeDefenseDamage(80)
		check('MAX_CITY_DEFENSE_DAMAGE: damage of the defense after 80 %, and more is possible',
			(pCity.getDefenseDamage(), bool(pCity.isBombardable(addUnit(INDIA, 'UNIT_CATAPULT', 16, 9)))), ((80, True), (50, False)))
		pCity.setBombarded(False)
		pTank = addUnit(HUMAN, 'UNIT_MODERN_ARMOR', 12, 9)
		pTank.setDamage(50, -1)
		(iTank, iOwner) = (pTank.getID(), pTank.plot().getOwner())
		aiSpies = [addUnit(HUMAN, 'UNIT_SPY', 14, 7).getID() for iI in range(4)]
		pCity.setBuildingProduction(findType('BUILDING_STONEHENGE'), 50)
		pIndia.getCapitalCity().setNumRealBuilding(findType('BUILDING_STONEHENGE'), 1)
		pPlayer.setGold(1000)
		iGold = 1000 + pPlayer.calculateGoldRate()
		yield 1
		check('CITY_DEFENSE_DAMAGE_HEAL_RATE: damage a turn later', pCity.getDefenseDamage(), (75, 40))
		check('ENEMY_HEAL_RATE: owner of the plot of a tank, and its damage a turn later', (iOwner, pPlayer.getUnit(iTank).getDamage()), ((INDIA, 45), (INDIA, 30)))
		iGold = pPlayer.getGold() - iGold
		t.note('%d gold more than the income' % iGold)
		check('MAXED_BUILDING_GOLD_PERCENT: gold for 50 production in a wonder that India has, rounded', (iGold + 5) / 10 * 10, (50, 100))
		yield 2

		# A spy changes the civics of India, which has the trait too now
		if bTrait:
			giveTrait(INDIA, szTrait)
		(eMission, eCivic) = (findType('ESPIONAGEMISSION_SWITCH_CIVIC'), findType('CIVIC_SLAVERY'))
		teamOf(HUMAN).setHasTech(gc.getEspionageMissionInfo(eMission).getTechPrereq(), True, HUMAN, False, False)
		giveTech(INDIA, 'TECH_BRONZE_WORKING')
		t.adopt(HUMAN, 'CIVIC_SLAVERY')
		teamOf(HUMAN).setEspionagePointsAgainstTeam(eIndia, 100000)
		pDelhi = pIndia.getCapitalCity().plot()
		iCost = pPlayer.getEspionageMissionCost(eMission, INDIA, pDelhi, eCivic)
		pSpy = livingUnits(HUMAN, aiSpies)[0]
		pPlayer.doEspionageMission(eMission, INDIA, pDelhi, eCivic, pSpy)
		iPaid = 100000 - teamOf(HUMAN).getEspionagePointsAgainstTeam(eIndia)
		t.note('the mission costs %d, and %d with a spy who has waited for %d turns' % (iCost, iPaid, pSpy.getFortifyTurns()))
		check('ESPIONAGE_EACH_TURN_UNIT_COST_DECREASE: turns, and % of the cost, rounded', (pSpy.getFortifyTurns(), (iPaid * 100 / iCost + 2) / 5 * 5), ((3, 70), (3, 55)))
		check('MIN_REVOLUTION_TURNS: the civic of India, and turns to the next change', (bool(pIndia.isCivic(eCivic)), pIndia.getRevolutionTimer()), ((True, 5), (True, 1)))
		pIndia.getCapitalCity().setHasReligion(findType('RELIGION_HINDUISM'), True, False, False)
		pIndia.convert(findType('RELIGION_HINDUISM'))
		check('MIN_CONVERSION_TURNS: turns to the next change of the religion, after the anarchy', pIndia.getConversionTimer() - pIndia.getAnarchyTurns(), (5, 1))


def occupation(t):
	"""Borders/Occupation with iTurnsAfterPeace 3, iTurnsWithoutUnit 5 and bRetakeOnEnter 1: the land of an enemy where a unit ends the turn belongs to
	the player of the unit, until it goes back"""
	(x, y) = (12, 9)
	pPlot = CyMap().plot(x, y)
	(theirs, ours) = ((INDIA, -1), (HUMAN, HUMAN))
	def owners():
		'The owner and the occupier'
		return (pPlot.getOwner(), pPlot.getOccupier())
	def enter():
		return addUnit(HUMAN, 'UNIT_MODERN_ARMOR', x, y)
	noOtherWars()
	declareWar(HUMAN, INDIA)
	pTank = enter()
	yield 1
	t.check('a tank has ended the turn there, without the trait: owner, occupier', owners(), theirs)
	giveTrait(HUMAN, 'TRAIT_TEST_OCCUPATION')
	yield 1
	t.check('with the trait', owners(), ours)
	pTank.kill(False, -1)
	yield 4
	t.check('4 turns after the tank has gone', owners(), ours)
	yield 1
	t.check('5 turns after it (iTurnsWithoutUnit)', owners(), theirs)
	pTank = enter()
	yield 1
	t.check('with another tank', owners(), ours)
	pTank.kill(False, -1)
	addUnit(INDIA, 'UNIT_WORKER', x, y).kill(False, -1)
	t.check('a worker of India has been there', owners(), ours)
	addUnit(INDIA, 'UNIT_WARRIOR', x, y).kill(False, -1)
	t.check('a warrior of India has been there (bRetakeOnEnter)', owners(), theirs)
	pTank = enter()
	yield 1
	makePeace(HUMAN, INDIA)
	aTurns = []
	while pPlot.getOccupier() == HUMAN and len(aTurns) < 8:
		aTurns.append(pPlot.getOccupationTurns())
		yield 1
	t.check('after the peace: the turns that are left, turn by turn (iTurnsAfterPeace)', aTurns, [3, 2, 1, 0])
	t.check('and then', owners(), theirs)


def observer(t):
	"""The AI observe mode: the player loses every city and unit, and what the types and promotions of the units do when they die (a scout,
	a forest) does not happen. Such a scout would stay, and wait for orders in every turn of the observer"""
	pPlayer = gc.getPlayer(HUMAN)
	(eForest, ePromotion) = (findType('FEATURE_FOREST'), findType('PROMOTION_TEST_EVENTS'))
	aPlots = [(8, 3), (8, 4), (9, 3), (9, 4)]
	def addTestUnits(aPlots):
		aUnits = [addUnit(HUMAN, 'UNIT_TEST_EVENTS', x, y) for x, y in aPlots]
		for pUnit in aUnits:
			pUnit.setHasPromotion(ePromotion, True)
		return aUnits
	def forests(aPlots):
		return len([1 for x, y in aPlots if CyMap().plot(x, y).getFeatureType() == eForest])
	t.check('forests before', forests(aPlots), 0)
	iScouts = countUnits(HUMAN, 'UNIT_SCOUT')
	addTestUnits(aPlots[:1])[0].kill(False, -1)
	t.check('one of them dies in the game: scouts more, forests', (countUnits(HUMAN, 'UNIT_SCOUT') - iScouts, forests(aPlots)), (1, 1))
	addTestUnits(aPlots[1:])
	gc.getGame().startObserveMode()
	t.check('the observe mode with three of them: cities, units, alive', (pPlayer.getNumCities(), pPlayer.getNumUnits(), bool(pPlayer.isAlive())), (0, 0, True))
	t.check('forests: only that of the one before', forests(aPlots), 1)
	yield 0
	t.check('a unit that the observer gets later dies: units, forests', (addTestUnits(aPlots[1:2])[0].kill(False, -1), pPlayer.getNumUnits(), forests(aPlots))[1:], (0, 1))
	yield RESTART
	t.check('back at the start: observe mode, cities', (bool(gc.getGame().isObserveMode()), gc.getPlayer(HUMAN).getNumCities()), (False, 1))


def movingCity(t):
	"""RelocateDirection: the units in the city go along, but the ships only to water that they can be built for (iMinAreaSize: 20 plots for
	a galleon). Else they put to sea with their cargo"""
	makeSea(range(18, 25), range(8, 14))
	CyMap().plot(22, 4).setPlotType(PlotTypes.PLOT_OCEAN, True, True)
	pCity = gc.getPlayer(MANSA).getCapitalCity()
	def places(*apThings):
		return [(pThing.getX(), pThing.getY()) for pThing in apThings]
	def atSea(pShip, x, y):
		'At sea, and how far from the plot'
		return (bool(pShip.plot().isWater()), plotDistance(pShip.getX(), pShip.getY(), x, y))
	(pWarrior, pShip, pCargo) = [addUnit(MANSA, szUnit, 21, 7) for szUnit in ('UNIT_WARRIOR', 'UNIT_GALLEON', 'UNIT_WARRIOR')]
	pCargo.setTransportUnit(pShip)
	pCity.relocate(DirectionTypes.DIRECTION_EAST)
	t.check('along the coast: city, warrior, ship, warrior on the ship', places(pCity, pWarrior, pShip, pCargo), [(22, 7)] * 4)
	pCity.relocate(DirectionTypes.DIRECTION_SOUTH)
	t.check('inland: city, warrior', places(pCity, pWarrior), [(22, 6)] * 2)
	t.check('the ship is at sea, 1 plot from the old place', atSea(pShip, 22, 7), (True, 1))
	t.check('the warrior on it: still on board, at the same place', (bool(pCargo.isCargo()), places(pCargo)), (True, places(pShip)))
	(pShip, pBoat) = [addUnit(MANSA, szUnit, 22, 6) for szUnit in ('UNIT_GALLEON', 'UNIT_WORKBOAT')]
	pCity.relocate(DirectionTypes.DIRECTION_SOUTH)
	t.check('to a lake of one plot: city, warrior, work boat', places(pCity, pWarrior, pBoat), [(22, 5)] * 3)
	t.check('a galleon does not go there: at sea, 2 plots from the old place', atSea(pShip, 22, 6), (True, 2))
	yield 0


def addAIUnits(iPlayer, szUnit, eUnitAI, x, y, iNumber = 1):
	'Units with this task for the AI'
	return [gc.getPlayer(iPlayer).initUnit(findType(szUnit), x, y, eUnitAI, DirectionTypes.DIRECTION_SOUTH) for iI in range(iNumber)]


def getCities(iPlayer):
	'Where its cities are'
	aCities = []
	(pCity, iIter) = gc.getPlayer(iPlayer).firstCity(False)
	while pCity:
		aCities.append((pCity.getX(), pCity.getY()))
		(pCity, iIter) = gc.getPlayer(iPlayer).nextCity(iIter, False)
	return aCities


def workersOnRichPlots(t):
	"""The AI improves the plots to which a trait gives yields (CvCityAI::AI_lastingYieldChange). TRAIT_TEST gives 2 food and 4 commerce to a plot
	with a river on all its edges, and BtS compares the natural yields and the improvement with the yields that the plot has now: a farm seemed to
	lose more than it gives"""
	aPlots = [(20, 6), (20, 7), (20, 8), (22, 6), (22, 7), (22, 8)]
	for x in range(19, 24):
		for y in range(5, 10):
			CyMap().plot(x, y).setNOfRiver(True, CardinalDirectionTypes.CARDINALDIRECTION_EAST)
			CyMap().plot(x, y).setWOfRiver(True, CardinalDirectionTypes.CARDINALDIRECTION_SOUTH)
	giveTrait(MANSA, 'TRAIT_TEST')
	noOtherWars()
	def yields(x, y):
		return [CyMap().plot(x, y).getYield(YieldTypes(i)) for i in range(3)]
	t.check('edges at a river and food of a plot of grass', (CyMap().plot(20, 7).getRiverEdgeCount(), yields(20, 7)[0]), (4, 4))
	addAIUnits(MANSA, 'UNIT_WORKER', UnitAITypes.UNITAI_WORKER, 21, 7, 3)
	iTurns = 0
	aBuilt = []
	while iTurns < 16 and len(aBuilt) < 2:
		yield 1
		iTurns += 1
		aBuilt = [(x, y) for (x, y) in aPlots if CyMap().plot(x, y).getImprovementType() >= 0]
	t.note('improvements %s' % [(x, y, gc.getImprovementInfo(CyMap().plot(x, y).getImprovementType()).getType(), yields(x, y)) for (x, y) in aBuilt])
	t.check('at least 2 of the 6 plots improved, after %d turns' % iTurns, len(aBuilt) >= 2, True)


def settlerShip(t):
	"""SeaCities: the AI ship with a settler goes to its site in the ocean without an escort (CvUnitAI::AI_isOceanSettlerReady). In BtS it
	waits for a full ship, or for a defender and a worker, whom a small island never sends"""
	(aiX, aiY) = (range(10, 26), range(8, 14))
	makeSea(aiX, aiY)
	for x, y in ((14, 10), (16, 10), (15, 12), (17, 12)):
		CyMap().plot(x, y).setBonusType(findType('BONUS_FISH'))
	giveTech(MANSA, 'TECH_ASTRONOMY')
	giveTrait(MANSA, 'TRAIT_TEST_SEA_CITIES')
	noOtherWars()
	(pShip, ) = addAIUnits(MANSA, 'UNIT_GALLEON', UnitAITypes.UNITAI_SETTLER_SEA, 21, 7)
	(pSettler, ) = addAIUnits(MANSA, 'UNIT_SETTLER', UnitAITypes.UNITAI_SETTLE, 21, 7)
	pSettler.setTransportUnit(pShip)
	t.check('on board: units, places', (pShip.getCargo(), pShip.cargoSpace()), (1, 3))
	iTurns = 0
	aOcean = []
	while iTurns < 12 and not aOcean:
		yield 1
		iTurns += 1
		aOcean = [(x, y) for (x, y) in getCities(MANSA) if x in aiX and y in aiY]
	t.note('value of the places at sea: %s' % [(x, y, CyMap().plot(x, y).getFoundValue(MANSA)) for x in range(14, 20) for y in (10, 11, 12) if CyMap().plot(x, y).getFoundValue(MANSA) > 0])
	t.check('a city in the ocean after %d turns' % iTurns, len(aOcean), 1)


def followBorders(t):
	"""Borders/ExtendAlong: the borders of a city go on along the forests and roads joined to it, as far again as its culture range (iRange:
	so many plots), and who owns the plots there is decided by the culture as everywhere"""
	(eForest, eJungle) = (findType('FEATURE_FOREST'), findType('FEATURE_JUNGLE'))
	(eRoad, eRail) = (findType('ROUTE_ROAD'), findType('ROUTE_RAILROAD'))
	def plot(x, y):
		return CyMap().plot(x, y)
	def owners(aPlots):
		return [plot(x, y).getOwner() for x, y in aPlots]
	def capital():
		return gc.getPlayer(HUMAN).getCapitalCity()
	def setCultureRange(iRange):
		capital().setCulture(HUMAN, gc.getGame().getCultureThreshold(iRange), True)
		t.check('culture range of the capital', capital().getCultureRange(), iRange)
	# The capital is at (5, 7). North: forest. West: a road, at (1, 7) a railroad. North-east: forest, diagonally. South-east: road and forest
	# in turn. South: jungle, which only the second trait follows
	setCultureRange(2)
	for y in range(8, 14):
		plot(5, y).setFeatureType(eForest, 0)
	for x in (3, 2, 0):
		plot(x, 7).setRouteType(eRoad)
	plot(1, 7).setRouteType(eRail)
	for x, y in ((6, 8), (7, 9), (8, 10), (9, 11), (7, 5), (9, 3)):
		plot(x, y).setFeatureType(eForest, 0)
	for x, y in ((6, 6), (8, 4)):
		plot(x, y).setRouteType(eRoad)
	for y in range(0, 7):
		plot(5, y).setFeatureType(eJungle, 0)
	aNorth = [(5, 10), (5, 11)]
	aWest = [(2, 7), (1, 7)]
	aReached = aNorth + aWest + [(7, 9), (8, 10), (7, 5), (8, 4)]
	aBeyond = [(5, 12), (0, 7), (9, 11), (9, 3)]
	aJungle = [(5, 4), (5, 3), (5, 2), (5, 1)]
	yield 1
	t.check('without the trait, plots beyond the culture range', owners(aReached + aBeyond + aJungle), [-1] * 16)

	giveTrait(HUMAN, 'TRAIT_TEST_FOLLOW_BORDERS')
	yield 1
	t.check('along forest, road, railroad, diagonally, and road and forest in turn', owners(aReached), [HUMAN] * len(aReached))
	t.check('more plots beyond the culture range than it has', owners(aBeyond), [-1] * 4)
	t.check('not along jungle', owners(aJungle), [-1] * 4)
	yield 2
	t.check('two turns later: not on from the plots reached this way', owners(aBeyond), [-1] * 4)

	plot(5, 9).setFeatureType(-1, -1)
	t.check('the forest cut at (5, 9): at once, the plot and those beyond it', owners([(5, 9)] + aNorth), [HUMAN, -1, -1])
	plot(5, 9).setFeatureType(eForest, 0)
	t.check('the forest there again', owners(aNorth), [HUMAN] * 2)
	plot(3, 7).setRouteType(-1)
	t.check('the road pillaged at (3, 7)', owners(aWest), [-1] * 2)
	plot(3, 7).setRouteType(eRail)
	t.check('a railroad there', owners(aWest), [HUMAN] * 2)

	yield RELOAD
	t.check('after a load', owners(aReached), [HUMAN] * len(aReached))
	plot(5, 9).setFeatureType(-1, -1)
	t.check('after a load, the forest cut', owners(aNorth), [-1] * 2)
	plot(5, 9).setFeatureType(eForest, 0)

	setCultureRange(3)
	yield 1
	t.check('culture range 3: 3 plots beyond it', owners([(5, 11), (5, 12), (5, 13), (0, 7), (9, 11)]), [HUMAN] * 5)
	setCultureRange(2)
	t.check('culture range 2 again: at once', owners([(5, 12), (5, 13), (0, 7), (9, 11)]), [-1] * 4)

	# The second trait: jungle, 4 plots. With both traits their features and routes, and the longer reach
	giveTrait(HUMAN, 'TRAIT_TEST_FOLLOW_RANGE')
	yield 1
	t.check('iRange 4: the jungle', owners(aJungle), [HUMAN] * 4)
	t.check('iRange 4: the fifth plot', owners([(5, 0)]), [-1])
	t.check('iRange 4: the forests and roads of the other trait too', owners(aBeyond), [HUMAN] * 4)

	# A road into the land of India: who has the plot is decided by the culture
	eIndia = INDIA
	pTheirs = plot(11, 7)
	t.check('(11, 7) before the road', pTheirs.getOwner(), eIndia)
	for x in range(7, 12):
		plot(x, 7).setRouteType(eRoad)
	yield 1
	t.note('culture at (11, 7): own %d, India %d' % (pTheirs.getCulture(HUMAN), pTheirs.getCulture(INDIA)))
	t.check('the culture of the capital reaches it', pTheirs.getCulture(HUMAN) > 0, True)
	t.check('less culture than India: still theirs', pTheirs.getOwner(), eIndia)
	pTheirs.setCulture(HUMAN, pTheirs.getCulture(INDIA) + 1000, True)
	t.check('more culture than India', pTheirs.getOwner(), HUMAN)
	plot(10, 7).setRouteType(-1)
	t.check('the road cut at (10, 7): theirs at once', pTheirs.getOwner(), eIndia)
	plot(10, 7).setRouteType(eRoad)
	t.check('the road there again', pTheirs.getOwner(), HUMAN)

	# A second city with a forest to the east, away from everyone: gone with the city
	pNew = gc.getPlayer(HUMAN).initCity(10, 1)
	pNew.setCulture(HUMAN, gc.getGame().getCultureThreshold(2), True)
	for x in range(11, 15):
		plot(x, 1).setFeatureType(eForest, 0)
	yield 1
	t.check('a second city reaches along its forest', owners([(13, 1), (14, 1)]), [HUMAN] * 2)
	pNew.kill()
	t.check('the city is gone: at once', owners([(13, 1), (14, 1)]), [-1] * 2)
	t.check('the capital keeps its own', owners(aReached), [HUMAN] * len(aReached))

	gc.getPlayer(HUMAN).changeFreeTraitCount(findType('TRAIT_TEST_FOLLOW_RANGE'), -1)
	gc.getPlayer(HUMAN).changeFreeTraitCount(findType('TRAIT_TEST_FOLLOW_BORDERS'), -1)
	t.check('without the traits: at once', owners(aReached + aBeyond + aJungle), [-1] * 16)
	t.check('and the land of India', pTheirs.getOwner(), eIndia)


def commander(t):
	"""Commander of the traits: a unit that learns tactics on its level-ups, has them only around it (StackPromotions/bStackHeldOnly),
	gets the experience of the battles on its plot (iMaxExperiencePerCombat), and a great general who would be born spreads a
	learned tactic to the whole army (bFreePromotionExistingUnits)"""
	quickFights()
	(eCity, eHome) = (findType('PROMOTION_TEST_TACTIC_CITY'), findType('PROMOTION_TEST_TACTIC_HOME'))
	(eCityTrait, eHomeTrait) = (findType('TRAIT_TEST_TACTIC_CITY'), findType('TRAIT_TEST_TACTIC_HOME'))
	eUnit = findType('UNIT_TEST_COMMANDER')
	pHuman = gc.getPlayer(HUMAN)
	def plot(x, y):
		return CyMap().plot(x, y)
	def clearPlot(x, y):
		pPlot = plot(x, y)
		for pUnit in [pPlot.getUnit(i) for i in range(pPlot.getNumUnits())]:
			pUnit.kill(False, -1)
	def commanders(iPlayer):
		aUnits = []
		(pUnit, iIter) = gc.getPlayer(iPlayer).firstUnit(False)
		while pUnit:
			if pUnit.getUnitType() == eUnit:
				aUnits.append(pUnit)
			(pUnit, iIter) = gc.getPlayer(iPlayer).nextUnit(iIter, False)
		return aUnits
	def her(iPlayer = HUMAN):
		return commanders(iPlayer)[0]
	def tactics(pUnit):
		return (pUnit.isHasPromotion(eCity), pUnit.isHasPromotion(eHome))
	def move(iID, x, y):
		pHuman.getUnit(iID).setXY(x, y, False, True, True)
	def of(iID):
		return tactics(pHuman.getUnit(iID))
	def greatGeneral(iPlayer):
		'So much combat experience that a great general is born'
		pPlayer = gc.getPlayer(iPlayer)
		pPlayer.changeCombatExperience(pPlayer.greatPeopleThreshold(True) - pPlayer.getCombatExperience())
	def choose(eTrait):
		CyMessageControl().sendModNetMessage(-20261230, HUMAN, eTrait, 0, 0)

	t.adopt(HUMAN, 'CIVIC_TEST_COMMANDER')
	yield 1
	t.check('the civic gives the trait: a commander in the capital', [(p.getX(), p.getY()) for p in commanders(HUMAN)], [(5, 7)])

	clearPlot(9, 2)
	clearPlot(10, 2)
	her().setXY(9, 2, False, True, True)
	iOnPlot = addUnit(HUMAN, 'UNIT_WARRIOR', 9, 2).getID()
	iAway = addUnit(HUMAN, 'UNIT_WARRIOR', 8, 1).getID()
	t.check('no tactic yet', (tactics(her()), of(iOnPlot)), ((False, False), (False, False)))
	t.check('only she can choose a tactic: she, a warrior',
		(bool(her().isPromotionValid(eCity)), bool(pHuman.getUnit(iOnPlot).isPromotionValid(eCity))), (True, False))

	# The experience of the battles of the units on her plot, at most 1 a battle
	declareWar(HUMAN, INDIA)
	pHuman.getUnit(iOnPlot).kill(False, -1)
	aWins = []
	for iI in range(40):
		if len(aWins) >= 2:
			break
		clearPlot(10, 2)
		addUnit(INDIA, 'UNIT_WARRIOR', 10, 2)
		pAttacker = addUnit(HUMAN, 'UNIT_WARRIOR', 9, 2)
		(iID, iBefore) = (pAttacker.getID(), her().getExperience())
		attack(pAttacker, plot(10, 2))
		if livingUnits(HUMAN, [iID]):
			iGained = pHuman.getUnit(iID).getExperience()
			if iGained > 0:
				aWins.append((iGained, her().getExperience() - iBefore))
			pHuman.getUnit(iID).kill(False, -1)
		yield 0
	t.note('won attacks: (experience of the warrior, of the commander) %s' % aWins)
	t.check('2 won attacks: she gets 1 each', [iHers for iTheirs, iHers in aWins], [1, 1])
	t.check('the warriors got more than 1', min([iTheirs for iTheirs, iHers in aWins]) > 1, True)
	makePeace(HUMAN, INDIA)
	clearPlot(10, 2)
	pHuman.changeCombatExperience(-pHuman.getCombatExperience())

	# She learns the first tactic: the units on her plot have it, and only there
	iOnPlot = addUnit(HUMAN, 'UNIT_WARRIOR', 9, 2).getID()
	t.check('2 experience: her level-up is ready', bool(her().canPromote(eCity, -1)), True)
	her().promote(eCity, -1)
	t.check('learned: she, a warrior on her plot, one away', (tactics(her()), of(iOnPlot), of(iAway)),
		((True, False), (True, False), (False, False)))
	move(iOnPlot, 8, 1)
	t.check('off her plot: the warrior loses it, she keeps it', (of(iOnPlot), tactics(her())), ((False, False), (True, False)))
	move(iOnPlot, 9, 2)
	t.check('back', of(iOnPlot), (True, False))
	t.check('tactics left, ready to spread, rights',
		(pHuman.countCommanderTacticsLeft(), pHuman.countCommanderTacticsReady(), pHuman.getCommanderRights()), (2, 1, 0))

	# A great general who would be born: a right to spread instead
	(iUnits, iGenerals, iThreshold) = (pHuman.getNumUnits(), pHuman.getGreatGeneralsCreated(), pHuman.greatPeopleThreshold(True))
	greatGeneral(HUMAN)
	t.check('no great general, a right', (pHuman.getNumUnits() - iUnits, pHuman.getCommanderRights()), (0, 1))
	t.check('the threshold goes up as for a great general', (pHuman.getGreatGeneralsCreated() - iGenerals,
		pHuman.greatPeopleThreshold(True) > iThreshold, pHuman.getCombatExperience()), (1, True, 0))

	yield RELOAD
	pHuman = gc.getPlayer(HUMAN)
	t.check('after a load: the right, her tactic, the warrior', (pHuman.getCommanderRights(), tactics(her()), of(iOnPlot)),
		(1, (True, False), (True, False)))

	choose(eHomeTrait)
	yield 1
	t.check('a tactic that she has not learned cannot be spread', (pHuman.getCommanderRights(), bool(pHuman.hasTrait(eHomeTrait))), (1, False))
	choose(eCityTrait)
	yield 1
	t.check('spread: the trait, no right left', (bool(pHuman.hasTrait(eCityTrait)), pHuman.getCommanderRights()), (True, 0))
	iNew = addUnit(HUMAN, 'UNIT_WARRIOR', 8, 1).getID()
	t.check('the warrior away, and a new one', (of(iAway), of(iNew)), ((True, False), (True, False)))
	move(iOnPlot, 8, 1)
	t.check('the warrior who leaves her keeps it, she too', (of(iOnPlot), tactics(her())), ((True, False), (True, False)))
	move(iOnPlot, 9, 2)

	# The second tactic
	her().setHasPromotion(eHome, True)
	t.check('the second tactic on her plot', (of(iOnPlot), of(iAway)), ((True, True), (True, False)))
	move(iOnPlot, 8, 1)
	t.check('off her plot: only the spread one stays', of(iOnPlot), (True, False))
	move(iOnPlot, 9, 2)
	greatGeneral(HUMAN)
	t.check('a right again', pHuman.getCommanderRights(), 1)
	choose(eHomeTrait)
	yield 1
	move(iOnPlot, 8, 1)
	t.check('both spread: away from her, both', (of(iOnPlot), of(iAway), pHuman.getCommanderRights()), ((True, True), (True, True), 0))

	# Nothing left to spread: CombatLevel/bAfterTactics, a level of 5 % instead of a great general
	t.check('no level while there was a tactic to spread', (pHuman.getCombatLevel(), pHuman.getCombatLevelPercent()), (0, 0))
	(iUnits, iGenerals) = (pHuman.getNumUnits(), pHuman.getGreatGeneralsCreated())
	iBefore = pHuman.getUnit(iOnPlot).getExtraCombatPercent()
	greatGeneral(HUMAN)
	t.check('all spread: no great general, no right, the level', (pHuman.getNumUnits() - iUnits, pHuman.getCommanderRights(),
		pHuman.getGreatGeneralsCreated() - iGenerals, pHuman.getCombatLevel(), pHuman.getCombatLevelPercent()), (0, 0, 1, 1, 5))
	t.check('the warrior has 5 % more', pHuman.getUnit(iOnPlot).getExtraCombatPercent() - iBefore, 5)

	# The AI: takes the tactic on its level-up, and spreads at once
	pMansa = gc.getPlayer(MANSA)
	giveTrait(MANSA, 'TRAIT_TEST_COMMANDER')
	yield 1
	t.check('a commander for the AI', len(commanders(MANSA)), 1)
	declareWar(HUMAN, MANSA)
	clearPlot(9, 2)
	clearPlot(10, 2)
	her(MANSA).setXY(10, 2, False, True, True)
	eWarrior = findType('UNIT_WARRIOR')
	for iI in range(60):
		if len(commanders(MANSA)) == 0 or her(MANSA).isHasPromotion(eCity):
			break
		# 3 fresh defenders, so that the attacker never takes the plot and her with it
		pPlot = plot(10, 2)
		for pUnit in [pPlot.getUnit(i) for i in range(pPlot.getNumUnits())]:
			if pUnit.getUnitType() == eWarrior:
				pUnit.kill(False, -1)
		for iJ in range(3):
			addUnit(MANSA, 'UNIT_WARRIOR', 10, 2)
		clearPlot(9, 2)
		attack(addUnit(HUMAN, 'UNIT_WARRIOR', 9, 2), plot(10, 2))
		yield 0
	t.check('the AI commander has learned the first tactic', tactics(her(MANSA)), (True, False))
	iTheirs = addUnit(MANSA, 'UNIT_WARRIOR', 21, 2).getID()
	greatGeneral(MANSA)
	t.check('the AI has spread it at once', (bool(pMansa.hasTrait(eCityTrait)), pMansa.getCommanderRights(),
		pMansa.getUnit(iTheirs).isHasPromotion(eCity)), (True, 0, True))
	makePeace(HUMAN, MANSA)

	# The withdrawal % has its cap also with a promotion that was not chosen
	pUnit = addUnit(HUMAN, 'UNIT_WARRIOR', 8, 1)
	pUnit.setHasPromotion(findType('PROMOTION_TEST'), True)
	t.check('withdrawal % with a promotion of +100', pUnit.withdrawalProbability(), 90)

	# StackPromotions without bStackHeldOnly as before: a unit of the class gives the promotion to the units on its plot
	giveTrait(HUMAN, 'TRAIT_TEST_CALENDAR')
	eStack = findType('PROMOTION_TEST_STACK')
	clearPlot(9, 2)
	iSchool = addUnit(HUMAN, 'UNIT_TEST_SCHOOL_A', 9, 2).getID()
	iID = addUnit(HUMAN, 'UNIT_WARRIOR', 9, 2).getID()
	t.check('StackPromotions of another trait: beside the source', bool(pHuman.getUnit(iID).isHasPromotion(eStack)), True)
	move(iID, 8, 1)
	t.check('StackPromotions of another trait: away from it', bool(pHuman.getUnit(iID).isHasPromotion(eStack)), False)


def combatLevel(t):
	"""CombatLevel without a commander: a level and the combat % of all units for each great general, who appears as normally,
	up to iMaxLevel"""
	pHuman = gc.getPlayer(HUMAN)
	def greatGeneral():
		pHuman.changeCombatExperience(pHuman.greatPeopleThreshold(True) - pHuman.getCombatExperience())

	t.adopt(HUMAN, 'CIVIC_TEST_COMBAT_LEVEL')
	yield 1
	pWarrior = addUnit(HUMAN, 'UNIT_WARRIOR', 8, 1)
	iBefore = pWarrior.getExtraCombatPercent()
	t.check('no great general yet', (pHuman.getCombatLevel(), pHuman.getCombatLevelPercent()), (0, 0))
	aSeen = []
	for iI in range(3):
		iUnits = pHuman.getNumUnits()
		greatGeneral()
		aSeen.append((pHuman.getNumUnits() - iUnits, pHuman.getCombatLevel(), pWarrior.getExtraCombatPercent() - iBefore))
	t.check('3 great generals: (units born, level, % of a warrior)', aSeen, [(1, 1, 10), (1, 2, 20), (1, 2, 20)])
	t.check('a new warrior too', addUnit(HUMAN, 'UNIT_WARRIOR', 8, 1).getExtraCombatPercent() - iBefore, 20)
	pRome = gc.getPlayer(MANSA)
	t.check('nothing for another player', (pRome.getCombatLevel(), pRome.getCombatLevelPercent()), (0, 0))

	# with the commander too: bAfterTactics does not count a great general that becomes a right of Commander
	giveTrait(MANSA, 'TRAIT_TEST_COMMANDER')
	giveTrait(MANSA, 'TRAIT_TEST_COMBAT_LEVEL')
	yield 1
	pRome.changeCombatExperience(pRome.greatPeopleThreshold(True) - pRome.getCombatExperience())
	t.check('two traits, a great general that becomes a right: only the 10 %', (pRome.countCommanderTacticsLeft() > 0,
		pRome.getCombatLevel(), pRome.getCombatLevelPercent()), (True, 1, 10))

	yield RELOAD
	pHuman = gc.getPlayer(HUMAN)
	t.check('after a load', (pHuman.getCombatLevel(), pHuman.getCombatLevelPercent()), (2, 20))


def combatLevelActions(t):
	"""Do/iCombatLevel: levels without great generals, up to iMaxLevel of the trait and not below 0, for all the traits with CombatLevel"""
	def levels():
		pPlayer = gc.getPlayer(HUMAN)
		return (pPlayer.getCombatLevel(), pPlayer.getCombatLevelPercent())
	pHuman = gc.getPlayer(HUMAN)
	pWarrior = addUnit(HUMAN, 'UNIT_WARRIOR', 8, 1)
	iBefore = pWarrior.getExtraCombatPercent()
	giveTrait(HUMAN, 'TRAIT_TEST_COMBAT_LEVEL_ACTIONS')
	yield 0
	t.check('3 levels when the trait is gained: level, %', levels(), (3, 9))
	t.check('% of a warrior', pWarrior.getExtraCombatPercent() - iBefore, 9)
	pHuman.changeCombatExperience(pHuman.greatPeopleThreshold(True) - pHuman.getCombatExperience())
	t.check('a great general is no level without bGreatGenerals', levels(), (3, 9))
	yield RELOAD
	t.check('after a load', levels(), (3, 9))
	aeTechs = [i for i in range(gc.getNumTechInfos()) if not teamOf(HUMAN).isHasTech(i)][:3]
	aSeen = []
	for eTech in aeTechs:
		teamOf(HUMAN).setHasTech(eTech, True, HUMAN, False, True)
		yield 0
		aSeen.append(levels())
	t.check('2 levels less for each tech, not below 0', aSeen, [(1, 3), (0, 0), (0, 0)])
	# A trait that counts the great generals has the levels of the Actions too: 1 great general, -1 from the Actions
	giveTrait(HUMAN, 'TRAIT_TEST_COMBAT_LEVEL')
	yield 0
	t.check('the great general and the levels of the Actions together', levels(), (0, 0))


def oldNames(t):
	'The names that the tags of a trait had in 3.0 are still read (CvTraitInfo::readNodes, readRenamedValue)'
	pTrait = gc.getTraitInfo(findType('TRAIT_TEST_OLD_NAMES'))
	t.check('iCappedPercent', pTrait.getFoodSharingCappedPercent(), 60)
	t.check('iSeaZoneLand', pTrait.getSeaZoneLand(), 7)
	t.check('iGreatPeoplePoolPercent', pTrait.getGreatPeoplePoolPercent(), 25)
	t.check('iKeepTurns, iUnheldTurns', (pTrait.getOccupationKeepTurns(), pTrait.getOccupationUnheldTurns()), (4, 3))
	t.check('iMaxGap', pTrait.getSiegeMaxGap(), 2)
	t.check('bProvokeWar 0 turns ProvokeWar off', bool(pTrait.isProvokeWar()), False)
	t.check('ProvokeWar without bProvokeWar is on', bool(gc.getTraitInfo(findType('TRAIT_TEST_WAR_DIPLOMACY')).isProvokeWar()), True)
	yield 0


def escort(t):
	"""AI: one great general and one commander (the sources of StackPromotions) go with an army of the AI instead of being spent; a second
	great general is used as normally"""
	quickFights()
	eGeneral = findType('UNIT_GREAT_GENERAL')
	eCommander = findType('UNIT_TEST_COMMANDER')
	pMansa = gc.getPlayer(MANSA)
	def unitsOfType(eUnit):
		aUnits = []
		(pUnit, iIter) = pMansa.firstUnit(False)
		while pUnit:
			if pUnit.getUnitType() == eUnit:
				aUnits.append(pUnit)
			(pUnit, iIter) = pMansa.nextUnit(iIter, False)
		return aUnits
	def fighting(pPlot):
		return [p for p in [pPlot.getUnit(i) for i in range(pPlot.getNumUnits())] if p.getOwner() == MANSA and p.canFight()]
	def served(eUnit):
		'The units of the type that are on a plot with fighting units of the player'
		return [p for p in unitsOfType(eUnit) if len(fighting(p.plot()))]

	noOtherWars((INDIA, MANSA))
	giveTrait(MANSA, 'TRAIT_TEST_COMBAT_LEVEL')
	giveTrait(MANSA, 'TRAIT_TEST_COMMANDER')
	yield 1
	pCapital = pMansa.getCapitalCity()
	(iX, iY) = (pCapital.getX(), pCapital.getY())
	aiArmy = []
	for iI in range(6):
		aiArmy.append(pMansa.initUnit(findType('UNIT_WARRIOR'), iX, iY, UnitAITypes.UNITAI_ATTACK, DirectionTypes.DIRECTION_SOUTH).getID())
	for iI in range(2):
		pMansa.initUnit(eGeneral, iX, iY, UnitAITypes.UNITAI_GENERAL, DirectionTypes.DIRECTION_SOUTH)
	aSeen = []
	for iI in range(8):
		yield 1
		aSeen.append((len(unitsOfType(eGeneral)), len(served(eGeneral)), len(served(eCommander))))
	t.note('each turn: (great generals, those on a plot with fighting units, commanders so) %s' % aSeen)
	t.check('one great general is left, with fighting units', (len(unitsOfType(eGeneral)), len(served(eGeneral))), (1, 1))
	t.check('the commander is with fighting units', len(served(eCommander)), 1)
	if served(eGeneral):
		pGeneral = served(eGeneral)[0]
		pPlot = pGeneral.plot()
		eStack = findType('PROMOTION_TEST_STACK')
		aWith = fighting(pPlot)
		t.check('the fighting units on its plot have the promotion', (len(aWith) > 0, min([int(p.isHasPromotion(eStack)) for p in aWith] + [1])), (True, 1))

	# at war the army marches, and they go with it
	declareWar(MANSA, INDIA)
	for iI in range(8):
		pMansa.initUnit(findType('UNIT_AXEMAN'), iX, iY, UnitAITypes.UNITAI_ATTACK_CITY, DirectionTypes.DIRECTION_SOUTH)
	aSeen = []
	for iI in range(10):
		yield 1
		aSeen.append([(p.getX(), p.getY(), len(fighting(p.plot()))) for p in unitsOfType(eGeneral) + unitsOfType(eCommander)])
	t.note('each turn of the war: (x, y, fighting units on the plot) of the general and the commander %s' % aSeen)
	aAll = [tUnit for aTurn in aSeen for tUnit in aTurn]
	t.check('both lived', [len(aTurn) for aTurn in aSeen], [2] * 10)
	# PROMOTION_TEST_STACK has +1 movement: in the group of the general, the army walks 2 plots in a turn
	aiSteps = [max(abs(aSeen[i + 1][0][0] - aSeen[i][0][0]), abs(aSeen[i + 1][0][1] - aSeen[i][0][1])) for i in range(9)]
	t.note('plots that the general has walked in each turn: %s' % aiSteps)
	t.check('the army marches with the general: at least one turn of 2 plots with fighting units', len([1 for i in range(9) if aiSteps[i] >= 2 and aSeen[i + 1][0][2] >= 8]) > 0, True)
	t.check('left the capital', len([1 for tUnit in aAll if (tUnit[0], tUnit[1]) != (iX, iY)]) > 0, True)
	# the first turns the army leaves the capital, and they catch up
	t.check('from the 3rd turn on, both with fighting units on their plot', [min([tUnit[2] for tUnit in aTurn] + [99]) > 0 for aTurn in aSeen[2:]], [True] * 8)


def startBiasLatitude(t):
	'StartBiasLatitudes of CIVILIZATION_TEST and CIVILIZATION_TEST_AI (up to -1: 200) and StartBias/Latitudes of TRAIT_TEST (-45 to -20: 100): the continent and the plot'
	# The map is 26 x 14 plots with latitudes from -60 to 60: the rows 0 to 6 are south of the equator
	def fill(ePlot, aiX, aiY):
		for x in aiX:
			for y in aiY:
				CyMap().plot(x, y).setPlotType(ePlot, True, True)
	def newPlayer(iPlayer, szCivilization):
		gc.getGame().addPlayer(iPlayer, findType('LEADER_MANSA_MUSA'), findType(szCivilization))
		return gc.getPlayer(iPlayer)
	def difference(pPlayer, x, y = 3):
		'The value of the plot in the south (row 3: latitude -32) less that of the plot that mirrors it in the north'
		return pPlayer.getStartBiasValue(CyMap().plot(x, y), 1000) - pPlayer.getStartBiasValue(CyMap().plot(x, 13 - y), 1000)
	def text(iMin, iMax, iPercent):
		return CyGameTextMgr().getStartBiasLatitudeText(iMin, iMax, iPercent)
	pSouthern = newPlayer(3, 'CIVILIZATION_TEST')
	pOther = newPlayer(4, 'CIVILIZATION_INDIA')
	t.check('inland: south less north, 200 % and 100 % of 1000', difference(pSouthern, 2), 3000)
	t.check('rows 1 to 5 (latitudes -51, -42, -32, -23, -14): the first and the last are outside the latitudes of the trait', [difference(pSouthern, 2, y) for y in range(1, 6)], [2000, 3000, 3000, 3000, 2000])
	t.check('inland, a civilization without the bias', difference(pOther, 2), 0)
	t.check('inland, the bias of a civilization alone', difference(newPlayer(5, 'CIVILIZATION_TEST_AI'), 2), 2000)
	# Two islands that mirror each other, of 9 plots and then of 25: a city needs land of 21
	fill(PlotTypes.PLOT_OCEAN, range(6, 13), range(14))
	for iRadius, iTiles, iDifference in ((1, 9, 0), (2, 25, 3000)):
		for iRow in (3, 10):
			fill(PlotTypes.PLOT_LAND, range(9 - iRadius, 10 + iRadius), range(iRow - iRadius, iRow + iRadius + 1))
		t.check('the island', CyMap().plot(9, 3).area().getNumTiles(), iTiles)
		t.check('on the island of %d plots' % iTiles, difference(pSouthern, 9), iDifference)
	szHelp = CyGameTextMgr().parseTraits(findType('TRAIT_TEST'), -1, False)
	t.check('the help of TRAIT_TEST has the line', szHelp.find(text(-45, -20, 100)) >= 0, True)
	pCivilization = gc.getCivilizationInfo(findType('CIVILIZATION_TEST'))
	t.check('iMinLatitude is -90 when left out', [(pCivilization.getStartBiasLatitudeMin(i), pCivilization.getStartBiasLatitudeMax(i), pCivilization.getStartBiasLatitudePercent(i))
		for i in range(pCivilization.getNumStartBiasLatitudes())], [(-90, -1, 200)])
	for tRange in ((-90, -1), (0, 90), (-45, -20), (-10, 10), (0, 30)):
		t.note('%s: %s' % (tRange, text(tRange[0], tRange[1], 100).encode('unicode_escape')))
	yield RESTART
	# A sea along row 6 makes two continents, the northern one larger. Without the starting plots of the three players of the scenario,
	# which are in the north and would send anyone to the south
	fill(PlotTypes.PLOT_OCEAN, range(26), [6])
	for iPlayer in range(3):
		gc.getPlayer(iPlayer).setStartingPlot(CyPlot(), True)
	# Not CIVILIZATION_TEST: the cities of its trait have a radius of 4, so this small map has no plot to start on
	pSouthern = newPlayer(3, 'CIVILIZATION_TEST_AI')
	pOther = newPlayer(4, 'CIVILIZATION_INDIA')
	t.check('the plots of the north and of the south', (CyMap().plot(2, 10).area().getNumTiles(), CyMap().plot(2, 3).area().getNumTiles()), (182, 156))
	for szWho, pPlayer, bSouth in (('without the bias', pOther, False), ('with it', pSouthern, True)):
		pPlot = pPlayer.findStartingPlot(False)
		t.note('%s: the start at (%d, %d)' % (szWho, pPlot.getX(), pPlot.getY()))
		t.check('%s: a start is found, and it is in the south' % szWho, (not pPlot.isNone(), pPlot.getY() < 6), (True, bSouth))
	yield 0


def outpostPlot(x, y):
	'A plot with gold that everyone knows'
	pPlot = CyMap().plot(x, y)
	pPlot.setBonusType(findType('BONUS_GOLD'))
	return pPlot


def buildOutpost(t, x, y):
	'A worker of the human player builds the test outback there'
	pWorker = addUnit(HUMAN, 'UNIT_WORKER', x, y)
	pWorker.getGroup().pushMission(MissionTypes.MISSION_BUILD, findType('BUILD_TEST_OUTPOST'), -1, 0, False, True, MissionAITypes.NO_MISSIONAI, pWorker.plot(), pWorker)
	iTurns = 0
	while iTurns < 12 and CyMap().plot(x, y).getImprovementType() < 0:
		yield 1
		iTurns += 1
	t.check('built at (%d, %d) within 12 turns' % (x, y), CyMap().plot(x, y).getImprovementType(), findType('IMPROVEMENT_TEST_OUTPOST'))
	(pUnit, iIter) = gc.getPlayer(HUMAN).firstUnit(False)
	aWorkers = []
	while pUnit:
		if (pUnit.getX(), pUnit.getY()) == (x, y):
			aWorkers.append(pUnit)
		(pUnit, iIter) = gc.getPlayer(HUMAN).nextUnit(iIter, False)
	for pUnit in aWorkers:
		pUnit.kill(False, -1)


def outpost(t):
	"""Outpost of the improvements (the test outback): built on a resource outside the city radius and within 6 of a city, it claims its
	plot; a road connects the resource; it grows without citizens and its borders widen; a foreign city within 2 plots or foreign culture
	removes it for gold, a pillage without"""
	eGold = findType('BONUS_GOLD')
	(eSmall, eGrown) = (findType('IMPROVEMENT_TEST_OUTPOST'), findType('IMPROVEMENT_TEST_OUTPOST_GROWN'))
	eBuild = findType('BUILD_TEST_OUTPOST')
	iPercent = gc.getGameSpeedInfo(gc.getGame().getGameSpeedType()).getTrainPercent()
	def capitalGold():
		return gc.getPlayer(HUMAN).getCapitalCity().getNumBonuses(eGold)
	def money():
		return gc.getPlayer(HUMAN).getGold()
	def state(x, y):
		pPlot = CyMap().plot(x, y)
		return (pPlot.getImprovementType(), pPlot.getOwner(), pPlot.getOutpostPlayer())
	def can(x, y):
		return CyMap().plot(x, y).canBuild(eBuild, HUMAN, False)
	for x in range(0, 13):
		for y in range(0, 14):
			CyMap().plot(x, y).setRevealed(teamOf(HUMAN).getID(), True, False, -1)
	noOtherWars()
	for eTech in (gc.getBonusInfo(eGold).getTechReveal(), gc.getBonusInfo(eGold).getTechCityTrade()):
		if eTech >= 0:
			teamOf(HUMAN).setHasTech(eTech, True, HUMAN, False, False)
	for x, y in ((5, 12), (5, 13), (5, 0), (6, 9), (2, 12), (5, 11), (4, 12)):
		outpostPlot(x, y)
	t.check('without the trait', gc.getPlayer(HUMAN).canBuildByTraits(eBuild), False)
	t.adopt(HUMAN, 'CIVIC_TEST_OUTPOST')
	t.check('with it', gc.getPlayer(HUMAN).canBuildByTraits(eBuild), True)
	t.check('neutral gold 5 and 6 from the capital', (can(5, 12), can(5, 13)), (True, True))
	t.check('7 from the capital, in the city radius, no resource', (can(5, 0), can(6, 9), can(6, 12)), (False, False, False))
	szHelp = CyGameTextMgr().getImprovementHelp(eSmall, False)
	for szKey, aArguments in (('TXT_KEY_IMPROVEMENT_OUTPOST_OUTSIDE_RADIUS', ()), ('TXT_KEY_IMPROVEMENT_OUTPOST_MAX_DISTANCE', (6,)),
			('TXT_KEY_IMPROVEMENT_OUTPOST_FOREIGN_CITY', (2,)), ('TXT_KEY_IMPROVEMENT_OUTPOST_LOST_CITY', ()), ('TXT_KEY_IMPROVEMENT_OUTPOST_COMPENSATION', (50 * iPercent / 100,))):
		t.check('the help has ' + szKey, szHelp.find(CyTranslator().getText(szKey, aArguments)) >= 0, True)
	for iSlices in buildOutpost(t, 5, 12):
		yield iSlices
	t.check('claimed: improvement, owner, builder', state(5, 12), (eSmall, HUMAN, HUMAN))
	t.check('the plot next to it is not claimed', CyMap().plot(6, 12).getOwner(), -1)
	t.check('gold in the capital without a road', capitalGold(), 0)
	for y in range(8, 13):
		CyMap().plot(5, y).setRouteType(findType('ROUTE_ROAD'))
	t.check('gold in the capital with a road', capitalGold(), 1)
	iProgress = CyMap().plot(5, 12).getUpgradeProgress()
	yield 1
	t.check('grows in a turn without citizens', CyMap().plot(5, 12).getUpgradeProgress() > iProgress, True)
	yield RELOAD
	t.check('after save and load: improvement, owner, builder', state(5, 12), (eSmall, HUMAN, HUMAN))
	CyMap().plot(5, 12).setUpgradeProgress(1000)
	yield 1
	yield 1
	t.check('grown: improvement, owner, builder', state(5, 12), (eGrown, HUMAN, HUMAN))
	t.check('the borders of the grown one', [CyMap().plot(x, y).getOwner() for x, y in ((6, 12), (4, 12), (5, 11), (6, 13), (7, 12))], [HUMAN, HUMAN, HUMAN, HUMAN, -1])
	t.check('gold in the capital', capitalGold(), 1)
	# A city of another civilization 2 plots away
	t.check('India can found at (7, 12)', gc.getPlayer(INDIA).canFound(7, 12), True)
	iMoney = money()
	gc.getPlayer(INDIA).found(7, 12)
	t.check('removed by the city: improvement, builder', (CyMap().plot(5, 12).getImprovementType(), CyMap().plot(5, 12).getOutpostPlayer()), (-1, -1))
	t.check('gold for the grown one', money() - iMoney, 150 * iPercent / 100)
	t.note('owner of (5, 12) after the city: %d' % CyMap().plot(5, 12).getOwner())
	t.check('not 2 plots from a foreign city', (can(5, 12), CyMap().plot(5, 12).getOwner()), (False, -1))
	# A pillage gives nothing (of the own outpost: a unit of an AI does not act in the turn of the human)
	for iSlices in buildOutpost(t, 2, 12):
		yield iSlices
	pRaider = addUnit(HUMAN, 'UNIT_WARRIOR', 2, 12)
	iMoney = money()
	pRaider.getGroup().pushMission(MissionTypes.MISSION_PILLAGE, -1, -1, 0, False, True, MissionAITypes.NO_MISSIONAI, pRaider.plot(), pRaider)
	yield 0
	t.check('pillaged: improvement, owner, builder', state(2, 12), (-1, -1, -1))
	t.check('no gold for a pillage', money() - iMoney, 0)
	CyMap().plot(2, 12).getUnit(0).kill(False, -1)
	# An own city does not remove it
	for iSlices in buildOutpost(t, 2, 12):
		yield iSlices
	t.check('the human can found at (2, 10)', gc.getPlayer(HUMAN).canFound(2, 10), True)
	gc.getPlayer(HUMAN).found(2, 10)
	t.check('an own city 2 plots away leaves it', state(2, 12), (eSmall, HUMAN, HUMAN))
	# The culture of the other civilization takes the plot
	for iSlices in buildOutpost(t, 4, 12):
		yield iSlices
	t.check('built 3 plots from the foreign city', state(4, 12), (eSmall, HUMAN, HUMAN))
	pCity = CyMap().plot(7, 12).getPlotCity()
	pCity.setCulture(INDIA, 5000, True)
	iMoney = money()
	CyMap().plot(4, 12).setCulture(INDIA, 100000, True)
	t.check('taken by the culture: improvement, owner, builder', state(4, 12), (-1, INDIA, -1))
	t.check('gold for the small one', money() - iMoney, 50 * iPercent / 100)
	yield 0


def claimsPlot(t):
	'bClaimsPlot without Outpost: built in the city radius and far from the cities too, and a foreign city near does not remove it'
	eClaim = findType('IMPROVEMENT_TEST_CLAIM')
	eBuild = findType('BUILD_TEST_CLAIM')
	def can(x, y):
		return CyMap().plot(x, y).canBuild(eBuild, HUMAN, False)
	for x in range(0, 13):
		for y in range(0, 14):
			CyMap().plot(x, y).setRevealed(teamOf(HUMAN).getID(), True, False, -1)
	noOtherWars()
	eTech = gc.getBonusInfo(findType('BONUS_GOLD')).getTechReveal()
	if eTech >= 0:
		teamOf(HUMAN).setHasTech(eTech, True, HUMAN, False, False)
	for x, y in ((5, 12), (5, 0), (6, 9)):
		outpostPlot(x, y)
	t.adopt(HUMAN, 'CIVIC_TEST_OUTPOST')
	t.check('neutral gold, 7 from the capital, in the city radius', (can(5, 12), can(5, 0), can(6, 9)), (True, True, True))
	szHelp = CyGameTextMgr().getImprovementHelp(eClaim, False)
	t.check('the help: claims, lost to the borders, nothing about cities or gold', [szHelp.find(CyTranslator().getText('TXT_KEY_IMPROVEMENT_OUTPOST_' + szKey, ())) >= 0
		for szKey in ('CLAIM', 'LOST', 'OUTSIDE_RADIUS', 'LOST_CITY')], [True, True, False, False])
	pWorker = addUnit(HUMAN, 'UNIT_WORKER', 5, 12)
	pWorker.getGroup().pushMission(MissionTypes.MISSION_BUILD, eBuild, -1, 0, False, True, MissionAITypes.NO_MISSIONAI, pWorker.plot(), pWorker)
	iTurns = 0
	while iTurns < 12 and CyMap().plot(5, 12).getImprovementType() < 0:
		yield 1
		iTurns += 1
	pPlot = CyMap().plot(5, 12)
	t.check('built after %d turns: improvement, owner, builder' % iTurns, (pPlot.getImprovementType(), pPlot.getOwner(), pPlot.getOutpostPlayer()), (eClaim, HUMAN, HUMAN))
	iMoney = gc.getPlayer(HUMAN).getGold()
	gc.getPlayer(INDIA).found(7, 12)
	t.check('a foreign city 2 plots away leaves it', (pPlot.getImprovementType(), pPlot.getOutpostPlayer()), (eClaim, HUMAN))
	# the culture range of a new city does not reach the plot
	CyMap().plot(7, 12).getPlotCity().setCulture(INDIA, 5000, True)
	pPlot.setCulture(INDIA, 100000, True)
	t.check('foreign culture takes it, without gold', (pPlot.getImprovementType(), pPlot.getOwner(), gc.getPlayer(HUMAN).getGold() - iMoney), (-1, INDIA, 0))


def outpostAI(t):
	'An AI with the trait sends a worker out to the gold and builds the outback (CvUnitAI::AI_outpost)'
	for x in range(17, 26):
		for y in range(4, 14):
			CyMap().plot(x, y).setRevealed(teamOf(MANSA).getID(), True, False, -1)
	noOtherWars()
	for eTech in (gc.getBonusInfo(findType('BONUS_GOLD')).getTechReveal(), gc.getBonusInfo(findType('BONUS_GOLD')).getTechCityTrade()):
		if eTech >= 0:
			teamOf(MANSA).setHasTech(eTech, True, MANSA, False, False)
	giveTech(MANSA, 'TECH_THE_WHEEL')
	outpostPlot(21, 12)
	giveTrait(MANSA, 'TRAIT_TEST_OUTPOST')
	addAIUnits(MANSA, 'UNIT_WORKER', UnitAITypes.UNITAI_WORKER, 21, 7, 2)
	iTurns = 0
	while iTurns < 20 and CyMap().plot(21, 12).getImprovementType() < 0:
		yield 1
		iTurns += 1
	pPlot = CyMap().plot(21, 12)
	t.check('the AI built it after %d turns: improvement, builder' % iTurns, (pPlot.getImprovementType(), pPlot.getOutpostPlayer()), (findType('IMPROVEMENT_TEST_OUTPOST'), MANSA))
	iTurns = 0
	while iTurns < 15 and gc.getPlayer(MANSA).getCapitalCity().getNumBonuses(findType('BONUS_GOLD')) < 1:
		yield 1
		iTurns += 1
	t.check('and connected it after %d more turns' % iTurns, gc.getPlayer(MANSA).getCapitalCity().getNumBonuses(findType('BONUS_GOLD')), 1)


def citiesOf(iPlayer):
	aCities = []
	(pCity, iIter) = gc.getPlayer(iPlayer).firstCity(False)
	while pCity:
		aCities.append(pCity)
		(pCity, iIter) = gc.getPlayer(iPlayer).nextCity(iIter, False)
	return aCities


def cityPopulations(iPlayer):
	return [pCity.getPopulation() for pCity in citiesOf(iPlayer)]


def rushTakes(iPlayer):
	'What a gold rush takes from each city: 1 from the largest one and 1 from each with unhappy citizens, at least 1 stays'
	aCities = citiesOf(iPlayer)
	aPopulations = [pCity.getPopulation() for pCity in aCities]
	aTakes = []
	for iI in range(len(aCities)):
		iTake = 0
		if iI == aPopulations.index(max(aPopulations)):
			iTake = 1
		if aCities[iI].angryPopulation(0) > 0:
			iTake += 1
		aTakes.append(min(iTake, aPopulations[iI] - 1))
	return aTakes


def buildAtOnce(x, y):
	'A worker of the human player finishes the test outback there at once'
	eBuild = findType('BUILD_TEST_OUTPOST')
	pPlot = CyMap().plot(x, y)
	pPlot.changeBuildProgress(eBuild, pPlot.getBuildTime(eBuild) - 1, teamOf(HUMAN).getID())
	pWorker = addUnit(HUMAN, 'UNIT_WORKER', x, y)
	iWorker = pWorker.getID()
	pWorker.getGroup().pushMission(MissionTypes.MISSION_BUILD, eBuild, -1, 0, False, True, MissionAITypes.NO_MISSIONAI, pWorker.plot(), pWorker)
	yield 0
	pWorker = gc.getPlayer(HUMAN).getUnit(iWorker)
	if pWorker and not pWorker.isNone():
		pWorker.kill(False, -1)
	yield 0


def attractImmigrants(t):
	'Actions OnImprovementChanged and attractImmigrants of CvHookUtils.py: a new kind of resource under an outpost draws people from the civilizations met, more from their unhappy cities'
	import CvHookUtils
	(eGold, eSilver) = (findType('BONUS_GOLD'), findType('BONUS_SILVER'))
	pPlayer = gc.getPlayer(HUMAN)
	for x in range(0, 13):
		for y in range(0, 14):
			CyMap().plot(x, y).setRevealed(teamOf(HUMAN).getID(), True, False, -1)
	noOtherWars()
	for eBonus in (eGold, eSilver):
		for eTech in (gc.getBonusInfo(eBonus).getTechReveal(), gc.getBonusInfo(eBonus).getTechCityTrade()):
			if eTech >= 0:
				teamOf(HUMAN).setHasTech(eTech, True, HUMAN, False, False)
	for iPlayer in (INDIA, MANSA):
		teamOf(HUMAN).meet(gc.getPlayer(iPlayer).getTeam(), False)
	outpostPlot(5, 12)
	outpostPlot(4, 12)
	CyMap().plot(2, 12).setBonusType(eSilver)
	giveTrait(HUMAN, 'TRAIT_TEST_OUTPOST')
	giveTrait(HUMAN, 'TRAIT_TEST_GOLD_RUSH')
	pPlayer.getCapitalCity().setPopulation(3)
	gc.getPlayer(INDIA).getCapitalCity().setPopulation(9)
	pSecond = gc.getPlayer(INDIA).initCity(14, 2)
	pSecond.setPopulation(4)
	pSecond.changeHurryAngerTimer(500)
	gc.getPlayer(MANSA).getCapitalCity().setPopulation(6)
	yield 0
	def rush(x, y, szWhat, bRush):
		aiBefore = dict([(iPlayer, cityPopulations(iPlayer)) for iPlayer in (HUMAN, INDIA, MANSA)])
		aiTakes = dict([(iPlayer, rushTakes(iPlayer)) for iPlayer in (INDIA, MANSA)])
		if not bRush:
			aiTakes = dict([(iPlayer, [0] * len(aiTakes[iPlayer])) for iPlayer in aiTakes])
		for iSlices in buildAtOnce(x, y):
			yield iSlices
		t.check('%s: the outback is built' % szWhat, CyMap().plot(x, y).getImprovementType(), findType('IMPROVEMENT_TEST_OUTPOST'))
		iTotal = 0
		for iPlayer in (INDIA, MANSA):
			iTotal += sum(aiTakes[iPlayer])
			t.check('%s: the cities of player %d, takes %s' % (szWhat, iPlayer, aiTakes[iPlayer]), cityPopulations(iPlayer),
				[aiBefore[iPlayer][iI] - aiTakes[iPlayer][iI] for iI in range(len(aiTakes[iPlayer]))])
		t.check('%s: the newcomers of the human' % szWhat, sum(cityPopulations(HUMAN)) - sum(aiBefore[HUMAN]), iTotal)
	def rushed():
		return CvHookUtils.playerData(gc.getPlayer(HUMAN)).get('attractImmigrants', [])
	t.check('an unhappy city of India', pSecond.angryPopulation(0) > 0, True)
	for iSlices in rush(5, 12, 'gold', True):
		yield iSlices
	t.check('rushed for gold', rushed(), ['BONUS_GOLD'])
	for iSlices in rush(4, 12, 'gold again', False):
		yield iSlices
	for iSlices in rush(2, 12, 'silver', True):
		yield iSlices
	yield RELOAD
	pPlayer = gc.getPlayer(HUMAN)
	t.check('after save and load', rushed(), ['BONUS_GOLD', 'BONUS_SILVER'])
	# The parameters, on the gold under the first outpost
	pPlot = CyMap().plot(5, 12)
	gc.getPlayer(INDIA).getCapitalCity().setPopulation(9)
	t.check('once per kind of bonus', CvHookUtils.attractImmigrants(pPlayer, pPlot, 1, 1), 0)
	t.check('a list of bonuses without gold', CvHookUtils.attractImmigrants(pPlayer, pPlot, 1, 1, ['BONUS_SILVER'], 1, False), 0)
	t.check('the cities keep iMinPopulation', CvHookUtils.attractImmigrants(pPlayer, pPlot, 1, 1, [], 100, False), 0)
	iExpected = sum(rushTakes(INDIA)) + sum(rushTakes(MANSA))
	t.check('somebody is left to come', iExpected > 0, True)
	t.check('not once: it rushes again', CvHookUtils.attractImmigrants(pPlayer, pPlot, 1, 1, ['BONUS_GOLD'], 1, False), iExpected)
	szHelp = CyGameTextMgr().parseTraits(findType('TRAIT_TEST_GOLD_RUSH'), CivilizationTypes.NO_CIVILIZATION, False)
	t.check('the help of the trait', szHelp.find(CyTranslator().getText('TXT_KEY_TEST_GOLD_RUSH_PYTHON_TEXT', ())) >= 0, True)


def speedTurns(iTurns):
	return max(1, iTurns * gc.getGameSpeedInfo(gc.getGame().getGameSpeedType()).getGoldenAgePercent() / 100)


def capitalProduction(iPlayer):
	return gc.getPlayer(iPlayer).getCapitalCity().getBaseYieldRateModifier(YieldTypes.YIELD_PRODUCTION, 0)


def liberationCity(iFounder, iFirst, x, y):
	'''A city of iFounder that iFirst has conquered, for someone else to conquer and give back to iFounder: with so much culture of iFounder
	that BtS offers it, however near the capital of the next owner is'''
	pCity = cityToTake(iFounder, iFirst, x, y)
	pCity.setCulture(iFounder, 2000000, True)
	gc.getPlayer(iFirst).acquireCity(pCity, True, False)
	return CyMap().plot(x, y).getPlotCity()


def warEffort(t):
	'Actions OnWarDeclared and OnCityLiberated give TRAIT_TEST_WAR_EFFORT (+44 % production) for 6 and for 10 turns'
	eEffort = findType('TRAIT_TEST_WAR_EFFORT')
	def state():
		return (gc.getPlayer(HUMAN).hasTrait(eEffort), gc.getPlayer(HUMAN).getTraitTurns(eEffort))
	pPlayer = gc.getPlayer(HUMAN)
	giveTrait(HUMAN, 'TRAIT_TEST_RALLY')
	noOtherWars()
	iBefore = capitalProduction(HUMAN)
	t.check('before', state(), (False, 0))
	declareWar(HUMAN, INDIA)
	t.check('the human declares: nothing', state(), (False, 0))
	makePeace(HUMAN, INDIA)
	declareWar(INDIA, HUMAN)
	t.check('India declares: the trait, turns', state(), (True, speedTurns(6)))
	t.check('the production of the capital', capitalProduction(HUMAN) - iBefore, 44)
	t.check('India does not get it', gc.getPlayer(INDIA).hasTrait(eEffort), False)
	makePeace(INDIA, HUMAN)
	yield 1
	t.check('a turn later', state(), (True, speedTurns(6) - 1))
	yield RELOAD
	pPlayer = gc.getPlayer(HUMAN)
	t.check('after save and load', state(), (True, speedTurns(6) - 1))
	for iI in range(speedTurns(6) - 1):
		yield 1
	t.check('over', state(), (False, 0))
	t.check('the production of the capital', capitalProduction(HUMAN) - iBefore, 0)
	# A defensive pact that joins the war declares it too, as PyOnWarDeclared sees it
	giveTech(MANSA, 'TECH_MILITARY_TRADITION')
	giveTech(INDIA, 'TECH_MILITARY_TRADITION')
	teamOf(MANSA).signDefensivePact(gc.getPlayer(INDIA).getTeam())
	t.check('Mansa has a defensive pact with India', teamOf(MANSA).isDefensivePact(gc.getPlayer(INDIA).getTeam()), True)
	declareWar(HUMAN, INDIA)
	t.check('Mansa has joined against the human', teamOf(MANSA).isAtWar(pPlayer.getTeam()), True)
	t.check('the pact joining does not count (bDefensivePact)', state(), (False, 0))
	makePeace(HUMAN, INDIA)
	makePeace(HUMAN, MANSA)
	# A city given back that was not taken by conquest: bConquest keeps the Action from it
	pCity = liberationCity(INDIA, MANSA, 18, 2)
	gc.getPlayer(HUMAN).acquireCity(pCity, False, True)
	yield 0
	pCity = CyMap().plot(18, 2).getPlotCity()
	ePlayer = pCity.getLiberationPlayer(False)
	t.check('a traded city can be given back', ePlayer >= 0 and ePlayer != HUMAN, True)
	pCity.liberate(False)
	t.check('not conquered: nothing', (state(), pPlayer.getNumLiberations()), ((False, 0), 0))
	# A liberation: a city of India that Mansa had conquered
	pCity = liberationCity(INDIA, MANSA, 18, 12)
	gc.getPlayer(HUMAN).acquireCity(pCity, True, False)
	yield 0
	pCity = CyMap().plot(18, 12).getPlotCity()
	ePlayer = pCity.getLiberationPlayer(True)
	t.check('the human can liberate it to another player', ePlayer >= 0 and ePlayer != HUMAN, True)
	iBefore = capitalProduction(HUMAN)
	pCity.liberate(True)
	t.check('liberated: liberations, the trait', (pPlayer.getNumLiberations(), state()), (1, (True, speedTurns(10))))
	t.check('the production of the capital', capitalProduction(HUMAN) - iBefore, 44)
	szHelp = CyGameTextMgr().parseTraits(findType('TRAIT_TEST_RALLY'), CivilizationTypes.NO_CIVILIZATION, False)
	t.check('the help of the trait', szHelp.find(CyTranslator().getText('TXT_KEY_ACTION_ON_CITY_LIBERATED', ())) >= 0, True)


def setAttitude(iPlayer, eAttitude):
	'The attitude of iPlayer toward the human, by its extra attitude'
	pPlayer = gc.getPlayer(iPlayer)
	for iExtra in range(-30, 31):
		pPlayer.AI_setAttitudeExtra(HUMAN, iExtra)
		if pPlayer.AI_getAttitude(HUMAN) == eAttitude:
			return True
	return False


def liberateAI(t):
	'CvPlayerAI::AI_liberateCity: an AI gives back a city it conquers for a trait that reacts to a liberation, or from the LiberateAttitudeThreshold of its leader, not without open borders'
	eRally = findType('TRAIT_TEST_RALLY')
	eEffort = findType('TRAIT_TEST_WAR_EFFORT')
	noOtherWars()
	for iPlayer in (INDIA, MANSA):
		teamOf(iPlayer).meet(gc.getPlayer(HUMAN).getTeam(), False)
	gc.getPlayer(MANSA).AI_setAttitudeExtra(HUMAN, 10)
	def conquer(iPlayer, iFirst, x, y):
		pCity = liberationCity(HUMAN, iFirst, x, y)
		gc.getPlayer(iPlayer).acquireCity(pCity, True, False)
	def outcome(x, y):
		return (CyMap().plot(x, y).getPlotCity().getOwner(), gc.getPlayer(MANSA).getNumLiberations(), gc.getPlayer(MANSA).getTraitTurns(eEffort))
	giveTrait(MANSA, 'TRAIT_TEST_RALLY')
	conquer(MANSA, INDIA, 18, 2)
	yield 0
	t.check('without open borders Mansa keeps it', outcome(18, 2), (MANSA, 0, 0))
	giveTech(MANSA, 'TECH_WRITING')
	teamOf(MANSA).signOpenBorders(gc.getPlayer(HUMAN).getTeam())
	t.check('open borders of Mansa with the human', teamOf(MANSA).isOpenBorders(gc.getPlayer(HUMAN).getTeam()), True)
	gc.getPlayer(MANSA).changeFreeTraitCount(eRally, -1)
	conquer(MANSA, INDIA, 18, 6)
	yield 0
	t.check('without the trait Mansa keeps it', outcome(18, 6), (MANSA, 0, 0))
	gc.getPlayer(MANSA).changeFreeTraitCount(eRally, 1)
	conquer(MANSA, INDIA, 18, 12)
	yield 0
	t.check('with both it goes back: owner, liberations, turns of the trait of Mansa', outcome(18, 12), (HUMAN, 1, speedTurns(10)))
	# The leader of India: LiberateAttitudeThreshold ATTITUDE_PLEASED, and no trait that reacts
	giveTech(INDIA, 'TECH_WRITING')
	teamOf(INDIA).signOpenBorders(gc.getPlayer(HUMAN).getTeam())
	def india(x, y):
		return (CyMap().plot(x, y).getPlotCity().getOwner(), gc.getPlayer(INDIA).getNumLiberations())
	t.check('India is cautious', setAttitude(INDIA, AttitudeTypes.ATTITUDE_CAUTIOUS), True)
	conquer(INDIA, MANSA, 14, 2)
	yield 0
	t.check('below the threshold of its leader India keeps it', india(14, 2), (INDIA, 0))
	t.check('India is pleased', setAttitude(INDIA, AttitudeTypes.ATTITUDE_PLEASED), True)
	conquer(INDIA, MANSA, 14, 7)
	yield 0
	t.check('from the threshold on it gives the city back', india(14, 7), (HUMAN, 1))


def agenda(t):
	'Agendas: of the leader of India (AGENDA_LIBERATED_CITIES +2, up to +3; AGENDA_OCCUPIED_CITIES -3, up to -4), and of a test leader with the other signs and texts of its own'
	def text(szKey, aArgs = ()):
		return CyTranslator().getText(szKey, aArgs)
	def names(aszNames):
		szNames = aszNames[0]
		for szName in aszNames[1:]:
			szNames = text('TXT_KEY_MISC_AGENDA_NAMES', (szNames, szName))
		return szNames
	def has(iPlayer, szKey, iValue, aszNames):
		return CyGameTextMgr().getAttitudeString(iPlayer, HUMAN).find(text(szKey, (iValue, names(aszNames)))) >= 0
	def lines(iPlayer):
		'The lines of the agenda in the attitude of iPlayer, counted by their values'
		szHelp = CyGameTextMgr().getAttitudeString(iPlayer, HUMAN)
		# the part of the line between the value and the names
		return [szHelp.find(text(szKey, (1, u'#')).split(': ', 1)[1].split(u'#')[0]) >= 0 for szKey in ('TXT_KEY_MISC_ATTITUDE_AGENDA_LIBERATOR', 'TXT_KEY_MISC_ATTITUDE_AGENDA_OCCUPIER')]
	def conquer(x, y):
		pCity = cityToTake(MANSA, HUMAN, x, y)
		szName = pCity.getName()
		gc.getPlayer(HUMAN).acquireCity(pCity, True, False)
		return szName
	def give(x, y):
		pCity = liberationCity(MANSA, INDIA, x, y)
		gc.getPlayer(HUMAN).acquireCity(pCity, True, False)
		pCity = CyMap().plot(x, y).getPlotCity()
		szName = pCity.getName()
		pCity.liberate(True)
		return szName
	pPlayer = gc.getPlayer(HUMAN)
	noOtherWars()
	t.check('at the start: no line', lines(INDIA), [False, False])
	declareWar(HUMAN, MANSA)
	szA = conquer(18, 2)
	yield 0
	t.check('one occupied city: -3', (pPlayer.getNumOccupiedCities(), has(INDIA, 'TXT_KEY_MISC_ATTITUDE_AGENDA_OCCUPIER', -3, [szA])), (1, True))
	szB = conquer(18, 6)
	yield 0
	t.check('two: no further than -4, both names', (pPlayer.getNumOccupiedCities(), has(INDIA, 'TXT_KEY_MISC_ATTITUDE_AGENDA_OCCUPIER', -4, [szA, szB])), (2, True))
	makePeace(HUMAN, MANSA)
	t.check('at peace: no occupation', (pPlayer.getNumOccupiedCities(), lines(INDIA)), (0, [False, False]))
	szC = give(18, 12)
	yield 0
	t.check('one liberation: +2', (pPlayer.getNumLiberations(), has(INDIA, 'TXT_KEY_MISC_ATTITUDE_AGENDA_LIBERATOR', 2, [szC])), (1, True))
	szD = give(14, 2)
	yield 0
	t.check('two: no further than +3, both names', (pPlayer.getNumLiberations(), has(INDIA, 'TXT_KEY_MISC_ATTITUDE_AGENDA_LIBERATOR', 3, [szC, szD])), (2, True))
	yield RELOAD
	pPlayer = gc.getPlayer(HUMAN)
	t.check('after save and load', (pPlayer.getNumLiberations(), has(INDIA, 'TXT_KEY_MISC_ATTITUDE_AGENDA_LIBERATOR', 3, [szC, szD])), (2, True))
	# The other signs, without a limit, and a text of its own
	gc.getPlayer(MANSA).setPersonalityType(findType('LEADER_TEST_SUCCESSION_2'))
	t.check('a leader who dislikes liberators: -1 each', has(MANSA, 'TXT_KEY_MISC_ATTITUDE_AGENDA_LIBERATOR_BAD', -2, [szC, szD]), True)
	declareWar(HUMAN, INDIA)
	pCity = cityToTake(INDIA, HUMAN, 14, 7)
	szE = pCity.getName()
	gc.getPlayer(HUMAN).acquireCity(pCity, True, False)
	yield 0
	t.check('and likes occupiers, in its own words', has(MANSA, 'TXT_KEY_TEST_AGENDA_ATTITUDE', 1, [szE]), True)
	# The lines on the page of the leader
	def page(szLeader, szLine):
		return CyGameTextMgr().parseLeaderTraits(findType(szLeader), CivilizationTypes.NO_CIVILIZATION, False, True).find(szLine) >= 0
	t.check('the page: the liberator', page('LEADER_TEST_NORMAL', text('TXT_KEY_LEADER_LIKED_LIBERATOR') + text('TXT_KEY_LEADER_AGENDA_PER_CITY_MAX', (2, 3))), True)
	t.check('the page: the occupier', page('LEADER_TEST_NORMAL', text('TXT_KEY_LEADER_DISLIKED_OCCUPIER') + text('TXT_KEY_LEADER_AGENDA_PER_CITY_MAX_PEACE', (-3, -4))), True)
	t.check('the page: without a limit', page('LEADER_TEST_SUCCESSION_2', text('TXT_KEY_LEADER_DISLIKED_LIBERATOR') + text('TXT_KEY_LEADER_AGENDA_PER_CITY', (-1,))), True)
	t.check('the page: a text of its own', page('LEADER_TEST_SUCCESSION_2', text('TXT_KEY_TEST_AGENDA_PEDIA', (1, 0))), True)


def roadToIndia():
	'A road from the capital of the human to the capital of India: one trade network, while they are not at war'
	for x in range(5, 15):
		CyMap().plot(x, 7).setRouteType(findType('ROUTE_ROAD'))


def tradePartners(iPlayer):
	'The owners of the cities on the trade routes of the capital'
	pCity = gc.getPlayer(iPlayer).getCapitalCity()
	aiOwners = []
	for iI in range(gc.getDefineINT('MAX_TRADE_ROUTES')):
		pTrade = pCity.getTradeCity(iI)
		if pTrade and not pTrade.isNone():
			aiOwners.append(pTrade.getOwner())
	return aiOwners


def tradeCulture(t):
	'iTradeRouteCulturePercent: half of the culture of the capital also goes to the city of India on its trade route, and to the land around it'
	noOtherWars()
	roadToIndia()
	for iPlayer in (HUMAN, INDIA):
		giveTech(iPlayer, 'TECH_WRITING')
	teamOf(HUMAN).signOpenBorders(gc.getPlayer(INDIA).getTeam())
	yield 1
	eCulture = CommerceTypes.COMMERCE_CULTURE
	def capital(iPlayer):
		return gc.getPlayer(iPlayer).getCapitalCity()
	def inIndia():
		'The culture of the human in the capital of India (hundredths), on its plot, on the plot next to it and on one 2 plots away'
		return (capital(INDIA).getCultureTimes100(HUMAN), CyMap().plot(14, 7).getCulture(HUMAN), CyMap().plot(15, 8).getCulture(HUMAN), CyMap().plot(16, 7).getCulture(HUMAN))
	t.check('the trade route of the human goes to India', tradePartners(HUMAN), [INDIA])
	t.check('without the trait no culture there', inIndia(), (0, 0, 0, 0))
	giveTrait(HUMAN, 'TRAIT_TEST_TRADE_CULTURE')
	iRate = capital(HUMAN).getCommerceRateTimes100(eCulture)
	iOwn = capital(HUMAN).getCultureTimes100(HUMAN)
	t.check('the capital makes culture', iRate > 0, True)
	yield 1
	t.check('one turn: half of it in the city, whole points on its plot and those next to it, none beyond', inIndia(), (iRate / 2, iRate / 200, iRate / 200, 0))
	t.check('the capital keeps all of its own', capital(HUMAN).getCultureTimes100(HUMAN) - iOwn, iRate)
	capital(INDIA).setCultureTimes100(HUMAN, 100 * gc.getGame().getCultureThreshold(2), False)
	(iCity, iPlot, iNext, iFar) = inIndia()
	yield 1
	t.check('with the second culture level there, one plot further', inIndia(), (iCity + iRate / 2, iPlot + iRate / 200, iNext + iRate / 200, iFar + iRate / 200))
	t.check('nothing the other way', capital(HUMAN).getCultureTimes100(INDIA), 0)


def tradeItem(eItem, iData):
	pItem = TradeData()
	pItem.ItemType = eItem
	pItem.iData = iData
	return pItem


def killDeals(iPlayer, iOther):
	for iDeal in range(gc.getGame().getIndexAfterLastDeal()):
		pDeal = gc.getGame().getDeal(iDeal)
		if pDeal and not pDeal.isNone() and (pDeal.getFirstPlayer(), pDeal.getSecondPlayer()) in ((iPlayer, iOther), (iOther, iPlayer)):
			pDeal.kill()


def transitTrade(t):
	'TransitTrade: gold of the trade routes between two others and the resources of their deals, while the human can trade with both'
	pHuman = gc.getPlayer(HUMAN)
	eSilk = findType('BONUS_SILK')
	noOtherWars()
	for x in range(5, 22):
		CyMap().plot(x, 7).setRouteType(findType('ROUTE_ROAD'))
	teamOf(INDIA).meet(gc.getPlayer(MANSA).getTeam(), False)
	for iPlayer in (HUMAN, INDIA, MANSA):
		for szTech in ('TECH_WRITING', 'TECH_CURRENCY', 'TECH_CALENDAR'):
			giveTech(iPlayer, szTech)
	# 2 of the silk for a deal; the human has none
	gc.getPlayer(INDIA).getCapitalCity().changeFreeBonus(eSilk, 3)
	for (iPlayer, iOther) in ((HUMAN, INDIA), (HUMAN, MANSA), (INDIA, MANSA)):
		teamOf(iPlayer).signOpenBorders(gc.getPlayer(iOther).getTeam())
	yield 1
	def commerce():
		'What the trade routes between India and Mansa make, both ways'
		iCommerce = 0
		for (iPlayer, iOther) in ((INDIA, MANSA), (MANSA, INDIA)):
			if iOther in tradePartners(iPlayer):
				pCity = gc.getPlayer(iPlayer).getCapitalCity()
				iCommerce += pCity.calculateTradeYield(YieldTypes.YIELD_COMMERCE, pCity.calculateTradeProfit(gc.getPlayer(iOther).getCapitalCity()))
		return iCommerce
	def values():
		'Gold, silk from the deals of others, silk in the capital, silk that can be traded away'
		return (pHuman.getTransitTradeGold(), pHuman.getTransitBonus(eSilk), pHuman.getCapitalCity().getNumBonuses(eSilk), pHuman.getNumTradeableBonuses(eSilk))
	t.check('India and Mansa trade with both others', (sorted(tradePartners(INDIA)), sorted(tradePartners(MANSA))), ([HUMAN, MANSA], [HUMAN, INDIA]))
	t.check('their routes make commerce (%d)' % commerce(), commerce() >= 2, True)
	t.check('without the trait', values(), (0, 0, 0, 0))
	iRate = pHuman.calculateGoldRate()
	giveTrait(HUMAN, 'TRAIT_TEST_TRANSIT_TRADE')
	iGold = commerce() * 50 / 100
	t.check('with it: half of the commerce', values(), (iGold, 0, 0, 0))
	t.check('a part of the gold of a turn', pHuman.calculateGoldRate() - iRate, iGold)
	gc.getGame().implementDeal(INDIA, MANSA, [tradeItem(TradeableItems.TRADE_RESOURCES, eSilk), tradeItem(TradeableItems.TRADE_RESOURCES, eSilk)], [])
	t.check('two silks for Mansa', gc.getPlayer(MANSA).getBonusImport(eSilk), 2)
	t.check('one of them here, not for sale', values(), (iGold, 1, 1, 0))
	t.check('nothing is taken from Mansa', gc.getPlayer(MANSA).getCapitalCity().getNumBonuses(eSilk), 2)
	(iBefore, iPerTurn) = (pHuman.getGold(), pHuman.calculateGoldRate())
	yield 1
	t.check('the treasury after a turn', pHuman.getGold() - iBefore, iPerTurn)
	yield RELOAD
	pHuman = gc.getPlayer(HUMAN)
	t.check('after a load', values(), (commerce() * 50 / 100, 1, 1, 0))
	killDeals(HUMAN, MANSA)
	t.check('no open borders with Mansa', values(), (0, 0, 0, 0))
	teamOf(HUMAN).signOpenBorders(gc.getPlayer(MANSA).getTeam())
	t.check('open borders again', values()[1:], (1, 1, 0))
	yield 1
	iGold = commerce() * 50 / 100
	t.check('and the gold of the routes', (values()[0], iGold > 0), (iGold, True))
	t.check('iMaxCities without a trait', pHuman.getMaxCities(), -1)
	giveTrait(HUMAN, 'TRAIT_TEST_TRANSIT_TRADE_LIMITS')
	t.check('a second trait, with iMaxGold 1', values(), (iGold + 1, 1, 1, 0))
	t.check('iMaxCities -1 is no limit', pHuman.getMaxCities(), -1)
	pHuman.changeFreeTraitCount(findType('TRAIT_TEST_TRANSIT_TRADE'), -1)
	t.check('the second one alone gives no resources', values(), (1, 0, 0, 0))
	pHuman.changeFreeTraitCount(findType('TRAIT_TEST_TRANSIT_TRADE'), 1)
	t.check('the first one again', values(), (iGold + 1, 1, 1, 0))
	killDeals(INDIA, MANSA)
	t.check('the deal of the two is over', values()[1:], (0, 0, 0))
	teamOf(INDIA).signOpenBorders(gc.getPlayer(MANSA).getTeam())
	declareWar(HUMAN, INDIA)
	t.check('at war with India', values(), (0, 0, 0, 0))


def routeCities(pCity):
	'The places of the cities on the trade routes of the city'
	aPlaces = []
	for iI in range(gc.getDefineINT('MAX_TRADE_ROUTES')):
		pTrade = pCity.getTradeCity(iI)
		if pTrade and not pTrade.isNone():
			aPlaces.append((pTrade.getX(), pTrade.getY()))
	aPlaces.sort()
	return aPlaces


def chooseRoutes():
	'The cities of all players choose their trade routes again'
	for iChange in (1, -1):
		gc.getGame().changeTradeRoutes(iChange)


def incomingTradeRoutes(t):
	"""IncomingTradeRoutes: the cities of India and Mansa give their foreign routes to those of the human first, and half of what these routes
	bring them comes as gold"""
	(pHuman, pIndia, pMansa) = [gc.getPlayer(iPlayer) for iPlayer in (HUMAN, INDIA, MANSA)]
	noOtherWars()
	for x in range(5, 22):
		CyMap().plot(x, 7).setRouteType(findType('ROUTE_ROAD'))
	for x in (9, 14):
		for y in range(2, 7):
			CyMap().plot(x, y).setRouteType(findType('ROUTE_ROAD'))
	teamOf(INDIA).meet(pMansa.getTeam(), False)
	for iPlayer in (HUMAN, INDIA, MANSA):
		for szTech in ('TECH_WRITING', 'TECH_CURRENCY'):
			giveTech(iPlayer, szTech)
	for (iPlayer, iOther) in ((HUMAN, INDIA), (HUMAN, MANSA), (INDIA, MANSA)):
		teamOf(iPlayer).signOpenBorders(gc.getPlayer(iOther).getTeam())
	# A small city of the human, a city of India inside the country, and large cities far away: by the income nobody takes the small one.
	# With the value of the game all the routes of this small map would make the least income there is
	t.setDefine('TRADE_PROFIT_PERCENT', 200)
	(pSmall, pInland) = (pHuman.initCity(9, 3), pIndia.initCity(14, 2))
	def places(*apCities):
		aPlaces = [(pCity.getX(), pCity.getY()) for pCity in apCities]
		aPlaces.sort()
		return aPlaces
	def setSizes():
		for (pCity, iPopulation) in ((pHuman.getCapitalCity(), 10), (pMansa.getCapitalCity(), 10), (pIndia.getCapitalCity(), 10), (pInland, 10), (pSmall, 1)):
			pCity.setPopulation(iPopulation)
	setSizes()
	pIndia.getCapitalCity().changeExtraTradeRoutes(3 - pIndia.getCapitalCity().getTradeRoutes())
	yield 1
	setSizes()
	chooseRoutes()
	def commerce():
		'What India and Mansa make from their routes to the human'
		iCommerce = 0
		for pPlayer in (pIndia, pMansa):
			(pCity, iter) = pPlayer.firstCity(False)
			while pCity:
				iProfit = 0
				for iI in range(gc.getDefineINT('MAX_TRADE_ROUTES')):
					pTrade = pCity.getTradeCity(iI)
					if pTrade and not pTrade.isNone() and pTrade.getOwner() == HUMAN:
						iProfit += pCity.calculateTradeProfit(pTrade)
				iCommerce += pCity.calculateTradeYield(YieldTypes.YIELD_COMMERCE, iProfit)
				(pCity, iter) = pPlayer.nextCity(iter, False)
		return iCommerce
	pCapital = pIndia.getCapitalCity()
	t.note('income of the capital of India: %s' % [(pCity.getName().encode('ascii', 'replace'), pCapital.calculateTradeProfit(pCity)) for pCity in (pHuman.getCapitalCity(), pMansa.getCapitalCity(), pInland, pSmall)])
	aBefore = routeCities(pCapital)
	t.check('the routes of India by the income', aBefore, places(pHuman.getCapitalCity(), pMansa.getCapitalCity(), pInland))
	aMansa = routeCities(pMansa.getCapitalCity())
	(iRate, iOld) = (pHuman.calculateGoldRate(), commerce())
	eMercantilism = findType('CIVIC_MERCANTILISM')
	iCivic = pHuman.AI_civicValue(eMercantilism)
	t.check('no gold without the trait', (pHuman.getIncomingTradeGold(), iOld > 0), (0, True))
	giveTrait(HUMAN, 'TRAIT_TEST_INCOMING_TRADE')
	aAfter = routeCities(pCapital)
	t.check('with it: the small city instead of Mansa, the city of India itself stays', aAfter, places(pHuman.getCapitalCity(), pSmall, pInland))
	t.check('Mansa has both cities of the human', [place in routeCities(pMansa.getCapitalCity()) for place in places(pHuman.getCapitalCity(), pSmall)], [True, True])
	t.check('their routes to the human bring more than before (%d, %d)' % (iOld, commerce()), commerce() > iOld, True)
	t.check('half of it as gold', pHuman.getIncomingTradeGold(), commerce() * 50 / 100)
	t.check('a part of the gold of a turn', pHuman.calculateGoldRate() - iRate, pHuman.getIncomingTradeGold())
	t.check('Mercantilism, which would end it, is worth less to the AI (%d, %d)' % (iCivic, pHuman.AI_civicValue(eMercantilism)), pHuman.AI_civicValue(eMercantilism) < iCivic, True)
	iGold = pHuman.getIncomingTradeGold()
	(iTreasury, iPerTurn) = (pHuman.getGold(), pHuman.calculateGoldRate())
	yield 1
	t.check('the treasury after a turn', pHuman.getGold() - iTreasury, iPerTurn)
	t.check('the routes after a turn', routeCities(pCapital), aAfter)
	iGold = pHuman.getIncomingTradeGold()
	yield RELOAD
	(pHuman, pIndia, pMansa) = [gc.getPlayer(iPlayer) for iPlayer in (HUMAN, INDIA, MANSA)]
	pCapital = pIndia.getCapitalCity()
	(pSmall, pInland) = (CyMap().plot(9, 3).getPlotCity(), CyMap().plot(14, 2).getPlotCity())
	t.check('after a load', (routeCities(pCapital), pHuman.getIncomingTradeGold()), (aAfter, iGold))
	giveTrait(MANSA, 'TRAIT_TEST_INCOMING_TRADE')
	setSizes()
	chooseRoutes()
	t.check('Mansa has the trait too: by the income again', routeCities(pCapital), aBefore)
	pMansa.changeFreeTraitCount(findType('TRAIT_TEST_INCOMING_TRADE'), -1)
	t.check('without it the human comes first at once', routeCities(pCapital), aAfter)
	pHuman.changeFreeTraitCount(findType('TRAIT_TEST_INCOMING_TRADE'), -1)
	t.check('the human loses the trait', (routeCities(pCapital), pHuman.getIncomingTradeGold()), (aBefore, 0))
	giveTrait(HUMAN, 'TRAIT_TEST_INCOMING_TRADE_LIMIT')
	t.check('iMaxGold 1 without bPreferred', (routeCities(pCapital), pHuman.getIncomingTradeGold()), (aBefore, 1))
	giveTrait(HUMAN, 'TRAIT_TEST_INCOMING_TRADE')
	t.check('both traits', (routeCities(pCapital), pHuman.getIncomingTradeGold()), (aAfter, 1 + commerce() * 50 / 100))
	killDeals(HUMAN, INDIA)
	t.check('no open borders with India', routeCities(pCapital), places(pMansa.getCapitalCity(), pInland))
	t.check('gold from Mansa only', pHuman.getIncomingTradeGold(), 1 + commerce() * 50 / 100)
	teamOf(HUMAN).signOpenBorders(pIndia.getTeam())
	t.check('open borders again', (routeCities(pCapital), pHuman.getIncomingTradeGold()), (aAfter, 1 + commerce() * 50 / 100))
	declareWar(HUMAN, INDIA)
	t.check('at war with India', (routeCities(pCapital), pHuman.getIncomingTradeGold()), (places(pMansa.getCapitalCity(), pInland), 1 + commerce() * 50 / 100))


def trainUnit(pCity, szUnit):
	'The city completes a unit of the type: the new units of its owner, the trained one first'
	def unitsOf(iPlayer):
		apUnits = []
		(pUnit, iIter) = gc.getPlayer(iPlayer).firstUnit(False)
		while pUnit:
			apUnits.append(pUnit)
			(pUnit, iIter) = gc.getPlayer(iPlayer).nextUnit(iIter, False)
		return apUnits
	aiOld = [pUnit.getID() for pUnit in unitsOf(pCity.getOwner())]
	pCity.clearOrderQueue()
	pCity.pushOrder(OrderTypes.ORDER_TRAIN, findType(szUnit), -1, False, False, False, True)
	pCity.popOrder(0, True, False)
	return [pUnit for pUnit in unitsOf(pCity.getOwner()) if not pUnit.getID() in aiOld]


def unitCost(pCity, szUnit):
	'The production that the city needs for the unit'
	pCity.clearOrderQueue()
	pCity.pushOrder(OrderTypes.ORDER_TRAIN, findType(szUnit), -1, False, False, False, True)
	iCost = pCity.getProductionNeeded()
	pCity.clearOrderQueue()
	return iCost


def extraTrainedUnits(t):
	"""ExtraTrainedUnits of a trait and of a building: how many units come, which of them, the counts of iEveryTimes, the cost and the
	experience"""
	pHuman = gc.getPlayer(HUMAN)
	(pCapital, pSecond) = (pHuman.getCapitalCity(), pHuman.initCity(9, 3))
	for pCity in (pCapital, pSecond):
		for szBuilding in ('BUILDING_BARRACKS', 'BUILDING_STABLE'):
			pCity.setNumRealBuilding(findType(szBuilding), 1)
	yield 1
	def numbers(pCity, szUnit, iTimes=1):
		return [len(trainUnit(pCity, szUnit)) for iI in range(iTimes)]
	t.check('without the trait', (numbers(pCapital, 'UNIT_HORSE_ARCHER'), numbers(pCapital, 'UNIT_WARRIOR', 3)), ([1], [1, 1, 1]))
	(iWarrior, iHorse) = (unitCost(pCapital, 'UNIT_WARRIOR'), unitCost(pCapital, 'UNIT_HORSE_ARCHER'))
	iExperience = pCapital.getProductionExperience(findType('UNIT_HORSE_ARCHER'))

	giveTrait(HUMAN, 'TRAIT_TEST_EXTRA_TRAINED')
	t.check('how many for 100', [pCapital.getExtraTrainedUnitsPercent(findType(szUnit)) for szUnit in ('UNIT_HORSE_ARCHER', 'UNIT_WAR_ELEPHANT', 'UNIT_WARRIOR', 'UNIT_JAPAN_SAMURAI', 'UNIT_MACEMAN')], [100, 100, 66, 100, 0])
	apUnits = trainUnit(pCapital, 'UNIT_HORSE_ARCHER')
	t.check('UnitCombats: two horse archers', [pUnit.getUnitType() for pUnit in apUnits], [findType('UNIT_HORSE_ARCHER')] * 2)
	t.check('their experience: all of it (%d) and half of it' % iExperience, ([pUnit.getExperience() for pUnit in apUnits], iExperience > 3), ([iExperience, iExperience / 2], True))
	t.check('in the city, without moves, with the same role', [(pUnit.getX(), pUnit.getY(), pUnit.movesLeft(), pUnit.getUnitAIType()) for pUnit in apUnits], [(5, 7, 0, apUnits[0].getUnitAIType())] * 2)
	t.check('the second city too', numbers(pSecond, 'UNIT_WAR_ELEPHANT'), [2])
	t.check('no extra cost of horse archers, +50% of warriors', (unitCost(pCapital, 'UNIT_HORSE_ARCHER'), unitCost(pCapital, 'UNIT_WARRIOR')), (iHorse, iWarrior * 150 / 100))
	t.check('UnitTypes: samurai, but no other macemen', (numbers(pCapital, 'UNIT_JAPAN_SAMURAI'), numbers(pCapital, 'UNIT_MACEMAN')), ([2], [1]))
	t.check('the samurai have the same experience', [pUnit.getExperience() for pUnit in trainUnit(pCapital, 'UNIT_JAPAN_SAMURAI')], [pCapital.getProductionExperience(findType('UNIT_JAPAN_SAMURAI'))] * 2)
	eWarrior = findType('UNIT_WARRIOR')
	t.check('UnitClasses, iEveryTimes 3: the first two warriors, counted in all cities', (numbers(pCapital, 'UNIT_WARRIOR'), pCapital.getNextExtraTrainedUnits(eWarrior), numbers(pSecond, 'UNIT_WARRIOR')), ([1], 0, [1]))
	t.check('before the third', pCapital.getNextExtraTrainedUnits(eWarrior), 2)
	yield RELOAD
	pHuman = gc.getPlayer(HUMAN)
	(pCapital, pSecond) = (pHuman.getCapitalCity(), CyMap().plot(9, 3).getPlotCity())
	t.check('the count after a load', pCapital.getNextExtraTrainedUnits(eWarrior), 2)
	apUnits = trainUnit(pCapital, 'UNIT_WARRIOR')
	t.check('the third: two more, without experience', ([pUnit.getExperience() for pUnit in apUnits][1:], apUnits[0].getExperience() > 0), ([0, 0], True))
	t.check('then from the beginning', numbers(pCapital, 'UNIT_WARRIOR', 3), [1, 1, 3])

	(eArcher, iArcher) = (findType('UNIT_ARCHER'), unitCost(pCapital, 'UNIT_ARCHER'))
	pCapital.setNumRealBuilding(findType('BUILDING_TEST_EXTRA_TRAINED'), 1)
	t.check('the building: +20% for archers in its city only', (unitCost(pCapital, 'UNIT_ARCHER'), unitCost(pSecond, 'UNIT_ARCHER')), (iArcher * 120 / 100, iArcher))
	t.check('every second archer or spearman of the city', (numbers(pCapital, 'UNIT_ARCHER'), numbers(pSecond, 'UNIT_ARCHER', 2), numbers(pCapital, 'UNIT_SPEARMAN'), numbers(pCapital, 'UNIT_ARCHER')), ([1], [1, 1], [2], [1]))
	yield RELOAD
	pHuman = gc.getPlayer(HUMAN)
	pCapital = pHuman.getCapitalCity()
	t.check('the count of the city after a load', (pCapital.getNextExtraTrainedUnits(eArcher), pCapital.getNextExtraTrainedUnits(findType('UNIT_AXEMAN'))), (1, 0))
	pCapital.setNumRealBuilding(findType('BUILDING_TEST_EXTRA_TRAINED'), 0)
	t.check('without the building', numbers(pCapital, 'UNIT_ARCHER', 2), [1, 1])

	kAll = gc.getTraitInfo(findType('TRAIT_TEST_EXTRA_TRAINED_ALL'))
	t.check('without lists: settlers and ships (with Domains), no unit of a limited class', [kAll.getExtraTrainedUnitsPercent(findType(szUnit)) for szUnit in ('UNIT_SETTLER', 'UNIT_GALLEY', 'UNIT_CHRISTIAN_MISSIONARY')], [50, 150, 0])
	giveTrait(HUMAN, 'TRAIT_TEST_EXTRA_TRAINED_ALL')
	t.check('both traits: the second horse archer brings two', numbers(pCapital, 'UNIT_HORSE_ARCHER', 2), [2, 3])
	pHuman.changeFreeTraitCount(findType('TRAIT_TEST_EXTRA_TRAINED'), -1)
	pHuman.changeFreeTraitCount(findType('TRAIT_TEST_EXTRA_TRAINED_ALL'), -1)
	t.check('without the traits', (numbers(pCapital, 'UNIT_HORSE_ARCHER', 2), unitCost(pCapital, 'UNIT_WARRIOR')), ([1, 1], iWarrior))


def envoy(iPlayer, x, y, szPresence):
	'A great spy (invisible, cannot fight) with the test promotion for a stay in a city'
	pUnit = addUnit(iPlayer, 'UNIT_GREAT_SPY', x, y)
	if szPresence:
		pUnit.setHasPromotion(findType('PROMOTION_TEST_PRESENCE_' + szPresence), True)
	return pUnit


def presence(t):
	'Presences of the promotions: what a unit does in an own city, in the capital of another civilization and in a city of an enemy'
	noOtherWars()
	pCapital = gc.getPlayer(HUMAN).getCapitalCity()
	(eWarrior, eWorker) = (findType('UNIT_WARRIOR'), findType('UNIT_WORKER'))
	aWarriors = [addUnit(HUMAN, 'UNIT_WARRIOR', x, 7) for x in (5, 7, 8)]
	pForeign = addUnit(MANSA, 'UNIT_WARRIOR', 21, 7)
	def own():
		'% for military units and for a worker, strength on the city, 2 and 3 plots away'
		return (pCapital.getUnitProductionModifier(eWarrior), pCapital.getUnitProductionModifier(eWorker), [p.getPresenceCombatPercent() for p in aWarriors])
	(iMilitary, iWorker, aiNone) = own()
	t.check('nobody in the city', aiNone, [0, 0, 0])
	pPlain = envoy(HUMAN, 5, 7, None)
	t.check('a unit without the promotion', own(), (iMilitary, iWorker, [0, 0, 0]))
	pHome = envoy(HUMAN, 5, 7, 'OWN')
	iHome = pHome.getID()
	t.check('with it: +20% for military units only, +10% strength up to 2 plots away', own(), (iMilitary + 20, iWorker, [10, 10, 0]))
	iBase = gc.getUnitInfo(eWarrior).getCombat() * 100
	t.check('the strength of the two warriors differs by 10%', aWarriors[1].maxCombatStr(aWarriors[1].plot(), pForeign) - aWarriors[2].maxCombatStr(aWarriors[2].plot(), pForeign), iBase / 10)
	pHome.setXY(4, 8, False, False, False)
	t.check('outside of the city', own(), (iMilitary, iWorker, [0, 0, 0]))
	pHome.setXY(5, 7, False, False, False)
	pMansaCity = gc.getPlayer(MANSA).getCapitalCity()
	iMansa = pMansaCity.getUnitProductionModifier(eWarrior)
	pAbroad = envoy(HUMAN, 21, 7, 'OWN')
	t.check('OWN does nothing in the city of another', (pMansaCity.getUnitProductionModifier(eWarrior) - iMansa, pForeign.getPresenceCombatPercent()), (0, 0))
	pAbroad.kill(False, -1)
	# In the capital of India
	(x, y) = (14, 7)
	pIndia = gc.getPlayer(INDIA)
	def hidden():
		return [gc.getPlayer(HUMAN).canSeeHiddenAttitude(i) for i in (INDIA, MANSA)]
	t.check('the hidden attitude before', hidden(), [False, False])
	pEnvoy = envoy(HUMAN, x, y, 'FOREIGN')
	iEnvoy = pEnvoy.getID()
	t.check('with an envoy in the capital of India', (hidden(), pIndia.getPresenceAttitude(HUMAN)), ([True, False], 0))
	aiSeen = []
	for iI in range(4):
		yield 2
		aiSeen.append(pIndia.getPresenceAttitude(HUMAN))
	t.check('+1 every 2 turns, up to +3', aiSeen, [1, 2, 3, 3])
	t.check('not for Mansa', (pIndia.getPresenceAttitude(MANSA), gc.getPlayer(MANSA).getPresenceAttitude(HUMAN)), (0, 0))
	szLine = CyTranslator().getText('TXT_KEY_MISC_ATTITUDE_PRESENCE', (3,))
	t.check('the line in the attitude', CyGameTextMgr().getAttitudeString(INDIA, HUMAN).find(szLine) >= 0, True)
	t.check('the one at home has 1 experience every 3 turns', gc.getPlayer(HUMAN).getUnit(iHome).getExperience(), 2)
	yield RELOAD
	pIndia = gc.getPlayer(INDIA)
	t.check('after a load', (pIndia.getPresenceAttitude(HUMAN), [gc.getPlayer(HUMAN).canSeeHiddenAttitude(i) for i in (INDIA, MANSA)]), (3, [True, False]))
	gc.getPlayer(HUMAN).getUnit(iEnvoy).setXY(5, 7, False, False, False)
	aiSeen = []
	for iI in range(4):
		yield 1
		aiSeen.append(pIndia.getPresenceAttitude(HUMAN))
	t.check('the envoy has left: 1 less every turn', aiSeen, [2, 1, 0, 0])
	# A city of India that is not its capital: CityCondition
	pSmall = pIndia.initCity(14, 2)
	gc.getPlayer(HUMAN).getUnit(iEnvoy).setXY(14, 2, False, False, False)
	t.check('bCapital: another city does not count', gc.getPlayer(HUMAN).canSeeHiddenAttitude(INDIA), False)
	yield 4
	t.check('and gives no attitude', pIndia.getPresenceAttitude(HUMAN), 0)
	# War with India
	pAgent = envoy(HUMAN, 14, 2, 'ENEMY')
	iAgent = pAgent.getID()
	pSmall = CyMap().plot(14, 2).getPlotCity()
	pArcher = addUnit(INDIA, 'UNIT_ARCHER', 14, 2)
	pAttacker = addUnit(HUMAN, 'UNIT_WARRIOR', 13, 2)
	pMansaUnit = addUnit(MANSA, 'UNIT_WARRIOR', 15, 2)
	def enemy():
		'% of our attack on the city and on the capital, the one of Mansa, the war plans, if India talks with us and with Mansa'
		return ([pAttacker.getPresenceCityAttackPercent(c) for c in (pSmall, pIndia.getCapitalCity())], pMansaUnit.getPresenceCityAttackPercent(pSmall),
			gc.getPlayer(HUMAN).canSeeWarPlans(INDIA), pIndia.AI_isWillingToTalk(HUMAN))
	t.check('at peace ENEMY does nothing', enemy(), ([0, 0], 0, False, True))
	pAgent.setHasPromotion(findType('PROMOTION_TEST_PRESENCE_ENEMY'), False)
	declareWar(HUMAN, INDIA)
	t.check('war without it: India does not talk', enemy(), ([0, 0], 0, False, False))
	iWithout = pArcher.maxCombatStr(pArcher.plot(), pAttacker)
	gc.getPlayer(HUMAN).getUnit(iAgent).setHasPromotion(findType('PROMOTION_TEST_PRESENCE_ENEMY'), True)
	t.check('with it', enemy(), ([10, 0], 0, True, True))
	t.check('the archer in the city is weaker against our attack (%d, %d before)' % (pArcher.maxCombatStr(pArcher.plot(), pAttacker), iWithout), pArcher.maxCombatStr(pArcher.plot(), pAttacker) < iWithout, True)
	yield 2
	pUnit = gc.getPlayer(HUMAN).getUnit(iAgent)
	t.check('it stays in the city of the enemy, and India still talks', (pUnit.getX(), pUnit.getY(), pIndia.AI_isWillingToTalk(HUMAN)), (14, 2, True))
	pUnit.kill(False, -1)
	t.check('without the agent India does not talk any more', pIndia.AI_isWillingToTalk(HUMAN), False)
	szHelp = CyGameTextMgr().getPromotionHelp(findType('PROMOTION_TEST_PRESENCE_FOREIGN'), False)
	t.note(szHelp.replace(u'\n', u' / '))
	t.check('the help of the promotion', szHelp.find(CyTranslator().getText('TXT_KEY_PROMOTION_PRESENCE_FOREIGN', ())) >= 0, True)


def noGrantedExperience(t):
	'bNoGrantedExperience: a great general gives nothing to such a unit, and does not count it'
	pGeneral = addUnit(HUMAN, 'UNIT_GREAT_GENERAL', 9, 3)
	pCommander = addUnit(HUMAN, 'UNIT_TEST_COMMANDER', 9, 3)
	t.check('the commander can take promotions', pCommander.canAcquirePromotionAny(), True)
	t.check('alone with the general: nobody to teach', pGeneral.canGiveExperience(pGeneral.plot()), 0)
	aWarriors = [addUnit(HUMAN, 'UNIT_WARRIOR', 9, 3) for i in range(2)]
	t.check('two warriors more: both, without the commander', pGeneral.canGiveExperience(pGeneral.plot()), 2)
	t.check('the general gives its experience', pGeneral.giveExperience(), True)
	aiExperience = [p.getExperience() for p in aWarriors]
	t.check('to the warriors only: %s' % aiExperience, (min(aiExperience) > 0, pCommander.getExperience()), (True, 0))
	says = CyGameTextMgr().getUnitHelp(findType('UNIT_TEST_COMMANDER'), True, False, False, None)
	t.check('the help of the unit', says.find(CyTranslator().getText('TXT_KEY_UNIT_NO_GRANTED_EXPERIENCE', ())) >= 0, True)
	yield 0


def presenceAI(t):
	'The AI sends its envoy to the capital of an AI that is not its friend, and it stays there'
	noOtherWars()
	pMansa = gc.getPlayer(MANSA)
	teamOf(INDIA).meet(pMansa.getTeam(), False)
	for iPlot in range(CyMap().numPlots()):
		CyMap().plotByIndex(iPlot).setRevealed(pMansa.getTeam(), True, False, -1)
	gc.getPlayer(INDIA).AI_setAttitudeExtra(MANSA, -5)
	pUnit = envoy(MANSA, 21, 7, 'OWN')
	iUnit = pUnit.getID()
	yield 2
	pUnit = pMansa.getUnit(iUnit)
	t.check('with OWN it stays at home', (pUnit.getX(), pUnit.getY()), (21, 7))
	pUnit.setHasPromotion(findType('PROMOTION_TEST_PRESENCE_FOREIGN'), True)
	aSeen = []
	for iI in range(10):
		yield 1
		pUnit = pMansa.getUnit(iUnit)
		aSeen.append((pUnit.getX(), pUnit.getY()))
	t.note('its way: %s' % aSeen)
	t.check('with FOREIGN it goes to the capital of India and stays', aSeen[-3:], [(14, 7)] * 3)
	t.check('India likes Mansa more', gc.getPlayer(INDIA).getPresenceAttitude(MANSA) > 0, True)


def keepTradeRoutes(t):
	'bKeepTradeRoutesDuringWar: the routes with foreign cities outlast a war, for the side with the trait. Without the trait as the control'
	eTrait = findType('TRAIT_TEST_TRADE_CULTURE')
	for bTrait in (False, True):
		if bTrait:
			yield RESTART
		noOtherWars()
		roadToIndia()
		for iPlayer in (HUMAN, INDIA):
			giveTech(iPlayer, 'TECH_WRITING')
		teamOf(HUMAN).signOpenBorders(gc.getPlayer(INDIA).getTeam())
		if bTrait:
			giveTrait(HUMAN, 'TRAIT_TEST_TRADE_CULTURE')
		yield 1
		t.check('trait %s: trade before the war' % bTrait, (tradePartners(HUMAN), tradePartners(INDIA)), ([INDIA], [HUMAN]))
		declareWar(HUMAN, INDIA)
		t.check('trait %s: war' % bTrait, teamOf(HUMAN).isAtWar(gc.getPlayer(INDIA).getTeam()), True)
		t.check('trait %s: trade at war' % bTrait, (tradePartners(HUMAN), tradePartners(INDIA)), (([], [INDIA])[bTrait], []))
	pNew = gc.getPlayer(INDIA).initCity(14, 2)
	iCulture = gc.getPlayer(INDIA).getCapitalCity().getCultureTimes100(HUMAN)
	yield 2
	t.check('two turns later', tradePartners(HUMAN), [INDIA])
	t.check('its culture still arrives', gc.getPlayer(INDIA).getCapitalCity().getCultureTimes100(HUMAN) > iCulture, True)
	t.check('no route to a city that had none before', CyMap().plot(14, 2).getPlotCity().isTradeRoute(HUMAN), False)
	yield RELOAD
	yield 1
	t.check('after a load', tradePartners(HUMAN), [INDIA])
	gc.getPlayer(HUMAN).changeFreeTraitCount(eTrait, -1)
	t.check('the trait lost', tradePartners(HUMAN), [])
	gc.getPlayer(HUMAN).changeFreeTraitCount(eTrait, 1)
	t.check('the trait again', tradePartners(HUMAN), [INDIA])
	t.adopt(HUMAN, 'CIVIC_MERCANTILISM')
	t.check('mercantilism ends them', tradePartners(HUMAN), [])
	t.restore()
	t.check('without it again', tradePartners(HUMAN), [INDIA])
	makePeace(HUMAN, INDIA)
	yield 1
	t.check('peace without open borders', (tradePartners(HUMAN), tradePartners(INDIA)), ([INDIA], []))
	teamOf(HUMAN).signOpenBorders(gc.getPlayer(INDIA).getTeam())
	yield 1
	t.check('open borders again', (tradePartners(HUMAN), tradePartners(INDIA)), ([INDIA], [HUMAN]))
	for iDeal in range(gc.getGame().getIndexAfterLastDeal()):
		pDeal = gc.getGame().getDeal(iDeal)
		if pDeal and not pDeal.isNone():
			pDeal.kill()
	t.check('no open borders any more', teamOf(HUMAN).isOpenBorders(gc.getPlayer(INDIA).getTeam()), False)
	t.check('open borders ended in peace: as in BtS, the routes end', tradePartners(HUMAN), [])


def naturalSpread(t):
	"""Religion/NaturalSpread: a religion also spreads by itself into a city that has one already, from its holy city as in BtS. The chance of the
	test traits is so high that it comes at once"""
	noOtherWars()
	roadToIndia()
	(eBuddhism, eHinduism, eJudaism) = [findType('RELIGION_' + szName) for szName in ('BUDDHISM', 'HINDUISM', 'JUDAISM')]
	def religions(iPlayer):
		pCity = gc.getPlayer(iPlayer).getCapitalCity()
		return [eReligion for eReligion in (eBuddhism, eHinduism, eJudaism) if pCity.isHasReligion(eReligion)]
	gc.getPlayer(HUMAN).getCapitalCity().setHasReligion(eBuddhism, True, False, False)
	gc.getGame().setHolyCity(eBuddhism, gc.getPlayer(HUMAN).getCapitalCity(), False)
	for eReligion in (eHinduism, eJudaism):
		gc.getPlayer(INDIA).getCapitalCity().setHasReligion(eReligion, True, False, False)
		gc.getGame().setHolyCity(eReligion, gc.getPlayer(INDIA).getCapitalCity(), False)
	t.check('one trade network', gc.getPlayer(HUMAN).getCapitalCity().isConnectedTo(gc.getPlayer(INDIA).getCapitalCity()), True)
	gc.getPlayer(HUMAN).setLastStateReligion(eBuddhism)
	t.check('the state religion of the human', gc.getPlayer(HUMAN).getStateReligion(), eBuddhism)
	yield 3
	t.check('without the traits: the human, India', (religions(HUMAN), religions(INDIA)), ([eBuddhism], [eHinduism, eJudaism]))

	giveTrait(HUMAN, 'TRAIT_TEST_NATURAL_SPREAD')
	yield 1
	t.check('bIntoOwnCities: one religion more for the human', (len(religions(HUMAN)), religions(INDIA)), (2, [eHinduism, eJudaism]))
	yield 2
	t.check('iMaxReligions 2: no third one', len(religions(HUMAN)), 2)

	gc.getPlayer(HUMAN).changeFreeTraitCount(findType('TRAIT_TEST_NATURAL_SPREAD'), -1)
	giveTrait(HUMAN, 'TRAIT_TEST_STATE_RELIGION_SPREAD')
	yield 1
	t.check('bStateReligion: into the city of India, and nothing more for the human', (len(religions(HUMAN)), religions(INDIA)), (2, [eBuddhism, eHinduism, eJudaism]))
	t.check('not to Mansa, whose city is not in the network', religions(MANSA), [])

	# War cuts the network, so the religion does not come back
	gc.getPlayer(INDIA).getCapitalCity().setHasReligion(eBuddhism, False, False, False)
	declareWar(HUMAN, INDIA)
	yield 2
	t.check('at war', religions(INDIA), [eHinduism, eJudaism])


def cultureVictoryType():
	'The victory by the culture of cities'
	for eVictory in range(gc.getNumVictoryInfos()):
		if gc.getVictoryInfo(eVictory).getNumCultureCities() > 0:
			return eVictory
	raise ValueError('no culture victory')


def cultureVictory(t):
	"""CultureVictory: 1 city with twice the culture of the last level in place of 3 at that level; ExtraCultureLevels: two more steps after it,
	each with one more plot of borders; iVictoryLandPercentChange. India without the trait as the control"""
	eVictory = cultureVictoryType()
	pPlayer = gc.getPlayer(HUMAN)
	pCapital = pPlayer.getCapitalCity()
	iLast = gc.getNumCultureLevelInfos() - 1
	iFull = gc.getGame().getCultureThreshold(iLast)
	iBtsCities = gc.getVictoryInfo(eVictory).getNumCultureCities()
	def rule(iPlayer):
		return (gc.getPlayer(iPlayer).getCultureVictoryCities(eVictory), gc.getPlayer(iPlayer).getCultureVictoryThreshold(eVictory))
	def land(iPlayer):
		return [gc.getPlayer(iPlayer).getVictoryLandPercent(eI) for eI in range(gc.getNumVictoryInfos())]
	def level(iCulture):
		'With this culture: the level, the steps after it, the range of the borders, the next goal and the victory'
		pCapital.setCulture(HUMAN, iCulture, False)
		return (pCapital.getCultureLevel(), pCapital.getExtraCultureLevel(), pCapital.getCultureRange(), pCapital.getCultureThreshold(), pPlayer.hasCultureVictoryCities(eVictory))
	aiLand = [gc.getGame().getAdjustedLandPercent(eI) for eI in range(gc.getNumVictoryInfos())]
	t.check('without the trait: the rule of the game', (rule(HUMAN), land(HUMAN)), ((iBtsCities, iFull), aiLand))
	t.check('and twice the culture is only the last level', level(2 * iFull), (iLast, 0, iLast, iFull, False))
	pCapital.setCulture(HUMAN, 0, False)
	giveTrait(HUMAN, 'TRAIT_TEST_CULTURE_VICTORY')
	t.check('the rule of the human', rule(HUMAN), (1, 2 * iFull))
	t.check('that of India stays', rule(INDIA), (iBtsCities, iFull))
	t.check('10 % less land, only where land counts', land(HUMAN), [(0, iLand - 10)[iLand > 0] for iLand in aiLand])
	t.check('the land for India', land(INDIA), aiLand)
	t.check('just below the last level', level(iFull - 1), (iLast - 1, 0, iLast - 1, iFull, False))
	t.check('the last level', level(iFull), (iLast, 0, iLast, iFull * 140 / 100, False))
	t.check('the first step', level(iFull * 140 / 100), (iLast, 1, iLast + 1, iFull * 170 / 100, False))
	t.check('7 plots away in the borders, 8 not', (CyMap().plot(12, 7).isWithinCultureRange(HUMAN), CyMap().plot(13, 7).isWithinCultureRange(HUMAN)), (True, False))
	t.check('the second step', level(iFull * 170 / 100), (iLast, 2, iLast + 2, 2 * iFull, False))
	t.check('8 plots away in the borders', CyMap().plot(13, 7).isWithinCultureRange(HUMAN), True)
	t.check('just below the victory', level(2 * iFull - 1), (iLast, 2, iLast + 2, 2 * iFull, False))
	t.check('the victory', level(2 * iFull), (iLast, 2, iLast + 2, 2 * iFull, True))
	gc.getPlayer(INDIA).getCapitalCity().setCulture(INDIA, 2 * iFull, False)
	t.check('not for India', gc.getPlayer(INDIA).hasCultureVictoryCities(eVictory), False)
	gc.getPlayer(INDIA).getCapitalCity().setCulture(INDIA, 0, False)
	level(iFull * 170 / 100)
	yield RELOAD
	pCapital = gc.getPlayer(HUMAN).getCapitalCity()
	t.check('after save and load', (pCapital.getExtraCultureLevel(), pCapital.getCultureRange(), CyMap().plot(13, 7).isWithinCultureRange(HUMAN)), (2, iLast + 2, True))
	gc.getPlayer(HUMAN).changeFreeTraitCount(findType('TRAIT_TEST_CULTURE_VICTORY'), -1)
	t.check('the trait lost: the borders of the last level', (pCapital.getExtraCultureLevel(), pCapital.getCultureRange(), CyMap().plot(13, 7).isWithinCultureRange(HUMAN)), (0, iLast, False))


def cultureBank(t):
	'iTradeRouteCultureToCapitalPercent: half of the culture of the foreign city on the trade route also goes to the capital; that city keeps all'
	noOtherWars()
	roadToIndia()
	for iPlayer in (HUMAN, INDIA):
		giveTech(iPlayer, 'TECH_WRITING')
	teamOf(HUMAN).signOpenBorders(gc.getPlayer(INDIA).getTeam())
	yield 1
	eCulture = CommerceTypes.COMMERCE_CULTURE
	pCapital = gc.getPlayer(HUMAN).getCapitalCity()
	pIndia = gc.getPlayer(INDIA).getCapitalCity()
	t.check('the trade route of the human goes to India', tradePartners(HUMAN), [INDIA])
	iOwn = pCapital.getCommerceRateTimes100(eCulture)
	iTheirs = pIndia.getCommerceRateTimes100(eCulture)
	t.check('India makes culture', iTheirs > 0, True)
	t.check('without the trait', pCapital.getCultureIncomeTimes100(), iOwn)
	giveTrait(HUMAN, 'TRAIT_TEST_CULTURE_BANK')
	t.check('with it', pCapital.getCultureIncomeTimes100(), iOwn + iTheirs / 2)
	t.check('nothing for India', pIndia.getCultureIncomeTimes100(), iTheirs)
	(iBefore, iIndia) = (pCapital.getCultureTimes100(HUMAN), pIndia.getCultureTimes100(INDIA))
	yield 1
	t.check('one turn: the capital', pCapital.getCultureTimes100(HUMAN) - iBefore, iOwn + iTheirs / 2)
	t.check('India keeps its own', pIndia.getCultureTimes100(INDIA) - iIndia, iTheirs)


def labors(t):
	"""Actions as labors: the third tech only, two camps on deer at the same time (PlotCondition/Bonuses and iMinPlots), two religions in a city
	(CityCondition/iMinReligions), and what needs the traits of both (PrereqAndTraits), as an Action and as a ConditionalFreeTrait"""
	pPlayer = gc.getPlayer(HUMAN)
	pCapital = pPlayer.getCapitalCity()
	giveTrait(HUMAN, 'TRAIT_TEST_LABORS')
	def traits():
		return [hasTrait(HUMAN, szTrait) for szTrait in ('TRAIT_AGRICULTURAL', 'TRAIT_EQUESTRIAN', 'TRAIT_MARITIME')]
	# the goals of bActionProgressScreen: (done, count, needed, percent, final) of the goal with the name of the key
	def goals(bDetails = True):
		return pPlayer.getTraitActionGoals(findType('TRAIT_TEST_LABORS'), bDetails)
	def name(szKey):
		return CyTranslator().getText(szKey, ())
	def goal(szKey):
		for aGoal in goals():
			if aGoal[0] == name(szKey):
				return tuple(aGoal[1:6])
	aszGoals = ['TXT_KEY_TEST_LABOR_' + szKey for szKey in ('FIRST_TECHS', 'CAMPS', 'RELIGIONS', 'VETERAN', 'VOYAGE', 'BOTH')]
	t.check('one goal for each name', [aGoal[0] for aGoal in goals()], [name(szKey) for szKey in aszGoals])
	t.check('a goal of nothing yet', goal('TXT_KEY_TEST_LABOR_FIRST_TECHS'), (False, 0, 3, False, False))
	t.check('the level of the best unit', goal('TXT_KEY_TEST_LABOR_VETERAN'), (False, 1, 3, False, False))
	t.check('the voyage, in percent', goal('TXT_KEY_TEST_LABOR_VOYAGE')[2:4], (90, True))
	t.check('the final one needs two traits', goal('TXT_KEY_TEST_LABOR_BOTH'), (False, 0, 2, False, True))
	aiGold = []
	for szTech in ('TECH_WRITING', 'TECH_IRON_WORKING', 'TECH_MATHEMATICS', 'TECH_HORSEBACK_RIDING', 'TECH_POLYTHEISM', 'TECH_MONOTHEISM'):
		if not hasTech(HUMAN, szTech):
			iGold = pPlayer.getGold()
			giveTech(HUMAN, szTech)
			aiGold.append(pPlayer.getGold() - iGold)
	t.check('gold at the third tech only', (len(aiGold) >= 4, aiGold), (True, [0, 0, 10] + [0] * (len(aiGold) - 3)))
	eCamp = findType('IMPROVEMENT_CAMP')
	apPlots = [CyMap().plot(4, 8), CyMap().plot(6, 8), CyMap().plot(4, 6)]
	for pPlot in apPlots:
		pPlot.setImprovementType(ImprovementTypes.NO_IMPROVEMENT)
	for pPlot in apPlots[:2]:
		pPlot.setBonusType(findType('BONUS_DEER'))
	apPlots[2].setBonusType(findType('BONUS_FUR'))
	apPlots[0].setImprovementType(eCamp)
	t.check('one camp on deer', traits(), [False, False, False])
	t.check('one camp on deer: the goal', goal('TXT_KEY_TEST_LABOR_CAMPS'), (False, 1, 2, False, False))
	apPlots[0].setImprovementType(ImprovementTypes.NO_IMPROVEMENT)
	apPlots[0].setImprovementType(eCamp)
	t.check('the same one built again', traits(), [False, False, False])
	apPlots[2].setImprovementType(eCamp)
	t.check('and one on furs', traits(), [False, False, False])
	apPlots[1].setImprovementType(eCamp)
	t.check('two camps on deer', traits(), [True, False, False])
	for iReligion in range(gc.getNumReligionInfos()):
		pCapital.setHasReligion(iReligion, False, False, False)
	pCapital.setHasReligion(0, True, True, False)
	t.check('one religion', traits(), [True, False, False])
	t.check('one religion: the goals', (goal('TXT_KEY_TEST_LABOR_CAMPS'), goal('TXT_KEY_TEST_LABOR_RELIGIONS')), ((True, 0, 0, False, False), (False, 1, 2, False, False)))
	pCapital.setHasReligion(1, True, True, False)
	t.check('two religions; both traits give the third', traits(), [True, True, True])
	t.check('the final goal before the turn', goal('TXT_KEY_TEST_LABOR_BOTH'), (False, 2, 2, False, True))
	iGold = pPlayer.getGold()
	yield 1
	iGold1 = pPlayer.getGold()
	yield 1
	t.check('all done: the gold once', (iGold1 - iGold > 900, pPlayer.getGold() - iGold1 < 900), (True, True))
	t.check('what is done, with and without details', ([aGoal[1] for aGoal in goals()], [aGoal[1] for aGoal in goals(False)]),
		([True, True, True, False, False, True], [True, True, True, False, False, True]))


def newBasicTraits(t):
	'TRAIT_AGRICULTURAL: food kept, half-price aqueducts and grocers. TRAIT_EQUESTRIAN: Flanking I for mounted units only, half-price stables'
	pCapital = gc.getPlayer(HUMAN).getCapitalCity()
	eFlanking = findType('PROMOTION_FLANKING1')
	def modifiers():
		return [pCapital.getBuildingProductionModifier(findType('BUILDING_' + szType)) for szType in ('AQUEDUCT', 'GROCER', 'STABLE', 'GRANARY')]
	aiOld = modifiers()
	iKept = pCapital.getMaxFoodKeptPercent()
	giveTrait(HUMAN, 'TRAIT_AGRICULTURAL')
	t.check('Agricultural: 25 % of the food, two buildings', (pCapital.getMaxFoodKeptPercent() - iKept, [iNew - iOld for iNew, iOld in zip(modifiers(), aiOld)]), (25, [100, 100, 0, 0]))
	t.check('without Equestrian', addUnit(HUMAN, 'UNIT_HORSE_ARCHER', 5, 7).isHasPromotion(eFlanking), False)
	giveTrait(HUMAN, 'TRAIT_EQUESTRIAN')
	t.check('Equestrian: the stable', [iNew - iOld for iNew, iOld in zip(modifiers(), aiOld)], [100, 100, 100, 0])
	t.check('a horse archer, a swordsman', [addUnit(HUMAN, szUnit, 5, 7).isHasPromotion(eFlanking) for szUnit in ('UNIT_HORSE_ARCHER', 'UNIT_SWORDSMAN')], [True, False])
	yield 0


def wasdCamera(t):
	"""CvWasdCamera.py: while the option is on, a held W, A, S or D moves the camera, also one that has been turned, and does nothing
	else; the other commands have their second key (X, V). Off, the keys do what they did before"""
	pPlayer = gc.getPlayer(HUMAN)
	pCapital = pPlayer.getCapitalCity()
	eOption = PlayerOptionTypes.PLAYEROPTION_MODDER_1
	giveTech(HUMAN, 'TECH_ECOLOGY')
	def unit(szClass, iX, iY):
		eUnit = gc.getCivilizationInfo(pPlayer.getCivilizationType()).getCivilizationUnits(findType(szClass))
		return pPlayer.initUnit(eUnit, iX, iY, UnitAITypes.NO_UNITAI, DirectionTypes.NO_DIRECTION)
	pWarrior = unit('UNITCLASS_WARRIOR', pCapital.getX(), pCapital.getY())
	pWorker = unit('UNITCLASS_WORKER', pCapital.getX() + 2, pCapital.getY())
	pFighter = unit('UNITCLASS_FIGHTER', pCapital.getX(), pCapital.getY())
	def select(pUnit):
		pUnit.getGroup().setActivityType(ActivityTypes.ACTIVITY_AWAKE)
		CyInterface().selectUnit(pUnit, True, False, False)
		CyCamera().JustLookAtPlot(pUnit.plot())
		return t.wait(1.0)
	def where():
		kPos = CyCamera().GetCurrentPosition()
		return (int(kPos.x), int(kPos.y))
	def press(szKey, iRepeats = 0):
		return t.key(ord(szKey), iRepeats, 1.0)
	def heading(kBefore):
		'Where the camera has gone since: (east or west, north or south), 0 for less than a third of a tile'
		kAfter = where()
		return tuple([cmp(iMoved, 0) * int(abs(iMoved) > 300) for iMoved in (kAfter[0] - kBefore[0], kAfter[1] - kBefore[1])])
	def sentry():
		return pWarrior.getGroup().getActivityType() == ActivityTypes.ACTIVITY_SENTRY

	t.setOption(eOption, True)
	yield select(pWarrior)
	for szKey, kHeading in (('W', (0, 1)), ('D', (1, 0)), ('S', (0, -1)), ('A', (-1, 0))):
		kBefore = where()
		yield press(szKey, 20)
		t.check('%s held' % szKey, heading(kBefore), kHeading)
	t.check('S goes to the camera alone: no sentry', sentry(), False)
	kBefore = where()
	yield t.wait(1.0)
	t.check('let go: the camera stops', where(), kBefore)
	gc.getGame().doControl(ControlTypes.CONTROL_ISOMETRIC_CAMERA_RIGHT)
	yield t.wait(2.5)
	kBefore = where()
	yield press('W', 20)
	t.check('the camera turned by 45 degrees: W is still up on the screen', heading(kBefore), (-1, 1))
	gc.getGame().doControl(ControlTypes.CONTROL_ISOMETRIC_CAMERA_LEFT)
	yield t.wait(2.5)

	yield select(pWarrior)
	yield press('X')
	t.check('X is sentry', sentry(), True)
	pFallout = pWorker.plot()
	pFallout.setImprovementType(-1)
	pFallout.setFeatureType(findType('FEATURE_FALLOUT'), 0)
	yield select(pWorker)
	yield press('X')
	t.check('X scrubs fallout', pWorker.getBuildType(), findType('BUILD_SCRUB_FALLOUT'))
	pFallout.setFeatureType(-1, 0)
	yield select(pWorker)
	yield press('A', 5)
	t.check('A does not automate', pWorker.isAutomated(), False)
	yield select(pWorker)
	yield press('V')
	t.check('V automates', pWorker.isAutomated(), True)
	yield select(pFighter)
	yield press('X')
	t.check('X is the air strike', CyInterface().getInterfaceMode(), InterfaceModeTypes.INTERFACEMODE_AIRSTRIKE)
	CyInterface().setInterfaceMode(InterfaceModeTypes.INTERFACEMODE_SELECTION)

	t.setOption(eOption, False)
	yield select(pWarrior)
	yield press('S')
	t.check('off: S is sentry', sentry(), True)


def cameraTurn(t):
	"""CvCameraTurn.py: Ctrl+Left and Ctrl+Right turn the camera by 45 degrees, eight times all the way round, and a held key turns it
	once; the yield icons go with it. The keys of the tool come without Ctrl, so a spy adds it"""
	def up():
		'The direction that is up on the screen, to the nearest 45 degrees: 0 north, 90 east'
		kPosition = CyCamera().GetCurrentPosition()
		kLookAt = NiPoint3()
		CyCamera().GetLookAt(kLookAt)
		return int(round(math.degrees(math.atan2(kLookAt.x - kPosition.x, kLookAt.y - kPosition.y)) / 45.0)) * 45 % 360
	def state():
		return (up(), int(CyMap().getYieldIconTurn()))
	function = CvCameraTurn.onKbdEvent
	def spy(eventType, key, bCtrl, bShift, bAlt):
		return function(eventType, key, True, bShift, bAlt)
	(iLeft, iRight) = (0x25, 0x27)
	CvCameraTurn.setTurn(0.0)
	yield t.wait(1.0)
	t.check('the north is at the top', state(), (0, 0))
	CvCameraTurn.onKbdEvent = spy
	aSeen = []
	for i in range(8):
		yield t.key(iRight, 0, 1.0)
		aSeen.append(state())
	t.check('eight times to the right: up on the screen, turn of the icons', aSeen, [((360 - iTurn) % 360, iTurn % 360) for iTurn in range(45, 361, 45)])
	yield t.key(iLeft, 0, 1.0)
	t.check('once to the left', state(), (45, 315))
	yield t.key(iLeft, 15, 1.0)
	t.check('held: once', state(), (90, 270))
	CvCameraTurn.onKbdEvent = function
	t.check('the arrow without Ctrl is left to the game', CvCameraTurn.onKbdEvent(6, int(InputTypes.KB_RIGHT), False, False, False), False)
	CyCamera().SetBaseTurn(0.0)
	CyCamera().SetZoom(CyCamera().GetZoom())
	CvCameraTurn.onGameUpdate()
	yield t.wait(1.0)
	t.check('the icons follow another script', state(), (0, 0))


def mergeWithEnemy(t):
	"""A turn of the AI ends although a friend it could join shares its plot with a visible enemy (CvUnitAI::AI_groupMergeRange). In BtS the
	unit tried to go there without end. A unit that cannot fight does not push the enemies off the plot when it is put there, as others do"""
	noOtherWars((INDIA, MANSA))
	declareWar(MANSA, INDIA)
	pMansa = gc.getPlayer(MANSA)
	pCapital = pMansa.getCapitalCity()
	def free(pPlot):
		return (not pPlot.isNone() and not pPlot.isWater() and not pPlot.isPeak() and not pPlot.isHills() and not pPlot.isOwned()
			and pPlot.getNumUnits() == 0 and pPlot.getFeatureType() == -1 and not pPlot.isGoody() and pPlot.getArea() == pCapital.plot().getArea())
	aPairs = []
	for i in range(CyMap().numPlots()):
		pPlot = CyMap().plotByIndex(i)
		iDistance = plotDistance(pPlot.getX(), pPlot.getY(), pCapital.getX(), pCapital.getY())
		if iDistance >= 3 and free(pPlot):
			aPairs += [(iDistance, pPlot.getX(), pPlot.getY(), p.getX(), p.getY()) for p in aroundPlots(pPlot) if free(p)]
	(iDistance, iX, iY, iFriendX, iFriendY) = min(aPairs)
	iUnit = pMansa.initUnit(findType('UNIT_AXEMAN'), iX, iY, UnitAITypes.UNITAI_ATTACK_CITY, DirectionTypes.DIRECTION_SOUTH).getID()
	pEnemy = addUnit(INDIA, 'UNIT_WARRIOR', iFriendX, iFriendY)
	pFriend = pMansa.initUnit(findType('UNIT_WORKER'), iFriendX, iFriendY, UnitAITypes.UNITAI_ATTACK_CITY, DirectionTypes.DIRECTION_SOUTH)
	for pUnit in (pEnemy, pFriend):
		pUnit.setImmobileTimer(5)
	iEnemy = pEnemy.getID()
	pPlot = CyMap().plot(iFriendX, iFriendY)
	t.check('owners of the units on the plot', [pPlot.getUnit(i).getOwner() for i in range(pPlot.getNumUnits())], [INDIA, MANSA])
	iTurn = gc.getGame().getGameTurn() + 1
	runner = t.runner
	runner.keepBusy()
	CyMessageControl().sendTurnComplete()
	fEnd = time.clock() + 10.0
	while not runner.isHumanTurn(iTurn) and time.clock() < fEnd:
		yield 0
	t.check('the turn of the AI has ended within 10 seconds', runner.isHumanTurn(iTurn), True)
	if not runner.isHumanTurn(iTurn):
		gc.getPlayer(INDIA).getUnit(iEnemy).kill(False, -1)		# the game goes on for the next case
		for iSlices in runner.waitFor('turn %d' % iTurn, lambda: runner.isHumanTurn(iTurn)):
			yield iSlices


def immigrantsEvent(t):
	'The condition of the event EVENTTRIGGER_IMMIGRANTS says yes: in BtS its function ended without a value, and the DLL read an undefined one'
	import CvRandomEventInterface
	pCity = gc.getPlayer(HUMAN).getCapitalCity()
	def state():
		return CvRandomEventInterface.canTriggerImmigrantCity((findType('EVENTTRIGGER_IMMIGRANTS'), HUMAN, pCity.getID()))
	t.check('little culture', bool(state()), False)
	pCity.changeExtraHappiness(20)
	pCity.changeExtraHealth(20)
	pCity.setBuildingCommerceChange(findType('BUILDINGCLASS_PALACE'), CommerceTypes.COMMERCE_CULTURE, 60)
	yield 0
	t.check('happy, healthy, 55 culture or more', (pCity.happyLevel() - pCity.unhappyLevel(0) >= 1, pCity.goodHealth() - pCity.badHealth(True) >= 1,
		pCity.getCommerceRateTimes100(CommerceTypes.COMMERCE_CULTURE) >= 5500), (True, True, True))
	t.check('the event can come', state(), True)


CASES = [scenario, attitude, rivalTechCosts, ignoreTechPrereqs, nonMilitaryProduction, improvementSpecialists,
	settledScientist, improvementWeight, ruleChanges, foodProduction, techShare, techShareFriends, freshWater, freeCitizens,
	greatPeoplePool, timeZones, seaZones, buildingEras, facing, withdrawal, lastStand, barbarianFights, justWar, justWarAttitude,
	provokeWar, nonAggression, submission, buyCity, submissionDemand, learnUniques, stackUniques, stackBuildings, vassalState,
	pythonApi, coastalCombat, civicCombat, shipwreck, storm, congress, laws, ruleEffects, occupation, observer, movingCity, workersOnRichPlots,
	settlerShip, followBorders, commander,
	combatLevel, combatLevelActions, oldNames, escort, startBiasLatitude, outpost, claimsPlot, outpostAI, attractImmigrants, warEffort, liberateAI, agenda,
	tradeCulture, keepTradeRoutes, transitTrade, incomingTradeRoutes, presence, presenceAI, noGrantedExperience, naturalSpread, cultureVictory, cultureBank, labors, newBasicTraits, wasdCamera, cameraTurn, extraTrainedUnits, mergeWithEnemy,
	immigrantsEvent]
