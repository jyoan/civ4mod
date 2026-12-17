# ct.py (added by Trait Workshop): short commands for the Python console (Shift + ~ with CheatCode = chipotle) to test the mod.
# Test only, left out of the release. In the console: import ct, then ct.ls(), ct.war(2) and so on. "me" is the active team.
# The console does not print the values of expressions, so the results go to the message area of the screen
#
#   ct.ls()          the alive players: player, team, civilization, at war with me, vassal / former master flags
#   ct.war(t)        team t declares war on me
#   ct.dow(t)        I declare war on team t
#   ct.peace(t)      peace between me and team t
#   ct.free(t)       team t becomes my former master (I become its vassal, then the vassal state ends)
#   ct.bonus(s)      the plots of bonus type s on the whole map (no default; BONUS_FAMOUS_HORSE on civ-design): count, x, y, owner, terrain.
#                    Also written to PythonDbg.log (LoggingEnabled = 1 in CivilizationIV.ini)
#   ct.gp(p)         great people of player p (default: every alive player): the settled ones in each city (free
#                    specialists from joining) and the units that can settle (GreatPeoples), with their unit AI and
#                    plot. Also written to PythonDbg.log
#   ct.give(p, s, n) n units of type s (default UNITCLASS_WORKER of the civilization of p) in the capital of player p
#   ct.workers(p)    workers (units of UNITCLASS_WORKER) and cities of player p (default: every alive player)
#   ct.indep()       FoundingOverlord: each player with a master of its trait, the state (1 vassal, 2 war, 3 over), its
#                    power and the master's (both without vassals) and whether its team prepares a total war
#   ct.tech(p, s)    player p gets tech s (default TECH_ENGINEERING) for its team
#   ct.untech(p, s)  player p loses tech s (default TECH_TEST_DIPLOMACY) for its team, to test the abilities that unlock trades
#   ct.digs(p)       units digging a river edge (BuildInfo RiverEdge) for player p (default: every alive player): plot,
#                    build, progress / time and turns left
#   ct.corp(s)       corporation s (no default; CORPORATION_VOC on civ-design): founded turn, headquarters, for each player the cities with it
#                    (coastal ones in brackets) and its executives with unit AI and plot
#   ct.ships(p)      ships of player p (default: every alive player) on land plots (a river with bRiverNavigation, a fort or
#                    city with bInlandCanals): unit, unit AI, plot, what is there
#   ct.traits(p)     traits of player p (default: the active player): for each trait it has, hasBaseTrait and the free
#                    count
#   ct.trait(s, n, p) changeFreeTraitCount(trait s, n) for player p (default n 1, the active player), then ct.traits(p)

from CvPythonExtensions import *

gc = CyGlobalContext()


def me():
	return gc.getGame().getActiveTeam()


def show(szText):
	for szLine in szText.split('\n'):
		CyInterface().addImmediateMessage(szLine, "")


def ls():
	eMe = me()
	pMyTeam = gc.getTeam(eMe)
	lRows = []
	for iPlayer in range(gc.getMAX_CIV_PLAYERS()):
		pPlayer = gc.getPlayer(iPlayer)
		if not pPlayer.isAlive():
			continue
		eTeam = pPlayer.getTeam()
		szFlags = ''
		if eTeam == eMe:
			szFlags = ' (me)'
		else:
			if pMyTeam.isAtWar(eTeam):
				szFlags += ' WAR'
				if gc.getTeam(eTeam).isWarDeclaredOn(eMe):
					szFlags += '(they declared)'
				elif pMyTeam.isWarDeclaredOn(eTeam):
					szFlags += '(I declared)'
			if pMyTeam.isVassal(eTeam):
				szFlags += ' MY_MASTER'
			if pMyTeam.isFormerMaster(eTeam):
				szFlags += ' MY_FORMER_MASTER'
			if gc.getTeam(eTeam).isVassal(eMe):
				szFlags += ' MY_VASSAL'
		lRows.append('player %d team %d %s%s' % (iPlayer, eTeam, gc.getCivilizationInfo(pPlayer.getCivilizationType()).getType(), szFlags))
	show('\n'.join(lRows))


def war(eTeam):
	gc.getTeam(eTeam).declareWar(me(), True, -1)
	ls()


def dow(eTeam):
	gc.getTeam(me()).declareWar(eTeam, True, -1)
	ls()


def peace(eTeam):
	gc.getTeam(me()).makePeace(eTeam)
	ls()


# The default is a civ-design name, so check_refs reports it on master
# def bonus(szType = 'BONUS_FAMOUS_HORSE'):
def bonus(szType):
	eBonus = gc.getInfoTypeForString(szType)
	if eBonus < 0:
		show('ct.bonus: unknown type %s' % szType)
		return
	pMap = CyMap()
	kBonus = gc.getBonusInfo(eBonus)
	lRows = []
	iCandidates = 0
	for iPlot in range(pMap.numPlots()):
		pPlot = pMap.plotByIndex(iPlot)
		if pPlot.canHaveBonus(eBonus, False):
			iCandidates += 1
		if pPlot.getBonusType(-1) == eBonus:
			szOwner = 'none'
			if pPlot.isOwned():
				szOwner = gc.getCivilizationInfo(gc.getPlayer(pPlot.getOwner()).getCivilizationType()).getType()
			lRows.append('  (%d, %d) area %d owner %s %s' % (pPlot.getX(), pPlot.getY(), pPlot.getArea(), szOwner, gc.getTerrainInfo(pPlot.getTerrainType()).getType()))
	szText = '%s: %d on the map (turn %d, map %d x %d)' % (szType, len(lRows), gc.getGame().getGameTurn(), pMap.getGridWidth(), pMap.getGridHeight())
	# The count of CvMapGenerator::calculateNumBonusesToAdd from the plots that can have it now (iPlayer left out: the
	# players are not alive when the map is made). Fewer on the map: canPlaceBonusAt (no other bonus adjacent, iUnique ...)
	if kBonus.getTilesPer() > 0:
		iBaseMin = kBonus.getConstAppearance()
		iBaseMax = iBaseMin + max(0, kBonus.getRandAppearance1() - 1) + max(0, kBonus.getRandAppearance2() - 1) + max(0, kBonus.getRandAppearance3() - 1) + max(0, kBonus.getRandAppearance4() - 1)
		iTiles = iCandidates / kBonus.getTilesPer()
		szText += '\n  candidate plots now %d, iTilesPer %d: count by the formula %d - %d' % (iCandidates, kBonus.getTilesPer(), max(1, iBaseMin * iTiles / 100), max(1, iBaseMax * iTiles / 100))
	if lRows:
		szText += '\n' + '\n'.join(lRows)
	show(szText)
	print(szText)


def gp(ePlayer = -1):
	lRows = ['great people, turn %d' % gc.getGame().getGameTurn()]
	for iPlayer in range(gc.getMAX_CIV_PLAYERS()):
		pPlayer = gc.getPlayer(iPlayer)
		if not pPlayer.isAlive() or (ePlayer >= 0 and iPlayer != ePlayer):
			continue
		lRows.append('player %d %s' % (iPlayer, gc.getCivilizationInfo(pPlayer.getCivilizationType()).getType()))
		(pCity, iter) = pPlayer.firstCity(False)
		while pCity:
			lSettled = []
			for iSpecialist in range(gc.getNumSpecialistInfos()):
				iCount = pCity.getFreeSpecialistCount(iSpecialist)
				if iCount > 0:
					lSettled.append('%s x%d' % (gc.getSpecialistInfo(iSpecialist).getType(), iCount))
			if lSettled:
				lRows.append('  city %s: %s' % (pCity.getName(), ', '.join(lSettled)))
			(pCity, iter) = pPlayer.nextCity(iter, False)
		(pUnit, iter) = pPlayer.firstUnit(False)
		while pUnit:
			kUnit = gc.getUnitInfo(pUnit.getUnitType())
			for iSpecialist in range(gc.getNumSpecialistInfos()):
				if kUnit.getGreatPeoples(iSpecialist):
					lRows.append('  unit %s AI %d at (%d, %d)' % (kUnit.getType(), pUnit.getUnitAIType(), pUnit.getX(), pUnit.getY()))
					break
			(pUnit, iter) = pPlayer.nextUnit(iter, False)
	szText = '\n'.join(lRows)
	show(szText)
	print(szText)


def free(eTeam):
	pMyTeam = gc.getTeam(me())
	pMyTeam.setVassal(eTeam, True, False)
	pMyTeam.setVassal(eTeam, False, False)
	ls()

def civUnit(ePlayer, szClass):
	eClass = gc.getInfoTypeForString(szClass)
	return gc.getCivilizationInfo(gc.getPlayer(ePlayer).getCivilizationType()).getCivilizationUnits(eClass)


def give(ePlayer, szType = '', iNum = 1):
	pPlayer = gc.getPlayer(ePlayer)
	pCity = pPlayer.getCapitalCity()
	if pCity is None or pCity.isNone():
		show('ct.give: player %d has no capital' % ePlayer)
		return
	if szType:
		eUnit = gc.getInfoTypeForString(szType)
	else:
		eUnit = civUnit(ePlayer, 'UNITCLASS_WORKER')
	if eUnit < 0:
		show('ct.give: unknown unit %s' % szType)
		return
	for i in range(iNum):
		pPlayer.initUnit(eUnit, pCity.getX(), pCity.getY(), UnitAITypes.NO_UNITAI, DirectionTypes.DIRECTION_SOUTH)
	show('ct.give: %d %s to player %d in %s' % (iNum, gc.getUnitInfo(eUnit).getType(), ePlayer, pCity.getName()))


def workers(ePlayer = -1):
	eClass = gc.getInfoTypeForString('UNITCLASS_WORKER')
	lRows = ['workers, turn %d' % gc.getGame().getGameTurn()]
	for iPlayer in range(gc.getMAX_CIV_PLAYERS()):
		pPlayer = gc.getPlayer(iPlayer)
		if not pPlayer.isAlive() or (ePlayer >= 0 and iPlayer != ePlayer):
			continue
		lRows.append('player %d %s: workers %d, cities %d' % (iPlayer, gc.getCivilizationInfo(pPlayer.getCivilizationType()).getType(), pPlayer.getUnitClassCount(eClass), pPlayer.getNumCities()))
	szText = '\n'.join(lRows)
	show(szText)
	print(szText)


def indep():
	lRows = ['independence, turn %d' % gc.getGame().getGameTurn()]
	for iPlayer in range(gc.getMAX_CIV_PLAYERS()):
		pPlayer = gc.getPlayer(iPlayer)
		if not pPlayer.isAlive() or pPlayer.getFoundingOverlord() < 0:
			continue
		pMaster = gc.getPlayer(pPlayer.getFoundingOverlord())
		pTeam = gc.getTeam(pPlayer.getTeam())
		szPlan = ''
		if pTeam.getWarPlanCount(WarPlanTypes.WARPLAN_PREPARING_TOTAL, True) > 0:
			szPlan = ', preparing a total war'
		lRows.append('player %d %s: state %d, power %d, master %d power %d, may declare %s%s' % (iPlayer, gc.getCivilizationInfo(pPlayer.getCivilizationType()).getType(), pPlayer.getIndependenceState(), pTeam.getPower(False), pPlayer.getFoundingOverlord(), gc.getTeam(pMaster.getTeam()).getPower(False), str(pPlayer.canDeclareIndependenceWar()), szPlan))
	szText = '\n'.join(lRows)
	show(szText)
	print(szText)

def tech(ePlayer, szType = 'TECH_ENGINEERING'):
	eTech = gc.getInfoTypeForString(szType)
	if eTech < 0:
		show('ct.tech: unknown tech %s' % szType)
		return
	gc.getTeam(gc.getPlayer(ePlayer).getTeam()).setHasTech(eTech, True, ePlayer, False, False)
	show('ct.tech: %s to player %d' % (szType, ePlayer))


def untech(ePlayer, szType = 'TECH_TEST_DIPLOMACY'):
	eTech = gc.getInfoTypeForString(szType)
	if eTech < 0:
		show('ct.untech: unknown tech %s' % szType)
		return
	gc.getTeam(gc.getPlayer(ePlayer).getTeam()).setHasTech(eTech, False, ePlayer, False, False)
	show('ct.untech: %s from player %d' % (szType, ePlayer))

def digs(ePlayer = -1):
	lRows = ['river digs, turn %d' % gc.getGame().getGameTurn()]
	for iPlayer in range(gc.getMAX_CIV_PLAYERS()):
		pPlayer = gc.getPlayer(iPlayer)
		if not pPlayer.isAlive() or (ePlayer >= 0 and iPlayer != ePlayer):
			continue
		(pUnit, iter) = pPlayer.firstUnit(False)
		while pUnit:
			eBuild = pUnit.getBuildType()
			if eBuild >= 0 and gc.getBuildInfo(eBuild).getRiverEdge() >= 0:
				pPlot = pUnit.plot()
				lRows.append('player %d unit %s at (%d, %d) %s %d / %d, turns left %d' % (iPlayer, gc.getUnitInfo(pUnit.getUnitType()).getType(), pPlot.getX(), pPlot.getY(), gc.getBuildInfo(eBuild).getType(), pPlot.getBuildProgress(eBuild), pPlot.getBuildTime(eBuild), pPlot.getBuildTurnsLeft(eBuild, 0, 0)))
			(pUnit, iter) = pPlayer.nextUnit(iter, False)
	szText = '\n'.join(lRows)
	show(szText)
	print(szText)

# The default is a civ-design name, so check_refs reports it on master
# def corp(szType = 'CORPORATION_VOC'):
def corp(szType):
	eCorp = gc.getInfoTypeForString(szType)
	if eCorp < 0:
		show('ct.corp: unknown corporation %s' % szType)
		return
	pGame = gc.getGame()
	lRows = ['%s, turn %d: founded turn %d, in game %s' % (szType, pGame.getGameTurn(), pGame.getCorporationGameTurnFounded(eCorp), str(pGame.isCorporationInGame(eCorp)))]
	pHQ = pGame.getHeadquarters(eCorp)
	if not pHQ.isNone():
		lRows.append('  headquarters %s (player %d)' % (pHQ.getName(), pHQ.getOwner()))
	for iPlayer in range(gc.getMAX_CIV_PLAYERS()):
		pPlayer = gc.getPlayer(iPlayer)
		if not pPlayer.isAlive():
			continue
		iHave = 0
		iCoastalHave = 0
		iCoastal = 0
		(pCity, iter) = pPlayer.firstCity(False)
		while pCity:
			bCoastal = pCity.isCoastal(gc.getMIN_WATER_SIZE_FOR_OCEAN())
			if bCoastal:
				iCoastal += 1
			if pCity.isHasCorporation(eCorp):
				iHave += 1
				if bCoastal:
					iCoastalHave += 1
			(pCity, iter) = pPlayer.nextCity(iter, False)
		lUnits = []
		(pUnit, iter) = pPlayer.firstUnit(False)
		while pUnit:
			if gc.getUnitInfo(pUnit.getUnitType()).getCorporationSpreads(eCorp) > 0:
				lUnits.append('%s AI %d at (%d, %d)' % (gc.getUnitInfo(pUnit.getUnitType()).getType(), pUnit.getUnitAIType(), pUnit.getX(), pUnit.getY()))
			(pUnit, iter) = pPlayer.nextUnit(iter, False)
		if iHave > 0 or lUnits:
			lRows.append('  player %d %s: cities %d / %d (coastal %d / %d), executives %d' % (iPlayer, gc.getCivilizationInfo(pPlayer.getCivilizationType()).getType(), iHave, pPlayer.getNumCities(), iCoastalHave, iCoastal, len(lUnits)))
			for szUnit in lUnits:
				lRows.append('    ' + szUnit)
	szText = '\n'.join(lRows)
	show(szText)
	print(szText)

def ships(ePlayer = -1):
	lRows = ['ships on land, turn %d' % gc.getGame().getGameTurn()]
	for iPlayer in range(gc.getMAX_CIV_PLAYERS()):
		pPlayer = gc.getPlayer(iPlayer)
		if not pPlayer.isAlive() or (ePlayer >= 0 and iPlayer != ePlayer):
			continue
		(pUnit, iter) = pPlayer.firstUnit(False)
		while pUnit:
			pPlot = pUnit.plot()
			if pUnit.getDomainType() == DomainTypes.DOMAIN_SEA and not pPlot.isWater():
				szWhat = 'land'
				if pPlot.isCity():
					szWhat = 'city'
					if not pPlot.isCoastalLand():
						szWhat = 'inland city'
				elif pPlot.getImprovementType() >= 0 and gc.getImprovementInfo(pPlot.getImprovementType()).isActsAsCity():
					szWhat = 'fort'
					if not pPlot.isCoastalLand():
						szWhat = 'inland fort'
				elif pPlot.isRiver():
					szWhat = 'river'
				lRows.append('player %d %s AI %d at (%d, %d) %s, owner %d' % (iPlayer, gc.getUnitInfo(pUnit.getUnitType()).getType(), pUnit.getUnitAIType(), pPlot.getX(), pPlot.getY(), szWhat, pPlot.getOwner()))
			(pUnit, iter) = pPlayer.nextUnit(iter, False)
	szText = '\n'.join(lRows)
	show(szText)
	print(szText)


def traits(ePlayer = -1):
	if ePlayer < 0:
		ePlayer = gc.getGame().getActivePlayer()
	pPlayer = gc.getPlayer(ePlayer)
	lOptions = []
	for szOption in ('GAMEOPTION_NO_CIV_TRAITS', 'GAMEOPTION_NO_LEADER_TRAITS'):
		if gc.getGame().isOption(gc.getInfoTypeForString(szOption)):
			lOptions.append(szOption)
	lRows = ['traits of player %d, options: %s' % (ePlayer, ', '.join(lOptions))]
	for eTrait in range(gc.getNumTraitInfos()):
		if pPlayer.hasTrait(eTrait):
			lRows.append('%s: base %d, free %d' % (gc.getTraitInfo(eTrait).getType(), pPlayer.hasBaseTrait(eTrait), pPlayer.getFreeTraitCount(eTrait)))
	szText = '\n'.join(lRows)
	show(szText)
	print(szText)

def trait(szType, iChange = 1, ePlayer = -1):
	eTrait = gc.getInfoTypeForString(szType)
	if eTrait < 0:
		show('ct.trait: unknown trait %s' % szType)
		return
	if ePlayer < 0:
		ePlayer = gc.getGame().getActivePlayer()
	gc.getPlayer(ePlayer).changeFreeTraitCount(eTrait, iChange)
	traits(ePlayer)
