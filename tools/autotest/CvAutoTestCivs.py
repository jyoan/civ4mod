# The cases for the real civilizations and leaders (added by Trait Workshop): only in the branch civ-design, as master does not have their
# data. CvAutoTest.py runs this file after CvAutoTestCases.py and in the same names, so everything of that one can be used here. What the
# values should be is in docs/manual/ja/civilizations.md. tools\run_autotest.ps1 -Cases CIVS runs all of them. Python 2.4, ASCII.
#
# The leader joins the scenario as an AI (join). A case where a unit has to attack or to walk gives the trait to the human instead, as
# the units of an AI do not carry out their missions in the turn of the human. Another leader of the same civilization, or another
# civilization, shows that the value comes from the trait.

NEW = 3			# the slot of the civilization that joins the game


def addCiv(szLeader, szCiv, iPlayer = NEW):
	'''The leader joins the game, with the war with the barbarians that everybody has from the start of a game. CvGame::addPlayer gives none: in a
	game, a civilization that joins becomes a vassal or a master at once, and takes over the wars of the other one'''
	CyGame().addPlayer(iPlayer, findType(szLeader), findType(szCiv))
	teamOf(gc.getBARBARIAN_PLAYER()).declareWar(gc.getPlayer(iPlayer).getTeam(), False, WarPlanTypes.NO_WARPLAN)


def join(szLeader, szCiv, x, y, iPlayer = NEW, bMeet = True):
	'The leader joins the game with a city there and with the first technologies of the civilization, and knows everybody (bMeet)'
	eCiv = findType(szCiv)
	addCiv(szLeader, szCiv, iPlayer)
	for eTech in range(gc.getNumTechInfos()):
		if gc.getCivilizationInfo(eCiv).isCivilizationFreeTechs(eTech):
			teamOf(iPlayer).setHasTech(eTech, True, iPlayer, False, False)
	pCity = gc.getPlayer(iPlayer).initCity(x, y)
	if bMeet:
		for iOther in range(gc.getMAX_CIV_PLAYERS()):
			if iOther != iPlayer and gc.getPlayer(iOther).isAlive():
				teamOf(iPlayer).meet(gc.getPlayer(iOther).getTeam(), False)
	return pCity


def checkTraits(t, szTraits, iPlayer = NEW):
	'The player has the basic traits, the trait of the leader and those of the civilization, and no other one'
	aTraits = [gc.getTraitInfo(i).getType()[6:] for i in range(gc.getNumTraitInfos()) if gc.getPlayer(iPlayer).hasTrait(i)]
	t.check('traits', ' '.join(sorted(aTraits)), ' '.join(sorted(szTraits.split())))


def changeLeader(szLeader, iPlayer = NEW):
	gc.getPlayer(iPlayer).changeLeader(findType(szLeader))


def startHook(iPlayer, szTrait):
	'What the trait does at the start of a game: not in a scenario, and not for a player who joins later'
	import CvTraitInterface
	eTrait = findType(szTrait)
	CvTraitInterface.onTraitHook(('PyOnGameStart', gc.getTraitInfo(eTrait).getPythonHookByTag('PyOnGameStart'), gc.getPlayer(iPlayer), eTrait))


def canTrade(iPlayer, iOther, eItem):
	'If the player can give it to the other one'
	pItem = TradeData()
	pItem.ItemType = eItem
	pItem.iData = 0
	return bool(gc.getPlayer(iPlayer).canTradeItem(iOther, pItem, False))


def attackPercent(pUnit):
	'The strength of its attack from where it stands, against nobody: % of the strength of its type'
	return pUnit.maxCombatStr(CyPlot(), CyUnit()) / gc.getUnitInfo(pUnit.getUnitType()).getCombat()


def difference(aiNew, aiOld):
	return [aiNew[i] - aiOld[i] for i in range(len(aiNew))]


def produce(pCity, szType):
	'The city produces only this'
	eOrder = OrderTypes.ORDER_CONSTRUCT
	if szType.startswith('UNIT_'):
		eOrder = OrderTypes.ORDER_TRAIN
	elif szType.startswith('PROJECT_'):
		eOrder = OrderTypes.ORDER_CREATE
	pCity.clearOrderQueue()
	pCity.pushOrder(eOrder, findType(szType), -1, False, False, True, True)


def checkSurplusFood(t, pCity, szType):
	'The city puts its surplus food into the production of this, one for one without the % of a forge, and does not grow'
	pCity.setNumRealBuilding(findType('BUILDING_FORGE'), 1)
	produce(pCity, szType)
	iSurplus = pCity.getYieldRate(YieldTypes.YIELD_FOOD) - pCity.foodConsumption(False, 0)
	t.check('the city has surplus food (%d)' % iSurplus, iSurplus > 0, True)
	(iAll, iWithout) = [pCity.getCurrentProductionDifference(bIgnoreFood, False) for bIgnoreFood in (False, True)]
	t.check('production of %s: %d, without the food %d' % (szType, iAll, iWithout), iAll - iWithout, iSurplus)
	t.check('the city does not grow', pCity.foodDifference(True), 0)
	produce(pCity, 'BUILDING_BARRACKS')
	t.check('with barracks in production: food for the growth', pCity.foodDifference(True), iSurplus)


#### Civilizations

def secretOfIron(t):
	"""Hittites: iron is seen from the start, and Iron Working needs no other technology. For all the others, also for those who have not met
	them, it costs twice as much until they have it or are gone. The new chariot, and the gate that lasts longer than the walls"""
	(eTech, eIron) = (findType('TECH_IRON_WORKING'), findType('BONUS_IRON'))
	aiOthers = (HUMAN, INDIA, MANSA)
	def costs():
		return [teamOf(iPlayer).getResearchCost(eTech) for iPlayer in aiOthers]
	aiNormal = costs()
	aiDouble = [2 * iCost for iCost in aiNormal]
	pCity = join('LEADER_HATTUSILI', 'CIVILIZATION_HITTITE', 10, 0, NEW, False)		# nobody sees this place
	pPlayer = gc.getPlayer(NEW)
	checkTraits(t, 'SPIRITUAL EQUESTRIAN TREATY_OF_KADESH SECRET_OF_IRON')
	t.check('who of the others has met them', [iPlayer for iPlayer in aiOthers if teamOf(iPlayer).isHasMet(pPlayer.getTeam())], [])
	t.check('research cost for the others, %s before' % aiNormal, costs(), aiDouble)
	t.check('for the Hittites', teamOf(NEW).getResearchCost(eTech), aiNormal[INDIA])
	def canLearn(iPlayer):
		'By research, and in a trade'
		return [bool(gc.getPlayer(iPlayer).canResearch(eTech, bTrade)) for bTrade in (False, True)]
	t.check('Bronze Working, then research and trade of Iron Working: the Hittites', (hasTech(NEW, 'TECH_BRONZE_WORKING'), canLearn(NEW)), (False, [True, True]))
	t.check('India', (hasTech(INDIA, 'TECH_BRONZE_WORKING'), canLearn(INDIA)), (False, [False, False]))
	pCity.plot().setBonusType(eIron)
	t.check('the iron under the city: seen by the Hittites, by India', [pCity.plot().getBonusType(gc.getPlayer(iPlayer).getTeam()) for iPlayer in (NEW, INDIA)], [eIron, -1])
	aUnits = ['UNIT_AXEMAN', 'UNIT_PIKEMAN', 'UNIT_SWORDSMAN']
	def units():
		return [bool(pCity.canTrain(findType(szUnit), False, False)) for szUnit in aUnits]
	giveTech(NEW, 'TECH_BRONZE_WORKING')
	giveTech(NEW, 'TECH_ENGINEERING')
	t.check('%s with the iron, without Iron Working' % aUnits, units(), [True, True, False])
	giveTech(NEW, 'TECH_IRON_WORKING')
	t.check('with it', units(), [True, True, True])
	t.check('research cost for the others then', costs(), aiNormal)
	teamOf(NEW).setHasTech(eTech, False, NEW, False, False)
	t.check('the Hittites have lost it: the cost', costs(), aiDouble)
	kChariot = gc.getUnitInfo(findType('UNIT_HITTITE_CHARIOT'))
	t.check('the chariot: strength, first strikes, cost', (kChariot.getCombat(), kChariot.getFirstStrikes(), kChariot.getProductionCost()), (5, 1, 35))
	eGate = findType('BUILDING_HITTITE_LION_GATE')
	pCity.setNumRealBuilding(eGate, 1)
	def gate():
		return (bool(pPlayer.isObsoleteBuilding(eGate)), pCity.getBuildingCommerceByBuilding(CommerceTypes.COMMERCE_CULTURE, eGate))
	t.check('the gate: obsolete, culture', gate(), (False, 2))
	giveTech(NEW, 'TECH_RIFLING')
	t.check('with Rifling', gate(), (True, 2))
	pCity.kill()
	yield 0
	yield 0
	t.check('without their only city: alive, the cost', (bool(pPlayer.isAlive()), costs()), (False, aiNormal))


def bushidoAndKokudaka(t):
	"""Japan. Bushido: a hurt unit of the melee and gun combats fights with its whole strength. Kokudaka: the surplus food goes into the production of
	military units, and units for 20 % of the citizens cost nothing"""
	pCity = join('LEADER_TOKUGAWA', 'CIVILIZATION_JAPAN', 18, 2)
	pOther = join('LEADER_HAMMURABI', 'CIVILIZATION_BABYLON', 18, 11, NEW + 1)
	checkTraits(t, 'PROTECTIVE AGGRESSIVE SAKOKU BUSHIDO KOKUDAKA')
	aTypes = ['UNIT_ARCHER', 'UNIT_JAPAN_SAMURAI', 'UNIT_JEWISH_MISSIONARY', 'BUILDING_BARRACKS', 'BUILDING_STONEHENGE']
	for pLoopCity, abFood in ((pCity, [True, True, False, False, False]), (pOther, [False] * 5)):
		t.check('%s: food for %s' % (gc.getPlayer(pLoopCity.getOwner()).getCivilizationAdjectiveKey(), aTypes), [bool(isFoodProduction(pLoopCity, szType)) for szType in aTypes], abFood)
	checkSurplusFood(t, pCity, 'UNIT_ARCHER')
	def hurt(iPlayer, szUnit):
		'% of its strength that such a unit has with half of its health'
		pUnit = addUnit(iPlayer, szUnit, 21, 2)
		pUnit.setDamage(50, -1)
		iPercent = pUnit.currCombatStr(CyPlot(), CyUnit()) * 100 / pUnit.maxCombatStr(CyPlot(), CyUnit())
		pUnit.kill(False, -1)
		return iPercent
	aUnits = ['UNIT_AXEMAN', 'UNIT_JAPAN_SAMURAI', 'UNIT_MUSKETMAN', 'UNIT_MECHANIZED_INFANTRY', 'UNIT_ARCHER', 'UNIT_KNIGHT', 'UNIT_CANNON', 'UNIT_TANK']
	t.check('strength %% of hurt units of Japan: %s' % aUnits, [hurt(NEW, szUnit) for szUnit in aUnits], [100] * 4 + [50] * 4)
	t.check('of Babylon', [hurt(NEW + 1, szUnit) for szUnit in aUnits], [50] * 8)
	for pLoopCity in (pCity, pOther):
		pLoopCity.setPopulation(20)
	def freeUnits(pCity):
		'So many warriors cost nothing'
		pPlayer = gc.getPlayer(pCity.getOwner())
		iUnits = 0
		while pPlayer.calculateUnitCost() == 0 and iUnits < 100:
			addUnit(pCity.getOwner(), 'UNIT_WARRIOR', pCity.getX(), pCity.getY())
			iUnits += 1
		return iUnits
	(iJapan, iBabylon) = (freeUnits(pCity), freeUnits(pOther))
	t.check('units without a cost with 20 citizens: %d of Japan, %d of Babylon' % (iJapan, iBabylon), iJapan - iBabylon, 4)
	yield 0


def astronomicalDiaries(t):
	'Babylon: a library gives 2 research more for every era since it was built'
	pCity = join('LEADER_HAMMURABI', 'CIVILIZATION_BABYLON', 18, 2)
	pOther = join('LEADER_LINCOLN', 'CIVILIZATION_AMERICA', 18, 11, NEW + 1)
	checkTraits(t, 'ORGANIZED AGGRESSIVE LAW_CODE ASTRONOMICAL_DIARIES')
	eLibrary = findType('BUILDING_LIBRARY')
	def libraries():
		return [pLoopCity.getBuildingCommerceByBuilding(CommerceTypes.COMMERCE_RESEARCH, eLibrary) for pLoopCity in (pCity, pOther)]
	for pLoopCity in (pCity, pOther):
		pLoopCity.setNumRealBuilding(eLibrary, 1)
	aiResearch = [libraries()]
	for iEra in (1, 2, 3):
		yield 1
		for iPlayer in (NEW, NEW + 1):
			gc.getPlayer(iPlayer).setCurrentEra(iEra)
		aiResearch.append(libraries())
	t.check('research of a library from the ancient era in the first four eras: Babylon, America', aiResearch, [[0, 0], [2, 0], [4, 0], [6, 0]])
	pNew = gc.getPlayer(NEW).initCity(10, 2)
	pNew.setNumRealBuilding(eLibrary, 1)
	t.check('a new library in the fourth era', pNew.getBuildingCommerceByBuilding(CommerceTypes.COMMERCE_RESEARCH, eLibrary), 0)


def hydraulicCity(t):
	"""Khmer: fresh water in the capital and around it, and a citizen more in every city, who works on a farm or on a plot without an
	improvement and needs nothing"""
	pCapital = join('LEADER_SURYAVARMAN', 'CIVILIZATION_KHMER', 18, 2)
	pCity = gc.getPlayer(NEW).initCity(18, 11)
	checkTraits(t, 'EXPANSIVE AGRICULTURAL GOD_KING_WORKS HYDRAULIC_CITY')
	aCities = [pCapital, pCity, gc.getPlayer(INDIA).getCapitalCity()]
	t.check('plots with fresh water in and around the capital, another city, the capital of India', [waterValues(pLoopCity)[0] for pLoopCity in aCities], [9, 0, 0])
	t.check('a farm beside the capital, beside the other city', [bool(CyMap().plot(x, y).canBuild(findType('BUILD_FARM'), NEW, False)) for x, y in ((19, 2), (19, 11))], [True, False])
	t.check('free citizens', [pLoopCity.getFreeCitizens() for pLoopCity in aCities], [1, 1, 0])
	for pLoopCity in aCities[:2]:
		pLoopCity.setPopulation(3)
		pLoopCity.setFood(0)
	yield 1		# the citizens of an AI go to work in its turn
	t.check('worked plots with 3 citizens', [workedPlots(pLoopCity)[0] for pLoopCity in aCities[:2]], [4, 4])
	t.check('food for 3 citizens', [pLoopCity.foodConsumption(False, 0) for pLoopCity in aCities[:2]], [6, 6])
	aPlots = [CyMap().plot(x, y) for x, y in ((19, 2), (19, 1), (18, 1))]
	aPlots[0].setImprovementType(findType('IMPROVEMENT_FARM'))
	aPlots[1].setImprovementType(findType('IMPROVEMENT_WORKSHOP'))
	t.check('the free citizen can work on a farm, on a workshop, on grassland', [bool(pCapital.isFreeCitizenPlot(pPlot)) for pPlot in aPlots], [True, False, True])
	pHome = gc.getPlayer(HUMAN).getCapitalCity()
	def needs():
		'The food without that of the sick: the fresh water makes them fewer'
		return (pHome.getPopulation(), pHome.foodConsumption(False, 0) + pHome.healthRate(False, 0), pHome.unhappyLevel(0), pHome.badHealth(False))
	tNeeds = needs()
	giveTrait(HUMAN, 'TRAIT_HYDRAULIC_CITY')
	t.check('the capital of the human gets a free citizen; its population, food, unhappiness and unhealthiness', (pHome.getFreeCitizens(), needs()), (1, tNeeds))


def ranks(t):
	"""Byzantium: the units on land and at sea get strength from the buildings of the state religion, for a monastery 2 %, a temple 3, a cathedral 5,
	the holy building 10, and 50 at most. The mission Silk Smuggling: a resource of Calendar that Byzantium has not, for the capital"""
	pCity = join('LEADER_JUSTINIAN', 'CIVILIZATION_BYZANTIUM', 18, 2)
	pPlayer = gc.getPlayer(NEW)
	checkTraits(t, 'SPIRITUAL IMPERIALIST HAGIA_SOPHIA RANKS THEMATA')
	pPlayer.setLastStateReligion(findType('RELIGION_JUDAISM'))
	t.check('the state religion', pPlayer.getStateReligion(), findType('RELIGION_JUDAISM'))
	aUnits = [addUnit(NEW, szUnit, 18, 2) for szUnit in ('UNIT_ARCHER', 'UNIT_GALLEY', 'UNIT_FIGHTER', 'UNIT_SPY')]
	t.check('the promotion: an archer, a galley, a fighter, a spy', [bool(pUnit.isHasPromotion(findType('PROMOTION_RANKS'))) for pUnit in aUnits], [True, True, False, False])
	pUnit = aUnits[0]
	def values():
		return (pUnit.getBuildingCombatPercent(), attackPercent(pUnit))
	t.check('without buildings', values(), (0, 100))
	for szBuilding, iPercent in (('JEWISH_MONASTERY', 2), ('JEWISH_TEMPLE', 5), ('JEWISH_CATHEDRAL', 10), ('JEWISH_SHRINE', 20), ('CHRISTIAN_TEMPLE', 20)):
		pCity.setNumRealBuilding(findType('BUILDING_' + szBuilding), 1)
		t.check('and with %s' % szBuilding, values(), (iPercent, 100 + iPercent))
	aiPercents = []
	for x, y in ((18, 11), (10, 2), (24, 2), (10, 11)):
		pNew = pPlayer.initCity(x, y)
		for szBuilding in ('JEWISH_MONASTERY', 'JEWISH_TEMPLE', 'JEWISH_CATHEDRAL'):
			pNew.setNumRealBuilding(findType('BUILDING_' + szBuilding), 1)
		aiPercents.append(values()[0])
	t.check('with the first three in 4 more cities', aiPercents, [30, 40, 50, 50])
	pPlayer.setLastStateReligion(findType('RELIGION_CHRISTIANITY'))
	t.check('with Christianity as the state religion', values()[0], 3)
	# The mission
	(eMission, eSilk, eIndia) = (findType('ESPIONAGEMISSION_SILK_SMUGGLERS'), findType('BONUS_SILK'), gc.getPlayer(INDIA).getTeam())
	pPlot = CyMap().plot(12, 7)
	t.check('the silk of India', (pPlot.getBonusType(-1), pPlot.getOwner()), (eSilk, INDIA))
	pPlot.setRevealed(pPlayer.getTeam(), True, False, -1)
	teamOf(NEW).setEspionagePointsAgainstTeam(eIndia, 10000)
	def can():
		return bool(pPlayer.canDoEspionageMission(eMission, INDIA, pPlot, -1))
	t.check('the mission without Calendar', can(), False)
	giveTech(NEW, 'TECH_CALENDAR')
	t.check('with it', can(), True)
	t.check('for India against Mansa: not without the trait', bool(gc.getPlayer(INDIA).canDoEspionageMission(eMission, MANSA, gc.getPlayer(MANSA).getCapitalCity().plot(), -1)), False)
	t.check('silk of the capital before', pCity.getNumBonuses(eSilk), 0)
	pPlayer.doEspionageMission(eMission, INDIA, pPlot, -1, addUnit(NEW, 'UNIT_SPY', 12, 7))
	t.check('and after the mission', pCity.getNumBonuses(eSilk), 1)
	aPossible = []
	for szBonus in ('SILK', 'BANANA', 'DYE', 'INCENSE', 'SPICES', 'SUGAR', 'WHEAT', 'GEMS'):
		pPlot.setBonusType(findType('BONUS_' + szBonus))
		if can():
			aPossible.append(szBonus)
	t.check('what else can be smuggled', aPossible, ['BANANA', 'DYE', 'INCENSE', 'SPICES', 'SUGAR'])
	yield RELOAD
	t.check('silk of the capital after a load', gc.getPlayer(NEW).getCapitalCity().getNumBonuses(eSilk), 1)


#### Leaders

def themata(t):
	"""Byzantium, the Themata. The stratiotes in place of the worker grows stronger with the eras, attacks only in the own land, cannot be captured, and seeks
	shelter in a theme fort. The fort helps the units within 2 plots, sees 2 plots far and gets commerce from the farms beside it; one for a city"""
	join('LEADER_JUSTINIAN', 'CIVILIZATION_BYZANTIUM', 18, 2)
	pPlayer = gc.getPlayer(NEW)
	(szStratiotes, eFort, eFarm) = ('UNIT_BYZANTINE_STRATIOTES', findType('IMPROVEMENT_THEME_FORT'), findType('IMPROVEMENT_FARM'))
	t.check('%s and the worker in the list' % szStratiotes, [findType(szUnit) in trainable(NEW) for szUnit in (szStratiotes, 'UNIT_WORKER')], [True, False])
	pUnit = addUnit(NEW, szStratiotes, 18, 3)
	(eEra, aiStrengths) = (pPlayer.getCurrentEra(), [])
	for i in range(gc.getNumEraInfos()):
		pPlayer.setCurrentEra(i)
		aiStrengths.append(pUnit.baseCombatStr())
	pPlayer.setCurrentEra(eEra)
	t.check('its strength in each era', aiStrengths, [3, 4, 6, 9, 14, 20, 24])
	giveTech(NEW, 'TECH_MATHEMATICS')
	(pFort, pFar) = (CyMap().plot(19, 3), CyMap().plot(21, 5))
	def fort(pPlot):
		return bool(pUnit.canBuild(pPlot, findType('BUILD_THEME_FORT'), False))
	def seen():
		return bool(pFar.isVisible(pPlayer.getTeam(), False))
	t.check('it can build a fort, a theme fort', (bool(pUnit.canBuild(pFort, findType('BUILD_FORT'), False)), fort(pFort)), (False, True))
	bSeen = seen()
	pFort.setImprovementType(eFort)
	t.check('a second one for the city', fort(CyMap().plot(17, 1)), False)
	t.check('a plot 2 plots away from it is seen, before and with it', (bSeen, seen()), (False, True))
	aiCommerce = [pFort.calculateYield(YieldTypes.YIELD_COMMERCE, False)]
	for x, y in ((18, 3), (19, 2)):
		CyMap().plot(x, y).setImprovementType(eFarm)
		aiCommerce.append(pFort.calculateYield(YieldTypes.YIELD_COMMERCE, False))
	t.check('its commerce with 0 to 2 farms beside it', aiCommerce, [0, 1, 2])
	# Units of the human around a fort of the human: on it, 1, 2 and 3 plots away (no warriors: the fort counts as a city, and they get 25% there)
	CyMap().plot(7, 9).setImprovementType(eFort)
	aUnits = [addUnit(HUMAN, 'UNIT_SPEARMAN', x, y) for x, y in ((7, 9), (7, 8), (5, 9), (4, 9))]
	pEnemy = addUnit(INDIA, 'UNIT_WARRIOR', 1, 12)
	aiStrengths = [pLoopUnit.maxCombatStr(pLoopUnit.plot(), pEnemy) / pLoopUnit.baseCombatStr() for pLoopUnit in aUnits]
	t.check('strength % on the fort, 1, 2 and 3 plots away, more than there', [i - aiStrengths[3] for i in aiStrengths], [50, 25, 25, 0])
	aiIDs = []
	for pLoopUnit in aUnits:
		pLoopUnit.setDamage(60, -1)
		aiIDs.append(pLoopUnit.getID())
	# The stratiotes of Byzantium with an enemy beside him
	noOtherWars()
	declareWar(INDIA, NEW)
	pUnit.setXY(17, 1, False, True, False)
	pEnemy.setXY(16, 0, False, True, False)
	pEnemy.setImmobileTimer(5)
	iUnit = pUnit.getID()
	yield 1
	pUnit = gc.getPlayer(NEW).getUnit(iUnit)
	t.check('a turn later he is in the fort', (pUnit.getX(), pUnit.getY()), (19, 3))
	aiDamages = [gc.getPlayer(HUMAN).getUnit(iID).getDamage() for iID in aiIDs]
	t.check('hurt units 1 and 2 plots away from a fort have healed more than one 3 plots away (%s)' % aiDamages, [aiDamages[3] - aiDamages[i] for i in (1, 2)], [10, 10])
	# Fights
	quickFights()
	declareWar(HUMAN, INDIA)
	(pInside, pOutside) = (addUnit(HUMAN, szStratiotes, 3, 5), addUnit(HUMAN, szStratiotes, 8, 4))
	aEnemies = [addUnit(INDIA, 'UNIT_WARRIOR', x, y) for x, y in ((2, 5), (9, 3))]
	for pEnemy in aEnemies:
		pEnemy.setDamage(90, -1)
	t.check('he can attack in the own land, outside', [bool(pLoopUnit.canMoveInto(pEnemy.plot(), True, False, False)) for pLoopUnit, pEnemy in ((pInside, aEnemies[0]), (pOutside, aEnemies[1]))], [True, False])
	aiIDs = [pEnemy.getID() for pEnemy in aEnemies]
	attack(pInside, CyMap().plot(2, 5))
	attack(pOutside, CyMap().plot(9, 3))
	yield 0
	t.check('the enemies after the attacks', [len(livingUnits(INDIA, [iID])) for iID in aiIDs], [0, 1])
	declareWar(HUMAN, NEW)
	pTank = addUnit(HUMAN, 'UNIT_MODERN_ARMOR', 17, 3)
	pUnit.setXY(17, 2, False, True, False)
	iWorkers = countUnits(HUMAN, szStratiotes) + countUnits(HUMAN, 'UNIT_WORKER')
	attack(pTank, CyMap().plot(17, 2))
	yield 0
	t.check('a tank beats him: alive, captured', (len(livingUnits(NEW, [iUnit])), countUnits(HUMAN, szStratiotes) + countUnits(HUMAN, 'UNIT_WORKER') - iWorkers), (0, 0))


def fiveEmperors(t):
	"""Nerva and the emperors after him: each one adopts the next with a project of his era, and has one basic trait more. Nerva: food for small cities. Trajan:
	production for a conquest, less maintenance for the number of cities. Hadrian: the aqueduct from a source 4 plots away (his wall is checked by hand).
	Antoninus: interest in peace. Marcus: research, and less war weariness, in a war"""
	pCity = join('LEADER_NERVA', 'CIVILIZATION_ROME', 18, 2)
	pPlayer = gc.getPlayer(NEW)
	noOtherWars()
	checkTraits(t, 'EXPANSIVE ALIMENTA APPIAN_WAY')
	def citizens(iPopulation):
		'The food that does not come from the plots, with so many citizens'
		pCity.setPopulation(iPopulation)
		return pCity.getBaseYieldRate(YieldTypes.YIELD_FOOD) - sum([pCity.getCityIndexPlot(iI).getYield(YieldTypes.YIELD_FOOD)
			for iI in range(gc.getNUM_CITY_PLOTS()) if pCity.isWorkingPlotByIndex(iI)])
	def adopt(szEra, szProject):
		'In this era the project opens. The city finishes it in the next turn'
		abOpen = [bool(pCity.canCreate(findType(szProject), False, False))]
		pPlayer.setCurrentEra(findType(szEra))
		abOpen.append(bool(pCity.canCreate(findType(szProject), False, False)))
		produce(pCity, szProject)
		pCity.setProduction(pCity.getProductionNeeded())
		t.check('%s before the era, in it' % szProject, abOpen, [False, True])
	def maintenance():
		pCity.setPopulation(5)
		return pCity.calculateNumCitiesMaintenanceTimes100()
	t.check('food of the cities with 5 and 6 citizens', [citizens(5), citizens(6)], [1, 0])
	iMaintenance = maintenance()
	adopt('ERA_CLASSICAL', 'PROJECT_ADOPT_TRAJAN')
	yield 1
	checkTraits(t, 'EXPANSIVE AGGRESSIVE LARGEST_EXTENT APPIAN_WAY')
	t.check('food of the cities with 5 and 6 citizens', [citizens(5), citizens(6)], [0, 0])
	t.check('maintenance for the number of cities (%d with Nerva)' % iMaintenance, maintenance(), iMaintenance / 2)
	produce(pCity, 'UNIT_MODERN_ARMOR')
	aiProduction = [pCity.getProduction()]
	for x, y, bConquest in ((14, 2, True), (22, 0, False)):
		pPlayer.acquireCity(cityToTake(INDIA, NEW, x, y), bConquest, not bConquest)
		aiProduction.append(pCity.getProduction())
	t.check('production of the capital for a conquest, for a city from a trade', difference(aiProduction[1:], aiProduction[:-1]), [100, 0])
	# A lake 4 plots away
	CyMap().plot(18, 6).setPlotType(PlotTypes.PLOT_OCEAN, True, True)
	pCity.setNumRealBuilding(findType('BUILDING_AQUEDUCT'), 1)
	def aqueduct():
		'its length, whether plots on its way have fresh water, commerce of a plot on its way, health of the city'
		return [pCity.getAqueductLength(), CyMap().plot(18, 3).isFreshWater(), CyMap().plot(18, 3).calculateYield(YieldTypes.YIELD_COMMERCE, False), pCity.goodHealth()]
	aiBefore = aqueduct()
	adopt('ERA_MEDIEVAL', 'PROJECT_ADOPT_HADRIAN')
	yield 1
	checkTraits(t, 'EXPANSIVE AGGRESSIVE PROTECTIVE HADRIANS_WALL HADRIANS_AQUEDUCT APPIAN_WAY')
	t.check('the aqueduct: length, fresh water, commerce and health more than with Trajan (%s)' % aiBefore, difference(aqueduct(), aiBefore),
		[4, 1, 1, 4 + gc.getDefineINT('FRESH_WATER_HEALTH_CHANGE')])
	adopt('ERA_RENAISSANCE', 'PROJECT_ADOPT_ANTONINUS')
	yield 1
	checkTraits(t, 'EXPANSIVE AGGRESSIVE PROTECTIVE FINANCIAL FULL_TREASURY FULL_TREASURY_PEACE HADRIANS_AQUEDUCT APPIAN_WAY')
	def interest():
		'The gold in a turn with 200 and 2000 in the treasury, more than with an empty one'
		aiGold = []
		for iGold in (0, 200, 2000):
			pPlayer.setGold(iGold)
			aiGold.append(pPlayer.calculateGoldRate())
		return [i - aiGold[0] for i in aiGold[1:]]
	aiPeace = interest()
	declareWar(INDIA, NEW)
	aiWar = interest()
	makePeace(INDIA, NEW)
	t.check('interest for 200 and 2000 gold in peace, in a war', (aiPeace, aiWar), ([10, 50], [0, 0]))
	adopt('ERA_INDUSTRIAL', 'PROJECT_ADOPT_MARCUS')
	yield 1
	checkTraits(t, 'EXPANSIVE AGGRESSIVE PROTECTIVE FINANCIAL PHILOSOPHICAL MEDITATIONS HADRIANS_AQUEDUCT APPIAN_WAY')
	aiResearch = [pCity.getTotalCommerceRateModifier(CommerceTypes.COMMERCE_RESEARCH)]
	declareWar(INDIA, NEW)
	aiResearch.append(pCity.getTotalCommerceRateModifier(CommerceTypes.COMMERCE_RESEARCH))
	t.check('research % in peace, in a war', aiResearch, [100, 120])
	teamOf(NEW).setWarWeariness(gc.getPlayer(INDIA).getTeam(), 20000)
	yield 1
	aiAnger = []
	for szLeader in ('LEADER_AUGUSTUS', 'LEADER_MARCUS_AURELIUS'):
		changeLeader(szLeader)
		aiAnger.append(pCity.getWarWearinessPercentAnger())
	t.check('anger from the war weariness, with Augustus and Marcus: %s' % aiAnger, (aiAnger[0] > 0, aiAnger[1]), (True, aiAnger[0] / 2))


def treatyOfKadesh(t):
	"""Hattusili: defensive pacts without the technology, also with one who has not got it either; the permanent alliances of the game are allowed from
	its start, and need their technology as always"""
	(eOption, ePact, eAlliance) = (GameOptionTypes.GAMEOPTION_PERMANENT_ALLIANCES, TradeableItems.TRADE_DEFENSIVE_PACT, TradeableItems.TRADE_PERMANENT_ALLIANCE)
	(eIndia, eMansa) = (gc.getPlayer(INDIA).getTeam(), gc.getPlayer(MANSA).getTeam())
	join('LEADER_HATTUSILI', 'CIVILIZATION_HITTITE', 18, 2)
	def both(iPlayer, iOther, eItem):
		return (canTrade(iPlayer, iOther, eItem), canTrade(iOther, iPlayer, eItem))
	t.check('a pact of the Hittites and India', both(NEW, INDIA, ePact), (True, True))
	t.check('of India and Mansa', both(INDIA, MANSA, ePact), (False, False))
	teamOf(NEW).signDefensivePact(eIndia)
	teamOf(MANSA).signDefensivePact(eIndia)
	t.check('both sign one with India', [bool(teamOf(iPlayer).isDefensivePact(eIndia)) for iPlayer in (NEW, MANSA)], [True, False])
	t.check('the option before the start of the game', bool(CyGame().isOption(eOption)), False)
	startHook(NEW, 'TRAIT_TREATY_OF_KADESH')
	t.check('and after it', bool(CyGame().isOption(eOption)), True)
	t.check('an alliance without the technology', both(NEW, INDIA, eAlliance), (False, False))
	giveTech(NEW, 'TECH_UTOPIA')		# Communism
	t.check('with it', both(NEW, INDIA, eAlliance), (True, True))
	declareWar(MANSA, NEW)
	t.check('Mansa attacks the Hittites: India is at war with Mansa', bool(teamOf(INDIA).isAtWar(eMansa)), True)
	yield 0


def hallOfWorthies(t):
	'Sejong: each settled great person gives 3 points for another one of the same kind; with Paper 0.2 research for every citizen'
	pCity = join('LEADER_SEJONG', 'CIVILIZATION_KOREA', 18, 2)
	pSecond = gc.getPlayer(NEW).initCity(18, 11)
	checkTraits(t, 'CREATIVE AGRICULTURAL HALL_OF_WORTHIES YANGBAN')
	aNames = ['PRIEST', 'ARTIST', 'SCIENTIST', 'MERCHANT', 'ENGINEER', 'GENERAL', 'SPY']
	aeSpecialists = [findType('SPECIALIST_GREAT_' + szName) for szName in aNames]
	aeUnits = [findType('UNIT_' + szName) for szName in ('PROPHET', 'ARTIST', 'SCIENTIST', 'MERCHANT', 'ENGINEER', 'GREAT_GENERAL', 'GREAT_SPY')]
	def points(pCity):
		return [pCity.getBaseGreatPeopleRate()] + [pCity.getGreatPeopleUnitRate(eUnit) for eUnit in aeUnits]
	def more(pCity, eSpecialist):
		aiBefore = points(pCity)
		pCity.changeFreeSpecialistCount(eSpecialist, 1)
		aiMore = difference(points(pCity), aiBefore)
		pCity.changeFreeSpecialistCount(eSpecialist, -1)
		return aiMore
	for i in range(len(aNames)):
		aiExpected = [3] + [0] * 7
		aiExpected[i + 1] = 3
		t.check('a settled great %s: points of the city, and of each kind' % aNames[i], more(pCity, aeSpecialists[i]), aiExpected)
	changeLeader('LEADER_WANGKON')
	t.check('with Wang Kon', [more(pCity, eSpecialist)[0] for eSpecialist in aeSpecialists], [0] * 7)
	changeLeader('LEADER_SEJONG')
	pCity.setPopulation(10)
	pSecond.setPopulation(4)
	yield 0
	def research():
		return [pLoopCity.getCommerceRateTimes100(CommerceTypes.COMMERCE_RESEARCH) for pLoopCity in (pCity, pSecond)]
	aiBefore = research()
	t.check('Hunminjeongeum before Paper', hasTrait(NEW, 'TRAIT_HUNMINJEONGEUM'), False)
	giveTech(NEW, 'TECH_PAPER')
	t.check('and with it', hasTrait(NEW, 'TRAIT_HUNMINJEONGEUM'), True)
	t.check('research of cities with 10 and with 4 citizens, in 1/100, more than %s' % aiBefore, difference(research(), aiBefore), [200, 80])


def lakeCapital(t):
	"""Itzcoatl: the citizens work on the water without Fishing, a lake gives 1 food and 1 production more, and with Construction the workers build
	chinampas on it: from the shore, and at once, as the workers of the Aztecs do everything"""
	for y in (2, 3):
		CyMap().plot(19, y).setPlotType(PlotTypes.PLOT_OCEAN, True, True)
	pLake = CyMap().plot(19, 2)
	pCity = join('LEADER_ITZCOATL', 'CIVILIZATION_AZTEC', 18, 2)
	checkTraits(t, 'IMPERIALIST AGRICULTURAL LAKE_CAPITAL HUMAN_SACRIFICE')
	t.check('a lake, and no Fishing', (bool(pLake.isLake()), hasTech(NEW, 'TECH_FISHING')), (True, False))
	def lake(pPlot, pCity):
		'If the citizens can work there, and the food, production and commerce'
		return (bool(pCity.canWork(pPlot)), [pPlot.calculateYield(YieldTypes(i), False) for i in range(YieldTypes.NUM_YIELD_TYPES)])
	t.check('work on the lake, and its yields', lake(pLake, pCity), (True, [3, 1, 2]))
	changeLeader('LEADER_MONTEZUMA')
	t.check('with Montezuma', lake(pLake, pCity), (False, [2, 0, 2]))
	changeLeader('LEADER_ITZCOATL')
	pWorker = addUnit(NEW, 'UNIT_AZTEC_MACEHUALLI', 18, 3)
	eBuild = findType('BUILD_CHINAMPA')
	def canBuild(iPlayer):
		return bool(pLake.canBuild(eBuild, iPlayer, False)) and bool(gc.getPlayer(iPlayer).canBuild(pLake, eBuild, False, False))
	t.check('a chinampa without Construction', canBuild(NEW), False)
	giveTech(NEW, 'TECH_CONSTRUCTION')
	t.check('with it', canBuild(NEW), True)
	pLake.setImprovementType(findType('IMPROVEMENT_CHINAMPA'))
	t.check('the lake with a chinampa', lake(pLake, pCity), (True, [4, 2, 2]))
	# The human has the workers, whose missions run now
	pCapital = gc.getPlayer(HUMAN).getCapitalCity()
	pPond = CyMap().plot(4, 9)
	pPond.setPlotType(PlotTypes.PLOT_OCEAN, True, True)
	t.check('a pond of the human', (pPond.getOwner(), bool(pPond.isLake())), (HUMAN, True))
	giveTech(HUMAN, 'TECH_CONSTRUCTION')
	for szTrait in ('TRAIT_LAKE_CAPITAL', 'TRAIT_HUMAN_SACRIFICE'):
		giveTrait(HUMAN, szTrait)
	(pWorker, pWarrior) = [addUnit(HUMAN, szUnit, 4, 8) for szUnit in ('UNIT_AZTEC_MACEHUALLI', 'UNIT_WARRIOR')]
	t.check('a warrior on the pond', bool(pWarrior.canMoveInto(pPond, False, False, False)), False)
	pWorker.getGroup().pushMission(MissionTypes.MISSION_BUILD, eBuild, CyMap().plotNum(4, 9), 0, False, True, MissionAITypes.NO_MISSIONAI, pWorker.plot(), pWorker)
	yield 0
	t.check('the improvement on the pond, and where the worker stands', (pPond.getImprovementType(), pWorker.getX(), pWorker.getY()), (findType('IMPROVEMENT_CHINAMPA'), 4, 8))
	t.check('a warrior on the chinampa', bool(pWarrior.canMoveInto(pPond, False, False, False)), True)


def greenIsland(t):
	"""Erik the Red: a new city turns the tundra around it into grassland and the ice into plains, and all his units on land and at sea cross
	the drift ice"""
	join('LEADER_ERIK_THE_RED', 'CIVILIZATION_VIKING', 18, 2)
	checkTraits(t, 'EXPANSIVE MARITIME GREEN_ISLAND LONGSHIP')
	aSides = aroundPlots(CyMap().plot(18, 11))
	(eTundra, eSnow, eGrass, ePlains, eDesert) = [findType('TERRAIN_' + szTerrain) for szTerrain in ('TUNDRA', 'SNOW', 'GRASS', 'PLAINS', 'DESERT')]
	aOld = [eTundra, eSnow, eDesert, eTundra, eSnow, eTundra, eTundra, eSnow]
	for i in range(8):
		aSides[i].setTerrainType(aOld[i], True, True)
	pFar = CyMap().plot(20, 12)
	pFar.setTerrainType(eTundra, True, True)
	t.check('the plots around the place of the new city: owners', [pPlot.getOwner() for pPlot in aSides], [-1, -1, -1, MANSA, MANSA, INDIA, -1, -1])
	gc.getPlayer(NEW).found(18, 11)
	t.check('their terrains then, those of the others as before', [pPlot.getTerrainType() for pPlot in aSides], [eGrass, ePlains, eDesert, eTundra, eSnow, eTundra, eGrass, ePlains])
	t.check('two plots away: still tundra', pFar.getTerrainType(), eTundra)
	(pIce, pCoast) = (CyMap().plot(22, 2), CyMap().plot(22, 3))
	for pPlot in (pIce, pCoast):
		pPlot.setPlotType(PlotTypes.PLOT_OCEAN, True, True)
	pIce.setFeatureType(findType('FEATURE_ICE'), 0)
	aLand = ['UNIT_SETTLER', 'UNIT_WORKER', 'UNIT_WARRIOR', 'UNIT_CATAPULT', 'UNIT_JEWISH_MISSIONARY']
	aSea = ['UNIT_WORKBOAT', 'UNIT_GALLEY', 'UNIT_FRIGATE']
	def onIce(iPlayer):
		aUnits = [addUnit(iPlayer, szUnit, 21, 2) for szUnit in aLand] + [addUnit(iPlayer, szUnit, 22, 3) for szUnit in aSea]
		return [bool(pUnit.canMoveInto(pIce, False, False, False)) for pUnit in aUnits]
	t.check('%s of Erik on the ice' % (aLand + aSea), onIce(NEW), [True] * 8)
	t.check('those of India', onIce(INDIA), [False] * 8)
	# A settler of the human walks there and stays for a turn
	giveTrait(HUMAN, 'TRAIT_GREEN_ISLAND')
	pIce = CyMap().plot(10, 2)
	pIce.setPlotType(PlotTypes.PLOT_OCEAN, True, True)
	pIce.setFeatureType(findType('FEATURE_ICE'), 0)
	pSettler = addUnit(HUMAN, 'UNIT_SETTLER', 9, 2)
	attack(pSettler, pIce)
	yield 0
	iSettler = pSettler.getID()
	yield 1
	t.check('the settler a turn later: place and damage', [(pUnit.getX(), pUnit.getY(), pUnit.getDamage()) for pUnit in livingUnits(HUMAN, [iSettler])], [(10, 2, 0)])


def corvee(t):
	"""Qin Shi Huang: the citizens hurry the wonders, of the world and national, without slavery and without their extra cost (100 % for Stonehenge).
	The wonders of a beaten civilization were checked by hand"""
	pCity = join('LEADER_QIN_SHI_HUANG', 'CIVILIZATION_CHINA', 18, 2)
	pPlayer = gc.getPlayer(NEW)
	checkTraits(t, 'INDUSTRIOUS PROTECTIVE CORVEE HUNDRED_SCHOOLS')
	(eHurry, eWonder) = (findType('HURRY_POPULATION'), findType('BUILDING_STONEHENGE'))
	pCity.setPopulation(40)		# half of them at most
	aTypes = ['BUILDING_STONEHENGE', 'BUILDING_HEROIC_EPIC', 'BUILDING_BARRACKS', 'UNIT_WARRIOR']
	def hurried():
		abHurry = []
		for szType in aTypes:
			produce(pCity, szType)
			abHurry.append(bool(pCity.canHurry(eHurry, False)))
		return abHurry
	t.check('hurried by the citizens without slavery: %s' % aTypes, hurried(), [True, True, False, False])
	changeLeader('LEADER_DUKE_OF_ZHOU')
	t.check('with the Duke of Zhou', hurried(), [False] * 4)
	t.adopt(NEW, 'CIVIC_SLAVERY')
	t.check('with the Duke of Zhou and slavery', hurried(), [True] * 4)
	def price(iModifier):
		'Citizens for the rest of the production, as CvCity::getHurryCost counts them. The new production costs 50 % more'
		iCost = ((pCity.getProductionNeeded() - pCity.getProduction()) * iModifier + 99) / 100
		iExtra = iCost * pCity.getBaseYieldRateModifier(YieldTypes.YIELD_PRODUCTION, pCity.getBuildingProductionModifier(eWonder)) / 100
		iCost = (iCost * iCost + iExtra - 1) / iExtra
		return (iCost - 1) / gc.getHurryInfo(eHurry).getProductionPerPopulation() + 1
	produce(pCity, 'BUILDING_STONEHENGE')
	aiCitizens = []
	for szLeader, iModifier in (('LEADER_DUKE_OF_ZHOU', 200), ('LEADER_QIN_SHI_HUANG', 100)):
		changeLeader(szLeader)
		for iStored, iNew in ((0, 150), (20, 100)):
			pCity.setBuildingProduction(eWonder, iStored)
			t.check('%s: citizens for the wonder of %d, %d of it done' % (szLeader, pCity.getProductionNeeded(), iStored), pCity.hurryPopulation(eHurry), price(iModifier * iNew / 100))
	t.restore()
	giveTech(NEW, 'TECH_MYSTICISM')
	produce(pCity, 'BUILDING_STONEHENGE')
	pCity.setBuildingProduction(eWonder, 20)
	(iCitizens, iPrice) = (pCity.getPopulation(), pCity.hurryPopulation(eHurry))
	pCity.hurry(eHurry)
	t.check('hurried: citizens less, and the production is done', (iCitizens - pCity.getPopulation(), pCity.getProduction() >= pCity.getProductionNeeded()), (iPrice, True))
	yield 1
	t.check('the wonder a turn later', pCity.getNumRealBuilding(eWonder), 1)


def sunKing(t):
	"""Louis XIV: 3 culture for each world wonder of the city, half of the cost of a world wonder as culture when the city completes it, and the
	points for great people of all cities in the capital"""
	pCity = join('LEADER_LOUIS_XIV', 'CIVILIZATION_FRANCE', 18, 2)
	pPlayer = gc.getPlayer(NEW)
	pSecond = pPlayer.initCity(18, 11)
	checkTraits(t, 'INDUSTRIOUS CREATIVE SUN_KING REVOLUTION')
	aBuildings = [findType('BUILDING_' + szBuilding) for szBuilding in ('STONEHENGE', 'ORACLE', 'HEROIC_EPIC')]
	def culture():
		'What each of them, one after the other, adds to the culture of the city, in 1/100'
		aiCulture = [pCity.getCommerceRateTimes100(CommerceTypes.COMMERCE_CULTURE)]
		for eBuilding in aBuildings:
			pCity.setNumRealBuilding(eBuilding, 1)
			aiCulture.append(pCity.getCommerceRateTimes100(CommerceTypes.COMMERCE_CULTURE))
		for eBuilding in aBuildings:
			pCity.setNumRealBuilding(eBuilding, 0)
		return difference(aiCulture[1:], aiCulture[:-1])
	aiLouis = culture()
	changeLeader('LEADER_NAPOLEON')
	aiNapoleon = culture()
	t.check('culture of Stonehenge, the Oracle and the Heroic Epic: %s, with Napoleon %s, more' % (aiLouis, aiNapoleon), difference(aiLouis, aiNapoleon), [300, 300, 0])
	changeLeader('LEADER_LOUIS_XIV')
	pSecond.changeFreeSpecialistCount(findType('SPECIALIST_ARTIST'), 2)
	pCity.changeFreeSpecialistCount(findType('SPECIALIST_SCIENTIST'), 1)
	(iCapital, iSecond) = (pCity.getGreatPeopleRate(), pSecond.getGreatPeopleRate())
	t.check('points of the capital, of the other city (%d, %d) for their bars' % (iCapital, iSecond), (pCity.getGreatPeopleBarRate(), pSecond.getGreatPeopleBarRate()), (iCapital + iSecond, 0))
	# A wonder and a national wonder that the city completes in this turn. Stonehenge has been there already, so nobody can build it again
	giveTech(NEW, 'TECH_MASONRY')
	giveTech(NEW, 'TECH_BIOLOGY')
	for szBuilding, iPercent in (('PYRAMID', 50), ('NATIONAL_PARK', 0)):
		eBuilding = findType('BUILDING_' + szBuilding)
		iNeeded = pPlayer.getBuildingProductionNeeded(eBuilding)
		produce(pCity, 'BUILDING_' + szBuilding)
		pCity.setBuildingProduction(eBuilding, iNeeded - 1)
		(iCulture, iRate) = (pCity.getCultureTimes100(NEW), pCity.getCommerceRateTimes100(CommerceTypes.COMMERCE_CULTURE))
		yield 1
		t.check('%s of %d is done: culture more than that of the turn (%d), in 1/100' % (szBuilding, iNeeded, iRate),
			(pCity.getNumRealBuilding(eBuilding), pCity.getCultureTimes100(NEW) - iCulture - iRate), (1, iNeeded * iPercent / 100 * 100))


def emancipation(t):
	'Lincoln: no slavery; emancipation from the start and without anarchy; with Liberalism a free specialist in every city'
	pCity = join('LEADER_LINCOLN', 'CIVILIZATION_AMERICA', 18, 2)
	pPlayer = gc.getPlayer(NEW)
	pSecond = pPlayer.initCity(18, 11)
	checkTraits(t, 'PHILOSOPHICAL CHARISMATIC EMANCIPATION DECLARATION_OF_INDEPENDENCE')
	giveTech(NEW, 'TECH_BRONZE_WORKING')
	(eSlavery, eEmancipation, eSerfdom) = [findType('CIVIC_' + szCivic) for szCivic in ('SLAVERY', 'EMANCIPATION', 'SERFDOM')]
	def civics():
		return [bool(pPlayer.canDoCivics(eCivic)) for eCivic in (eSlavery, eEmancipation)]
	t.check('slavery with Bronze Working, emancipation without Democracy', civics(), [False, True])
	changeLeader('LEADER_WASHINGTON')
	t.check('with Washington', civics(), [True, False])
	changeLeader('LEADER_LINCOLN')
	def anarchy(eCivic):
		'The turns of anarchy for this change alone'
		aeCivics = [pPlayer.getCivics(i) for i in range(gc.getNumCivicOptionInfos())]
		aeCivics[gc.getCivicInfo(eCivic).getCivicOptionType()] = eCivic
		return pPlayer.getCivicAnarchyLength(aeCivics)
	(iTurns, iOther) = (anarchy(eEmancipation), anarchy(eSerfdom))
	t.check('turns of anarchy for emancipation; for serfdom there are some (%d)' % iOther, (iTurns, iOther > 0), (0, True))
	aiBefore = [pLoopCity.totalFreeSpecialists() for pLoopCity in (pCity, pSecond)]
	giveTech(NEW, 'TECH_LIBERALISM')
	t.check('the act with Liberalism', hasTrait(NEW, 'TRAIT_EMANCIPATION_ACT'), True)
	t.check('free specialists of both cities more than %s' % aiBefore, difference([pLoopCity.totalFreeSpecialists() for pLoopCity in (pCity, pSecond)], aiBefore), [1, 1])
	yield 0


def godKingWorks(t):
	'Suryavarman II: the surplus food goes into the production of a world wonder, but not of a national one'
	pCity = join('LEADER_SURYAVARMAN', 'CIVILIZATION_KHMER', 18, 2)
	aTypes = ['BUILDING_STONEHENGE', 'BUILDING_HEROIC_EPIC', 'BUILDING_BARRACKS', 'UNIT_WARRIOR', 'PROJECT_MANHATTAN_PROJECT']
	t.check('food for %s' % aTypes, [bool(isFoodProduction(pCity, szType)) for szType in aTypes], [True, False, False, False, False])
	t.check('of India', [bool(isFoodProduction(gc.getPlayer(INDIA).getCapitalCity(), szType)) for szType in aTypes], [False] * 5)
	checkSurplusFood(t, pCity, 'BUILDING_STONEHENGE')
	yield 0


def bloodAndIron(t):
	"""Bismarck: 25 % more production for gunpowder units and tanks, a pact of 20 turns without a war, and a war that the other one declares, so that the
	ally of a defensive pact comes to help"""
	pCity = join('LEADER_BISMARCK', 'CIVILIZATION_GERMANY', 18, 2)
	pPlayer = gc.getPlayer(NEW)
	(eGermany, eIndia, eMansa) = [gc.getPlayer(iPlayer).getTeam() for iPlayer in (NEW, INDIA, MANSA)]
	checkTraits(t, 'EXPANSIVE INDUSTRIOUS BLOOD_AND_IRON INDUSTRIALIZATION RUHR')
	aUnits = ['UNIT_MUSKETMAN', 'UNIT_INFANTRY', 'UNIT_GERMAN_PANZER', 'UNIT_MACEMAN', 'UNIT_CANNON', 'UNIT_FIGHTER']
	def modifiers():
		return [pCity.getUnitProductionModifier(findType(szUnit)) for szUnit in aUnits]
	aiBismarck = modifiers()
	changeLeader('LEADER_FREDERICK')
	t.check('%% of production for %s more than with Frederick' % aUnits, difference(aiBismarck, modifiers()), [25, 25, 25, 0, 0, 0])
	t.check('with Frederick: turns of a pact, a war can be provoked', (pPlayer.getNonAggressionTurns(INDIA), bool(pPlayer.canProvokeWar(INDIA))), (0, False))
	changeLeader('LEADER_BISMARCK')
	t.check('with Bismarck', (pPlayer.getNonAggressionTurns(INDIA), bool(pPlayer.canProvokeWar(INDIA))), (20, True))
	giveTech(NEW, 'TECH_MILITARY_TRADITION')
	teamOf(NEW).signDefensivePact(eMansa)
	t.check('a defensive pact with Mansa', bool(teamOf(NEW).isDefensivePact(eMansa)), True)
	pPlayer.provokeWar(INDIA)
	t.check('India has declared the war', (bool(teamOf(NEW).isAtWar(eIndia)), bool(teamOf(INDIA).isWarDeclaredOn(eGermany)), bool(teamOf(NEW).isWarDeclaredOn(eIndia))), (True, True, False))
	t.check('Mansa is at war with India', bool(teamOf(MANSA).isAtWar(eIndia)), True)
	yield 0


def bankOfEngland(t):
	'William III: the stock exchange, and the bank of the others, is built twice as fast. The debt was checked by hand'
	pCity = join('LEADER_WILLIAM_III', 'CIVILIZATION_ENGLAND', 18, 2)
	checkTraits(t, 'ORGANIZED MARITIME BANK_OF_ENGLAND SUN_NEVER_SETS')
	aBuildings = ['BUILDING_ENGLISH_STOCK_EXCHANGE', 'BUILDING_BANK', 'BUILDING_MARKET']
	def modifiers():
		return [pCity.getBuildingProductionModifier(findType(szBuilding)) for szBuilding in aBuildings]
	aiWilliam = modifiers()
	changeLeader('LEADER_VICTORIA')
	t.check('%% of production for %s: with William %s, with Victoria %s, more' % (aBuildings, aiWilliam, modifiers()), difference(aiWilliam, modifiers()), [100, 100, 0])
	yield 0


def newModelArmy(t):
	"""Cromwell: +25 % against a civilization with Hereditary Rule, not while England has it too. The AI dislikes those who have it and does not
	want it for itself"""
	pCity = join('LEADER_CROMWELL', 'CIVILIZATION_ENGLAND', 18, 2)
	pPlayer = gc.getPlayer(NEW)
	checkTraits(t, 'CHARISMATIC EQUESTRIAN NAVIGATION_ACTS NEW_MODEL_ARMY SUN_NEVER_SETS')
	(eKings, eDespots) = (findType('CIVIC_HEREDITARY_RULE'), findType('CIVIC_DESPOTISM'))
	ePromotion = findType('PROMOTION_NEW_MODEL_ARMY')
	aUnits = [addUnit(NEW, szUnit, 18, 2) for szUnit in ('UNIT_WARRIOR', 'UNIT_HORSE_ARCHER', 'UNIT_CATAPULT', 'UNIT_WORKER')]
	t.check('the promotion of a warrior, a horse archer, a catapult, a worker', [bool(pUnit.isHasPromotion(ePromotion)) for pUnit in aUnits], [True, True, True, False])
	t.check('Flanking I of the horse archer', bool(aUnits[1].isHasPromotion(findType('PROMOTION_FLANKING1'))), True)
	for iPlayer in (NEW, INDIA):
		t.adopt(iPlayer, 'CIVIC_DESPOTISM')
	def values():
		return [pUnit.getCivicCombatModifier(INDIA) for pUnit in aUnits]
	t.check('India has Despotism', values(), [0, 0, 0, 0])
	szLine = CyTranslator().getText('TXT_KEY_MISC_ATTITUDE_DISLIKED_CIVIC', (-3, gc.getCivicInfo(eKings).getDescription()))
	def dislikes():
		return CyGameTextMgr().getAttitudeString(NEW, INDIA).find(szLine) >= 0
	bBefore = dislikes()
	t.adopt(INDIA, 'CIVIC_HEREDITARY_RULE')
	t.check('India has Hereditary Rule', values(), [25, 25, 25, 0])
	t.check('-3 in the attitude toward India, with Despotism and with Hereditary Rule', (bBefore, dislikes()), (False, True))
	pEnemy = addUnit(INDIA, 'UNIT_WARRIOR', 10, 2)
	iWith = aUnits[0].maxCombatStr(aUnits[0].plot(), pEnemy)
	t.adopt(NEW, 'CIVIC_HEREDITARY_RULE')
	t.check('England has it too', values(), [0, 0, 0, 0])
	t.check('the strength of the warrior with the bonus and without it', iWith - aUnits[0].maxCombatStr(aUnits[0].plot(), pEnemy), gc.getUnitInfo(aUnits[0].getUnitType()).getCombat() * 25)
	t.adopt(NEW, 'CIVIC_DESPOTISM')
	def worth():
		return (pPlayer.AI_civicValue(eKings), pPlayer.AI_civicValue(eDespots))
	(aCromwell, bWorse) = (worth(), worth()[0] < worth()[1])
	changeLeader('LEADER_VICTORIA')
	aVictoria = worth()
	t.note('value of Hereditary Rule and Despotism: Cromwell %s, Victoria %s' % (aCromwell, aVictoria))
	t.check('the AI prefers Despotism with Cromwell, Hereditary Rule is worth more to Victoria', (bWorse, aVictoria[0] > aCromwell[0]), (True, True))
	yield 0


def navigationActs(t):
	'Cromwell: the one foreign trade route of the human goes to small England instead of the large India, and a quarter of its commerce to him'
	pCity = join('LEADER_CROMWELL', 'CIVILIZATION_ENGLAND', 18, 2)
	(pHuman, pIndia, pPlayer) = (gc.getPlayer(HUMAN), gc.getPlayer(INDIA), gc.getPlayer(NEW))
	noOtherWars()
	eRoad = findType('ROUTE_ROAD')
	for x in range(5, 19):
		CyMap().plot(x, 7).setRouteType(eRoad)
	for y in range(2, 7):
		CyMap().plot(18, y).setRouteType(eRoad)
	for iPlayer in (HUMAN, INDIA, NEW):
		giveTech(iPlayer, 'TECH_WRITING')
	for iOther in (INDIA, NEW):
		teamOf(HUMAN).signOpenBorders(gc.getPlayer(iOther).getTeam())
	pCapital = pHuman.getCapitalCity()
	yield 1
	pCapital.changeExtraTradeRoutes(1 - pCapital.getTradeRoutes())
	for (pOther, iPopulation) in ((pCapital, 10), (pIndia.getCapitalCity(), 10), (pCity, 1)):
		pOther.setPopulation(iPopulation)
	def values():
		'After a new choice: the partner of the human, and the gold of England with the % of the commerce it should be'
		for szLeader in ('LEADER_VICTORIA', 'LEADER_CROMWELL'):
			changeLeader(szLeader)
			pTrade = pCapital.getTradeCity(0)
			iCommerce = 0
			if pTrade.getOwner() == NEW:
				iCommerce = pCapital.calculateTradeYield(YieldTypes.YIELD_COMMERCE, pCapital.calculateTradeProfit(pTrade))
			aValues.append((szLeader, pTrade.getOwner(), pPlayer.getIncomingTradeGold() == iCommerce * 25 / 100))
	aValues = []
	values()
	t.check('the trade route of the human with Victoria, with Cromwell', aValues, [('LEADER_VICTORIA', INDIA, True), ('LEADER_CROMWELL', NEW, True)])
	pCity.setPopulation(20)
	t.check('the % of his trait', [gc.getTraitInfo(findType('TRAIT_NAVIGATION_ACTS')).getIncomingTradeRoutePercent(), gc.getTraitInfo(findType('TRAIT_NAVIGATION_ACTS')).getIncomingTradeMaxGold()], [25, -1])


def greatExhibition(t):
	"""Victoria: a world wonder gives great person points, no research. Her project needs Steam Power; finished, she gets what 3 civilizations
	know, at once and later, and the city gains culture for each of the great people born in the world"""
	import CvHookUtils
	pCity = join('LEADER_VICTORIA', 'CIVILIZATION_ENGLAND', 18, 2)
	pPlayer = gc.getPlayer(NEW)
	checkTraits(t, 'IMPERIALIST FINANCIAL GREAT_EXHIBITION SUN_NEVER_SETS')
	iResearch = pCity.getBaseCommerceRate(CommerceTypes.COMMERCE_RESEARCH)
	pCity.setNumRealBuilding(findType('BUILDING_STONEHENGE'), 1)
	t.check('research for a world wonder', pCity.getBaseCommerceRate(CommerceTypes.COMMERCE_RESEARCH) - iResearch, 0)
	eProject = findType('PROJECT_CRYSTAL_PALACE')
	def canCreate():
		return bool(pCity.canCreate(eProject, False, False))
	bBefore = canCreate()
	giveTech(NEW, 'TECH_STEAM_POWER')
	t.check('the project without and with Steam Power', (bBefore, canCreate()), (False, True))
	giveTech(HUMAN, 'TECH_STEAM_POWER')
	t.check('for another civilization', bool(gc.getPlayer(HUMAN).getCapitalCity().canCreate(eProject, False, False)), False)
	(szAll, szTwo) = ('TECH_MONARCHY', 'TECH_DRAMA')
	for iPlayer in (HUMAN, INDIA, MANSA):
		giveTech(iPlayer, szAll)
		if iPlayer != MANSA:
			giveTech(iPlayer, szTwo)
	t.check('known by 3, by 2, before the project', (hasTech(NEW, szAll), hasTech(NEW, szTwo)), (False, False))
	iBorn = CvHookUtils.countGreatPeopleBorn()
	eArtist = findType('UNIT_ARTIST')
	for (iPlayer, iNum) in ((NEW, 1), (HUMAN, 2), (INDIA, 3)):
		pCapital = gc.getPlayer(iPlayer).getCapitalCity()
		for i in range(iNum):
			pCapital.createGreatPeople(eArtist, True, False)
	pCity.createGreatPeople(eArtist, False, False)		# a free one
	t.check('great people born in the world', CvHookUtils.countGreatPeopleBorn() - iBorn, 6)
	iCulture = pCity.getCulture(NEW)
	pCity.clearOrderQueue()
	pCity.pushOrder(OrderTypes.ORDER_CREATE, eProject, -1, False, False, True, True)
	pCity.popOrder(0, True, False)
	iPercent = gc.getGameSpeedInfo(CyGame().getGameSpeedType()).getUnitGreatWorkPercent()
	t.check('culture of the city', pCity.getCulture(NEW) - iCulture, (iBorn + 6) * 100 * iPercent / 100)
	t.check('known by 3, by 2, with the project', (hasTech(NEW, szAll), hasTech(NEW, szTwo)), (True, False))
	giveTech(MANSA, szTwo)
	t.check('when the third one learns it', hasTech(NEW, szTwo), True)
	t.check('a second time', canCreate(), False)
	yield 0


def periplus(t):
	"""Ethiopia: a tenth of the commerce of the trade routes between two others, and one of each resource they trade with each other for the
	capital. A city stands on a hill, and the hills make no religious buildings faster"""
	pCity = join('LEADER_ZARA_YAQOB', 'CIVILIZATION_ETHIOPIA', 18, 2)
	pPlayer = gc.getPlayer(NEW)
	checkTraits(t, 'CREATIVE ORGANIZED KING_OF_FAITH HIGHLAND_KINGDOM PERIPLUS')
	for x, y in ((17, 2), (19, 2), (18, 3)):
		CyMap().plot(x, y).setPlotType(PlotTypes.PLOT_HILLS, True, True)
	eTemple = findType('BUILDING_JEWISH_TEMPLE')
	t.check('% for a temple with 3 hills', pCity.getBuildingProductionModifier(eTemple), 0)
	eTrait = findType('TRAIT_PERIPLUS')
	pInfo = gc.getTraitInfo(eTrait)
	t.check('10 %, no limit, one of each resource', (pInfo.getTransitTradeRoutePercent(), pInfo.getTransitTradeMaxGold(), bool(pInfo.isTransitTradeSupplyBonuses()),
		pInfo.getTransitTradeMaxBonuses()), (10, -1, True, 1))
	eSilk = findType('BONUS_SILK')
	noOtherWars()
	for x in range(5, 22):
		CyMap().plot(x, 7).setRouteType(findType('ROUTE_ROAD'))
	teamOf(INDIA).meet(gc.getPlayer(MANSA).getTeam(), False)
	for iPlayer in (NEW, INDIA, MANSA):
		for szTech in ('TECH_WRITING', 'TECH_CURRENCY', 'TECH_CALENDAR'):
			giveTech(iPlayer, szTech)
	gc.getPlayer(INDIA).getCapitalCity().changeFreeBonus(eSilk, 3)
	for iPlayer, iOther in ((INDIA, MANSA), (NEW, INDIA)):
		teamOf(iPlayer).signOpenBorders(gc.getPlayer(iOther).getTeam())
	pSilk = tradeItem(TradeableItems.TRADE_RESOURCES, eSilk)
	gc.getGame().implementDeal(INDIA, MANSA, [pSilk], [])
	def silk():
		return (pPlayer.getTransitBonus(eSilk), pCity.getNumBonuses(eSilk))
	t.check('open borders with one of the two only', silk(), (0, 0))
	teamOf(NEW).signOpenBorders(gc.getPlayer(MANSA).getTeam())
	gc.getGame().implementDeal(INDIA, MANSA, [pSilk], [])
	t.check('with both, two silks between them', silk(), (1, 1))
	yield 0


def ibrahim(t):
	"""Suleiman: Ibrahim appears in the capital with Civil Service, once. Nobody sees him, he cannot fight, and no great general teaches him. He
	gains experience with the turns, and 37 are enough for his six titles; nobody else can have them"""
	pCity = join('LEADER_SULEIMAN', 'CIVILIZATION_OTTOMAN', 18, 2)
	pPlayer = gc.getPlayer(NEW)
	checkTraits(t, 'IMPERIALIST PHILOSOPHICAL SINAN DEVSHIRME')
	noOtherWars()
	eUnit = findType('UNIT_IBRAHIM')
	def his():
		aUnits = []
		(pUnit, iIter) = pPlayer.firstUnit(False)
		while pUnit:
			if pUnit.getUnitType() == eUnit:
				aUnits.append(pUnit)
			(pUnit, iIter) = pPlayer.nextUnit(iIter, False)
		return aUnits
	t.check('before Civil Service', len(his()), 0)
	giveTech(NEW, 'TECH_CIVIL_SERVICE')
	t.check('with it', [(pUnit.getX(), pUnit.getY()) for pUnit in his()], [(18, 2)])
	teamOf(NEW).setHasTech(findType('TECH_CIVIL_SERVICE'), False, NEW, False, False)
	giveTech(NEW, 'TECH_CIVIL_SERVICE')
	t.check('a second time', len(his()), 1)
	giveTech(HUMAN, 'TECH_CIVIL_SERVICE')
	t.check('another civilization', gc.getPlayer(HUMAN).getUnitClassCount(findType('UNITCLASS_IBRAHIM')), 0)
	pUnit = his()[0]
	iUnit = pUnit.getID()
	t.check('invisible for the others, cannot fight, moves', (bool(pUnit.isInvisible(teamOf(HUMAN).getID(), False)), bool(pUnit.canFight()), pUnit.baseMoves()), (True, False, 2))
	t.check('he can enter the land of others, and use their roads', [bool(pUnit.isHasPromotion(findType('PROMOTION_' + szName))) for szName in ('COMMANDO', 'IBRAHIM_FAVORITE')] + [bool(pUnit.isRivalTerritory())],
		[True, True, True])
	t.check('a city cannot train another one', bool(pCity.canTrain(eUnit, False, False)), False)
	pGeneral = addUnit(NEW, 'UNIT_GREAT_GENERAL', 18, 2)
	(iOthers, pArcher) = (pGeneral.canGiveExperience(pGeneral.plot()), addUnit(NEW, 'UNIT_ARCHER', 18, 2))
	t.check('a great general teaches the archer, not him', (pGeneral.canGiveExperience(pGeneral.plot()) - iOthers, pUnit.canAcquirePromotionAny()), (1, True))
	pGeneral.giveExperience()
	t.check('his experience', (pUnit.getExperience(), pArcher.getExperience() > 0), (0, True))
	pGeneral.kill(False, -1)
	aTitles = ['PROMOTION_IBRAHIM_' + szName for szName in ('PASHA', 'FALCONER', 'SERASKER', 'GATEKEEPER', 'CHAMBERLAIN', 'GRAND_VIZIER')]
	def learnable(pWho):
		return [gc.getPromotionInfo(i).getType() for i in range(gc.getNumPromotionInfos()) if pWho.canAcquirePromotion(i)]
	t.check('what he can learn', sorted(learnable(pUnit)), sorted(aTitles))
	t.check('the archer can learn none of it', [szTitle for szTitle in learnable(pArcher) if szTitle in aTitles], [])
	for szTitle in aTitles:
		szHelp = CyGameTextMgr().getPromotionHelp(findType(szTitle), False)
		t.note(szHelp.replace(u'\n', u' / ').encode('unicode_escape'))
	t.note(CyGameTextMgr().parseTraits(findType('TRAIT_SINAN'), findType('CIVILIZATION_OTTOMAN'), False).encode('unicode_escape'))
	iBefore = pUnit.getExperience()
	yield 7		# the turn of an AI comes after that of the human
	pUnit = pPlayer.getUnit(iUnit)
	t.check('6 turns later', pUnit.getExperience() - iBefore, 2)
	pUnit.setExperience(36, -1)
	yield 9
	pUnit = pPlayer.getUnit(iUnit)
	t.check('no more than 37', (pUnit.getExperience(), pUnit.getLevel()), (37, 7))
	t.check('the AI has taken all the titles', learnable(pUnit), [])


def personalUnion(t):
	'Charles V: Charles I of Spain joins with his first city. While a trade network connects the capitals, each counts the resources of both'
	addCiv('LEADER_CHARLES_V', 'CIVILIZATION_HOLY_ROMAN')
	pPlayer = gc.getPlayer(NEW)
	giveTech(NEW, 'TECH_THE_WHEEL')
	pPlayer.found(18, 2)
	pCity = pPlayer.getCapitalCity()
	iOther = pPlayer.getUnionPlayer()
	t.check('he is the head of a union', (iOther >= 0, bool(pPlayer.isUnionHead()), bool(pPlayer.isUnionHuman())), (True, True, False))
	pOther = gc.getPlayer(iOther)
	t.check('with Spain, in the same team', (gc.getCivilizationInfo(pOther.getCivilizationType()).getType(), pOther.getTeam() == pPlayer.getTeam()), ('CIVILIZATION_SPAIN', True))
	noOtherWars()
	if pOther.getNumCities() == 0:
		pStart = pOther.getStartingPlot()
		pOther.initCity(pStart.getX(), pStart.getY())
	pOtherCity = pOther.getCapitalCity()
	(eSilk, eIron) = (findType('BONUS_SILK'), findType('BONUS_IRON'))
	for szTech in ('TECH_CALENDAR', 'TECH_IRON_WORKING'):
		giveTech(NEW, szTech)
	pCity.changeFreeBonus(eSilk, 2)
	pOtherCity.changeFreeBonus(eIron, 1)
	def shared():
		return ([p.getUnionBonus(eBonus) for p in (pPlayer, pOther) for eBonus in (eSilk, eIron)], [p.getNumBonuses(eBonus) for p in (pCity, pOtherCity) for eBonus in (eSilk, eIron)])
	yield 1
	t.check('not connected: silk and iron from the other one, in the capitals', (bool(pPlayer.isUnionLinked()), shared()), (False, ([0, 0, 0, 0], [2, 0, 0, 1])))
	(x, y) = (pCity.getX(), pCity.getY())
	while (x, y) != (pOtherCity.getX(), pOtherCity.getY()):
		pPlot = CyMap().plot(x, y)
		if pPlot.isWater() or pPlot.isPeak():
			pPlot.setPlotType(PlotTypes.PLOT_LAND, True, True)
		pPlot.setRevealed(pPlayer.getTeam(), True, False, -1)		# a trade network needs the plots without an owner revealed
		pPlot.setRouteType(findType('ROUTE_ROAD'))
		x = x + cmp(pOtherCity.getX(), x)
		y = y + cmp(pOtherCity.getY(), y)
	yield 2
	t.check('connected', (bool(pPlayer.isUnionLinked()), shared()), (True, ([0, 1, 2, 0], [2, 1, 2, 1])))
	yield 1
	t.check('a turn later: nothing is counted twice', shared(), ([0, 1, 2, 0], [2, 1, 2, 1]))


def worldNotEnough(t):
	"""Philip II of Spain: 12 zones of the map from west to east, and the capital gets 5 % production and commerce for each one with a city. A zone
	with fewer than 10 plots of land counts once a ship has been there. A golden age when all of them count"""
	for x in (24, 25):		# the last zone is a sea
		for y in range(14):
			CyMap().plot(x, y).setPlotType(PlotTypes.PLOT_OCEAN, True, True)
	pCapital = join('LEADER_PHILIP_II', 'CIVILIZATION_SPAIN', 1, 1)
	pPlayer = gc.getPlayer(NEW)
	checkTraits(t, 'IMPERIALIST MARITIME WORLD_NOT_ENOUGH NEW_WORLD_EXPLORATION')
	def values():
		return (pPlayer.getNumCityTimeZones(),) + zoneValues(pCapital)[:2]
	aValues = [values()]
	for x, y in ((4, 12), (6, 1), (8, 12), (10, 1), (12, 12), (14, 1), (17, 12), (19, 1), (21, 12), (23, 1)):
		pPlayer.found(x, y)
		aValues.append(values())
	t.check('zones, production % and commerce % of the capital with 1 to 11 cities', aValues, [(i, 100 + 5 * i, 100 + 5 * i) for i in range(1, 12)])
	pPlayer.found(23, 4)
	t.check('with a second city in a zone', values(), (11, 155, 155))
	yield 1
	t.check('a golden age with 11 zones', bool(pPlayer.isGoldenAge()), False)
	pShip = addUnit(NEW, 'UNIT_CARAVEL', 24, 13)
	t.check('with a ship in the last one', values(), (12, 160, 160))
	yield 1
	t.check('a golden age', bool(pPlayer.isGoldenAge()), True)


def shoreOfDilmun(t):
	"""Ziusudra: his units, his borders and the plots of his cities go over the edges of the map, west and east, north and south, and only his. His
	ships cross the ice. The cut edges of a round map are in the case worldEdges"""
	pCity = join('LEADER_ZIUSUDRA', 'CIVILIZATION_SUMERIA', 0, 0)
	pOther = join('LEADER_HAMMURABI', 'CIVILIZATION_BABYLON', 0, 11, NEW + 1)
	checkTraits(t, 'SPIRITUAL AGRICULTURAL SHORE_OF_DILMUN MESOPOTAMIA')
	t.check('the map goes round for nobody else', (bool(CyMap().isWrapX()), bool(CyMap().isWrapY())), (False, False))
	def plots(pCity):
		'The columns and the rows of the plots of the city'
		aPlots = [pCity.getCityIndexPlot(i) for i in range(gc.getNUM_CITY_PLOTS())]
		aPlots = [pPlot for pPlot in aPlots if pPlot and not pPlot.isNone()]
		return (sorted(dict([(pPlot.getX(), 1) for pPlot in aPlots]).keys()), sorted(dict([(pPlot.getY(), 1) for pPlot in aPlots]).keys()))
	t.check('columns and rows of the city in the corner', plots(pCity), ([0, 1, 2, 24, 25], [0, 1, 2, 12, 13]))
	t.check('of a city of Babylon at the edge', plots(pOther), ([0, 1, 2], [9, 10, 11, 12, 13]))
	aEdges = [CyMap().plot(x, y) for x, y in ((25, 0), (0, 13), (25, 13))]
	t.check('the land behind both edges belongs to it', [pPlot.getOwner() for pPlot in aEdges], [NEW] * 3)
	t.check('the land behind the edge of Babylon', CyMap().plot(25, 11).getOwner(), -1)
	abConnected = []
	for pLoopCity in (pCity, pOther):
		(iPlayer, y) = (pLoopCity.getOwner(), pLoopCity.getY())
		pFar = gc.getPlayer(iPlayer).initCity(23, y)
		abConnected.append(bool(pLoopCity.isConnectedTo(pFar)))
		for x in (23, 24, 25, 0):
			CyMap().plot(x, y).setRouteType(findType('ROUTE_ROAD'))
		abConnected.append(bool(pLoopCity.isConnectedTo(pFar)))
	t.check('a city near the other edge is connected without and with a road over the edge; the same for Babylon', abConnected, [False, True, False, False])
	for x, y in ((20, 1), (21, 1)):
		CyMap().plot(x, y).setPlotType(PlotTypes.PLOT_OCEAN, True, True)
	pIce = CyMap().plot(21, 1)
	pIce.setFeatureType(findType('FEATURE_ICE'), 0)
	t.check('a galley and a frigate cross the ice, a warrior does not', [bool(addUnit(NEW, szUnit, 20, 1).canMoveInto(pIce, False, False, False)) for szUnit in ('UNIT_GALLEY', 'UNIT_FRIGATE', 'UNIT_WARRIOR')], [True, True, False])
	t.check('a frigate of Babylon', bool(addUnit(NEW + 1, 'UNIT_FRIGATE', 20, 1).canMoveInto(pIce, False, False, False)), False)
	# The way of the units of the human: 25 plots over the land, or one step over the edge
	quickFights()
	aSteps = [(0, 5, 25, 5), (25, 4, 0, 4), (12, 0, 12, 13), (12, 13, 12, 0)]
	def walk():
		'Where warriors are after one turn on their way to these places'
		aUnits = [addUnit(HUMAN, 'UNIT_WARRIOR', tStep[0], tStep[1]) for tStep in aSteps]
		for i in range(len(aSteps)):
			attack(aUnits[i], CyMap().plot(aSteps[i][2], aSteps[i][3]))
		return aUnits
	for bTrait in (False, True):
		if bTrait:
			giveTrait(HUMAN, 'TRAIT_SHORE_OF_DILMUN')
		aUnits = walk()
		yield 0
		aThere = [(aUnits[i].getX(), aUnits[i].getY()) == aSteps[i][2:] for i in range(len(aSteps))]
		t.check('warriors at the other edge after a step, trait of the human %s' % bTrait, aThere, [bTrait] * 4)
		for pUnit in aUnits:
			pUnit.kill(False, -1)
	declareWar(HUMAN, INDIA)
	iEnemy = addUnit(INDIA, 'UNIT_WARRIOR', 25, 5).getID()
	pTank = addUnit(HUMAN, 'UNIT_MODERN_ARMOR', 0, 5)
	t.check('a tank sees the enemy behind the edge', bool(CyMap().plot(25, 5).isVisible(gc.getPlayer(HUMAN).getTeam(), False)), True)
	attack(pTank, CyMap().plot(25, 5))
	yield 0
	t.check('and beats it: enemies left, place of the tank', (len(livingUnits(INDIA, [iEnemy])), pTank.getX(), pTank.getY()), (0, 25, 5))


def worldEdges(t):
	"""Ziusudra on a map that goes round, which needs another start of the scenario: run_autotest.ps1 -Scenario ROUND, where he comes later, and
	-Scenario ZIUSUDRA, where he is there from the start. The edges are the end of the world for everybody but him"""
	bFromStart = (gc.getPlayer(MANSA).getLeaderType() == findType('LEADER_ZIUSUDRA'))
	iPlayer = MANSA
	def edges():
		return (bool(CyMap().isWrapX()), bool(CyMap().isWrapY()))
	def step(iPlayer, x, y, iX2, iY2):
		'If a unit of the player can go there in one step'
		pUnit = addUnit(iPlayer, 'UNIT_WARRIOR', x, y)
		attack(pUnit, CyMap().plot(iX2, iY2))
		bThere = ((pUnit.getX(), pUnit.getY()) == (iX2, iY2))
		pUnit.kill(False, -1)
		return bThere
	def steps():
		return (step(HUMAN, 0, 2, 25, 2), step(HUMAN, 12, 0, 12, 13))
	if not bFromStart:
		iPlayer = NEW
		t.check('the map goes round, west-east and north-south', edges(), (True, True))
		t.check('a warrior of the human goes over the edges', steps(), (True, True))
		join('LEADER_ZIUSUDRA', 'CIVILIZATION_SUMERIA', 25, 0)
	else:
		gc.getPlayer(MANSA).initCity(25, 0)
	t.check('with Ziusudra: the map goes round', edges(), (False, False))
	t.check('a warrior of the human goes over the edges', steps(), (False, False))
	pCity = CyMap().plot(25, 0).getPlotCity()
	aPlots = [pCity.getCityIndexPlot(i) for i in range(gc.getNUM_CITY_PLOTS())]
	aPlots = [(pPlot.getX(), pPlot.getY()) for pPlot in aPlots if pPlot and not pPlot.isNone()]
	t.check('the city of Ziusudra in the corner has plots behind both edges', [tPlot in aPlots for tPlot in ((0, 0), (1, 1), (25, 13), (24, 12), (0, 13))], [True] * 5)
	yield RELOAD
	t.check('after a load', edges(), (False, False))
	t.check('a warrior of the human after a load', steps(), (False, False))
	pPlayer = gc.getPlayer(iPlayer)
	for iCity in [pPlayer.getCity(i).getID() for i in range(pPlayer.getNumCities())]:
		pPlayer.getCity(iCity).kill()
	pPlayer.killUnits()
	yield 0
	yield 0
	t.check('Ziusudra is gone: alive, the map goes round', (bool(pPlayer.isAlive()), edges()), (False, (False, False)))


def divineWind(t):
	"""Hojo Tokimune, as an AI that the human attacks: 15 % more strength on land beside the sea and for ships near the coast; and a typhoon beside a
	fleet of 3 units or more in his waters, the cargo counted, for 3 turns and twice in a war, when others have declared the war"""
	makeSea(range(14, 26), range(0, 2))
	pCity = join('LEADER_HOJO_TOKIMUNE', 'CIVILIZATION_JAPAN', 18, 2)
	pPlayer = gc.getPlayer(NEW)
	checkTraits(t, 'SPIRITUAL ORGANIZED DIVINE_WIND BUSHIDO KOKUDAKA')
	(pArcher, pShip) = (addUnit(NEW, 'UNIT_ARCHER', 18, 2), addUnit(NEW, 'UNIT_FRIGATE', 18, 1))
	aiPercents = []
	for pUnit, x, y in ((pArcher, 20, 2), (pArcher, 20, 3), (pShip, 20, 1), (pShip, 20, 0)):
		pUnit.setXY(x, y, False, True, False)
		aiPercents.append(attackPercent(pUnit))
	t.check('strength of an archer beside the sea and inland, of a frigate at the coast and on the ocean', aiPercents, [115, 100, 115, 100])
	pArcher.kill(False, -1)
	pShip.kill(False, -1)
	noOtherWars()
	(eTyphoon, eTrait) = (findType('UNIT_TYPHOON'), findType('TRAIT_DIVINE_WIND'))
	t.check('the waters of Japan', [CyMap().plot(x, 1).getOwner() for x in (17, 18, 19)], [NEW] * 3)
	pShip = addUnit(HUMAN, 'UNIT_GALLEON', 18, 1)
	pShip.setImmobileTimer(90)
	iShip = pShip.getID()
	aiFleet = [iShip]
	def load():
		pCargo = addUnit(HUMAN, 'UNIT_WARRIOR', 18, 1)
		pCargo.setTransportUnit(gc.getPlayer(HUMAN).getUnit(iShip))
		aiFleet.append(pCargo.getID())
	def typhoons():
		'ID and turns left'
		aStorms = []
		(pLoopUnit, iIter) = pPlayer.firstUnit(False)
		while pLoopUnit:
			if pLoopUnit.getUnitType() == eTyphoon:
				aStorms.append((pLoopUnit.getID(), pLoopUnit.getDuration()))
				t.note('typhoon %d at (%d, %d), %d turns left' % (pLoopUnit.getID(), pLoopUnit.getX(), pLoopUnit.getY(), pLoopUnit.getDuration()))
			(pLoopUnit, iIter) = pPlayer.nextUnit(iIter, False)
		return aStorms
	load()
	declareWar(HUMAN, NEW)
	yield 2
	t.check('at war with the human, a ship with a warrior: units there, typhoons', (len(livingUnits(HUMAN, aiFleet)), typhoons()), (2, []))
	load()
	(dTurns, iMost, aiDamage) = ({}, 0, [])
	for iTurn in range(14):
		yield 1
		aStorms = typhoons()
		iMost = max(iMost, len(aStorms))
		for iStorm, iLeft in aStorms:
			dTurns[iStorm] = dTurns.get(iStorm, 0) + 1
		aUnits = livingUnits(HUMAN, aiFleet)
		if len(aStorms) > 0:
			aiDamage += [pUnit.getDamage() for pUnit in aUnits]
		for pUnit in aUnits:
			pUnit.setDamage(0, -1)
	t.check('with a second warrior: typhoons in 14 turns, at most at a time', (len(dTurns), iMost), (2, 1))
	t.check('turns that each was there', dTurns.values(), [3, 3])
	t.note('damage of the units in these turns: %s' % aiDamage)
	t.check('the fleet is hurt, and nobody more than 45 times 2 in a turn', (max(aiDamage) > 0, max(aiDamage) <= 90), (True, True))
	makePeace(HUMAN, NEW)
	yield 1
	t.check('peace: the counter of the typhoons', pPlayer.getTraitCounter(eTrait), 0)
	for iUnit in aiFleet[len(livingUnits(HUMAN, aiFleet)):]:
		load()
	declareWar(NEW, HUMAN)
	yield 3
	t.check('Japan has declared this war: units of the fleet there, typhoons', (len(livingUnits(HUMAN, aiFleet)) >= 3, typhoons()), (True, []))


def lawOfWarAndPeace(t):
	"""Grotius: 10 % more strength for each cause of a war, defense (1), recovery (2) and punishment (4), and no war weariness in such a war. The
	Peace Palace needs a meeting with everybody, and makes him the chair of the congress, with a vote every 10 turns"""
	pCity = join('LEADER_GROTIUS', 'CIVILIZATION_NETHERLANDS', 18, 2)
	pPlayer = gc.getPlayer(NEW)
	(eIndia, eGrotius) = (gc.getPlayer(INDIA).getTeam(), pPlayer.getTeam())
	checkTraits(t, 'PHILOSOPHICAL MARITIME LAW_OF_WAR_AND_PEACE VOC')
	noOtherWars()
	pUnit = addUnit(NEW, 'UNIT_WARRIOR', 18, 2)
	def values():
		'Causes against India, their %, and those of a unit in the war'
		return (pPlayer.getJustWarCauses(eIndia), pPlayer.getJustWarCombatPercent(eIndia), pUnit.getJustWarCombatModifier(INDIA))
	t.check('in peace', values(), (0, 0, 0))
	declareWar(INDIA, HUMAN)
	t.check('India has attacked the human', values(), (4, 10, 0))
	pMansa = gc.getPlayer(MANSA)
	pMansa.AI_setAttitudeExtra(INDIA, 30)
	aiMemory = []
	for szLeader in ('LEADER_GROTIUS', 'LEADER_WILLEM_VAN_ORANJE'):
		changeLeader(szLeader)
		declareWar(NEW, INDIA)
		aiMemory.append(pMansa.AI_getMemoryCount(NEW, MemoryTypes.MEMORY_DECLARED_WAR_ON_FRIEND))
		makePeace(NEW, INDIA)
	t.check('Mansa, a friend of India, remembers such a war of Grotius, of William of Orange', aiMemory, [0, 1])
	changeLeader('LEADER_GROTIUS')
	declareWar(INDIA, NEW)
	t.check('and the Netherlands', values(), (5, 20, 20))
	gc.getPlayer(INDIA).acquireCity(cityToTake(NEW, INDIA, 24, 2), True, False)
	t.check('and has taken a city', values(), (7, 30, 30))
	teamOf(NEW).setWarWeariness(eIndia, 400000)
	yield 1
	t.check('war weariness in a just war', pPlayer.getWarWearinessPercentAnger(), 0)
	makePeace(INDIA, NEW)
	makePeace(INDIA, HUMAN)
	# The palace and the congress
	(ePalace, eSource) = (findType('BUILDING_PEACE_PALACE'), findType('DIPLOVOTE_CONGRESS'))
	def canBuild():
		return bool(pPlayer.getCapitalCity().canConstruct(ePalace, False, False, False))
	t.check('the Peace Palace: the Netherlands, India', (canBuild(), bool(gc.getPlayer(INDIA).getCapitalCity().canConstruct(ePalace, False, False, False))), (True, False))
	join('LEADER_PACAL', 'CIVILIZATION_MAYA', 10, 0, NEW + 1, False)
	t.check('with a civilization that they have not met', canBuild(), False)
	teamOf(NEW).meet(gc.getPlayer(NEW + 1).getTeam(), False)
	t.check('after a meeting', canBuild(), True)
	(iCulture, iPoints) = (pCity.getCommerceRateTimes100(CommerceTypes.COMMERCE_CULTURE), pCity.getBaseGreatPeopleRate())
	pCity.setNumRealBuilding(ePalace, 1)
	t.check('culture and points for great people of the palace', (pCity.getCommerceRateTimes100(CommerceTypes.COMMERCE_CULTURE) - iCulture, pCity.getBaseGreatPeopleRate() - iPoints), (400, 2))
	t.check('the congress, and its chair', (bool(CyGame().isDiploVote(eSource)), CyGame().getSecretaryGeneral(eSource)), (True, eGrotius))
	aiTimers = []
	for iTurn in range(13):
		yield 1
		aiTimers.append(CyGame().getVoteTimer(eSource))
	t.check('turns to the next vote', aiTimers, range(10, -1, -1) + [10, 9])
	t.note('laws after 13 turns: %s' % lawsInForce())


def goldenDonkey(t):
	"""Philip II of Macedon: spears that are strong in front and weak behind, for spearmen, pikemen and the phalanx; and the mission that buys a
	city of an enemy with an army beside it"""
	join('LEADER_PHILIP_MACEDON', 'CIVILIZATION_GREECE', 18, 2)
	pPlayer = gc.getPlayer(NEW)
	checkTraits(t, 'EQUESTRIAN FINANCIAL GOLDEN_DONKEY AGORA')
	(eSarissa, eIndia) = (findType('PROMOTION_SARISSA'), gc.getPlayer(INDIA).getTeam())
	aUnits = ['UNIT_SPEARMAN', 'UNIT_PIKEMAN', 'UNIT_GREEK_PHALANX', 'UNIT_ARCHER', 'UNIT_SWORDSMAN']
	t.check('the sarissa: %s' % aUnits, [bool(addUnit(NEW, szUnit, 18, 2).isHasPromotion(eSarissa)) for szUnit in aUnits], [True, True, True, False, False])
	pField = CyMap().plot(20, 2)
	pPhalanx = addUnit(NEW, 'UNIT_GREEK_PHALANX', 20, 2)
	pPhalanx.turnTo(DirectionTypes.DIRECTION_NORTH)
	t.check('looking north: % against an attack from north, northeast, ...', [pPhalanx.getFacingCombatPercent(pPlot) for pPlot in aroundPlots(pField)], [50, 50, 0, -50, -50, -50, 0, 50])
	aEnemies = [addUnit(INDIA, 'UNIT_WARRIOR', pPlot.getX(), pPlot.getY()) for pPlot in aroundPlots(pField)]
	aiStrengths = [pPhalanx.maxCombatStr(pField, pEnemy) for pEnemy in aEnemies]
	(iFront, iSide, iBack) = (aiStrengths[0], aiStrengths[2], aiStrengths[4])
	t.note('strength in front %d, at the side %d, behind %d' % (iFront, iSide, iBack))
	t.check('strongest in front, weakest behind', (iFront > iSide > iBack, aiStrengths), (True, [iFront, iFront, iSide, iBack, iBack, iBack, iSide, iFront]))
	for pEnemy in aEnemies:
		pEnemy.kill(False, -1)
	pHome = addUnit(NEW, 'UNIT_GREEK_PHALANX', 18, 2)
	pHome.turnTo(DirectionTypes.DIRECTION_NORTH)
	t.check('in a city', [pHome.getFacingCombatPercent(pPlot) for pPlot in aroundPlots(CyMap().plot(18, 2))], [0] * 8)
	# The city
	noOtherWars()
	eMission = findType('ESPIONAGEMISSION_BUY_CITY')
	(pPlot, eBarracks) = (CyMap().plot(14, 2), findType('BUILDING_BARRACKS'))
	pCity = gc.getPlayer(INDIA).initCity(14, 2)
	pCity.setNumRealBuilding(eBarracks, 1)
	teamOf(NEW).setEspionagePointsAgainstTeam(eIndia, 20000)
	def can(pPlot):
		return bool(pPlayer.canDoEspionageMission(eMission, INDIA, pPlot, -1))
	(pPhalanx, pWarrior) = (addUnit(NEW, 'UNIT_GREEK_PHALANX', 9, 0), addUnit(NEW, 'UNIT_WARRIOR', 9, 0))
	addUnit(NEW, 'UNIT_WARRIOR', 14, 8)
	declareWar(NEW, INDIA)
	t.check('at war, no army beside the city', can(pPlot), False)
	def march():
		pPhalanx.setXY(13, 2, False, True, False)
		pWarrior.setXY(14, 3, False, True, False)
	march()
	t.check('with an army there; the capital, with an army beside it', (can(pPlot), can(CyMap().plot(14, 7))), (True, False))
	def cost():
		return pPlayer.getEspionageMissionCost(eMission, INDIA, pPlot, -1)
	aiCosts = [cost()]
	pCity.setPopulation(3)
	aiCosts.append(cost())
	aiDefenders = [addUnit(INDIA, 'UNIT_ARCHER', 14, 2).getID()]
	aiCosts.append(cost())
	t.check('cost with one citizen, with 3, with a defender too: %s, in %%' % aiCosts, [(iCost * 100 + aiCosts[0] / 2) / aiCosts[0] for iCost in aiCosts], [100, 120, 150])
	makePeace(NEW, INDIA)
	march()		# the peace has sent them home
	t.check('in peace', can(pPlot), False)
	declareWar(NEW, INDIA)
	march()
	pCity.setPopulation(4)
	pPlayer.doEspionageMission(eMission, INDIA, pPlot, -1, addUnit(NEW, 'UNIT_SPY', 14, 2))
	pCity = pPlot.getPlotCity()
	t.check('owner, citizens, barracks, turns of the revolt', (pCity.getOwner(), pCity.getPopulation(), pCity.getNumRealBuilding(eBarracks), pCity.getOccupationTimer()), (NEW, 4, 1, 0))
	t.check('the phalanx, stronger than the warrior, is in the city', [(pUnit.getX(), pUnit.getY()) for pUnit in (pPhalanx, pWarrior)], [(14, 2), (14, 3)])
	t.check('the defender lives outside', [(pUnit.getX(), pUnit.getY()) == (14, 2) for pUnit in livingUnits(INDIA, aiDefenders)], [False])
	yield 0


def imperialEstates(t):
	"""The Holy Roman Empire: a prince with a civilization of his own joins near the first city as a vassal, with one basic trait. He does not leave as
	long as he is not furious"""
	addCiv('LEADER_CHARLEMAGNE', 'CIVILIZATION_HOLY_ROMAN')
	pPlayer = gc.getPlayer(NEW)
	checkTraits(t, 'IMPERIALIST PROTECTIVE TWELVE_PALADINS IMPERIAL_ESTATES')
	pPlayer.found(18, 12)
	aiNew = [i for i in range(NEW + 1, gc.getMAX_CIV_PLAYERS()) if gc.getPlayer(i).isAlive()]
	t.check('players that joined with the first city', len(aiNew), 1)
	iPrince = aiNew[0]
	pPrince = gc.getPlayer(iPrince)
	(eEmperor, ePrince) = (pPlayer.getTeam(), pPrince.getTeam())
	szCiv = gc.getCivilizationInfo(pPrince.getCivilizationType()).getType()[13:]
	t.check('%s is one of the six' % szCiv, szCiv in ('NEUSTRIA', 'AQUITAINE', 'BURGUNDY', 'LOMBARDY', 'SAXONY', 'BAVARIA'), True)
	pStart = pPrince.getStartingPlot()
	t.check('its place, %d plots away, is within 5' % plotDistance(18, 12, pStart.getX(), pStart.getY()), plotDistance(18, 12, pStart.getX(), pStart.getY()) <= 5, True)
	def vassal():
		return bool(teamOf(iPrince).isVassal(eEmperor))
	t.check('a vassal with a team of its own; the difficulty of the AI', (vassal(), ePrince != eEmperor, pPrince.getAIHandicapType()), (True, True, findType('HANDICAP_NOBLE')))
	aiTraits = [i for i in range(gc.getNumTraitInfos()) if pPrince.hasTrait(i)]
	t.check('its traits: the prince, and basic ones', ([gc.getTraitInfo(i).getType() for i in aiTraits if not gc.getTraitInfo(i).isBasicTrait()], len(aiTraits)), (['TRAIT_IMPERIAL_PRINCE'], 2))
	t.check('it has taken over the war with the barbarians', bool(teamOf(iPrince).isAtWar(gc.getPlayer(gc.getBARBARIAN_PLAYER()).getTeam())), True)
	noOtherWars()
	pPlayer.found(24, 12)
	t.check('nobody joins with the second city', len([i for i in range(NEW + 1, gc.getMAX_CIV_PLAYERS()) if gc.getPlayer(i).isAlive()]), 1)
	yield 23		# an AI looks at a deal again after 20 turns
	t.check('after 23 turns: a vassal', vassal(), True)
	pPrince.AI_setAttitudeExtra(NEW, -60)		# furious. Python cannot see that: it gets friendly for any vassal by agreement
	yield 2
	t.check('two turns after it has become furious: a vassal', vassal(), False)


def countingCoup(t):
	"""Sioux: mounted units and helicopters get away from 25 of 100 more of the attacks that they lose on flat land, with 3 experience; on hills
	they are 20 % weaker. With Horseback Riding a horse. The human has the trait for the fights"""
	quickFights()
	noOtherWars()
	giveTrait(HUMAN, 'TRAIT_COUNTING_COUP')
	declareWar(HUMAN, INDIA)
	ePromotion = findType('PROMOTION_COUNTING_COUP')
	aUnits = ['UNIT_KNIGHT', 'UNIT_GUNSHIP', 'UNIT_WARRIOR', 'UNIT_CATAPULT']
	t.check('the promotion: %s' % aUnits, [bool(addUnit(HUMAN, szUnit, 8, 1).isHasPromotion(ePromotion)) for szUnit in aUnits], [True, True, False, False])
	pField = CyMap().plot(10, 2)
	pTank = addUnit(INDIA, 'UNIT_MODERN_ARMOR', 10, 2)
	def survivors(iAttackers, bPromotion = True):
		'The knights that are left of so many that have attacked the tank. A knight alone never gets away'
		aiIDs = []
		for iI in range(iAttackers):
			pTank.setDamage(0, -1)
			pUnit = addUnit(HUMAN, 'UNIT_KNIGHT', 9, 2)
			pUnit.setHasPromotion(ePromotion, bPromotion)
			aiIDs.append(pUnit.getID())
			attack(pUnit, pField)
		return livingUnits(HUMAN, aiIDs)
	t.check('without the promotion: knights left of 20', len(survivors(20, False)), 0)
	yield 0
	aUnits = survivors(60)
	yield 0
	t.check('%d of 60 with it on flat land: 5 to 25' % len(aUnits), 5 <= len(aUnits) <= 25, True)
	t.check('their experience', [pUnit.getExperience() for pUnit in aUnits], [3] * len(aUnits))
	gc.getPlayer(INDIA).initCity(10, 2)
	iLeft = len(survivors(60))
	yield 0
	t.check('%d of 60 against a city on flat land: 5 to 25' % iLeft, 5 <= iLeft <= 25, True)
	pField.getPlotCity().kill()
	for szWhat, ePlot, szFeature in (('a forest', PlotTypes.PLOT_LAND, 'FEATURE_FOREST'), ('a jungle', PlotTypes.PLOT_LAND, 'FEATURE_JUNGLE'), ('hills', PlotTypes.PLOT_HILLS, None)):
		pField.setPlotType(ePlot, True, True)
		if szFeature is None:
			pField.setFeatureType(-1, 0)
		else:
			pField.setFeatureType(findType(szFeature), 0)
		t.check('%s: knights left of 20' % szWhat, len(survivors(20)), 0)
		yield 0
	(pOld, pNew) = (addUnit(HUMAN, 'UNIT_KNIGHT', 9, 2), addUnit(HUMAN, 'UNIT_KNIGHT', 9, 2))
	pOld.setHasPromotion(ePromotion, False)
	(iOld, iNew) = [pTank.maxCombatStr(pField, pUnit) / pTank.baseCombatStr() for pUnit in (pOld, pNew)]
	t.check('strength %% of the tank on the hills against an attack of a knight without the promotion %d, with it %d, more' % (iOld, iNew), iNew - iOld, 20)
	CyMap().plot(9, 2).setPlotType(PlotTypes.PLOT_HILLS, True, True)
	t.check('strength % of the knights on hills against the tank', [pUnit.maxCombatStr(pUnit.plot(), pTank) / pUnit.baseCombatStr() for pUnit in (pOld, pNew)], [100, 100 * 100 / 120])
	# The horse
	pCity = join('LEADER_SITTING_BULL', 'CIVILIZATION_NATIVE_AMERICA', 18, 2)
	checkTraits(t, 'PHILOSOPHICAL PROTECTIVE BLACK_HILLS COUNTING_COUP')
	eHorse = findType('BONUS_HORSE')
	pStart = CyMap().plot(10, 11)
	def starts():
		'What a place of the value 1000 is worth to them and to India at the start of a game'
		return [gc.getPlayer(iPlayer).getStartBiasValue(pStart, 1000) for iPlayer in (NEW, INDIA)]
	aStarts = [starts()]
	for x in (9, 10, 11):
		CyMap().plot(x, 12).setTerrainType(findType('TERRAIN_PLAINS'), True, True)
	aStarts.append(starts())
	CyMap().plot(10, 12).setBonusType(eHorse)
	aStarts.append(starts())
	t.check('a place for the start near nothing, 3 plains, a horse too', aStarts, [[1000, 1000], [1300, 1000], [1800, 1000]])
	aiHorses = [pCity.getNumBonuses(eHorse)]
	giveTech(NEW, 'TECH_HORSEBACK_RIDING')
	aiHorses.append(pCity.getNumBonuses(eHorse))
	t.check('horses of the capital without and with Horseback Riding', aiHorses, [0, 1])


def blackHills(t):
	'Sitting Bull: the fighting units on land have 20 % more strength in his land, in attack and in defense'
	join('LEADER_SITTING_BULL', 'CIVILIZATION_NATIVE_AMERICA', 18, 2)
	makeSea(range(14, 26), range(0, 2))
	(pArcher, pShip) = (addUnit(NEW, 'UNIT_ARCHER', 18, 3), addUnit(NEW, 'UNIT_FRIGATE', 18, 1))
	pEnemy = addUnit(INDIA, 'UNIT_WARRIOR', 22, 3)
	def place(pUnit, x, y):
		'The owner of the plot, and the strength % of an attack from there and of the defense there'
		pUnit.setXY(x, y, False, True, False)
		iBase = gc.getUnitInfo(pUnit.getUnitType()).getCombat()
		return (pUnit.plot().getOwner(), attackPercent(pUnit), pUnit.maxCombatStr(pUnit.plot(), pEnemy) / iBase)
	t.check('an archer in the own land', place(pArcher, 19, 3), (NEW, 120, 120))
	t.check('in the land of nobody', place(pArcher, 21, 2), (-1, 100, 100))
	t.check('in the land of India', place(pArcher, 14, 4), (INDIA, 100, 100))
	t.check('a frigate in the own waters', place(pShip, 18, 1)[:2], (NEW, 100))
	yield 0


def steppeUnity(t):
	"""Genghis Khan: the fighting units on land have 25 % more strength against barbarians, and half of those that they beat join him, but no animals;
	with Horseback Riding he sees them, and with Feudalism an AI can capitulate to him in peace. The human has the trait for the fights"""
	pCity = join('LEADER_GENGHIS_KHAN', 'CIVILIZATION_MONGOL', 18, 2)
	checkTraits(t, 'AGGRESSIVE IMPERIALIST STEPPE_UNITY HORSE_PEOPLE')
	ePromotion = findType('PROMOTION_STEPPE_UNITY')
	aUnits = ['UNIT_ARCHER', 'UNIT_SCOUT', 'UNIT_MONGOL_KESHIK', 'UNIT_WORKER', 'UNIT_FRIGATE', 'UNIT_FIGHTER']
	t.check('the promotion: %s' % aUnits, [bool(addUnit(NEW, szUnit, 18, 2).isHasPromotion(ePromotion)) for szUnit in aUnits], [True, True, True, False, False, False])
	eBarbarians = gc.getBARBARIAN_PLAYER()
	pBarbarian = addUnit(eBarbarians, 'UNIT_WARRIOR', 1, 12)
	def vision():
		return (bool(teamOf(NEW).isBarbarianVision()), bool(pBarbarian.plot().isVisible(gc.getPlayer(NEW).getTeam(), False)))
	t.check('barbarians far away without Horseback Riding: vision, the warrior is seen', vision(), (False, False))
	giveTech(NEW, 'TECH_HORSEBACK_RIDING')
	yield 1
	pBarbarian = addUnit(eBarbarians, 'UNIT_WARRIOR', 1, 12)
	t.check('with it', vision(), (True, True))
	# The capitulation
	gc.getPlayer(INDIA).getCapitalCity().setPopulation(1)		# only those with less than half of the land or the citizens give in (BtS)
	pCity.setPopulation(10)
	gc.getPlayer(INDIA).AI_setAttitudeExtra(NEW, -30)
	for iI in range(16):
		addUnit(NEW, 'UNIT_MODERN_ARMOR', 18, 2)
	t.check('India is furious, and there is no war', (gc.getPlayer(INDIA).AI_getAttitude(NEW), bool(teamOf(INDIA).isAtWar(gc.getPlayer(NEW).getTeam()))), (AttitudeTypes.ATTITUDE_FURIOUS, False))
	t.check('its capitulation without Feudalism', bool(surrender(INDIA, NEW)[0]), False)
	giveTech(NEW, 'TECH_FEUDALISM')
	(bPossible, eDenial) = surrender(INDIA, NEW)
	t.check('with it: possible, and accepted', (bool(bPossible), eDenial), (True, DenialTypes.NO_DENIAL))
	changeLeader('LEADER_KUBLAI_KHAN')
	t.check('with Kublai Khan', bool(surrender(INDIA, NEW)[0]), False)
	# The fights
	quickFights()
	giveTrait(HUMAN, 'TRAIT_STEPPE_UNITY')
	pField = CyMap().plot(10, 2)
	(pOwn, pEnemy) = (addUnit(HUMAN, 'UNIT_ARCHER', 9, 2), addUnit(eBarbarians, 'UNIT_WARRIOR', 10, 2))
	aiStrengths = []
	for bPromotion in (False, True):
		pOwn.setHasPromotion(ePromotion, bPromotion)
		aiStrengths.append(pOwn.maxCombatStr(pOwn.plot(), pEnemy) / pOwn.baseCombatStr())
	t.check('strength %% of an archer against a barbarian without and with the promotion: %s, more' % aiStrengths, aiStrengths[1] - aiStrengths[0], 25)
	pOwn.kill(False, -1)
	pEnemy.kill(False, -1)
	def joined(szEnemy, iFights):
		'So many enemies of the type have joined the human after the attacks of macemen on them'
		iBefore = countUnits(HUMAN, szEnemy)
		for iI in range(iFights):
			addUnit(eBarbarians, szEnemy, 10, 2)
			pUnit = addUnit(HUMAN, 'UNIT_MACEMAN', 9, 2)
			pUnit.setHasPromotion(findType('PROMOTION_COMBAT4'), True)
			attack(pUnit, pField)
		iJoined = countUnits(HUMAN, szEnemy) - iBefore
		for iI in range(pField.getNumUnits()):
			pLoopUnit = pField.getUnit(0)
			if pLoopUnit and not pLoopUnit.isNone():
				pLoopUnit.kill(False, -1)
		return iJoined
	(iWarriors, iWolves) = (joined('UNIT_WARRIOR', 40), joined('UNIT_WOLF', 10))
	yield 0
	t.check('%d warriors of 40 have joined: 10 to 30' % iWarriors, 10 <= iWarriors <= 30, True)
	t.check('wolves of 10', iWolves, 0)


def finestHour(t):
	"""Churchill: 15 % more production in a war that others have declared, or against stronger enemies, and 15 more with soldiers of an enemy in the
	land. Interception I for aircraft"""
	pCity = join('LEADER_CHURCHILL', 'CIVILIZATION_ENGLAND', 18, 2)
	checkTraits(t, 'CHARISMATIC PROTECTIVE FINEST_HOUR SUN_NEVER_SETS')
	(eOwn, eIndia) = (gc.getPlayer(NEW).getTeam(), gc.getPlayer(INDIA).getTeam())
	noOtherWars()
	ePromotion = findType('PROMOTION_INTERCEPTION1')
	aUnits = ['UNIT_FIGHTER', 'UNIT_BOMBER', 'UNIT_ARCHER']
	t.check('interception: %s' % aUnits, [bool(addUnit(NEW, szUnit, 18, 2).isHasPromotion(ePromotion)) for szUnit in aUnits], [True, True, False])
	def tanks(iPlayer, iTanks):
		for iI in range(iTanks):
			addUnit(iPlayer, 'UNIT_MODERN_ARMOR', gc.getPlayer(iPlayer).getCapitalCity().getX(), gc.getPlayer(iPlayer).getCapitalCity().getY()).setImmobileTimer(60)
	def production():
		return pCity.getBaseYieldRateModifier(YieldTypes.YIELD_PRODUCTION, 0)
	tanks(NEW, 4)
	t.check('in peace', production(), 100)
	declareWar(NEW, INDIA)
	t.check('a war of his own, and he is stronger', production(), 100)
	tanks(INDIA, 8)
	yield 1
	t.check('India is stronger', (teamOf(INDIA).getPower(False) > teamOf(NEW).getPower(True), production()), (True, 115))
	makePeace(NEW, INDIA)
	t.check('peace', production(), 100)
	declareWar(INDIA, NEW)
	t.check('India, who is stronger, has declared a war', production(), 115)
	tanks(NEW, 8)
	yield 1
	t.check('India is weaker, but has declared the war', (teamOf(INDIA).getPower(False) < teamOf(NEW).getPower(True), production()), (True, 115))
	pWorker = addUnit(INDIA, 'UNIT_WORKER', 19, 3)
	pWorker.setImmobileTimer(9)
	yield 1
	t.check('a worker of India in the land', production(), 115)
	pTank = addUnit(INDIA, 'UNIT_MODERN_ARMOR', 19, 1)
	pTank.setImmobileTimer(9)
	iTank = pTank.getID()
	yield 1
	t.check('a tank of India in the land: there, production', (len(livingUnits(INDIA, [iTank])), production()), (1, 130))
	makePeace(INDIA, NEW)
	yield 1
	t.check('peace', production(), 100)


def cosmopolitanism(t):
	"""Alexander: the units and the buildings of the civilizations whose cities he conquers, or that become his vassals, beside his own; two buildings of
	a class in one city, both with their effects"""
	iMaya = NEW + 1
	pCity = join('LEADER_ALEXANDER', 'CIVILIZATION_GREECE', 18, 12)
	pPlayer = gc.getPlayer(NEW)
	join('LEADER_PACAL', 'CIVILIZATION_MAYA', 1, 1, iMaya)
	checkTraits(t, 'PHILOSOPHICAL AGGRESSIVE ORIENTALISM AGORA')
	aUnits = ['UNIT_GREEK_PHALANX', 'UNIT_SPEARMAN', 'UNIT_MAYA_HOLKAN', 'UNIT_WORKER', 'UNIT_INDIAN_FAST_WORKER']
	aBuildings = ['BUILDING_GREEK_ODEON', 'BUILDING_COLOSSEUM', 'BUILDING_MAYA_BALL_COURT', 'BUILDING_JAIL', 'BUILDING_INDIAN_MAUSOLEUM']
	def known():
		(aeUnits, aeBuildings) = (trainable(NEW), constructable(NEW))
		return ([findType(szUnit) in aeUnits for szUnit in aUnits], [findType(szBuilding) in aeBuildings for szBuilding in aBuildings])
	t.check('%s, %s at first' % (aUnits, aBuildings), known(), ([True, True, False, True, False], [True, False, False, True, False]))
	pPlayer.acquireCity(cityToTake(iMaya, NEW, 18, 2), True, False)
	t.check('after the conquest of a city of the Maya', known(), ([True, False, True, True, False], [True, False, True, True, False]))
	teamOf(NEW).assignVassal(gc.getPlayer(INDIA).getTeam(), False)
	t.check('with India as a vassal', known(), ([True, False, True, False, True], [True, False, True, False, True]))
	for szTech in ('TECH_HUNTING', 'TECH_BRONZE_WORKING', 'TECH_CONSTRUCTION'):
		giveTech(NEW, szTech)
	t.check('the capital can make the holkan, the fast worker, the odeon, the ball court', [bool(pCity.canTrain(findType(szUnit), False, False)) for szUnit in ('UNIT_MAYA_HOLKAN', 'UNIT_INDIAN_FAST_WORKER')]
		+ [bool(pCity.canConstruct(findType(szBuilding), False, False, False)) for szBuilding in ('BUILDING_GREEK_ODEON', 'BUILDING_MAYA_BALL_COURT')], [True] * 4)
	aiHappy = [pCity.getBuildingGoodHappiness()]
	for szBuilding in ('BUILDING_GREEK_ODEON', 'BUILDING_MAYA_BALL_COURT'):
		pCity.setNumRealBuilding(findType(szBuilding), 1)
		aiHappy.append(pCity.getBuildingGoodHappiness())
	aiOwn = [gc.getBuildingInfo(findType(szBuilding)).getHappiness() for szBuilding in ('BUILDING_GREEK_ODEON', 'BUILDING_MAYA_BALL_COURT')]
	t.check('happiness of the odeon, and of the ball court beside it', difference(aiHappy[1:], aiHappy[:-1]), aiOwn)
	yield RELOAD
	pPlayer = gc.getPlayer(NEW)
	t.check('after a load', known(), ([True, False, True, False, True], [True, False, True, False, True]))


def palaceStores(t):
	"""The Minoans: 30 % of the surplus food of the cities of a trade network, and all of that of a city where another citizen would be angry, goes to the cities
	that starve, then to those that can grow, the smallest one first. Half as much again arrives"""
	aCities = [join('LEADER_MINOS', 'CIVILIZATION_MINOA', 18, 2)]
	pPlayer = gc.getPlayer(NEW)
	checkTraits(t, 'PROTECTIVE MARITIME LABYRINTH_AND_TRIBUTE PALACE_STORES')
	aCities += [pPlayer.initCity(14, 1), pPlayer.initCity(10, 1)]
	def shares(*aiSurplus):
		'What the cities with 8, 5 and 2 citizens get from the others, if this is the surplus of each one'
		for pCity, iPopulation, iSurplus in zip(aCities, (8, 5, 2), aiSurplus):
			pCity.setPopulation(iPopulation)
			pCity.setFood(0)
			pCity.changeBaseYieldRate(YieldTypes.YIELD_FOOD, iSurplus - pCity.foodDifference(False))
		return [pCity.getSharedFood() for pCity in aCities]
	for pCity in aCities:
		pCity.changeExtraHappiness(20)
	t.check('10, 6 and 1 to spare, without roads', shares(10, 6, 1), [0, 0, 0])
	for x in range(10, 19):
		CyMap().plot(x, 1).setRevealed(pPlayer.getTeam(), True, False, -1)
		CyMap().plot(x, 1).setRouteType(findType('ROUTE_ROAD'))
	t.check('10, 6 and 1 to spare, with roads', shares(10, 6, 1), [-4, 0, 6])
	t.check('the growth of each one', [pCity.foodDifference(True) for pCity in aCities], [6, 6, 7])
	t.check('the second one lacks 4', shares(10, -4, 1), [-3, 4, 0])
	while aCities[0].angryPopulation(1) == 0:
		aCities[0].changeExtraHappiness(-1)
	t.check('another citizen of the first one would be angry', shares(10, 6, 1), [-10, -1, 16])
	yield 0


def uniqueUnits(t):
	"""What the unique units of the new civilizations of v3 have more than those they replace. The units of the Mapuche and of Assyria are checked by hand, the
	stratiotes in themata"""
	makeSea()
	pCity = join('LEADER_HIAWATHA', 'CIVILIZATION_IROQUOIS', 18, 2)
	pPlayer = gc.getPlayer(HUMAN)
	for iPlayer in (HUMAN, NEW):
		giveTech(iPlayer, 'TECH_IRON_WORKING')
	t.check('without iron: a Mohawk warrior, a swordsman of somebody else', [bool(pLoopCity.canTrain(findType(szUnit), False, False))
		for pLoopCity, szUnit in ((pCity, 'UNIT_IROQUOIS_MOHAWK_WARRIOR'), (pPlayer.getCapitalCity(), 'UNIT_SWORDSMAN'))], [True, False])
	# On land
	aPlots = [CyMap().plot(x, 1) for x in (9, 10, 11)]
	aPlots[0].setFeatureType(findType('FEATURE_FOREST'), 0)
	aPlots[1].setFeatureType(findType('FEATURE_JUNGLE'), 0)
	def strengths(pUnit, pAttacker):
		'Of the unit in a forest, in a jungle and on open land, against the attacker, in % of its type. It has to stand there'
		aiStrengths = []
		for pPlot in aPlots:
			pUnit.setXY(pPlot.getX(), pPlot.getY(), False, True, False)
			aiStrengths.append(pUnit.maxCombatStr(pPlot, pAttacker) / gc.getUnitInfo(pUnit.getUnitType()).getCombat())
		return aiStrengths
	pEnemy = addUnit(INDIA, 'UNIT_ARCHER', 13, 1)
	(pMohawk, pSwordsman, pVolunteer, pRifleman) = [addUnit(HUMAN, szUnit, 10, 2) for szUnit in
		('UNIT_IROQUOIS_MOHAWK_WARRIOR', 'UNIT_SWORDSMAN', 'UNIT_BRAZIL_FATHERLAND_VOLUNTEER', 'UNIT_RIFLEMAN')]
	t.check('% in a forest, a jungle, on open land: a Mohawk warrior attacks', difference(strengths(pEnemy, pSwordsman), strengths(pEnemy, pMohawk)), [33, 33, 0])
	t.check('% in a forest, a jungle, on open land: he defends', difference(strengths(pMohawk, pEnemy), strengths(pSwordsman, pEnemy)), [33, 33, 0])
	t.check('% in a forest, a jungle, on open land: a fatherland volunteer attacks', difference(strengths(pEnemy, pRifleman), strengths(pEnemy, pVolunteer)), [25, 25, 0])
	aUnits = [addUnit(HUMAN, szUnit, 10, 2) for szUnit in ('UNIT_AUSTRIA_HUSSAR', 'UNIT_CAVALRY')]
	t.check('moves, withdrawal: hussar, cavalry', [(pUnit.baseMoves(), pUnit.withdrawalProbability()) for pUnit in aUnits], [(3, 40), (2, 30)])
	aUnits = [addUnit(HUMAN, szUnit, 10, 2) for szUnit in ('UNIT_HITTITE_CHARIOT', 'UNIT_CHARIOT')]
	t.check('strength, first strikes, cost: Hittite chariot, chariot', [(pUnit.baseCombatStr(), pUnit.firstStrikes(), gc.getUnitInfo(pUnit.getUnitType()).getProductionCost())
		for pUnit in aUnits], [(5, 1, 35), (4, 0, 30)])
	def archer(szUnit):
		'(first strikes, strength % of an attack and of the defence in the own land, both outside)'
		aUnits = [addUnit(HUMAN, szUnit, x, y) for x, y in ((5, 5), (10, 3))]
		return [aUnits[0].firstStrikes()] + [i for pUnit in aUnits for i in (attackPercent(pUnit), pUnit.maxCombatStr(pUnit.plot(), pEnemy) / pUnit.baseCombatStr())]
	t.check('first strikes, strength % in the own land and outside: Cretan archer, archer', (archer('UNIT_MINOA_CRETAN_ARCHER'), archer('UNIT_ARCHER')),
		([2, 125, 125, 100, 100], [1, 100, 100, 100, 100]))
	# At sea
	aShips = [addUnit(HUMAN, 'UNIT_VENICE_GREAT_GALLEY', 4, 10), addUnit(HUMAN, 'UNIT_TRIREME', 6, 10)]
	for x, pShip in ((4, aShips[0]), (4, aShips[0]), (4, aShips[0]), (6, aShips[1])):
		attack(addUnit(HUMAN, 'UNIT_WARRIOR', x, 9), pShip.plot())
	t.check('strength, how many of 3 warriors and of 1 are on board: great galley, trireme', [(pShip.baseCombatStr(), pShip.getCargo()) for pShip in aShips], [(3, 2), (2, 0)])
	pPort = gc.getPlayer(MANSA).initCity(9, 11)
	giveTech(HUMAN, 'TECH_WRITING')
	teamOf(HUMAN).signOpenBorders(gc.getPlayer(MANSA).getTeam())
	aShips = [addUnit(HUMAN, szUnit, 8, 11) for szUnit in ('UNIT_RYUKYU_TRIBUTE_SHIP', 'UNIT_CARAVEL')]
	for pShip in aShips:
		attack(pShip, pPort.plot())
	yield 0
	t.check('trade in a foreign port: tribute ship, caravel', [bool(pShip.canTrade(pPort.plot(), False)) for pShip in aShips], [True, False])
	(iTrade, iGold, iShip) = (aShips[0].getTradeGold(pPort.plot()), pPlayer.getGold(), aShips[0].getID())
	aShips[0].getGroup().pushMission(MissionTypes.MISSION_TRADE, -1, -1, 0, False, True, MissionAITypes.NO_MISSIONAI, aShips[0].plot(), aShips[0])
	yield 0
	t.check('gold for its trade (%d), ships left' % iTrade, (iTrade > 0, pPlayer.getGold() - iGold, len(livingUnits(HUMAN, [iShip]))), (True, iTrade, 0))
	# Two victories
	quickFights()
	noOtherWars()
	declareWar(HUMAN, INDIA)
	pKris = addUnit(HUMAN, 'UNIT_INDONESIA_KRIS', 9, 3)
	aePromotions = [findType('PROMOTION_' + szPromotion) for szPromotion in ('COMBAT1', 'CITY_RAIDER1', 'MEDIC1', 'AMPHIBIOUS', 'MARCH', 'COMMANDO')]
	def promotions():
		return len([ePromotion for ePromotion in aePromotions if pKris.isHasPromotion(ePromotion)])
	(aResults, iPromotions) = ([], promotions())
	for x in (10, 11):
		pEnemy = addUnit(INDIA, 'UNIT_WARRIOR', x, 3)
		pEnemy.setDamage(90, -1)
		iEnemy = pEnemy.getID()
		attack(pKris, CyMap().plot(x, 3))
		yield 0
		aResults.append((len(livingUnits(INDIA, [iEnemy])), promotions() - iPromotions))
		pKris.setMadeAttack(False)
		pKris.setMoves(0)
	t.check('the enemy, the new promotions of a kris swordsman after each of two victories', aResults, [(0, 1), (0, 1)])


def tributeShip(t):
	'The AI of the Ryukyu sends its ship to a foreign port and trades there, once nothing is left to explore and the trade pays the ship'
	makeSea()
	pCity = join('LEADER_SHO_SHIN', 'CIVILIZATION_RYUKYU', 22, 1)
	pPlayer = gc.getPlayer(NEW)
	noOtherWars()
	pCity.setPopulation(20)
	# A port that can make the ship: the AI gives a ship other work if it knows a better one for exploring
	pPlayer.initCity(9, 11)
	for szTech in ('SAILING', 'WRITING', 'OPTICS'):
		giveTech(NEW, 'TECH_' + szTech)
	for iI in range(CyMap().numPlots()):
		CyMap().plotByIndex(iI).setRevealed(pPlayer.getTeam(), True, False, -1)
	pPort = gc.getPlayer(MANSA).initCity(1, 11)
	pPort.setNumRealBuilding(findType('BUILDING_HARBOR'), 1)
	teamOf(NEW).signOpenBorders(gc.getPlayer(MANSA).getTeam())
	pShip = pPlayer.initUnit(findType('UNIT_RYUKYU_TRIBUTE_SHIP'), 9, 11, UnitAITypes.UNITAI_EXPLORE_SEA, DirectionTypes.DIRECTION_SOUTH)
	iShip = pShip.getID()
	(iTrade, iCost) = (pShip.getTradeGold(pPort.plot()), pPlayer.getUnitProductionNeeded(pShip.getUnitType()))
	t.check('the trade (%d) pays the ship (%d)' % (iTrade, iCost), iTrade >= iCost, True)
	aSteps = []
	while len(aSteps) < 6 and len(livingUnits(NEW, [iShip])) == 1:
		pShip = pPlayer.getUnit(iShip)
		aSteps.append((pShip.getX(), pShip.getY()))
		# The big city shrinks, so the trade and the income are not quite what they are now
		(iTrade, iExpected) = (pShip.getTradeGold(pPort.plot()), pPlayer.getGold() + pPlayer.calculateGoldRate())
		yield 1
	iGold = pPlayer.getGold() - iExpected
	t.check('its way %s: ships left, about %d gold for the trade (%d)' % (aSteps, iTrade, iGold), (len(livingUnits(NEW, [iShip])), abs(iGold - iTrade) <= iTrade / 4), (0, True))


def uniqueBuildings(t):
	'What the unique buildings of the new civilizations of v3 do, beside those they replace. That of Assyria is checked by hand'
	makeSea()
	pCity = join('LEADER_DANDOLO', 'CIVILIZATION_VENICE', 9, 11)
	pCity.setPopulation(6)
	def values():
		return [pCity.getBuildingGoodHappiness(), pCity.getBuildingCommerce(CommerceTypes.COMMERCE_CULTURE), pCity.getTotalGreatPeopleRateModifier(),
			pCity.getBaseYieldRateModifier(YieldTypes.YIELD_PRODUCTION, 0), pCity.getTotalCommerceRateModifier(CommerceTypes.COMMERCE_RESEARCH)]
	def effects(szBuilding, function = values):
		'What the function finds more in the city with the building'
		aiBefore = function()
		pCity.setNumRealBuilding(findType(szBuilding), 1)
		aiEffects = difference(function(), aiBefore)
		pCity.setNumRealBuilding(findType(szBuilding), 0)
		return aiEffects
	for szUnique, aiUnique, szBase, aiBase in (
		('BUILDING_MINOA_BULL_COURT', [2, 2, 0, 0, 0], 'BUILDING_COLOSSEUM', [1, 0, 0, 0, 0]),
		('BUILDING_AUSTRIA_COFFEE_HOUSE', [1, 0, 25, 0, 0], 'BUILDING_GROCER', [0, 0, 0, 0, 0]),
		('BUILDING_HITTITE_LION_GATE', [0, 2, 0, 0, 0], 'BUILDING_WALLS', [0, 0, 0, 0, 0]),
		('BUILDING_INDONESIA_CANDI', [0, 1, 25, 0, 0], 'BUILDING_OBELISK', [0, 1, 0, 0, 0]),
		('BUILDING_RYUKYU_GUSUKU', [0, 1, 0, 0, 0], 'BUILDING_CASTLE', [0, 1, 0, 0, 0]),
		('BUILDING_IROQUOIS_LONGHOUSE', [0, 0, 0, 10, 0], 'BUILDING_FORGE', [0, 0, 0, 25, 0]),
		('BUILDING_BRAZIL_BOTANICAL_GARDEN', [0, 0, 0, 0, 20], 'BUILDING_OBSERVATORY', [0, 0, 0, 0, 25])):
		t.check('happiness, culture, %% of great people, production, research: %s, %s' % (szUnique, szBase), (effects(szUnique), effects(szBase)), (aiUnique, aiBase))
	aPlots = [pCity.getCityIndexPlot(iI) for iI in range(1, gc.getNUM_CITY_PLOTS())]
	def cover(szFeature):
		for pPlot in aPlots:
			if not pPlot.isWater():
				pPlot.setFeatureType(findType(szFeature), 0)
	cover('FEATURE_FOREST')
	yield 1
	iWorked = len([iI for iI in range(1, gc.getNUM_CITY_PLOTS()) if pCity.isWorkingPlotByIndex(iI) and not pCity.getCityIndexPlot(iI).isWater()])
	aResults = []
	for szFeature, szBuilding in (('FEATURE_FOREST', 'BUILDING_IROQUOIS_LONGHOUSE'), ('FEATURE_JUNGLE', 'BUILDING_BRAZIL_BOTANICAL_GARDEN')):
		cover(szFeature)
		aResults.append(effects(szBuilding, lambda: [pCity.getBaseYieldRate(eYield) for eYield in range(YieldTypes.NUM_YIELD_TYPES)]))
	t.check('yields of the longhouse with %d worked forests, of the botanical garden with as many jungles' % iWorked, (iWorked > 0, aResults), (True, [[0, iWorked, 0], [0, 0, iWorked]]))
	(eArsenale, abOpen) = (findType('BUILDING_VENICE_ARSENALE'), [])
	for szTech in ('TECH_ECONOMICS', 'TECH_ASTRONOMY', 'TECH_RIFLING', 'TECH_COMPASS'):
		abOpen.append(bool(pCity.canConstruct(eArsenale, False, False, False)))
		giveTech(NEW, szTech)
	t.check('the arsenale without and with the compass, but no steel', (abOpen[-1], bool(pCity.canConstruct(eArsenale, False, False, False)), hasTech(NEW, 'TECH_STEEL')), (False, True, False))
	aBuildings = ['BUILDING_RYUKYU_GUSUKU', 'BUILDING_CASTLE', 'BUILDING_INDONESIA_CANDI', 'BUILDING_OBELISK', 'BUILDING_WALLS']
	t.check('obsolete then: %s' % aBuildings, [bool(teamOf(NEW).isObsoleteBuilding(findType(szBuilding))) for szBuilding in aBuildings], [False, True, False, True, True])
	t.check('culture of the lion gate then', effects('BUILDING_HITTITE_LION_GATE')[1], 2)
	t.check('cost of a gusuku, of a castle', [gc.getBuildingInfo(findType(szBuilding)).getProductionCost() for szBuilding in aBuildings[:2]], [80, 100])


# Other starts of the scenario, for run_autotest.ps1 -Scenario: what changes in its file. worldEdges and, with the
# random events on, storyChain are made for them, and for nothing else, so they are not in CIVS
SCENARIOS = {
	'STORIES': [('\tOption=GAMEOPTION_NO_EVENTS\n', '')],
	'ROUND': [('wrap X=0', 'wrap X=1'), ('wrap Y=0', 'wrap Y=1')],
	'ZIUSUDRA': [('wrap X=0', 'wrap X=1'), ('wrap Y=0', 'wrap Y=1'),
		('LeaderType=LEADER_MANSA_MUSA\n\tCivType=CIVILIZATION_TEST_AI', 'LeaderType=LEADER_ZIUSUDRA\n\tCivType=CIVILIZATION_SUMERIA')],
}

def newPairs(t):
	'The leaders of v3 who got a new pair of basic traits (2027-01-01): no two leaders of this list, and no other playable one, have the same pair'
	dPairs = {}
	for eCiv in range(gc.getNumCivilizationInfos()):
		pCiv = gc.getCivilizationInfo(eCiv)
		if pCiv.isPlayable() and pCiv.getType().find('TEST') == -1:
			for eLeader in range(gc.getNumLeaderHeadInfos()):
				if pCiv.isLeaders(eLeader):
					aTraits = [gc.getTraitInfo(eI).getType()[6:] for eI in range(gc.getNumTraitInfos()) if gc.getLeaderHeadInfo(eLeader).hasTrait(eI) and gc.getTraitInfo(eI).isBasicTrait()]
					aTraits.sort()
					dPairs.setdefault(' '.join(aTraits), []).append(gc.getLeaderHeadInfo(eLeader).getType()[7:])
	for (szPair, szLeader) in (('AGGRESSIVE EQUESTRIAN', 'ATTILA'), ('EQUESTRIAN FINANCIAL', 'PHILIP_MACEDON'), ('EQUESTRIAN PROTECTIVE', 'LAUTARO'), ('EQUESTRIAN SPIRITUAL', 'HATTUSILI'),
			('EQUESTRIAN IMPERIALIST', 'TIGLATH_PILESER'), ('EQUESTRIAN PHILOSOPHICAL', 'ASHURBANIPAL'), ('AGRICULTURAL IMPERIALIST', 'ITZCOATL'),
			('AGRICULTURAL SPIRITUAL', 'ZIUSUDRA'), ('AGRICULTURAL CREATIVE', 'SEJONG'), ('AGRICULTURAL ORGANIZED', 'DUKE_OF_ZHOU'), ('AGRICULTURAL PROTECTIVE', 'HIAWATHA'), ('AGRICULTURAL EXPANSIVE', 'SURYAVARMAN'), ('CREATIVE EXPANSIVE', 'COSIMO'), ('CHARISMATIC EQUESTRIAN', 'CROMWELL'), ('CREATIVE EQUESTRIAN', 'TOMYRIS')):
		t.check(szPair, dPairs.get(szPair), [szLeader])
	yield 0


def twelveLabors(t):
	'Heracles: no basic trait at the start, one for each labor, and a golden age after the twelfth'
	quickFights()
	noOtherWars()
	makeSea()
	changeLeader('LEADER_HERACLES', HUMAN)
	pPlayer = gc.getPlayer(HUMAN)
	pCity = pPlayer.getCapitalCity()
	def basicTraits():
		return [gc.getTraitInfo(eI).getType()[6:] for eI in range(gc.getNumTraitInfos()) if gc.getTraitInfo(eI).isBasicTrait() and pPlayer.hasTrait(eI)]
	t.check('no basic trait at the start', (basicTraits(), hasTrait(HUMAN, 'TRAIT_TWELVE_LABORS')), ([], True))
	eBarbarians = gc.getBARBARIAN_PLAYER()
	def has(szTrait):
		return hasTrait(HUMAN, 'TRAIT_' + szTrait)
	def win(szUnit, iEnemy, szEnemy, iWins, x = 10, y = 2):
		'The new trait must not come before the last win; the enemy has no chance'
		pField = CyMap().plot(x, y)
		for iI in range(iWins):
			pEnemy = addUnit(iEnemy, szEnemy, x, y)
			pEnemy.setDamage(90, HUMAN)
			pUnit = addUnit(HUMAN, szUnit, x - 1, y)
			pUnit.setBaseCombatStr(200)
			attack(pUnit, pField)
			if not pUnit.isDead():
				pUnit.kill(False, -1)
	win('UNIT_WARRIOR', eBarbarians, 'UNIT_LION', 2)
	aBefore = has('AGGRESSIVE')
	win('UNIT_WARRIOR', eBarbarians, 'UNIT_WARRIOR', 1)
	t.check('the lion: the third win against barbarians', (aBefore, has('AGGRESSIVE')), (False, True))
	yield 0
	win('UNIT_ARCHER', eBarbarians, 'UNIT_WARRIOR', 4)
	aBefore = has('PROTECTIVE')
	win('UNIT_ARCHER', eBarbarians, 'UNIT_WARRIOR', 1)
	t.check('the Hydra: the fifth win of archers', (aBefore, has('PROTECTIVE')), (False, True))
	yield 0
	win('UNIT_WARRIOR', eBarbarians, 'UNIT_HORSE_ARCHER', 2)
	aBefore = has('EQUESTRIAN')
	win('UNIT_WARRIOR', eBarbarians, 'UNIT_CHARIOT', 1)
	t.check('the mares: the third mounted unit', (aBefore, has('EQUESTRIAN')), (False, True))
	yield 0
	pCity.setCulture(HUMAN, 100, True)
	for (szImprovement, szBonus, aiPlots, szTrait) in (('IMPROVEMENT_CAMP', 'BONUS_DEER', ((4, 8), (6, 8)), 'INDUSTRIOUS'), ('IMPROVEMENT_PASTURE', 'BONUS_PIG', ((4, 6), (6, 6)), 'ORGANIZED'), ('IMPROVEMENT_MINE', 'BONUS_COPPER', ((5, 8), ), 'CREATIVE')):
		giveTech(HUMAN, 'TECH_BRONZE_WORKING')
		aHas = []
		for (x, y) in aiPlots:
			pPlot = CyMap().plot(x, y)
			pPlot.setOwner(HUMAN)
			pPlot.setImprovementType(ImprovementTypes.NO_IMPROVEMENT)
			pPlot.setBonusType(findType(szBonus))
			aHas.append(has(szTrait))
			pPlot.setImprovementType(findType(szImprovement))
		aHas.append(has(szTrait))
		t.check('%s on %s' % (szImprovement, szBonus), aHas, [False] * len(aiPlots) + [True])
	# The stables: a dry city first, then one by a river
	eAqueduct = findType('BUILDING_AQUEDUCT')
	def finish():
		pCity.pushOrder(OrderTypes.ORDER_CONSTRUCT, eAqueduct, -1, False, False, False, True)
		pCity.setBuildingProduction(eAqueduct, 9999)
		pCity.popOrder(0, True, False)
	giveTech(HUMAN, 'TECH_MATHEMATICS')
	finish()
	(bRiver, bBefore) = (pCity.plot().isRiver(), has('EXPANSIVE'))
	pCity.setNumRealBuilding(eAqueduct, 0)
	pCity.plot().setNOfRiver(True, CardinalDirectionTypes.CARDINALDIRECTION_EAST)
	finish()
	t.check('the stables: an aqueduct in a city by a river', (bool(bRiver), bBefore, bool(pCity.plot().isRiver()), has('EXPANSIVE')), (False, False, True, True))
	yield 0
	# The bull: the third win at sea
	win('UNIT_FRIGATE', eBarbarians, 'UNIT_FRIGATE', 2, 5, 11)
	aBefore = has('MARITIME')
	win('UNIT_FRIGATE', eBarbarians, 'UNIT_FRIGATE', 1, 5, 11)
	t.check('the bull: the third win at sea', (aBefore, has('MARITIME')), (False, True))
	yield 0
	# The girdle
	pUnit = addUnit(HUMAN, 'UNIT_SWORDSMAN', 5, 7)
	aHas = []
	for iLevel in (4, 5):
		pUnit.setLevel(iLevel - 1)
		pUnit.setExperience(100, -1)
		pUnit.setPromotionReady(True)
		pUnit.promote(findType(('PROMOTION_CITY_RAIDER1', 'PROMOTION_CITY_RAIDER2')[iLevel == 5]), -1)
		aHas.append((pUnit.getLevel(), has('CHARISMATIC')))
	t.check('the girdle: a unit of level 5', aHas, [(4, False), (5, True)])
	# Cerberus
	aHas = []
	for iReligion in range(gc.getNumReligionInfos()):
		pCity.setHasReligion(iReligion, False, False, False)
	for iReligion in range(3):
		pCity.setHasReligion(iReligion, True, True, False)
		aHas.append(has('SPIRITUAL'))
	t.check('Cerberus: three religions', aHas, [False, False, True])
	# The apples: techs that nobody has, and one that others have
	aHas = []
	iFirst = 0
	for eTech in range(gc.getNumTechInfos()):
		if iFirst < 3 and CyGame().countKnownTechNumTeams(eTech) == 0:
			aHas.append(has('PHILOSOPHICAL'))
			teamOf(HUMAN).setHasTech(eTech, True, HUMAN, True, False)
			iFirst += 1
	aHas.append(has('PHILOSOPHICAL'))
	t.check('the apples: the third tech that nobody has', aHas, [False, False, False, True])
	yield 1
	t.check('eleven labors: no golden age', (has('FINANCIAL'), pPlayer.isGoldenAge()), (False, False))
	# Geryon: a ship in the other corner of the map
	for x in (24, 25):
		CyMap().plot(x, 0).setPlotType(PlotTypes.PLOT_OCEAN, True, True)
	pShip = addUnit(HUMAN, 'UNIT_GALLEY', 24, 0)
	attack(pShip, CyMap().plot(25, 0))
	yield 1
	t.check('Geryon: a ship far away', has('FINANCIAL'), True)
	yield 1
	t.check('all twelve: a golden age', bool(pPlayer.isGoldenAge()), True)
	t.check('the twelve traits', len(basicTraits()), 12)
	szHelp = CyGameTextMgr().parseTraits(findType('TRAIT_TWELVE_LABORS'), findType('CIVILIZATION_GREECE'), False)
	szDone = CyTranslator().getText('TXT_KEY_ACTION_VOYAGE_DONE', ())
	t.check('"done" once in each line, but not for the two other ways to the bull', [szLine.count(szDone) for szLine in szHelp.split('\n')[2:]], [1] * 6 + [0, 0] + [1] * 7)
	t.note(szHelp)


def bloodBrothers(t):
	"""Scythia: a mounted unit brings a second one at no cost, with half of the experience. Tomyris: a won fight heals the unit. The Saka horse archer needs no
	horses, the kurgan keeps units without upkeep"""
	quickFights()
	pCity = join('LEADER_TOMYRIS', 'CIVILIZATION_SCYTHIA', 18, 2)
	pPlayer = gc.getPlayer(NEW)
	pOther = gc.getPlayer(HUMAN).getCapitalCity()
	checkTraits(t, 'CREATIVE EQUESTRIAN SKIN_OF_BLOOD BLOOD_BROTHERS')
	for iPlayer in (HUMAN, NEW):
		for szTech in ('TECH_ARCHERY', 'TECH_HORSEBACK_RIDING'):
			giveTech(iPlayer, szTech)
	(eSaka, eHorseArcher) = (findType('UNIT_SCYTHIA_SAKA_HORSE_ARCHER'), findType('UNIT_HORSE_ARCHER'))
	t.check('without horses: the Saka, a horse archer of somebody else', (bool(pCity.canTrain(eSaka, False, False)), bool(pOther.canTrain(eHorseArcher, False, False))), (True, False))
	def values(eUnit):
		pInfo = gc.getUnitInfo(eUnit)
		return (pInfo.getCombat(), pInfo.getFirstStrikes(), pInfo.getProductionCost(), pInfo.getMoves(), pInfo.getWithdrawalProbability())
	t.check('strength, first strikes, cost, moves, withdrawal', (values(eSaka), values(eHorseArcher)), ((5, 2, 50, 2, 20), (6, 0, 50, 2, 20)))
	for pLoopCity in (pCity, pOther):
		for szBuilding in ('BUILDING_BARRACKS', 'BUILDING_STABLE'):
			pLoopCity.setNumRealBuilding(findType(szBuilding), 1)
	iExperience = pCity.getProductionExperience(eSaka)
	apUnits = trainUnit(pCity, 'UNIT_SCYTHIA_SAKA_HORSE_ARCHER')
	t.check('two Saka, all of the experience (%d) and half of it' % iExperience, ([(pUnit.getUnitType(), pUnit.getExperience()) for pUnit in apUnits], iExperience > 3), ([(eSaka, iExperience), (eSaka, iExperience / 2)], True))
	t.check('the free promotion of Equestrian for both', [bool(pUnit.isHasPromotion(findType('PROMOTION_FLANKING1'))) for pUnit in apUnits], [True, True])
	t.check('war elephants, cavalry, archers', [len(trainUnit(pCity, szUnit)) for szUnit in ('UNIT_WAR_ELEPHANT', 'UNIT_CAVALRY', 'UNIT_ARCHER')], [2, 2, 1])
	t.check('somebody else', len(trainUnit(pOther, 'UNIT_HORSE_ARCHER')), 1)
	t.check('the same cost', unitCost(pCity, 'UNIT_WAR_ELEPHANT'), unitCost(pOther, 'UNIT_WAR_ELEPHANT'))
	# The kurgan
	def kurgan():
		return [pPlayer.getBaseFreeUnits(), pCity.getBuildingCommerce(CommerceTypes.COMMERCE_CULTURE)]
	aiBefore = kurgan()
	pCity.setNumRealBuilding(findType('BUILDING_SCYTHIA_KURGAN'), 1)
	t.check('the kurgan: free units, culture', difference(kurgan(), aiBefore), [2, 1])
	giveTech(NEW, 'TECH_ASTRONOMY')
	t.check('with Astronomy', difference(kurgan(), aiBefore), [2, 1])
	# The skin of blood, with the same fights
	eBarbarians = gc.getBARBARIAN_PLAYER()
	aiDamage = []
	szOldLeader = gc.getLeaderHeadInfo(gc.getPlayer(HUMAN).getLeaderType()).getType()
	for szLeader in (szOldLeader, 'LEADER_TOMYRIS'):
		changeLeader(szLeader, HUMAN)
		addUnit(eBarbarians, 'UNIT_WARRIOR', 10, 2).setDamage(95, HUMAN)
		pUnit = addUnit(HUMAN, 'UNIT_HORSE_ARCHER', 9, 2)
		pUnit.setDamage(50, eBarbarians)
		attack(pUnit, CyMap().plot(10, 2))
		aiDamage.append(pUnit.getDamage())
	t.check('the damage after a won attack, 50 before: %s and Tomyris' % szOldLeader, aiDamage, [50, 20])
	yield 0


def cityOfFlowers(t):
	'Florence: one city for the Cultural Victory and two more culture levels. The condottiere: no resources, gold for wins. The bottega: artists and wonders'
	quickFights()
	pCity = join('LEADER_COSIMO', 'CIVILIZATION_FLORENCE', 18, 2)
	pPlayer = gc.getPlayer(NEW)
	checkTraits(t, 'EXPANSIVE CREATIVE MEDICI_BANK CITY_OF_FLOWERS')
	eVictory = cultureVictoryType()
	iFull = CyGame().getCultureThreshold(gc.getNumCultureLevelInfos() - 1)
	t.check('one city with twice the culture', (pPlayer.getCultureVictoryCities(eVictory), pPlayer.getCultureVictoryThreshold(eVictory)), (1, 2 * iFull))
	aSteps = []
	for iPercent in (100, 140, 170, 200):
		pCity.setCulture(NEW, iFull * iPercent / 100, False)
		aSteps.append((pCity.getExtraCultureLevel(), bool(pPlayer.hasCultureVictoryCities(eVictory))))
	t.check('the steps and the victory', aSteps, [(0, False), (1, False), (2, False), (2, True)])
	pCity.setCulture(NEW, 0, False)
	t.check('the bank', gc.getTraitInfo(findType('TRAIT_MEDICI_BANK')).getTradeRouteCultureToCapitalPercent(), 20)
	# The condottiere
	for iPlayer in (HUMAN, NEW):
		for szTech in ('TECH_HORSEBACK_RIDING', 'TECH_GUILDS'):
			giveTech(iPlayer, szTech)
	t.check('without horses and iron: a condottiere, a knight of somebody else', (bool(pCity.canTrain(findType('UNIT_FLORENCE_CONDOTTIERE'), False, False)),
		bool(gc.getPlayer(HUMAN).getCapitalCity().canTrain(findType('UNIT_KNIGHT'), False, False))), (True, False))
	(eBarbarians, aiGold) = (gc.getBARBARIAN_PLAYER(), [])
	for szUnit in ('UNIT_KNIGHT', 'UNIT_FLORENCE_CONDOTTIERE'):
		addUnit(eBarbarians, 'UNIT_ARCHER', 10, 2).setDamage(90, HUMAN)
		iGold = gc.getPlayer(HUMAN).getGold()
		attack(addUnit(HUMAN, szUnit, 9, 2), CyMap().plot(10, 2))
		aiGold.append(gc.getPlayer(HUMAN).getGold() - iGold)
	t.check('gold for a win against an archer: a knight, a condottiere', aiGold, [0, 2 * gc.getUnitInfo(findType('UNIT_ARCHER')).getCombat()])
	eCuirassier = findType('UNIT_CUIRASSIER')
	aiPrices = [addUnit(HUMAN, szUnit, 5, 7).upgradePrice(eCuirassier) for szUnit in ('UNIT_KNIGHT', 'UNIT_FLORENCE_CONDOTTIERE')]
	t.note('price of the upgrade: knight %d, condottiere %d' % tuple(aiPrices))
	t.check('the upgrade is much cheaper', 0 < aiPrices[1] * 100 <= aiPrices[0] * 60, True)
	# The bottega
	def values():
		return [pCity.getMaxSpecialistCount(findType('SPECIALIST_ARTIST')), pCity.getMaxSpecialistCount(findType('SPECIALIST_ENGINEER')), pCity.getBaseYieldRateModifier(YieldTypes.YIELD_PRODUCTION, 0),
			pCity.getBuildingCommerce(CommerceTypes.COMMERCE_CULTURE)]
	aiBefore = values()
	pCity.setNumRealBuilding(findType('BUILDING_FLORENCE_BOTTEGA'), 1)
	t.check('the bottega: artists, engineers, production, culture without a wonder', difference(values(), aiBefore), [2, 1, 25, 0])
	pCity.setNumRealBuilding(findType('BUILDING_PYRAMID'), 1)
	iWith = values()[3]
	pCity.setNumRealBuilding(findType('BUILDING_FLORENCE_BOTTEGA'), 0)
	t.check('culture for a wonder', iWith - values()[3], 2)
	yield 0


class StoryData:
	'What the functions of the random events read of the data of an event'
	def __init__(self, pCity, pUnit = None):
		(self.ePlayer, self.iCityId, self.iUnitId) = (pCity.getOwner(), pCity.getID(), -1)
		if pUnit is not None:
			self.iUnitId = pUnit.getID()


def joinHarun():
	'Harun with the book, in a city between a hill and a sea, with land and water of his own around it'
	makeSea(range(20, 24), range(0, 5))
	CyMap().plot(17, 2).setPlotType(PlotTypes.PLOT_HILLS, True, True)
	pCity = join('LEADER_HARUN', 'CIVILIZATION_ARABIA', 18, 2)
	pCity.setNumRealBuilding(findType('BUILDING_THOUSAND_AND_ONE_NIGHTS'), 1)
	for x in range(16, 21):
		for y in range(0, 5):
			CyMap().plot(x, y).setOwner(NEW)
	noOtherWars()
	return pCity


def storyFinds(t):
	'Harun al-Rashid: what the Python of the choices of the stories does, and that every choice says if the story ends'
	import CvRandomEventInterface as Stories
	pCity = joinHarun()
	pPlayer = gc.getPlayer(NEW)
	pShip = addUnit(NEW, 'UNIT_GALLEY', 20, 2)
	def choose(szFunction, szEvent, pUnit = None):
		kData = StoryData(pCity, pUnit)
		t.check('help of ' + szEvent, len(Stories.getHelpStory((findType(szEvent), kData))) > 0, True)
		getattr(Stories, szFunction)((findType(szEvent), kData))
	def ownPlots(szBonus):
		aPlots = [CyMap().plotByIndex(i) for i in range(CyMap().numPlots())]
		return [(pPlot.isWater(), pPlot.isHills(), pPlot.getImprovementType()) for pPlot in aPlots if pPlot.getOwner() == NEW and pPlot.getBonusType(-1) == findType(szBonus)]
	choose('applySindbad', 'EVENT_SINDBAD_TREASURE_1')
	t.check('whales in the sea', ownPlots('BONUS_WHALE'), [(True, False, -1)])
	choose('applySindbad', 'EVENT_SINDBAD_VOW_2')
	t.check('gems with a mine on the hill', ownPlots('BONUS_GEMS'), [(False, True, findType('IMPROVEMENT_MINE'))])
	iExperience = pShip.getExperience()
	choose('applySindbad', 'EVENT_SINDBAD_TREASURE_3', pShip)
	t.check('experience of the ship', pShip.getExperience() - iExperience, 2)
	t.check('the ship: navigation, damage', (bool(pShip.isHasPromotion(findType('PROMOTION_NAVIGATION1'))), pShip.getDamage()), (True, 50))
	def revealed():
		return len([i for i in range(CyMap().numPlots()) if CyMap().plotByIndex(i).isRevealed(pPlayer.getTeam(), False)])
	aiBefore = (pCity.getFreeBonus(findType('BONUS_SPICES')), pCity.getFreeBonus(findType('BONUS_IVORY')), revealed())
	for iVoyage in (5, 6, 7):
		choose('applySindbad', 'EVENT_SINDBAD_VOW_%d' % iVoyage)
	t.check('spices, ivory of the city', (pCity.getFreeBonus(findType('BONUS_SPICES')) - aiBefore[0], pCity.getFreeBonus(findType('BONUS_IVORY')) - aiBefore[1]), (1, 1))
	t.check('the map shows new plots', revealed() > aiBefore[2] + 10, True)
	choose('applyAladdinGifts', 'EVENT_ALADDIN_GIFTS_2')
	t.check('memory of India', gc.getPlayer(INDIA).AI_getMemoryCount(NEW, MemoryTypes.MEMORY_EVENT_GOOD_TO_US), 2)
	for szBuilding, szTech, aiDone in (('BUILDING_BARRACKS', '', (1, 2, 3)), ('BUILDING_STONEHENGE', 'TECH_MYSTICISM', (3, ))):
		if szTech:
			giveTech(NEW, szTech)
		for iWish in (1, 2, 3):
			produce(pCity, szBuilding)
			pCity.setProduction(0)
			iCulture = pCity.getCulture(NEW)
			choose('applyAladdinPalace', 'EVENT_ALADDIN_PALACE_%d' % iWish)
			bDone = iWish in aiDone
			iExpected = 50 * iWish
			if bDone:
				iExpected = 0
			t.check('wish %d for %s: finished, culture' % (iWish, szBuilding), (pCity.getProduction() >= pCity.getProductionNeeded(), pCity.getCulture(NEW) - iCulture), (bDone, iExpected))
	yield 1
	t.check('the wonder stands on the next turn', pCity.getNumRealBuilding(findType('BUILDING_STONEHENGE')), 1)
	def commerce():
		return sum([CyMap().plot(x, y).getYield(YieldTypes.YIELD_COMMERCE) for x in range(16, 21) for y in range(0, 5)])
	iCommerce = commerce()
	choose('applyAliBabaMarks', 'EVENT_ALI_BABA_MARKS')
	t.check('commerce of the cave', commerce() - iCommerce, 4)
	iCulture = pCity.getCulture(NEW)
	aiMissing = [i for i in range(gc.getNumReligionInfos()) if CyGame().isReligionFounded(i) and not pCity.isHasReligion(i)]
	choose('applyFishermanFish', 'EVENT_FISHERMAN_FISH')
	t.check('religions that came (of %d)' % len(aiMissing), len([i for i in aiMissing if pCity.isHasReligion(i)]), min(4, len(aiMissing)))
	t.check('culture only without a religion', pCity.getCulture(NEW) - iCulture, [60, 0][len(aiMissing) > 0])
	(szEnds, aszWrong) = (CyTranslator().getText('TXT_KEY_EVENT_STORY_ENDS', ()), [])
	for i in range(gc.getNumEventInfos()):
		szType = gc.getEventInfo(i).getType()
		for szPrefix, szEnd in Stories.STORIES:
			if szType.startswith(szPrefix) and szType != szEnd and not szType.endswith('_DONE'):
				szLine = Stories.getStoryLine(i)
				if not szLine or (szLine == szEnds) != (gc.getEventInfo(i).getAdditionalEventChance(findType(szEnd)) == 100):
					aszWrong.append(szType)
	t.check('choices without the right line', aszWrong, [])


def storyChain(t):
	'''Harun as an AI goes through the four stories to the last night. Sindbad makes a vow, mostly after the sixth voyage, or the ship is wrecked before it.
	Only with -Scenario STORIES: a game that starts without random events never has them'''
	pCity = joinHarun()
	pPlayer = gc.getPlayer(NEW)
	iShip = addUnit(NEW, 'UNIT_GALLEY', 20, 2).getID()
	giveTech(NEW, 'TECH_FISHING')
	pPlot = CyMap().plot(20, 3)
	pPlot.setBonusType(findType('BONUS_FISH'))
	pPlot.setImprovementType(findType('IMPROVEMENT_FISHING_BOATS'))
	eEpic = findType('BUILDINGCLASS_NATIONAL_EPIC')
	def occurred(szEvent):
		return pPlayer.getEventOccured(findType(szEvent)) != None
	for iTurn in range(110):
		yield 1
		if pPlot.getImprovementType() != findType('IMPROVEMENT_FISHING_BOATS'):
			t.note('the boats were lost in turn %d: new ones' % (iTurn + 1))
			pPlot.setImprovementType(findType('IMPROVEMENT_FISHING_BOATS'))
		if occurred('EVENT_NIGHT_1001_FEAST') or occurred('EVENT_NIGHT_1001_BOOK'):
			break
	t.note('%d turns' % (iTurn + 1))
	t.note('the boats: improvement %d, owner %d; events of the fisherman: %s' % (pPlot.getImprovementType(), pPlot.getOwner(),
		[gc.getEventInfo(i).getType() for i in range(gc.getNumEventInfos()) if gc.getEventInfo(i).getType().startswith('EVENT_FISHERMAN_') and pPlayer.getEventOccured(i) != None]))
	t.check('the ends of the stories', [occurred('EVENT_%s_END' % sz) for sz in ('ALADDIN', 'SINDBAD', 'ALI_BABA', 'FISHERMAN')], [True] * 4)
	t.check('the last night', occurred('EVENT_NIGHT_1001_FEAST') or occurred('EVENT_NIGHT_1001_BOOK'), True)
	aiVoyages = [i for i in range(1, 7) if occurred('EVENT_SINDBAD_TREASURE_%d' % i)]
	bWreck = occurred('EVENT_SINDBAD_WRECK')
	t.note('voyages that went on: %s, wreck: %s' % (aiVoyages, bWreck))
	iCulture = pCity.getBuildingCommerceChange(eEpic, CommerceTypes.COMMERCE_CULTURE)
	if bWreck:
		iLast = max(aiVoyages)
		t.check('after the wreck: culture, the next voyage', (iCulture, occurred('EVENT_SINDBAD_VOYAGE_%d_DONE' % iLast)), (0, False))
	else:
		# The AI mostly waits for the sixth voyage, but there is chance in its choice
		iVow = len(aiVoyages) + 1
		t.check('without a wreck: a vow after voyage %d, culture' % iVow, (occurred('EVENT_SINDBAD_VOW_%d' % iVow), iCulture), (True, [1, 2, 3, 5, 7, 10, 14][iVow - 1]))


CIVS = [storyFinds, secretOfIron, bushidoAndKokudaka, astronomicalDiaries, hydraulicCity, ranks, themata, fiveEmperors, imperialEstates, countingCoup, treatyOfKadesh, hallOfWorthies,
	lakeCapital, greenIsland, corvee, sunKing, emancipation, godKingWorks, bloodAndIron, bankOfEngland, greatExhibition, newModelArmy, navigationActs, periplus, ibrahim, personalUnion, worldNotEnough, shoreOfDilmun, divineWind,
	lawOfWarAndPeace, goldenDonkey, newPairs, twelveLabors, cityOfFlowers, bloodBrothers, blackHills, steppeUnity, finestHour, cosmopolitanism, palaceStores, uniqueUnits,
	tributeShip, uniqueBuildings]
CASES = CASES + CIVS
