# What only eyes can check, for the test data (added by Trait Workshop): these cases take pictures of the window of the game. They belong to
# the list SCREENS, not to CASES: tools\run_autotest.ps1 -Cases SCREENS. The result LOOK says that somebody has to look at the pictures in
# Logs\AutoTest_pictures: delete those that are right, and keep only what is wrong or has to be asked. Python 2.4, ASCII.
#
# The branch with the real civilizations adds its own cases to the list (CvAutoTestCivScreens.py). The window has 1280x800 pixels. The popups
# of the game wait while the cases run: t.runner.holdPopups(False) lets them come.

import CvScreensInterface
import CvScreenEnums


def openCity(t, pCity):
	'The screen of the city, of the player of the scenario'
	CyInterface().selectCity(pCity, True)
	return t.wait(1.5)


def closeCity(t):
	CyInterface().clearSelectedCities()
	return t.wait(0.5)


def lookAt(t, x, y, fSeconds = 1.0):
	'The map with this plot in the middle'
	CyCamera().JustLookAtPlot(CyMap().plot(x, y))
	return t.wait(fSeconds)


def produceNow(pCity, szType):
	'The city produces only this'
	eOrder = OrderTypes.ORDER_CONSTRUCT
	if szType.startswith('UNIT_'):
		eOrder = OrderTypes.ORDER_TRAIN
	elif szType.startswith('PROJECT_'):
		eOrder = OrderTypes.ORDER_CREATE
	pCity.clearOrderQueue()
	pCity.pushOrder(eOrder, findType(szType), -1, False, False, True, True)


def showPopups(t):
	'From here on the popups of the game open. No research, as each technology would open one'
	gc.getPlayer(HUMAN).setCommercePercent(CommerceTypes.COMMERCE_RESEARCH, 0)
	t.runner.holdPopups(False)


def endTalks(t, fSeconds = 1.0):
	'Waits so long, and closes the screen of the diplomacy when an AI comes to talk'
	for iSlices in t.wait(fSeconds):
		t.runner.endTalk()
		yield iSlices


def selectUnit(t, pUnit):
	'The unit with its buttons, in the middle of the map'
	CyInterface().selectUnit(pUnit, True, False, False)
	return lookAt(t, pUnit.getX(), pUnit.getY())


def screenFoodProduction(t):
	'FoodProduction: the bars of the city with a wonder and with a barracks in production, and the text of the civic'
	pCity = gc.getPlayer(HUMAN).getCapitalCity()
	t.adopt(HUMAN, 'CIVIC_TEST_FOOD_BUILDINGS')
	for szType in ('BUILDING_BARRACKS', 'UNIT_WARRIOR'):
		produceNow(pCity, szType)
		yield openCity(t, pCity)
		yield t.picture('food_%s' % szType.lower())
		yield closeCity(t)
	t.openPedia('CIVIC_TEST_FOOD_BUILDINGS')
	yield t.picture('food_pedia')
	t.closePedia()
	CvScreensInterface.showCivicsScreen()
	yield t.picture('food_civics', 1.5)
	CyGInterfaceScreen('CivicsScreen', CvScreenEnums.CIVICS_SCREEN).hideScreen()


def screenRuleChanges(t):
	'RuleChanges: the 30 constants on the page of the trait'
	t.openPedia('TRAIT_TEST_RULE_CHANGES')
	yield t.picture('rules_1', 1.0)
	yield t.click(865, 640)
	yield t.picture('rules_2')
	t.closePedia()
	yield 0


def screenCongress(t):
	"""A congress with the player in the chair: the popups of the proposal, the vote and the result, the pages about it on the screen of the
	victories, and a spy whose missions the law forbids"""
	noOtherWars()
	giveTrait(HUMAN, 'TRAIT_TEST_CONGRESS')
	pCapital = gc.getPlayer(HUMAN).getCapitalCity()
	pCapital.setPopulation(20)
	for iPlayer in (INDIA, MANSA):
		gc.getPlayer(iPlayer).AI_setAttitudeExtra(HUMAN, 10)
	pCapital.setNumRealBuilding(findType('BUILDING_TEST_CONGRESS'), 1)
	showPopups(t)
	yield 1
	yield endTalks(t)
	yield t.picture('congress_1_proposals')
	yield t.click(1233, 505)		# the scroll bar: what the laws do, below the buttons
	yield t.picture('congress_2_explanations')
	yield t.click(1233, 125)		# and back
	yield t.click(1050, 397)		# the ban on spies
	yield t.picture('congress_3_vote')
	yield t.click(1060, 188)		# yes
	yield 1
	yield endTalks(t)
	yield t.picture('congress_4_result')
	yield t.click(1060, 236)		# OK
	t.check('the law is in force', lawsInForce(), ['NO_SPY_MISSIONS'])
	t.runner.holdPopups(True)
	CvScreensInterface.showVictoryScreen()
	yield t.wait(1.0)
	yield t.click(668, 756)
	yield t.picture('congress_5_laws')
	yield t.click(887, 756)
	yield t.picture('congress_6_members')
	CyGInterfaceScreen('VictoryScreen', CvScreenEnums.VICTORY_SCREEN).hideScreen()
	yield selectUnit(t, addUnit(HUMAN, 'UNIT_SPY', 14, 7))
	yield t.picture('congress_7_spy')


def screenMessages(t):
	"""What the player does is told at once, not in the next turn. Four pictures, with the latest message at the top:
	1. a great person kidnapped, a resource smuggled, a great person bought
	2. the first ship in a time zone of the sea, the survivors of a shipwreck, a religion erased
	3. a just war: India has attacked Mansa
	4. land won back from an occupier, and the tribute that comes with the peace"""
	import CvHookReligion
	(pPlayer, pIndia) = (gc.getPlayer(HUMAN), gc.getPlayer(INDIA))
	(pCapital, pTarget) = (pPlayer.getCapitalCity(), pIndia.getCapitalCity())
	(eScientist, eReligion) = (findType('SPECIALIST_GREAT_SCIENTIST'), findType('RELIGION_BUDDHISM'))
	makeSea()
	for x in range(22, 26):
		for y in range(14):
			CyMap().plot(x, y).setPlotType(PlotTypes.PLOT_OCEAN, True, True)
	giveTrait(HUMAN, 'TRAIT_TEST_TIME_ZONES')
	pPlayer.setGold(5000)
	pCapital.changeGreatPeopleUnitProgress(findType('UNIT_ARTIST'), 1)
	pTarget.changeFreeSpecialistCount(eScientist, 1)
	pTarget.setHasReligion(eReligion, True, False, False)
	teamOf(HUMAN).setEspionagePointsAgainstTeam(pIndia.getTeam(), 100000)
	yield lookAt(t, 5, 7)
	pPlayer.doEspionageMission(findType('ESPIONAGEMISSION_KIDNAP_GREAT_PERSON'), INDIA, pTarget.plot(), eScientist, addUnit(HUMAN, 'UNIT_SPY', 14, 7))
	pPlayer.doEspionageMission(findType('ESPIONAGEMISSION_TEST_SMUGGLE_BONUS'), INDIA, CyMap().plot(12, 7), -1, addUnit(HUMAN, 'UNIT_SPY', 12, 7))
	t.note('bought: %s' % pCapital.hurryGreatPeople())
	yield t.picture('messages_1_spies', 0.3)
	addUnit(HUMAN, 'UNIT_FRIGATE', 24, 5)
	pShip = addUnit(HUMAN, 'UNIT_GALLEON', 4, 10)		# on the coast: on the ocean nobody survives
	pShip.setHasPromotion(findType('PROMOTION_TEST_SHIPWRECK'), True)
	addUnit(HUMAN, 'UNIT_WARRIOR', 4, 10).setTransportUnit(pShip)
	pShip.kill(False, -1)
	t.note('erased: %s' % CvHookReligion.eraseReligion(pPlayer, eReligion, 10, 1, -3))
	yield t.picture('messages_2_world', 0.3)

	noOtherWars()
	quickFights()
	giveTrait(INDIA, 'TRAIT_TEST_OCCUPATION')
	giveTrait(HUMAN, 'TRAIT_TEST_JUST_WAR')
	giveTrait(HUMAN, 'TRAIT_TEST_PEACE_TRIBUTE')
	declareWar(INDIA, MANSA)
	declareWar(HUMAN, INDIA)
	yield t.picture('messages_3_just_war', 0.3)
	pTank = addUnit(INDIA, 'UNIT_MODERN_ARMOR', 3, 6)
	pTank.setImmobileTimer(9)
	yield 1
	t.note('the occupier of the plot: %d' % CyMap().plot(3, 6).getOccupier())
	pTank.kill(False, -1)
	addUnit(HUMAN, 'UNIT_WARRIOR', 3, 6)
	addUnit(INDIA, 'UNIT_WARRIOR', 11, 1)
	attack(addUnit(HUMAN, 'UNIT_MODERN_ARMOR', 10, 1), CyMap().plot(11, 1))
	t.note('war success that is missing for the tribute: %d' % pPlayer.getTributeWarSuccessLeft(pIndia.getTeam()))
	makePeace(HUMAN, INDIA)
	yield t.picture('messages_4_tribute', 0.3)


def screenCommander(t):
	"""Commander of the traits. 1. the button beside the great general bar on the military advisor, with 1 right and 2 learned tactics, and the combat level
	2. after a click on it: the popup with the tactics"""
	import CvScreensInterface
	t.adopt(HUMAN, 'CIVIC_TEST_COMMANDER')
	yield 1
	pPlayer = gc.getPlayer(HUMAN)
	eUnit = findType('UNIT_TEST_COMMANDER')
	(pUnit, iIter) = pPlayer.firstUnit(False)
	while pUnit:
		if pUnit.getUnitType() == eUnit:
			for szPromotion in ('PROMOTION_TEST_TACTIC_CITY', 'PROMOTION_TEST_TACTIC_HOME'):
				pUnit.setHasPromotion(findType(szPromotion), True)
		(pUnit, iIter) = pPlayer.nextUnit(iIter, False)
	# the label of the combat level stands after the button
	pPlayer.changeFreeTraitCount(findType('TRAIT_TEST_COMBAT_LEVEL'), 1)
	pPlayer.changeCombatExperience(pPlayer.greatPeopleThreshold(True) - pPlayer.getCombatExperience())
	t.note('rights %d, ready %d' % (pPlayer.getCommanderRights(), pPlayer.countCommanderTacticsReady()))
	CvScreensInterface.showMilitaryAdvisor()
	yield t.picture('commander_1_advisor', 1.5)
	yield t.click(588, 761)
	t.runner.holdPopups(False)
	yield t.picture('commander_2_popup', 1.5)
	yield t.click(1062, 209)		# "later"; once more for the popup of the right itself
	yield t.click(1062, 209)


def screenCultureVictory(t):
	'The screen of the victories and that of a city with CultureVictory, ExtraCultureLevels and iTradeRouteCultureToCapitalPercent'
	iFull = gc.getGame().getCultureThreshold(gc.getNumCultureLevelInfos() - 1)
	noOtherWars()
	roadToIndia()
	for iPlayer in (HUMAN, INDIA):
		giveTech(iPlayer, 'TECH_WRITING')
	teamOf(HUMAN).signOpenBorders(gc.getPlayer(INDIA).getTeam())
	yield 1
	for szTrait in ('TRAIT_TEST_CULTURE_VICTORY', 'TRAIT_TEST_CULTURE_BANK'):
		giveTrait(HUMAN, szTrait)
	pCapital = gc.getPlayer(HUMAN).getCapitalCity()
	pCapital.setCulture(HUMAN, iFull * 140 / 100, False)
	gc.getPlayer(INDIA).getCapitalCity().setCulture(INDIA, 1234, False)
	yield endTalks(t)
	CvScreensInterface.showVictoryScreen()
	yield t.wait(1.0)
	yield t.picture('culture_victory_1')
	CyGInterfaceScreen('VictoryScreen', CvScreenEnums.VICTORY_SCREEN).hideScreen()
	yield openCity(t, pCapital)
	yield t.picture('culture_victory_2_city')
	yield closeCity(t)


def screenPassiveEspionage(t):
	"""Passive missions with bSeeWonderProduction and bSeeWarPlans: 1. the espionage advisor without the trait has no row for them, 2. with it three more
	rows, 3. the message of a new wonder, 4. that of a new war plan"""
	(eIndia, eMansa) = (gc.getPlayer(INDIA).getTeam(), gc.getPlayer(MANSA).getTeam())
	noOtherWars()
	teamOf(HUMAN).meet(eMansa, False)
	yield endTalks(t)
	for szName in ('passive_espionage_1_without', 'passive_espionage_2_with'):
		CvScreensInterface.showEspionageAdvisor()
		yield t.wait(1.0)
		yield t.picture(szName)
		CyGInterfaceScreen('EspionageAdvisor', CvScreenEnums.ESPIONAGE_ADVISOR).hideScreen()
		if szName.endswith('without'):
			giveTrait(HUMAN, 'TRAIT_TEST_PASSIVE_ESPIONAGE')
	teamOf(HUMAN).setEspionagePointsAgainstTeam(eIndia, 100000)
	pDelhi = gc.getPlayer(INDIA).getCapitalCity()
	giveTech(INDIA, gc.getTechInfo(gc.getBuildingInfo(findType('BUILDING_PYRAMID')).getPrereqAndTech()).getType())		# without it the order is taken out
	produceNow(pDelhi, 'BUILDING_PYRAMID')
	pDelhi.setBuildingProduction(findType('BUILDING_PYRAMID'), 10)		# the AI keeps a wonder that it has begun
	yield 1
	t.note('India sees to %s, seen: %s' % (pDelhi.getProductionNameKey(), gc.getPlayer(HUMAN).canSeeWonderProduction(INDIA)))
	yield t.picture('passive_espionage_3_wonder', 0.3)
	teamOf(INDIA).AI_setWarPlan(eMansa, WarPlanTypes.NO_WARPLAN)
	teamOf(INDIA).AI_setWarPlan(eMansa, WarPlanTypes.WARPLAN_PREPARING_LIMITED)
	yield endTalks(t)
	yield t.picture('passive_espionage_4_war_plan', 0.3)


def screenActionProgress(t):
	"""bActionProgressScreen: 1. the button on the main screen, 2. the screen of the goals, with some of them done or on the way,
	3. after a click on another goal"""
	noOtherWars()
	giveTrait(HUMAN, 'TRAIT_TEST_LABORS')
	giveTech(HUMAN, 'TECH_WRITING')
	CyMap().plot(4, 8).setBonusType(findType('BONUS_DEER'))
	CyMap().plot(4, 8).setImprovementType(findType('IMPROVEMENT_CAMP'))
	for iReligion in range(2):
		gc.getPlayer(HUMAN).getCapitalCity().setHasReligion(iReligion, True, True, False)
	yield endTalks(t)
	yield t.picture('action_progress_1_button', 1.5)
	yield t.click(1189, 76)
	yield t.picture('action_progress_2_screen', 1.5)
	yield t.click(248, 230)
	yield t.picture('action_progress_3_row', 1.0)
	CyGInterfaceScreen('ActionProgressScreen', CvScreenEnums.ACTION_PROGRESS_SCREEN).hideScreen()


SCREENS = [screenFoodProduction, screenRuleChanges, screenCongress, screenMessages, screenCommander, screenCultureVictory, screenPassiveEspionage,
	screenActionProgress]
