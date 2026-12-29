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
	for i in range(3):
		yield t.click(1233, 505)
	yield t.picture('congress_2_buttons')
	yield t.click(1010, 447)		# the ban on spies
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


SCREENS = [screenFoodProduction, screenRuleChanges, screenCongress]
