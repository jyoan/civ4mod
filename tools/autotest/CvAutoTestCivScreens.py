# The screens of the real leaders, which only eyes can check (added by Trait Workshop): pictures, as in CvAutoTestScreens.py, whose
# functions they use. They join the list SCREENS: tools\run_autotest.ps1 -Cases SCREENS. The player of the scenario plays the leader here, so
# that his screens show it. Only in the branch with the real civilizations. Python 2.4, ASCII.

import time


def playAs(szLeader, aszTraits = (), aFreePairs = ()):
	"""The player of the scenario becomes this leader, with these traits of the civilization. Only these pairs of players can declare a war on each
	other (noOtherWars). Gives the player and the capital"""
	changeLeader(szLeader, HUMAN)
	for szTrait in aszTraits:
		giveTrait(HUMAN, szTrait)
	noOtherWars(*aFreePairs)
	return (gc.getPlayer(HUMAN), gc.getPlayer(HUMAN).getCapitalCity())


def pictureOfCity(t, szName, pCity):
	'The screen of the city'
	for iSlices in openCity(t, pCity):
		yield iSlices
	for iSlices in t.picture(szName):
		yield iSlices
	for iSlices in closeCity(t):
		yield iSlices


def openPopup(eType, iData1 = -1, iData2 = -1, iData3 = -1):
	'A window of the game for the player of the scenario (after showPopups)'
	popup = CyPopupInfo()
	popup.setButtonPopupType(eType)
	popup.setData1(iData1)
	popup.setData2(iData2)
	popup.setData3(iData3)
	popup.addPopup(HUMAN)


def isNewEraOpen(iEra):
	'The picture of the new era is on the screen. The game deletes it when it closes, so nobody may keep it'
	return CyGInterfaceScreen('EraMovieScreen' + str(iEra), CvScreenEnums.ERA_MOVIE_SCREEN).isActive()


def closeNewEra(t, iEra = 1):
	'OK in the picture of the new era, which opens some time after showPopups and would cover the picture of the case'
	for bOpen in (True, False):
		fEnd = time.clock() + 10.0
		while isNewEraOpen(iEra) != bOpen and time.clock() < fEnd:
			for iSlices in endTalks(t, 0.2):
				yield iSlices
		if bOpen:
			for iSlices in t.click(496, 667):
				yield iSlices
	for iSlices in endTalks(t):
		yield iSlices
	t.check('the picture of the new era is closed', isNewEraOpen(iEra), False)


def screenSunKing(t):
	'Louis XIV: the bar of the great people in the capital, with the points of the other city, and in that city'
	(pPlayer, pCapital) = playAs('LEADER_LOUIS_XIV')
	pSecond = pPlayer.initCity(8, 2)
	pCapital.changeFreeSpecialistCount(findType('SPECIALIST_SCIENTIST'), 1)
	pSecond.changeFreeSpecialistCount(findType('SPECIALIST_ARTIST'), 2)
	yield 1
	yield pictureOfCity(t, 'sunking_capital', pCapital)
	yield pictureOfCity(t, 'sunking_other', pSecond)


def screenGodKing(t):
	'Suryavarman II: the food in the bar of the production of a wonder, and the bar of the growth without its turns'
	(pPlayer, pCapital) = playAs('LEADER_SURYAVARMAN')
	produceNow(pCapital, 'BUILDING_STONEHENGE')
	yield pictureOfCity(t, 'godking_wonder', pCapital)


def screenTimeZones(t):
	"""Philip II of Spain with a settler: the zones with a city of his are green, those without yellow, and blue the zones of the sea where no
	ship of his has been"""
	for x in range(9, 13):
		for y in range(14):
			CyMap().plot(x, y).setPlotType(PlotTypes.PLOT_OCEAN, True, True)
	(pPlayer, pCapital) = playAs('LEADER_PHILIP_II')
	know(HUMAN, 13, 7, 14)
	yield selectUnit(t, addUnit(HUMAN, 'UNIT_SETTLER', 8, 4))
	yield t.picture('zones_west')
	yield lookAt(t, 13, 7)
	yield t.picture('zones_east')


def screenOrientalism(t):
	"""Alexander conquers a city of the Maya and one of the Greeks: the messages about their uniques, at once, and the list of the production with the
	ball court and the odeon"""
	(pPlayer, pCapital) = playAs('LEADER_ALEXANDER')
	join('LEADER_PACAL', 'CIVILIZATION_MAYA', 18, 12)
	join('LEADER_PERICLES', 'CIVILIZATION_GREECE', 24, 12, NEW + 1)
	for iPlayer, x, y in ((NEW, 8, 2), (NEW + 1, 2, 2)):
		pPlayer.acquireCity(cityToTake(iPlayer, HUMAN, x, y), True, False)
	yield t.picture('orientalism_1_message')
	yield 1
	for szTech in ('TECH_HUNTING', 'TECH_BRONZE_WORKING', 'TECH_CONSTRUCTION'):
		giveTech(HUMAN, szTech)
	showPopups(t)
	yield closeNewEra(t)
	pCapital.clearOrderQueue()
	openPopup(ButtonPopupTypes.BUTTONPOPUP_CHOOSEPRODUCTION, pCapital.getID(), OrderTypes.NO_ORDER, -1)
	yield endTalks(t)
	yield t.picture('orientalism_2_production')
	yield t.click(1233, 505)		# the scroll bar
	yield t.picture('orientalism_3_production')


def screenDivineWind(t):
	'Hojo Tokimune: the typhoon beside an enemy fleet in his waters, the message, and that nobody can give it orders'
	(pPlayer, pCapital) = playAs('LEADER_HOJO_TOKIMUNE')
	makeSea()
	(x, y) = (5, 11)
	for szUnit in ('UNIT_GALLEON', 'UNIT_FRIGATE', 'UNIT_FRIGATE'):
		addUnit(INDIA, szUnit, x, y).setImmobileTimer(9)
	t.note('owner of the water: %d' % CyMap().plot(x, y).getOwner())
	declareWar(INDIA, HUMAN)
	eTyphoon = findType('UNIT_TYPHOON')
	pStorm = None
	for iTurn in range(8):
		yield 1
		(pUnit, iIter) = pPlayer.firstUnit(False)
		while pUnit:
			if pUnit.getUnitType() == eTyphoon:
				pStorm = pUnit
			(pUnit, iIter) = pPlayer.nextUnit(iIter, False)
		if pStorm:
			break
	t.check('a typhoon, after %d turns' % (iTurn + 1), pStorm is not None, True)
	yield lookAt(t, pStorm.getX(), pStorm.getY())
	yield t.picture('typhoon_seen')
	yield selectUnit(t, pStorm)
	yield t.picture('typhoon_selected')


def screenSarissa(t):
	'Philip II of Macedon: the front of a phalanx is green and its back red, and it turns with the button'
	(pPlayer, pCapital) = playAs('LEADER_PHILIP_MACEDON')
	pPhalanx = addUnit(HUMAN, 'UNIT_GREEK_PHALANX', 5, 2)
	pPhalanx.turnTo(DirectionTypes.DIRECTION_NORTH)
	yield 1
	yield selectUnit(t, pPhalanx)
	yield t.picture('sarissa_1_north')
	yield t.click(542, 712)		# the button: now the plots around it are white
	yield t.picture('sarissa_2_button')
	yield t.click(816, 300)		# the plot in the east
	yield t.picture('sarissa_3_east')
	t.check('it looks east', pPhalanx.getFacingDirection(), DirectionTypes.DIRECTION_EAST)


def screenPickPlot(t):
	'Itzcoatl: the button of the chinampa, whose worker stands on the shore, and then the lake is green'
	(pPlayer, pCapital) = playAs('LEADER_ITZCOATL')
	giveTech(HUMAN, 'TECH_CONSTRUCTION')
	CyMap().plot(8, 5).setPlotType(PlotTypes.PLOT_OCEAN, True, True)
	pWorker = addUnit(HUMAN, 'UNIT_WORKER', 8, 4)
	yield 1
	showPopups(t)
	yield closeNewEra(t)
	yield selectUnit(t, pWorker)
	yield t.click(842, 712)		# the button of the chinampa
	yield t.picture('chinampa_pick')
	CyInterface().setInterfaceMode(InterfaceModeTypes.INTERFACEMODE_SELECTION)


def screenBoughtCity(t):
	"""Philip II of Macedon buys a city: the missions of his spy there with their prices, and the message; and the message when an AI buys a city of
	the player"""
	(pPlayer, pCapital) = playAs('LEADER_PHILIP_MACEDON')
	eMission = findType('ESPIONAGEMISSION_BUY_CITY')
	pCity = gc.getPlayer(INDIA).initCity(8, 1)
	pCity.setPopulation(3)
	addUnit(INDIA, 'UNIT_ARCHER', 8, 1)
	declareWar(HUMAN, INDIA)
	addUnit(HUMAN, 'UNIT_GREEK_PHALANX', 7, 1)
	teamOf(HUMAN).setEspionagePointsAgainstTeam(gc.getPlayer(INDIA).getTeam(), 20000)
	pSpy = addUnit(HUMAN, 'UNIT_SPY', 8, 1)
	showPopups(t)
	yield selectUnit(t, pSpy)
	openPopup(ButtonPopupTypes.BUTTONPOPUP_DOESPIONAGE)
	yield endTalks(t)
	yield t.picture('buycity_1_missions')
	pPlayer.doEspionageMission(eMission, INDIA, CyMap().plot(8, 1), -1, pSpy)
	yield t.picture('buycity_2_bought')


def screenLostCity(t):
	'The other side: the message when an AI, Philip II of Macedon, buys a city of the player'
	join('LEADER_PHILIP_MACEDON', 'CIVILIZATION_GREECE', 18, 2)
	noOtherWars()
	pCity = gc.getPlayer(HUMAN).initCity(8, 1)
	declareWar(NEW, HUMAN)
	addUnit(NEW, 'UNIT_GREEK_PHALANX', 9, 1)
	teamOf(NEW).setEspionagePointsAgainstTeam(gc.getPlayer(HUMAN).getTeam(), 20000)
	pSpy = addUnit(NEW, 'UNIT_SPY', 8, 1)
	yield lookAt(t, 8, 1)
	gc.getPlayer(NEW).doEspionageMission(findType('ESPIONAGEMISSION_BUY_CITY'), HUMAN, CyMap().plot(8, 1), -1, pSpy)
	yield t.picture('buycity_3_lost')


def screenJustWar(t):
	'Grotius before a war: the window says whether it would be just, against Mansa without a cause and against India, who has attacked Mansa'
	(pPlayer, pCapital) = playAs('LEADER_GROTIUS')
	declareWar(INDIA, MANSA)
	showPopups(t)
	for iPlayer, szName in ((MANSA, 'justwar_1_no_cause'), (INDIA, 'justwar_2_cause')):
		pTheirs = gc.getPlayer(iPlayer).getCapitalCity()
		openPopup(ButtonPopupTypes.BUTTONPOPUP_DECLAREWARMOVE, gc.getPlayer(iPlayer).getTeam(), pTheirs.getX(), pTheirs.getY())
		yield endTalks(t)
		yield t.picture(szName)
		yield t.click(1060, 217)		# no: the next window comes only then


def screenBismarck(t):
	'Bismarck talks with India: the telegram among the answers, and the pact among the things to trade'
	(pPlayer, pCapital) = playAs('LEADER_BISMARCK', (), [(HUMAN, INDIA)])
	giveTech(HUMAN, 'TECH_WRITING')
	showPopups(t)
	pPlayer.contact(INDIA)
	yield t.wait(2.0)
	yield t.click(638, 683)		# let us talk about something else
	yield t.picture('bismarck_1_telegram', 1.0)
	t.runner.endTalk()
	yield t.wait(1.0)
	pPlayer.contact(INDIA)
	yield t.wait(2.0)
	yield t.click(638, 652)		# a trade
	yield t.picture('bismarck_2_trade', 1.0)


def screenGenghisKhan(t):
	'Genghis Khan talks with India, who is weak: its capitulation in peace among the things to trade'
	(pPlayer, pCapital) = playAs('LEADER_GENGHIS_KHAN')
	giveTech(HUMAN, 'TECH_FEUDALISM')
	giveTech(HUMAN, 'TECH_HORSEBACK_RIDING')
	gc.getPlayer(INDIA).getCapitalCity().setPopulation(1)
	pCapital.setPopulation(10)
	for iI in range(16):
		addUnit(HUMAN, 'UNIT_MODERN_ARMOR', 5, 7)
	showPopups(t)
	pPlayer.contact(INDIA)
	yield t.wait(2.0)
	yield t.click(638, 652)		# a trade
	yield t.picture('genghis_1_trade', 1.0)


def screenHallOfWorthies(t):
	'Sejong: the bar of the great people with a settled great merchant, and the names of their kinds'
	(pPlayer, pCapital) = playAs('LEADER_SEJONG')
	pCapital.changeFreeSpecialistCount(findType('SPECIALIST_GREAT_MERCHANT'), 1)
	pCapital.changeFreeSpecialistCount(findType('SPECIALIST_GREAT_SCIENTIST'), 1)
	yield 1
	yield pictureOfCity(t, 'worthies_city', pCapital)


def screenSecretOfIron(t):
	'The Hittites: Iron Working among the technologies one can choose, though Bronze Working is not known'
	playAs('LEADER_HATTUSILI', ['TRAIT_SECRET_OF_IRON'])
	CvScreensInterface.showTechChooser()
	yield t.picture('iron_1_techs', 1.5)
	CyGInterfaceScreen('TechChooser', CvScreenEnums.TECH_CHOOSER).hideScreen()
	showPopups(t)
	openPopup(ButtonPopupTypes.BUTTONPOPUP_CHOOSETECH, 0)
	yield endTalks(t)
	yield t.picture('iron_2_choice')
	yield t.click(1233, 505)		# the scroll bar
	yield t.picture('iron_3_choice')


def wallsArePictures(t):
	'The module EdgeWalls is loaded (ModularLoading = 1 in the .ini of the mod): without it the walls are orange lines'
	t.check('the pictures of the walls are there', gc.getInfoTypeForString('BONUS_EDGE_WALL_N') >= 0, True)


def countWalls(iPlayer):
	'The plots of the player with a wall'
	aPlots = [CyMap().plotByIndex(i) for i in range(CyMap().numPlots())]
	return len([pPlot for pPlot in aPlots if pPlot.getOwner() == iPlayer and pPlot.getLabyrinthWalls() != 0])


def screenLabyrinth(t):
	"""Minos is attacked: his land becomes a labyrinth, with the Great Wall on the edges of the plots, beside the farms and mines; and with the icons of
	the resources on, which must not come for the walls"""
	(pPlayer, pCapital) = playAs('LEADER_MINOS', ['TRAIT_PALACE_STORES'])
	wallsArePictures(t)
	declareWar(INDIA, HUMAN)
	yield 1
	t.check('there are walls', countWalls(HUMAN) > 20, True)
	yield lookAt(t, pCapital.getX(), pCapital.getY())
	yield t.picture('walls_1_labyrinth', 2.0)
	CyGame().doControl(ControlTypes.CONTROL_RESOURCE_ALL)
	yield t.picture('walls_1_labyrinth_icons', 1.5)
	CyGame().doControl(ControlTypes.CONTROL_RESOURCE_ALL)


def screenHadriansWall(t):
	'Hadrian: the Great Wall along the border of his land, with a gate in every fourth edge'
	(pPlayer, pCapital) = playAs('LEADER_HADRIAN')
	wallsArePictures(t)
	yield 1
	t.check('there are walls', countWalls(HUMAN) > 8, True)
	for x, y, szName in ((pCapital.getX() + 3, pCapital.getY(), 'walls_2_border_east'), (pCapital.getX(), pCapital.getY() + 3, 'walls_3_border_north')):
		yield lookAt(t, x, y)
		yield t.picture(szName, 2.0)


def screenStories(t):
	'Harun al-Rashid: the popups of the stories, each choice with what it does and if the story ends'
	makeSea()
	(pPlayer, pCapital) = playAs('LEADER_HARUN')
	pCapital.setNumRealBuilding(findType('BUILDING_THOUSAND_AND_ONE_NIGHTS'), 1)
	pShip = addUnit(HUMAN, 'UNIT_GALLEY', 5, 10)
	showPopups(t)
	for szTrigger, iCity, iUnit in (('SINDBAD_4', -1, pShip.getID()), ('ALADDIN_3', pCapital.getID(), -1), ('ALI_BABA_3', pCapital.getID(), -1), ('FISHERMAN_3', pCapital.getID(), -1)):
		kData = pPlayer.initTriggeredData(findType('EVENTTRIGGER_' + szTrigger), True, iCity, 5, 10, PlayerTypes.NO_PLAYER, -1, ReligionTypes.NO_RELIGION, CorporationTypes.NO_CORPORATION, iUnit, BuildingTypes.NO_BUILDING)
		t.check('the event came: ' + szTrigger, kData is not None, True)
		kTrigger = gc.getEventTriggerInfo(findType('EVENTTRIGGER_' + szTrigger))
		for i in range(kTrigger.getNumEvents()):
			szHelp = overWidget(WidgetTypes.WIDGET_CHOOSE_EVENT, kTrigger.getEvent(i), kData.iId)
			t.note('%s: %s' % (gc.getEventInfo(kTrigger.getEvent(i)).getType(), szHelp.replace('\n', ' / ')))
			bEnds = szHelp.find(CyTranslator().getText('TXT_KEY_EVENT_STORY_ENDS', ())) >= 0
			t.check('the text under the mouse says that the story ends', bEnds, True)
		yield t.picture('story_' + szTrigger.lower(), 1.5)
		yield t.click(1010, 204, 1.0)


SCREENS = SCREENS + [screenStories, screenSunKing, screenGodKing, screenTimeZones, screenOrientalism, screenDivineWind, screenSarissa, screenPickPlot, screenBoughtCity,
	screenLostCity, screenJustWar, screenBismarck, screenGenghisKhan, screenHallOfWorthies, screenSecretOfIron, screenLabyrinth,
	screenHadriansWall]
