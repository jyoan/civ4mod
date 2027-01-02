# The texts that the game shows under the mouse (added by Trait Workshop). No picture shows them, as the game looks at the real mouse, so
# these cases ask the functions that the exe asks: CyGameTextMgr.getWidgetHelp and getPlotHelp. They check that a line is there with its
# numbers and names, by its text key, in any language. The list TEXTS, which runs with all others too. Python 2.4, ASCII.
#
# After CvAutoTestScreens.py, whose functions they use (openCity, selectUnit ...).

import re

texts = CyGameTextMgr()


def overWidget(eWidget, iData1 = -1, iData2 = -1, bOption = False):
	'What the game shows with the mouse on this widget'
	return texts.getWidgetHelp(int(eWidget), iData1, iData2, bOption)


def overPlot(x, y, bAlt = False):
	'With the mouse on this plot, on the map or in the screen of a city; bAlt: and with the Alt key, the odds of the selected unit'
	return texts.getPlotHelp(CyMap().plot(x, y), None, bAlt)


def overCityBar(pCity):
	'With the mouse on the bar of the city on the map'
	return texts.getPlotHelp(None, pCity, False)


def says(t, szWhere, szText, szKey, tArgs = (), bExpected = True):
	"""The text has the line of this key, with these numbers and names (bExpected False: it has not). Texts for tArgs are the keys of the names, as
	in the DLL. If it is not so, the whole text goes to the log"""
	bFound = szText.find(CyTranslator().getText(szKey, tuple(tArgs))) >= 0
	t.check('%s: %s %s' % (szWhere, szKey, list(tArgs)), bFound, bExpected)
	if bFound != bExpected:
		for szLine in re.sub(u'<[^>]*>', u'', szText).split(u'\n'):
			t.note(u'    ' + szLine)


def textsGreatPeople(t):
	'iGreatPeopleToCapitalPercent: the bar of the capital names the points of the other cities, that of another city the capital'
	giveTrait(HUMAN, 'TRAIT_TEST_GREAT_PEOPLE_POOL')
	pCapital = gc.getPlayer(HUMAN).getCapitalCity()
	pCity = gc.getPlayer(HUMAN).initCity(8, 3)
	pCity.changeFreeSpecialistCount(findType('SPECIALIST_ARTIST'), 2)
	yield 1
	yield openCity(t, pCapital)
	says(t, 'the bar of the capital', overWidget(WidgetTypes.WIDGET_HELP_GREAT_PEOPLE), 'TXT_KEY_MISC_GREAT_PEOPLE_POOL_CAPITAL', (6, ))
	yield closeCity(t)
	yield openCity(t, pCity)
	says(t, 'the bar of the other city', overWidget(WidgetTypes.WIDGET_HELP_GREAT_PEOPLE), 'TXT_KEY_MISC_GREAT_PEOPLE_POOL_CITY', (pCapital.getNameKey(), ))
	yield closeCity(t)


def textsCity(t):
	'The plots of the free citizens, only in the screen of the city; the clean water of the city; what the eras have added to a building'
	pCapital = gc.getPlayer(HUMAN).getCapitalCity()
	for szTrait in ('FREE_CITIZEN', 'FRESH_WATER', 'BUILDING_ERA'):
		giveTrait(HUMAN, 'TRAIT_TEST_' + szTrait)
	eLibrary = findType('BUILDING_LIBRARY')
	pCapital.setNumRealBuilding(eLibrary, 1)
	yield 1
	gc.getPlayer(HUMAN).setCurrentEra(gc.getPlayer(HUMAN).getCurrentEra() + 1)
	yield openCity(t, pCapital)
	tCitizens = (pCapital.getWorkingFreeCitizens(), pCapital.getFreeCitizens())
	t.check('there are free citizens', tCitizens[1] > 0, True)
	says(t, 'a farm', overPlot(5, 8), 'TXT_KEY_PLOT_FREE_CITIZEN', tCitizens)
	says(t, 'a mine', overPlot(5, 6), 'TXT_KEY_PLOT_FREE_CITIZEN', tCitizens, False)
	says(t, 'the health of the city', overWidget(WidgetTypes.WIDGET_HELP_HEALTH), 'TXT_KEY_MISC_HEALTH_FROM_FRESH_WATER', (pCapital.getFreshWaterGoodHealth(), ))
	szTrait = gc.getTraitInfo(findType('TRAIT_TEST_BUILDING_ERA')).getTextKey()
	says(t, 'the library of the city', texts.getBuildingHelp(eLibrary, False, False, False, pCapital), 'TXT_KEY_BUILDING_ERA_CHANGE', (szTrait, ))
	yield closeCity(t)
	says(t, 'the farm on the map', overPlot(5, 8), 'TXT_KEY_PLOT_FREE_CITIZEN', tCitizens, False)
	t.check('the bar of the city on the map names it', overCityBar(pCapital).find(pCapital.getName()) >= 0, True)


def textsTimeZones(t):
	'The time zone of a plot: with a city of the player, without one, of the sea before and after the first ship'
	for x in range(22, 26):
		for y in range(14):
			CyMap().plot(x, y).setPlotType(PlotTypes.PLOT_OCEAN, True, True)
	giveTrait(HUMAN, 'TRAIT_TEST_TIME_ZONES')
	pPlayer = gc.getPlayer(HUMAN)
	(iCity, iNone, iSea) = [pPlayer.getTimeZone(x) for x in (5, 13, 24)]
	for x, y in ((5, 8), (13, 7), (24, 5)):
		CyMap().plot(x, y).setRevealed(pPlayer.getTeam(), True, False, -1)
	says(t, 'beside the capital', overPlot(5, 8), 'TXT_KEY_PLOT_TIME_ZONE_CITY', (iCity + 1, ))
	says(t, 'in the land of India', overPlot(13, 7), 'TXT_KEY_PLOT_TIME_ZONE', (iNone + 1, ))
	says(t, 'in the sea', overPlot(24, 5), 'TXT_KEY_PLOT_TIME_ZONE_SEA', (iSea + 1, ))
	addUnit(HUMAN, 'UNIT_FRIGATE', 24, 5)
	yield 0
	says(t, 'in the sea, with a ship', overPlot(24, 5), 'TXT_KEY_PLOT_TIME_ZONE_SEA_SAILED', (iSea + 1, ))


def textsCombat(t):
	'The side of the enemy that is attacked and the odds to get away, with the Alt key over the enemy'
	declareWar(HUMAN, INDIA)
	giveTrait(HUMAN, 'TRAIT_TEST_WITHDRAWAL')
	giveTrait(INDIA, 'TRAIT_TEST_FACING')
	pTank = addUnit(INDIA, 'UNIT_MODERN_ARMOR', 10, 2)
	pWarrior = addUnit(HUMAN, 'UNIT_WARRIOR', 9, 2)
	yield selectUnit(t, pWarrior)
	for eDirection, szSide, iPercent in (('WEST', 'FRONT', 53), ('NORTH', 'SIDE', 7), ('EAST', 'REAR', -47)):
		pTank.turnTo(getattr(DirectionTypes, 'DIRECTION_' + eDirection))
		says(t, 'over a tank that looks %s' % eDirection.lower(), overPlot(10, 2, True), 'TXT_KEY_COMBAT_PLOT_FACING_%s_MOD' % szSide, (iPercent, ))
	says(t, 'a warrior with 60 % to get away', overPlot(10, 2, True), 'TXT_KEY_COMBAT_PLOT_ODDS_RETREAT', (u'60.0', ))
	CyMap().plot(10, 2).setFeatureType(findType('FEATURE_FOREST'), 0)
	says(t, 'the tank in a forest', overPlot(10, 2, True), 'TXT_KEY_COMBAT_PLOT_ODDS_RETREAT', (u'60.0', ), False)


def textsJustWar(t):
	'The cause of a war against a civilization, over its name in the list of the scores'
	giveTrait(HUMAN, 'TRAIT_TEST_JUST_WAR')
	noOtherWars()
	pPlayer = gc.getPlayer(HUMAN)
	def overIndia():
		return overWidget(WidgetTypes.WIDGET_CONTACT_CIV, INDIA)
	def cause(szKey, tArgs = ()):
		return CyTranslator().getText(szKey, tArgs)
	says(t, 'in peace', overIndia(), 'TXT_KEY_JUST_WAR_NOT')
	declareWar(INDIA, MANSA)
	szPunishment = cause('TXT_KEY_JUST_WAR_PUNISHMENT', (gc.getPlayer(MANSA).getCivilizationShortDescription(0), ))
	says(t, 'India has attacked Mansa', overIndia(), 'TXT_KEY_JUST_WAR', (7, szPunishment))
	declareWar(INDIA, HUMAN)
	szCauses = cause('TXT_KEY_JUST_WAR_DEFENSE') + cause('TXT_KEY_JUST_WAR_SEPARATOR') + szPunishment
	says(t, 'and the player', overIndia(), 'TXT_KEY_JUST_WAR', (pPlayer.getJustWarCombatPercent(gc.getPlayer(INDIA).getTeam()), szCauses))
	yield 0


def textsCivicCombat(t):
	'CivicCombatPercents: the lines in the help of the promotion, and the line in the odds of a fight for the attacker and for the defender'
	ePromotion = findType('PROMOTION_TEST_CIVIC_COMBAT')
	szHelp = re.sub(u'<[^>]*>', u'', texts.getPromotionHelp(ePromotion, False))
	says(t, 'the promotion', szHelp, 'TXT_KEY_PROMOTION_CIVIC_COMBAT_NOT_OWN', (20, gc.getCivicInfo(findType('CIVIC_HEREDITARY_RULE')).getDescription()))
	says(t, 'the promotion', szHelp, 'TXT_KEY_PROMOTION_CIVIC_COMBAT', (5, gc.getCivicInfo(findType('CIVIC_THEOCRACY')).getDescription()))
	declareWar(HUMAN, INDIA)
	t.adopt(HUMAN, 'CIVIC_DESPOTISM')
	t.adopt(INDIA, 'CIVIC_DESPOTISM')
	t.adopt(HUMAN, 'CIVIC_PAGANISM')
	t.adopt(INDIA, 'CIVIC_PAGANISM')
	pEnemy = addUnit(INDIA, 'UNIT_WARRIOR', 10, 2)
	pWarrior = addUnit(HUMAN, 'UNIT_WARRIOR', 9, 2)
	pWarrior.setHasPromotion(ePromotion, True)
	yield selectUnit(t, pWarrior)
	says(t, 'against Despotism', overPlot(10, 2, True), 'TXT_KEY_COMBAT_PLOT_CIVIC_MOD', (20, ), False)
	t.adopt(INDIA, 'CIVIC_HEREDITARY_RULE')
	says(t, 'against Hereditary Rule', overPlot(10, 2, True), 'TXT_KEY_COMBAT_PLOT_CIVIC_MOD', (20, ))
	pWarrior.setHasPromotion(ePromotion, False)
	pEnemy.setHasPromotion(ePromotion, True)
	says(t, 'the enemy has the promotion', overPlot(10, 2, True), 'TXT_KEY_COMBAT_PLOT_CIVIC_MOD', (20, ), False)
	t.adopt(HUMAN, 'CIVIC_THEOCRACY')
	says(t, 'the enemy has the promotion, and the human Theocracy', overPlot(10, 2, True), 'TXT_KEY_COMBAT_PLOT_CIVIC_MOD', (5, ))


def textsBuyCity(t):
	'The price of a city: its people, its defenders, and who marches in'
	giveTrait(HUMAN, 'TRAIT_TEST_BUY_CITY')
	declareWar(HUMAN, INDIA)
	teamOf(HUMAN).setEspionagePointsAgainstTeam(gc.getPlayer(INDIA).getTeam(), 20000)
	pCity = gc.getPlayer(INDIA).initCity(14, 2)
	pCity.setPopulation(3)
	for i in range(2):
		addUnit(INDIA, 'UNIT_ARCHER', 14, 2)
	eMission = findType('ESPIONAGEMISSION_TEST_BUY_CITY')		# 10 % for each citizen after the first, 25 % for each defender
	yield selectUnit(t, addUnit(HUMAN, 'UNIT_SPY', 14, 2))
	def price():
		return overWidget(WidgetTypes.WIDGET_HELP_ESPIONAGE_COST, eMission, -1)
	szMaceman = gc.getUnitInfo(findType('UNIT_MACEMAN')).getTextKey()
	says(t, 'without an army beside it', price(), 'TXT_KEY_ESPIONAGE_HELP_BUY_CITY_ARMY', (szMaceman, ), False)
	addUnit(HUMAN, 'UNIT_MACEMAN', 13, 2)
	says(t, 'with a maceman beside it', price(), 'TXT_KEY_ESPIONAGE_HELP_BUY_CITY_ARMY', (szMaceman, ))
	says(t, 'with 3 citizens', price(), 'TXT_KEY_ESPIONAGE_POPULATION_MOD', (20, ))
	says(t, 'with 2 defenders', price(), 'TXT_KEY_ESPIONAGE_DEFENDERS_MOD', (50, 2))


def textsTechs(t):
	'RivalTechCosts: a technology that a civilization keeps from the others, in the list of the research and in that of the technologies'
	eTech = findType('TECH_COMPASS')
	tHolder = (150, gc.getPlayer(INDIA).getCivilizationShortDescription(0))
	for szWhere, eWidget in (('in the list of the research', WidgetTypes.WIDGET_RESEARCH), ('on the screen of the technologies', WidgetTypes.WIDGET_TECH_TREE)):
		says(t, szWhere, overWidget(eWidget, eTech), 'TXT_KEY_TECH_RIVAL_COST', tHolder)
	giveTech(INDIA, 'TECH_COMPASS')
	says(t, 'when India knows it', overWidget(WidgetTypes.WIDGET_RESEARCH, eTech), 'TXT_KEY_TECH_RIVAL_COST', tHolder, False)
	yield 0


def textsFollowBorders(t):
	'Borders/ExtendAlong: the help of a trait names the features and routes, and iRange when it has one'
	def name(pInfo):
		return pInfo.getDescription()
	for szTrait, szKey, tArgs in (
			('TRAIT_TEST_FOLLOW_BORDERS', 'TXT_KEY_TRAIT_FOLLOW_BORDERS', (u', '.join([name(gc.getFeatureInfo(findType('FEATURE_FOREST'))),
				name(gc.getRouteInfo(findType('ROUTE_ROAD'))), name(gc.getRouteInfo(findType('ROUTE_RAILROAD')))]), )),
			('TRAIT_TEST_FOLLOW_RANGE', 'TXT_KEY_TRAIT_FOLLOW_BORDERS_RANGE', (name(gc.getFeatureInfo(findType('FEATURE_JUNGLE'))), 4))):
		szHelp = re.sub(u'<[^>]*>', u'', texts.parseTraits(findType(szTrait), -1, False))
		says(t, 'the help of ' + szTrait, szHelp, szKey, tArgs)
	yield 0


def textsCommander(t):
	'The help of the traits of the commander'
	def name(pInfo):
		return pInfo.getDescription()
	szUnit = name(gc.getUnitClassInfo(findType('UNITCLASS_TEST_COMMANDER')))
	szTactics = u', '.join([name(gc.getTraitInfo(findType(szTrait))) for szTrait in ('TRAIT_TEST_TACTIC_CITY', 'TRAIT_TEST_TACTIC_HOME')])
	for szTrait, szKey, tArgs in (
			('TRAIT_TEST_COMMANDER', 'TXT_KEY_TRAIT_COMMANDER', (szUnit, szTactics)),
			('TRAIT_TEST_COMMANDER', 'TXT_KEY_TRAIT_COMMANDER_EXPERIENCE_CAP', (szUnit, 1)),
			('TRAIT_TEST_COMMANDER', 'TXT_KEY_TRAIT_STACK_PROMOTION_HELD_ONLY', (szUnit, )),
			('TRAIT_TEST_TACTIC_CITY', 'TXT_KEY_TRAIT_FREE_PROMOTION_EXISTING_UNITS', ()),
			('TRAIT_TEST_COMMANDER', 'TXT_KEY_TRAIT_COMBAT_LEVEL_GENERALS', (5, )),
			('TRAIT_TEST_COMMANDER', 'TXT_KEY_TRAIT_COMBAT_LEVEL_AFTER_TACTICS', ()),
			('TRAIT_TEST_COMMANDER', 'TXT_KEY_TRAIT_COMBAT_LEVEL_NO_UNIT', ()),
			('TRAIT_TEST_COMBAT_LEVEL', 'TXT_KEY_TRAIT_COMBAT_LEVEL_GENERALS', (10, )),
			('TRAIT_TEST_COMBAT_LEVEL_ACTIONS', 'TXT_KEY_TRAIT_COMBAT_LEVEL', (3, )),
			('TRAIT_TEST_COMBAT_LEVEL_ACTIONS', 'TXT_KEY_ACTION_DO_COMBAT_LEVEL', (3, )),
			('TRAIT_TEST_COMBAT_LEVEL', 'TXT_KEY_TRAIT_COMBAT_LEVEL_MAX', (2, ))):
		szHelp = re.sub(u'<[^>]*>', u'', texts.parseTraits(findType(szTrait), -1, False))
		says(t, 'the help of ' + szTrait, szHelp, szKey, tArgs)
	t.note(re.sub(u'<[^>]*>', u'', texts.parseTraits(findType('TRAIT_TEST_COMMANDER'), -1, False)).encode('unicode_escape'))
	yield 0


def textsTradeAndReligion(t):
	'The help of the traits for the trade routes and the spread of religions, and a trade route in the screen of the city'
	for szTrait, szKey, tArgs in (
			('TRAIT_TEST_TRADE_CULTURE', 'TXT_KEY_TRAIT_TRADE_ROUTE_CULTURE', (50, )),
			('TRAIT_TEST_TRADE_CULTURE', 'TXT_KEY_TRAIT_KEEP_TRADE_ROUTES_DURING_WAR', ()),
			('TRAIT_TEST_NATURAL_SPREAD', 'TXT_KEY_TRAIT_NATURAL_SPREAD_OWN_CITIES', ()),
			('TRAIT_TEST_NATURAL_SPREAD', 'TXT_KEY_TRAIT_NATURAL_SPREAD_MAX', (2, )),
			('TRAIT_TEST_NATURAL_SPREAD', 'TXT_KEY_TRAIT_NATURAL_SPREAD_CHANCE', (99900, )),
			('TRAIT_TEST_STATE_RELIGION_SPREAD', 'TXT_KEY_TRAIT_NATURAL_SPREAD_STATE_RELIGION', ()),
			('TRAIT_TEST_TRANSIT_TRADE', 'TXT_KEY_TRAIT_TRANSIT_TRADE_GOLD', (50, )),
			('TRAIT_TEST_TRANSIT_TRADE', 'TXT_KEY_TRAIT_TRANSIT_TRADE_BONUSES', ()),
			('TRAIT_TEST_TRANSIT_TRADE', 'TXT_KEY_TRAIT_TRANSIT_TRADE_MAX_BONUSES', (1, )),
			('TRAIT_TEST_TRANSIT_TRADE_LIMITS', 'TXT_KEY_TRAIT_TRANSIT_TRADE_MAX_GOLD', (1, )),
			('TRAIT_TEST_INCOMING_TRADE', 'TXT_KEY_TRAIT_INCOMING_TRADE_ROUTES_PREFERRED', ()),
			('TRAIT_TEST_INCOMING_TRADE', 'TXT_KEY_TRAIT_INCOMING_TRADE_ROUTES_GOLD', (50, )),
			('TRAIT_TEST_INCOMING_TRADE_LIMIT', 'TXT_KEY_TRAIT_TRANSIT_TRADE_MAX_GOLD', (1, ))):
		szHelp = re.sub(u'<[^>]*>', u'', texts.parseTraits(findType(szTrait), -1, False))
		says(t, 'the help of ' + szTrait, szHelp, szKey, tArgs)
	roadToIndia()
	for iPlayer in (HUMAN, INDIA):
		giveTech(iPlayer, 'TECH_WRITING')
	teamOf(HUMAN).signOpenBorders(gc.getPlayer(INDIA).getTeam())
	yield 1
	pCapital = gc.getPlayer(HUMAN).getCapitalCity()
	iHalf = pCapital.getCommerceRateTimes100(CommerceTypes.COMMERCE_CULTURE) / 2
	tCulture = (u'%d.%02d' % (iHalf / 100, iHalf % 100), )
	yield openCity(t, pCapital)
	says(t, 'the trade route without the trait', overWidget(WidgetTypes.WIDGET_HELP_TRADE_ROUTE_CITY, 0), 'TXT_KEY_TRADE_ROUTE_CULTURE', tCulture, False)
	giveTrait(HUMAN, 'TRAIT_TEST_TRADE_CULTURE')
	says(t, 'the trade route', overWidget(WidgetTypes.WIDGET_HELP_TRADE_ROUTE_CITY, 0), 'TXT_KEY_TRADE_ROUTE_CULTURE', tCulture)
	tPreferred = (gc.getTraitInfo(findType('TRAIT_TEST_INCOMING_TRADE')).getDescription(), gc.getPlayer(INDIA).getCivilizationShortDescription(0))
	says(t, 'the trade route to India', overWidget(WidgetTypes.WIDGET_HELP_TRADE_ROUTE_CITY, 0), 'TXT_KEY_TRADE_ROUTE_PREFERRED', tPreferred, False)
	giveTrait(INDIA, 'TRAIT_TEST_INCOMING_TRADE')
	says(t, 'the trade route to India, which has IncomingTradeRoutes', overWidget(WidgetTypes.WIDGET_HELP_TRADE_ROUTE_CITY, 0), 'TXT_KEY_TRADE_ROUTE_PREFERRED', tPreferred)
	yield closeCity(t)


def textsExtraTrainedUnits(t):
	'The help of a trait and a building with ExtraTrainedUnits, and of a unit in the city that trains it'
	def name(kInfo):
		return kInfo.getDescription()
	def plain(szText):
		return re.sub(u'<[^>]*>', u'', szText)
	(szMounted, szArcher) = [name(gc.getUnitCombatInfo(findType(szType))) for szType in ('UNITCOMBAT_MOUNTED', 'UNITCOMBAT_ARCHER')]
	szHelp = plain(texts.parseTraits(findType('TRAIT_TEST_EXTRA_TRAINED'), -1, False))
	for szKey, tArgs in (
			('TXT_KEY_EXTRA_TRAINED_UNITS', (szMounted, 1)), ('TXT_KEY_EXTRA_TRAINED_UNITS_EXPERIENCE', (50, )),
			('TXT_KEY_EXTRA_TRAINED_UNITS_EVERY', (name(gc.getUnitClassInfo(findType('UNITCLASS_WARRIOR'))), 2, 3)), ('TXT_KEY_EXTRA_TRAINED_UNITS_COST', (50, )),
			('TXT_KEY_EXTRA_TRAINED_UNITS', (name(gc.getUnitInfo(findType('UNIT_JAPAN_SAMURAI'))), 1))):
		says(t, 'the help of TRAIT_TEST_EXTRA_TRAINED', szHelp, szKey, tArgs)
	szHelp = plain(texts.parseTraits(findType('TRAIT_TEST_EXTRA_TRAINED_ALL'), -1, False))
	says(t, 'any unit', szHelp, 'TXT_KEY_EXTRA_TRAINED_UNITS_EVERY', (CyTranslator().getText('TXT_KEY_EXTRA_TRAINED_UNITS_ANY', ()), 1, 2))
	says(t, 'the ships', szHelp, 'TXT_KEY_EXTRA_TRAINED_UNITS', (name(gc.getDomainInfo(DomainTypes.DOMAIN_SEA)), 1))
	szHelp = plain(texts.getBuildingHelp(findType('BUILDING_TEST_EXTRA_TRAINED'), False, False, False, None))
	szUnits = u'%s, %s (%s)' % (szArcher, name(gc.getUnitInfo(findType('UNIT_SPEARMAN'))), name(gc.getDomainInfo(DomainTypes.DOMAIN_LAND)))
	says(t, 'the help of the building', szHelp, 'TXT_KEY_EXTRA_TRAINED_UNITS_EVERY', (szUnits, 1, 2))
	t.note(szHelp)
	pCapital = gc.getPlayer(HUMAN).getCapitalCity()
	eHorse = findType('UNIT_HORSE_ARCHER')
	says(t, 'the unit without the trait', plain(texts.getUnitHelp(eHorse, False, False, False, pCapital)), 'TXT_KEY_UNIT_EXTRA_TRAINED_UNITS', (1, ), False)
	giveTrait(HUMAN, 'TRAIT_TEST_EXTRA_TRAINED')
	says(t, 'the unit in the city', plain(texts.getUnitHelp(eHorse, False, False, False, pCapital)), 'TXT_KEY_UNIT_EXTRA_TRAINED_UNITS', (1, ))
	yield 0


def textsPresence(t):
	'The help of the promotions with Presences, and the lines in the odds of a fight for a unit in the city nearby and in the city attacked'
	def helpOf(szName):
		return re.sub(u'<[^>]*>', u'', texts.getPromotionHelp(findType('PROMOTION_TEST_PRESENCE_' + szName), False))
	for szName, aLines in (
			('OWN', (('TXT_KEY_PROMOTION_PRESENCE_OWN', ()), ('TXT_KEY_PROMOTION_PRESENCE_MILITARY_PRODUCTION', (20, )), ('TXT_KEY_PROMOTION_PRESENCE_COMBAT', (10, 2)),
				('TXT_KEY_PROMOTION_FREE_XP_TURNS', (1, 100, 3)))),
			('FOREIGN', (('TXT_KEY_PROMOTION_PRESENCE_FOREIGN', ()), ('TXT_KEY_PROMOTION_PRESENCE_ATTITUDE', (2, )), ('TXT_KEY_PROMOTION_PRESENCE_ATTITUDE_MAX', (3, )),
				('TXT_KEY_PROMOTION_PRESENCE_ATTITUDE_DECAY', (1, )), ('TXT_KEY_PROMOTION_PRESENCE_HIDDEN_ATTITUDE', ()))),
			('ENEMY', (('TXT_KEY_PROMOTION_PRESENCE_ENEMY', ()), ('TXT_KEY_PROMOTION_PRESENCE_CITY_ATTACK', (10, )), ('TXT_KEY_PROMOTION_PRESENCE_WAR_PLANS', ()),
				('TXT_KEY_PROMOTION_PRESENCE_ALWAYS_TALKS', ())))):
		szHelp = helpOf(szName)
		for szKey, tArgs in aLines:
			says(t, 'the help of ' + szName, szHelp, szKey, tArgs)
		t.note(szHelp.encode('unicode_escape'))

	declareWar(HUMAN, INDIA)
	pWarrior = addUnit(HUMAN, 'UNIT_WARRIOR', 13, 7)
	addUnit(INDIA, 'UNIT_WARRIOR', 14, 7)
	yield selectUnit(t, pWarrior)
	says(t, 'over the capital of India', overPlot(14, 7, True), 'TXT_KEY_COMBAT_PLOT_PRESENCE_CITY_MOD', (10, ), False)
	pSpy = addUnit(HUMAN, 'UNIT_GREAT_SPY', 14, 7)
	pSpy.setHasPromotion(findType('PROMOTION_TEST_PRESENCE_ENEMY'), True)
	says(t, 'with an agent in it', overPlot(14, 7, True), 'TXT_KEY_COMBAT_PLOT_PRESENCE_CITY_MOD', (10, ))
	# Near the capital of the player
	addUnit(INDIA, 'UNIT_WARRIOR', 8, 7)
	pHome = addUnit(HUMAN, 'UNIT_WARRIOR', 7, 7)
	yield selectUnit(t, pHome)
	says(t, 'near the capital', overPlot(8, 7, True), 'TXT_KEY_COMBAT_PLOT_PRESENCE_MOD', (10, ), False)
	pSpy = addUnit(HUMAN, 'UNIT_GREAT_SPY', 5, 7)
	pSpy.setHasPromotion(findType('PROMOTION_TEST_PRESENCE_OWN'), True)
	says(t, 'with a governor in it', overPlot(8, 7, True), 'TXT_KEY_COMBAT_PLOT_PRESENCE_MOD', (10, ))


def textsCultureVictory(t):
	'The help of CultureVictory, ExtraCultureLevels and iTradeRouteCultureToCapitalPercent, the bar and the culture of a city, and the labors done so far'
	iFull = gc.getGame().getCultureThreshold(gc.getNumCultureLevelInfos() - 1)
	def helpOf(szTrait):
		return re.sub(u'<[^>]*>', u'', texts.parseTraits(findType(szTrait), -1, False))
	def extra(iLevel):
		return CyTranslator().getText('TXT_KEY_CULTURE_LEVEL_EXTRA', ('TXT_KEY_CULTURELEVEL_LEGENDARY', iLevel))
	szHelp = helpOf('TRAIT_TEST_CULTURE_VICTORY')
	t.note(szHelp.encode('unicode_escape'))
	says(t, 'the help of the trait', szHelp, 'TXT_KEY_TRAIT_CULTURE_VICTORY', (gc.getVictoryInfo(cultureVictoryType()).getDescription(), 1, str(2 * iFull)))
	says(t, 'the help of the trait', szHelp, 'TXT_KEY_TRAIT_VICTORY_LAND_PERCENT', (-10, ))
	says(t, 'the help of the trait', szHelp, 'TXT_KEY_TRAIT_EXTRA_CULTURE_LEVEL', (extra(2), str(iFull * 140 / 100)))
	says(t, 'the help of the trait', szHelp, 'TXT_KEY_TRAIT_EXTRA_CULTURE_LEVEL', (extra(3), str(iFull * 170 / 100)))
	says(t, 'the help of the trait', helpOf('TRAIT_TEST_CULTURE_BANK'), 'TXT_KEY_TRAIT_TRADE_ROUTE_CULTURE_TO_CAPITAL', (50, ))

	# The labors
	says(t, 'the labors of another player', helpOf('TRAIT_TEST_LABORS'), 'TXT_KEY_ACTION_PROGRESS', (0, 3), False)
	giveTrait(HUMAN, 'TRAIT_TEST_LABORS')
	szHelp = helpOf('TRAIT_TEST_LABORS')
	t.note(szHelp.encode('unicode_escape'))
	says(t, 'the labors at the start', szHelp, 'TXT_KEY_ACTION_PROGRESS', (0, 3))
	says(t, 'the labors at the start', szHelp, 'TXT_KEY_ACTION_PROGRESS', (0, 2))
	says(t, 'the labors at the start', szHelp, 'TXT_KEY_CONDITION_RECORD_NOW_OF', (0, 2))
	says(t, 'the labors at the start', szHelp, 'TXT_KEY_ACTION_VOYAGE_DONE', (), False)
	aszTechs = [szTech for szTech in ('TECH_WRITING', 'TECH_IRON_WORKING', 'TECH_MATHEMATICS', 'TECH_HORSEBACK_RIDING', 'TECH_MONOTHEISM') if not hasTech(HUMAN, szTech)]
	giveTech(HUMAN, aszTechs[0])
	says(t, 'after one tech', helpOf('TRAIT_TEST_LABORS'), 'TXT_KEY_ACTION_PROGRESS', (1, 3))
	giveTech(HUMAN, aszTechs[1])
	giveTech(HUMAN, aszTechs[2])
	szHelp = helpOf('TRAIT_TEST_LABORS')
	says(t, 'after three', szHelp, 'TXT_KEY_ACTION_VOYAGE_DONE')
	says(t, 'after three', szHelp, 'TXT_KEY_ACTION_PROGRESS', (0, 3), False)

	# The city
	roadToIndia()
	teamOf(HUMAN).signOpenBorders(gc.getPlayer(INDIA).getTeam())
	yield 1
	giveTrait(HUMAN, 'TRAIT_TEST_CULTURE_VICTORY')
	giveTrait(HUMAN, 'TRAIT_TEST_CULTURE_BANK')
	pCapital = gc.getPlayer(HUMAN).getCapitalCity()
	pCapital.setCulture(HUMAN, iFull * 140 / 100, False)
	says(t, 'the bar of the city', overCityBar(pCapital), 'TXT_KEY_CITY_BAR_CULTURE', (iFull * 140 / 100, iFull * 170 / 100, extra(2)))
	iHalf = gc.getPlayer(INDIA).getCapitalCity().getCommerceRateTimes100(CommerceTypes.COMMERCE_CULTURE) / 2
	szHalf = u'+%d' % (iHalf / 100)
	if iHalf % 100:
		szHalf += u'.%02d' % (iHalf % 100)
	yield openCity(t, pCapital)
	says(t, 'the culture of the capital', overWidget(WidgetTypes.WIDGET_HELP_CULTURE), 'TXT_KEY_TRADE_ROUTE_CULTURE_INCOME', (szHalf, ))
	says(t, 'the trade route', overWidget(WidgetTypes.WIDGET_HELP_TRADE_ROUTE_CITY, 0), 'TXT_KEY_TRADE_ROUTE_CULTURE_TO_CAPITAL', (szHalf, ))
	yield closeCity(t)


def textsPassiveEspionage(t):
	"""bSeeHiddenAttitude, bSeeWonderProduction, bSeeWarPlans of passive missions: each one from its own number of points on, against this civilization only;
	and Reveal of a trait shows them without any points"""
	(pPlayer, eIndia, eMansa) = (gc.getPlayer(HUMAN), gc.getPlayer(INDIA).getTeam(), gc.getPlayer(MANSA).getTeam())
	pDelhi = gc.getPlayer(INDIA).getCapitalCity()
	(eAttitude, eWonder, eWar) = [findType('ESPIONAGEMISSION_TEST_SEE_' + szType) for szType in ('HIDDEN_ATTITUDE', 'WONDER_PRODUCTION', 'WAR_PLANS')]
	noOtherWars()
	teamOf(HUMAN).meet(eMansa, False)
	produceNow(pDelhi, 'BUILDING_PYRAMID')
	teamOf(INDIA).AI_setWarPlan(eMansa, WarPlanTypes.WARPLAN_PREPARING_LIMITED)
	def points(iPoints):
		teamOf(HUMAN).setEspionagePointsAgainstTeam(eIndia, iPoints)
	def cost(eMission):
		return pPlayer.getEspionageMissionCost(eMission, INDIA, None, -1)
	def seen(iPlayer = INDIA):
		return (pPlayer.canSeeHiddenAttitude(iPlayer), pPlayer.canSeeWonderProduction(iPlayer), pPlayer.canSeeWarPlans(iPlayer))
	def says3(szWhere, bAttitude, bWonder, bWar):
		'The three kinds of lines in the help of the face of the leader of India, and of the name at the bottom right of the main screen'
		szWar = CyTranslator().getText('TXT_KEY_REVEALED_WAR_PLAN', (gc.getPlayer(MANSA).getCivilizationShortDescription(0), u'|')).split(u'|')[0]
		for szWidget, szHelp in (('the face', overWidget(WidgetTypes.WIDGET_LEADERHEAD, INDIA, HUMAN)), ('the name', overWidget(WidgetTypes.WIDGET_CONTACT_CIV, INDIA, -1))):
			szPlace = '%s, %s' % (szWhere, szWidget)
			says(t, szPlace, szHelp, 'TXT_KEY_MISC_ATTITUDE_HIDDEN_PERSONALITY', (gc.getLeaderHeadInfo(gc.getPlayer(INDIA).getLeaderType()).getBaseAttitude(), ), bAttitude)
			says(t, szPlace, szHelp, 'TXT_KEY_REVEALED_WONDER_PRODUCTION', (gc.getBuildingInfo(findType('BUILDING_PYRAMID')).getDescription(), pDelhi.getName()), bWonder)
			t.check('%s: a war plan' % szPlace, szHelp.find(szWar) >= 0, bWar)
	pDelhi.plot().setRevealed(pPlayer.getTeam(), True, False, -1)
	points(100000)
	t.check('points without the trait', seen(), (False, False, False))
	says3('points without the trait', False, False, False)
	t.check('costs without the trait', [cost(eMission) for eMission in (eAttitude, eWonder, eWar)], [-1, -1, -1])

	giveTrait(HUMAN, 'TRAIT_TEST_PASSIVE_ESPIONAGE')
	aiCosts = [cost(eMission) for eMission in (eAttitude, eWonder, eWar)]
	t.note('costs %s' % aiCosts)
	t.check('the costs rise', 0 < aiCosts[0] < aiCosts[1] < aiCosts[2], True)
	points(0)
	t.check('the trait without points', seen(), (False, False, False))
	points(aiCosts[0] - 1)
	t.check('one point less than the first', seen(), (False, False, False))
	says3('one point less than the first', False, False, False)
	points(aiCosts[0])
	t.check('the first', seen(), (True, False, False))
	says3('the first', True, False, False)
	points(aiCosts[1])
	t.check('the second', seen(), (True, True, False))
	says3('the second', True, True, False)
	points(aiCosts[2])
	t.check('all', seen(), (True, True, True))
	says3('all', True, True, True)
	t.check('the points are still there', teamOf(HUMAN).getEspionagePointsAgainstTeam(eIndia), aiCosts[2])
	teamOf(HUMAN).setEspionagePointsAgainstTeam(eMansa, 0)
	t.check('nothing of Mansa', seen(MANSA), (False, False, False))
	iOld = teamOf(INDIA).getEspionagePointsAgainstTeam(pPlayer.getTeam())
	teamOf(INDIA).setEspionagePointsAgainstTeam(pPlayer.getTeam(), iOld + 500)
	t.check('the points of India against the player raise the costs', (cost(eWar) > aiCosts[2], seen()[2]), (True, False))
	teamOf(INDIA).setEspionagePointsAgainstTeam(pPlayer.getTeam(), iOld)

	points(0)
	giveTrait(HUMAN, 'TRAIT_TEST')
	t.check('Reveal of a trait, without points', (seen(), seen(MANSA)), ((True, True, True), (True, True, True)))
	szHelp = re.sub(u'<[^>]*>', u'', texts.parseTraits(findType('TRAIT_TEST_PASSIVE_ESPIONAGE'), -1, False))
	t.check('the help of the trait names the missions', [szHelp.find(gc.getEspionageMissionInfo(eMission).getDescription()) >= 0 for eMission in (eAttitude, eWonder, eWar)], [True, True, True])
	yield 0


TEXTS = [textsGreatPeople, textsCity, textsTimeZones, textsCombat, textsJustWar, textsCivicCombat, textsBuyCity, textsTechs, textsFollowBorders, textsCommander, textsTradeAndReligion, textsPresence, textsCultureVictory, textsPassiveEspionage, textsExtraTrainedUnits]
CASES = CASES + TEXTS
