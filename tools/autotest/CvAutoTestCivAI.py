# Does the AI use the abilities of the real leaders by itself? Each case puts one of them, as an AI, where the ability would help, and waits
# for it (added by Trait Workshop). They are the list AIUSE, not in CASES: tools\run_autotest.ps1 -Cases AIUSE, after a change of the AI.
# The AI thinks of some of these only now and then, so a case can take many turns; one that fails with one seed can pass with another
# (-Seed 2). What the AI does on an ordinary map: run_autotest.ps1 -World and tools\ai_report.py. Not here, as the AI shall not use them: the
# loans of William III, and the cities of Dido on the land of others. Only in the branch with the real civilizations. Python 2.4, ASCII.


def know(iPlayer, x, y, iRange = 6):
	'The player has seen the map around this plot'
	for iX in range(x - iRange, x + iRange + 1):
		for iY in range(y - iRange, y + iRange + 1):
			pPlot = CyMap().plot(iX, iY)
			if pPlot and not pPlot.isNone():
				pPlot.setRevealed(gc.getPlayer(iPlayer).getTeam(), True, False, -1)


def until(t, szWhat, iTurns, function):
	'Ends turns until the function gives True, so many at most: a step of a case'
	iStart = gc.getGame().getGameTurn()
	while gc.getGame().getGameTurn() < iStart + iTurns and not function():
		for iSlices in t.runner.endTurns(1):
			yield iSlices
	t.check('%s, after %d turns' % (szWhat, gc.getGame().getGameTurn() - iStart), bool(function()), True)


def makeRich(pCity, iProduction):
	'A city that can build what the AI wants'
	pCity.setPopulation(6)
	pCity.setBuildingYieldChange(findType('BUILDINGCLASS_PALACE'), YieldTypes.YIELD_PRODUCTION, iProduction)


def cityOwner(x, y):
	pCity = CyMap().plot(x, y).getPlotCity()
	if pCity is None or pCity.isNone():
		return -1
	return pCity.getOwner()


def aiErasesReligion(t):
	'Nobunaga conquers a holy city: the AI erases the religion'
	join('LEADER_ODA_NOBUNAGA', 'CIVILIZATION_JAPAN', 18, 2)
	eReligion = findType('RELIGION_JUDAISM')
	pCity = cityToTake(INDIA, NEW, 14, 2)
	pCity.setHasReligion(eReligion, True, False, False)
	gc.getGame().setHolyCity(eReligion, pCity, False)
	gc.getPlayer(INDIA).getCapitalCity().setHasReligion(eReligion, True, False, False)
	iBefore = gc.getGame().countReligionLevels(eReligion)
	declareWar(NEW, INDIA)
	gc.getPlayer(NEW).acquireCity(CyMap().plot(14, 2).getPlotCity(), True, False)
	yield 0
	t.check('cities with the religion before and after the conquest', (iBefore, gc.getGame().countReligionLevels(eReligion)), (2, 0))


def aiHiresWar(t):
	'Dandolo pays Mansa Musa for a war with India, whom he does not like, and gets the first city'
	join('LEADER_DANDOLO', 'CIVILIZATION_VENICE', 18, 2)
	pPlayer = gc.getPlayer(NEW)
	(eIndia, eMansa) = [gc.getPlayer(iPlayer).getTeam() for iPlayer in (INDIA, MANSA)]
	for iPlayer in (INDIA, MANSA):
		gc.getPlayer(iPlayer).getCapitalCity().setCulture(iPlayer, 60000, True)		# the borders touch
	makeSea(range(12, 17), range(11, 14))
	gc.getPlayer(INDIA).initCity(15, 10)
	know(NEW, 15, 10, 1)
	know(NEW, 14, 7, 1)
	addAIUnits(MANSA, 'UNIT_MACEMAN', UnitAITypes.NO_UNITAI, 21, 7, 14)
	pPlayer.setGold(4000)
	pPlayer.AI_setAttitudeExtra(INDIA, -30)
	yield until(t, 'Mansa is at war with India', 80, lambda: teamOf(MANSA).isAtWar(eIndia))
	t.check('cities that still go to Dandolo', pPlayer.getHireWarCitiesLeft(eMansa, eIndia), 1)


def aiBuysCity(t):
	'Philip II of Macedon at war, his army in front of walls: his spies buy the city'
	join('LEADER_PHILIP_MACEDON', 'CIVILIZATION_GREECE', 18, 2)
	noOtherWars()
	eIndia = gc.getPlayer(INDIA).getTeam()
	pCity = gc.getPlayer(INDIA).initCity(14, 2)
	pCity.setPopulation(3)
	for szBuilding in ('BUILDING_WALLS', 'BUILDING_CASTLE'):
		pCity.setNumRealBuilding(findType(szBuilding), 1)
	addAIUnits(INDIA, 'UNIT_LONGBOWMAN', UnitAITypes.UNITAI_CITY_DEFENSE, 14, 2, 6)
	addAIUnits(INDIA, 'UNIT_MACHINE_GUN', UnitAITypes.UNITAI_CITY_DEFENSE, 14, 7, 6)
	addAIUnits(NEW, 'UNIT_CATAPULT', UnitAITypes.UNITAI_ATTACK_CITY, 17, 2, 6)
	addAIUnits(NEW, 'UNIT_SWORDSMAN', UnitAITypes.UNITAI_ATTACK_CITY, 17, 2, 14)
	addAIUnits(NEW, 'UNIT_SPY', UnitAITypes.UNITAI_SPY, 18, 2, 4)
	know(NEW, 14, 2, 1)
	declareWar(NEW, INDIA)
	pBeside = addUnit(NEW, 'UNIT_WARRIOR', 15, 2)		# the price with an army beside the city
	iCost = gc.getPlayer(NEW).getEspionageMissionCost(findType('ESPIONAGEMISSION_BUY_CITY'), INDIA, CyMap().plot(14, 2), -1)
	pBeside.kill(False, -1)
	teamOf(NEW).setEspionagePointsAgainstTeam(eIndia, 2 * iCost)
	yield until(t, 'the city belongs to Philip', 40, lambda: cityOwner(14, 2) == NEW)
	t.check('bought, not conquered', (INDIA, NEW, False, True) in t.aAcquired, True)


def aiBesiegesCity(t):
	'Ashurbanipal at war: his army closes the ring around a city that is too strong for an assault'
	join('LEADER_ASHURBANIPAL', 'CIVILIZATION_ASSYRIA', 18, 2)
	noOtherWars()
	gc.getPlayer(INDIA).initCity(14, 2).setPopulation(4)
	addAIUnits(INDIA, 'UNIT_INFANTRY', UnitAITypes.UNITAI_CITY_DEFENSE, 14, 2, 3)
	addAIUnits(INDIA, 'UNIT_INFANTRY', UnitAITypes.UNITAI_CITY_DEFENSE, 14, 7, 6)
	addAIUnits(NEW, 'UNIT_SWORDSMAN', UnitAITypes.UNITAI_ATTACK_CITY, 17, 2, 24)
	know(NEW, 14, 2, 1)
	declareWar(NEW, INDIA)
	yield until(t, 'the ring is closed', 40, lambda: CyMap().plot(14, 2).getPlotCity().getBesieger() == NEW)


def aiProvokesWar(t):
	'Bismarck has planned a war and marches: India declares it'
	join('LEADER_BISMARCK', 'CIVILIZATION_GERMANY', 18, 2)
	(eGermany, eIndia) = [gc.getPlayer(iPlayer).getTeam() for iPlayer in (NEW, INDIA)]
	gc.getPlayer(INDIA).initCity(14, 2)
	addUnit(INDIA, 'UNIT_WARRIOR', 14, 2)
	addAIUnits(NEW, 'UNIT_SWORDSMAN', UnitAITypes.UNITAI_ATTACK_CITY, 18, 2, 14)
	know(NEW, 14, 2, 1)
	know(NEW, 14, 7, 1)
	gc.getPlayer(NEW).AI_setAttitudeExtra(INDIA, -30)
	teamOf(NEW).AI_setWarPlan(eIndia, WarPlanTypes.WARPLAN_LIMITED)
	yield until(t, 'Germany and India are at war', 40, lambda: teamOf(NEW).isAtWar(eIndia))
	t.check('declared by India, by Germany', (bool(teamOf(INDIA).isWarDeclaredOn(eGermany)), bool(teamOf(NEW).isWarDeclaredOn(eIndia))), (True, False))


def aiStopsWorld(t):
	'Medb at war makes the project that stops the world'
	pCity = join('LEADER_MEDB', 'CIVILIZATION_CELT', 18, 2)
	noOtherWars()
	makeRich(pCity, 40)
	giveTech(NEW, 'TECH_MYSTICISM')
	giveTech(NEW, 'TECH_POLYTHEISM')
	declareWar(NEW, INDIA)
	eProject = findType('PROJECT_CURSE_OF_MACHA')
	yield until(t, 'the curse of Macha', 60, lambda: gc.getGame().getProjectCreatedCount(eProject) > 0)


def aiHoldsExhibition(t):
	'Victoria makes the project of the Great Exhibition'
	pCity = join('LEADER_VICTORIA', 'CIVILIZATION_ENGLAND', 18, 2)
	noOtherWars()
	makeRich(pCity, 100)
	giveTech(NEW, 'TECH_STEAM_POWER')
	eProject = findType('PROJECT_CRYSTAL_PALACE')
	yield until(t, 'the Great Exhibition', 60, lambda: gc.getGame().getProjectCreatedCount(eProject) > 0)


def aiSendsIbrahim(t):
	'Suleiman: Ibrahim stays where his titles are worth something: at home as a pasha, in the capital of another AI with the title for it'
	pCity = join('LEADER_SULEIMAN', 'CIVILIZATION_OTTOMAN', 18, 2)
	pPlayer = gc.getPlayer(NEW)
	noOtherWars()
	giveTech(NEW, 'TECH_CIVIL_SERVICE')
	for iPlayer in (INDIA, MANSA):
		know(NEW, gc.getPlayer(iPlayer).getCapitalCity().getX(), gc.getPlayer(iPlayer).getCapitalCity().getY())
		gc.getPlayer(iPlayer).AI_setAttitudeExtra(NEW, -6)
	eUnit = findType('UNIT_IBRAHIM')
	def him():
		(pUnit, iIter) = pPlayer.firstUnit(False)
		while pUnit:
			if pUnit.getUnitType() == eUnit:
				return pUnit
			(pUnit, iIter) = pPlayer.nextUnit(iIter, False)
		return None
	def owner():
		return cityOwner(him().getX(), him().getY())
	him().changeExperience(2, -1, False, False, False)
	yield 2
	t.check('his first title, and where he is', ([gc.getPromotionInfo(i).getType() for i in range(gc.getNumPromotionInfos()) if him().isHasPromotion(i) and gc.getPromotionInfo(i).getNumPresences() > 0] != [], owner()), (True, NEW))
	him().setHasPromotion(findType('PROMOTION_IBRAHIM_GATEKEEPER'), True)
	yield until(t, 'he is in the capital of another civilization', 15, lambda: owner() in (INDIA, MANSA))
	iOwner = owner()
	yield until(t, 'and it likes Suleiman more', 15, lambda: gc.getPlayer(INDIA).getPresenceAttitude(NEW) + gc.getPlayer(MANSA).getPresenceAttitude(NEW) > 0)


def aiAdoptsHeir(t):
	'Nerva adopts Trajan'
	pCity = join('LEADER_NERVA', 'CIVILIZATION_ROME', 18, 2)
	noOtherWars()
	makeRich(pCity, 40)
	for szTech in ('TECH_MYSTICISM', 'TECH_MASONRY', 'TECH_BRONZE_WORKING', 'TECH_IRON_WORKING', 'TECH_WRITING', 'TECH_ALPHABET', 'TECH_MATHEMATICS'):
		giveTech(NEW, szTech)
	yield until(t, 'the leader is Trajan', 60, lambda: gc.getLeaderHeadInfo(gc.getPlayer(NEW).getLeaderType()).getType() == 'LEADER_TRAJAN')


def aiMakesLaws(t):
	'Grotius builds the Peace Palace, and his congress makes a law'
	pCity = join('LEADER_GROTIUS', 'CIVILIZATION_NETHERLANDS', 18, 2)
	noOtherWars()
	makeRich(pCity, 60)
	ePalace = findType('BUILDINGCLASS_PEACE_PALACE')
	yield until(t, 'the Peace Palace', 60, lambda: gc.getGame().getBuildingClassCreatedCount(ePalace) > 0)
	yield until(t, 'a law', 60, lambda: len(lawsInForce()) > 0)
	t.note('laws in force: %s' % lawsInForce())


def aiEnfeoffs(t):
	'The Duke of Zhou gives cities that cost more than they bring to a vassal of his own'
	join('LEADER_DUKE_OF_ZHOU', 'CIVILIZATION_CHINA', 1, 1)
	noOtherWars()
	for (x, y) in ((25, 1), (25, 12), (10, 12), (10, 2), (1, 12), (18, 1), (18, 12)):
		gc.getPlayer(NEW).initCity(x, y)
	yield until(t, 'a vassal of its own', 60, lambda: gc.getPlayer(NEW).getNumColonies() > 0)


def aiBuildsChinampas(t):
	'The workers of Itzcoatl build chinampas on the lakes of the capital'
	aLakes = [(19, 2), (19, 3), (17, 1), (17, 3)]
	for (x, y) in aLakes:
		CyMap().plot(x, y).setPlotType(PlotTypes.PLOT_OCEAN, True, True)
	join('LEADER_ITZCOATL', 'CIVILIZATION_AZTEC', 18, 2).setPopulation(5)
	giveTech(NEW, 'TECH_CONSTRUCTION')
	addAIUnits(NEW, 'UNIT_AZTEC_MACEHUALLI', UnitAITypes.UNITAI_WORKER, 18, 2, 3)
	addAIUnits(NEW, 'UNIT_ARCHER', UnitAITypes.UNITAI_CITY_DEFENSE, 18, 2, 2)
	yield until(t, 'chinampas on all %d lakes' % len(aLakes), 30, lambda: countImprovements(NEW, 'IMPROVEMENT_CHINAMPA') == len(aLakes))


def aiFarmsRivers(t):
	'The workers of Gilgamesh improve the plots with a river on 3 edges, which his trait makes rich'
	aPlots = [(19, 1), (19, 2), (19, 3), (17, 1), (17, 3), (18, 4)]
	for x in range(16, 21):
		for y in range(0, 5):
			pPlot = CyMap().plot(x, y)
			pPlot.setBonusType(-1)
			pPlot.setNOfRiver(True, CardinalDirectionTypes.CARDINALDIRECTION_EAST)
			if x in (17, 18, 19):
				pPlot.setWOfRiver(x != 18 or y == 4, CardinalDirectionTypes.CARDINALDIRECTION_SOUTH)
	for (x, y) in aPlots:
		CyMap().plot(x, y).setFeatureType(-1, -1)
		CyMap().plot(x, y).setPlotType(PlotTypes.PLOT_LAND, True, True)
		CyMap().plot(x, y).setTerrainType(findType('TERRAIN_GRASS'), True, True)
	join('LEADER_GILGAMESH', 'CIVILIZATION_SUMERIA', 18, 2).setPopulation(6)
	for szTech in ('TECH_MINING', 'TECH_POTTERY', 'TECH_AGRICULTURE'):
		giveTech(NEW, szTech)
	addAIUnits(NEW, 'UNIT_WORKER', UnitAITypes.UNITAI_WORKER, 18, 2, 3)
	addAIUnits(NEW, 'UNIT_ARCHER', UnitAITypes.UNITAI_CITY_DEFENSE, 18, 2, 3)
	t.check('edges with a river', [CyMap().plot(x, y).getRiverEdgeCount() for (x, y) in aPlots], [3] * len(aPlots))
	yield until(t, 'an improvement on every one', 40, lambda: -1 not in [CyMap().plot(x, y).getImprovementType() for (x, y) in aPlots])


def aiSettlesOcean(t):
	'Maui on a small island, with a settler on a ship: a city in the ocean, where the fish are'
	aIsland = [(18, 12), (19, 12), (18, 13), (19, 13)]
	aSea = [(x, y) for x in range(10, 26) for y in range(8, 14) if (x, y) not in aIsland]
	for (x, y) in aSea:
		CyMap().plot(x, y).setPlotType(PlotTypes.PLOT_OCEAN, True, True)
	for (x, y) in ((12, 10), (14, 10), (13, 12), (15, 12)):
		CyMap().plot(x, y).setBonusType(findType('BONUS_FISH'))
	join('LEADER_MAUI', 'CIVILIZATION_HAWAII', 18, 12)
	noOtherWars()
	giveTech(NEW, 'TECH_SAILING')
	know(NEW, 18, 12, 9)
	addAIUnits(NEW, 'UNIT_ARCHER', UnitAITypes.UNITAI_CITY_DEFENSE, 18, 12, 2)
	(pShip, ) = addAIUnits(NEW, 'UNIT_HAWAII_DOUBLE_CANOE', UnitAITypes.UNITAI_SETTLER_SEA, 18, 12)
	(pSettler, ) = addAIUnits(NEW, 'UNIT_SETTLER', UnitAITypes.UNITAI_SETTLE, 18, 12)
	pSettler.setTransportUnit(pShip)
	yield until(t, 'a city in the ocean', 20, lambda: [xy for xy in getCities(NEW) if xy in aSea])


def aiSettlesTundra(t):
	'Erik the Red wants more of a place in the north than Ragnar, who has not his trait, and founds a city'
	aLand = [(x, y) for x in range(26) for y in range(3) if CyMap().plot(x, y).getOwner() < 0 and abs(x - 18) > 2]
	(eTundra, eSnow) = (findType('TERRAIN_TUNDRA'), findType('TERRAIN_SNOW'))
	for (x, y) in aLand:
		CyMap().plot(x, y).setTerrainType([eTundra, eSnow][(x + y) % 2], True, True)
	join('LEADER_RAGNAR', 'CIVILIZATION_VIKING', 18, 2)
	for (x, y) in aLand:
		know(NEW, x, y, 0)
	def best():
		return max([gc.getPlayer(NEW).AI_foundValue(x, y, -1, False) for (x, y) in aLand])
	iRagnar = best()
	changeLeader('LEADER_ERIK_THE_RED')
	iErik = best()
	t.note('the best place there: %d for Ragnar, %d for Erik' % (iRagnar, iErik))
	t.check('worth more to Erik', iErik > iRagnar, True)
	addAIUnits(NEW, 'UNIT_SETTLER', UnitAITypes.UNITAI_SETTLE, 18, 2)
	addAIUnits(NEW, 'UNIT_ARCHER', UnitAITypes.UNITAI_CITY_DEFENSE, 18, 2, 3)
	yield until(t, 'a city there', 30, lambda: [xy for xy in getCities(NEW) if xy in aLand])


def aiSeeksTimeZones(t):
	'To Philip II a good place in a time zone without a city of his is worth more than to Isabella, who has not his trait'
	join('LEADER_ISABELLA', 'CIVILIZATION_SPAIN', 18, 2)
	know(NEW, 13, 7, 14)
	aPlaces = [(x, y) for x in range(26) for y in range(14) if gc.getPlayer(NEW).canFound(x, y)]
	def values():
		return [gc.getPlayer(NEW).AI_foundValue(x, y, -1, False) for (x, y) in aPlaces]
	aIsabella = values()
	changeLeader('LEADER_PHILIP_II')
	aPhilip = values()
	aiMore = [aPhilip[i] - aIsabella[i] for i in range(len(aPlaces)) if aIsabella[i] > 0
		and not gc.getPlayer(NEW).isCityTimeZone(gc.getPlayer(NEW).getTimeZone(aPlaces[i][0]))]
	t.note('%d places in new zones: %d to %d more' % (len(aiMore), min(aiMore), max(aiMore)))
	t.check('none is worth less, some are worth more', (min(aiMore) >= 0, max(aiMore) > 0), (True, True))
	yield 0


AIUSE = [aiErasesReligion, aiHiresWar, aiBuysCity, aiBesiegesCity, aiProvokesWar, aiStopsWorld, aiHoldsExhibition, aiSendsIbrahim, aiAdoptsHeir, aiMakesLaws, aiEnfeoffs,
	aiBuildsChinampas, aiFarmsRivers, aiSettlesOcean, aiSettlesTundra, aiSeeksTimeZones]
