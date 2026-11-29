# ct.py (added by this mod): short commands for the Python console (Shift + ~ with CheatCode = chipotle) to test the mod.
# Test only, left out of the release. In the console: import ct, then ct.ls(), ct.war(2) and so on. "me" is the active team.
# The console does not print the values of expressions, so the results go to the message area of the screen
#
#   ct.ls()          the alive players: player, team, civilization, at war with me, vassal / former master flags
#   ct.war(t)        team t declares war on me
#   ct.dow(t)        I declare war on team t
#   ct.peace(t)      peace between me and team t
#   ct.free(t)       team t becomes my former master (I become its vassal, then the vassal state ends)
#   ct.bonus(s)      the plots of bonus type s on the whole map (default BONUS_FAMOUS_HORSE): count, x, y, owner, terrain.
#                    Also written to PythonDbg.log (LoggingEnabled = 1 in CivilizationIV.ini)
#   ct.gp(p)         great people of player p (default: every alive player): the settled ones in each city (free
#                    specialists from joining) and the units that can settle (GreatPeoples), with their unit AI and
#                    plot. Also written to PythonDbg.log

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


def bonus(szType = 'BONUS_FAMOUS_HORSE'):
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
