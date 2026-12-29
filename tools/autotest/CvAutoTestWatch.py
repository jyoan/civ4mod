# What every player does in the game of the AI alone (added by Trait Workshop): counts the events, the deals, the traits, the civics and the
# states of the mechanisms of the mod, to see whether the AI uses them. CvAutoTest.py runs this file with the cases and uses the Watcher in
# aiGame. Python 2.4, ASCII.
#
# The files, in the folder of the log, are written again every 10 turns, so they are there after a crash too:
#   AutoTest_aiuse.tsv      player, kind, what, number, first turn, last turn. Player -1 is the world. tools\ai_report.py prints it by leader
#   AutoTest_history.tsv    turn, player, text: the history of the game (wars, wonders, religions, cities), in the language of the game

import os
import sys
from CvPythonExtensions import *
import CvAutoTestConfig

gc = CyGlobalContext()

LOOK_TURNS = 2			# the states are looked at every second turn: "turns of" counts these looks
WRITE_TURNS = 10


def typeOf(getInfo, iIndex):
	if iIndex < 0:
		return 'NONE'
	return getInfo(iIndex).getType()


def allUnits(pPlayer):
	(pUnit, iIter) = pPlayer.firstUnit(False)
	while pUnit:
		yield pUnit
		(pUnit, iIter) = pPlayer.nextUnit(iIter, False)


def allCities(pPlayer):
	(pCity, iIter) = pPlayer.firstCity(False)
	while pCity:
		yield pCity
		(pCity, iIter) = pPlayer.nextCity(iIter, False)


def livingPlayers():
	return [gc.getPlayer(i) for i in range(gc.getMAX_CIV_PLAYERS()) if gc.getPlayer(i).isAlive()]


class Watcher:
	def __init__(self, manager):
		self.manager = manager
		self.counts = {}		# (player, kind, what): [number, first turn, last turn]
		self.seen = {}			# what a player had at the last look
		self.deals = {}
		self.owners = {}
		self.trades = {}		# the numbers of the kinds of trades
		for szName in dir(TradeableItems):
			if szName.startswith('TRADE_'):
				self.trades[int(getattr(TradeableItems, szName))] = szName
		self.plots = {}			# (x, y): the terrain, and whether it was water, at the start
		for i in range(CyMap().numPlots()):
			pPlot = CyMap().plotByIndex(i)
			self.plots[pPlot.getX(), pPlot.getY()] = (pPlot.getTerrainType(), pPlot.isWater())

	def start(self):
		'From now on the events come here first, and then to the event manager'
		self.stop()
		handle = self.manager.handleEvent
		def handleEvent(argsList):
			self.seeEvent(argsList[0], argsList[1:-6])
			return handle(argsList)
		self.manager.handleEvent = handleEvent

	def stop(self):
		if 'handleEvent' in self.manager.__dict__:
			del self.manager.handleEvent

	def count(self, iPlayer, szKind, szWhat = '', iNumber = 1):
		iTurn = gc.getGame().getGameTurn()
		entry = self.counts.setdefault((iPlayer, szKind, szWhat), [0, iTurn, iTurn])
		entry[0] += iNumber
		entry[2] = iTurn

	def seeEvent(self, szEvent, a):
		'An event of the game with its arguments'
		see = getattr(self, 'see_' + szEvent, None)
		if see:
			try:
				see(a)
			except:
				self.count(-1, 'error of the watcher', '%s: %s' % (szEvent, sys.exc_info()[1]))

	def see_unitBuilt(self, a):
		self.count(a[1].getOwner(), 'unit', typeOf(gc.getUnitInfo, a[1].getUnitType()))

	def see_buildingBuilt(self, a):
		self.count(a[0].getOwner(), 'building', typeOf(gc.getBuildingInfo, a[1]))

	def see_projectBuilt(self, a):
		self.count(a[0].getOwner(), 'project', typeOf(gc.getProjectInfo, a[1]))

	def see_improvementBuilt(self, a):
		self.count(CyMap().plot(a[1], a[2]).getOwner(), 'improvement', typeOf(gc.getImprovementInfo, a[0]))

	def see_unitPromoted(self, a):
		self.count(a[0].getOwner(), 'promotion', typeOf(gc.getPromotionInfo, a[1]))

	def see_combatResult(self, a):
		self.count(a[0].getOwner(), 'fight won', typeOf(gc.getUnitInfo, a[0].getUnitType()))
		self.count(a[1].getOwner(), 'fight lost', typeOf(gc.getUnitInfo, a[1].getUnitType()))

	def see_greatPersonBorn(self, a):
		self.count(a[1], 'great person', typeOf(gc.getUnitInfo, a[0].getUnitType()))

	def see_goldenAge(self, a):
		self.count(a[0], 'golden age')

	def see_cityBuilt(self, a):
		(x, y) = (a[0].getX(), a[0].getY())
		szWhere = 'founded'
		iBefore = self.owners.get((x, y), -1)
		if iBefore >= 0 and iBefore != a[0].getOwner():
			szWhere += ' on the land of player %d' % iBefore
		(eTerrain, bWater) = self.plots[x, y]
		if bWater:
			szWhere += ' in the water'
		self.count(a[0].getOwner(), 'city', szWhere)
		self.count(a[0].getOwner(), 'city founded on', typeOf(gc.getTerrainInfo, eTerrain))

	def see_cityRazed(self, a):
		self.count(a[1], 'city', 'razed')

	def see_cityAcquired(self, a):
		szHow = 'taken over'
		if a[3]:
			szHow = 'conquered'
		elif a[4]:
			szHow = 'traded'
		self.count(a[1], 'city', '%s from player %d' % (szHow, a[0]))

	def see_vassalState(self, a):
		self.count(gc.getTeam(a[1]).getLeaderID(), 'vassal of team %d' % a[0], ('ended', 'began')[bool(a[2])])

	def see_changeWar(self, a):
		self.count(gc.getTeam(a[1]).getLeaderID(), ('peace', 'war')[bool(a[0])], 'with team %d' % a[2])

	def see_corporationFounded(self, a):
		self.count(a[1], 'corporation', typeOf(gc.getCorporationInfo, a[0]))

	def see_cityHurry(self, a):
		self.count(a[0].getOwner(), 'hurry', typeOf(gc.getHurryInfo, a[1]))

	def see_playerChangeStateReligion(self, a):
		self.count(a[0], 'state religion', typeOf(gc.getReligionInfo, a[1]))

	def see_religionRemove(self, a):
		self.count(a[1], 'religion removed', typeOf(gc.getReligionInfo, a[0]))

	def see_unitPillage(self, a):
		self.count(a[0].getOwner(), 'pillage', typeOf(gc.getImprovementInfo, a[1]))

	def see_playerGoldTrade(self, a):
		self.count(a[0], 'gold', 'to player %d' % a[1], a[2])

	def see_EndPlayerTurn(self, a):
		for pCity in allCities(gc.getPlayer(a[1])):
			if pCity.getCurrAirlift() > 0:
				self.count(a[1], 'airlifts', '', pCity.getCurrAirlift())

	def endTurn(self, iTurn):
		'After every turn of the game'
		self.lookAtDeals()
		if iTurn % LOOK_TURNS == 0:
			for pPlayer in livingPlayers():
				self.lookAtPlayer(pPlayer.getID(), pPlayer, gc.getTeam(pPlayer.getTeam()))
			self.lookAtMap()
		if iTurn % WRITE_TURNS == 0:
			self.write()

	def lookAtDeals(self):
		game = gc.getGame()
		for i in range(game.getIndexAfterLastDeal()):
			pDeal = game.getDeal(i)
			if pDeal.isNone() or pDeal.getID() in self.deals:
				continue
			self.deals[pDeal.getID()] = True
			(iFirst, iSecond) = (pDeal.getFirstPlayer(), pDeal.getSecondPlayer())
			for j in range(pDeal.getLengthFirstTrades()):
				self.countTrade(iFirst, iSecond, pDeal.getFirstTrade(j))
			for j in range(pDeal.getLengthSecondTrades()):
				self.countTrade(iSecond, iFirst, pDeal.getSecondTrade(j))

	def countTrade(self, iGiver, iOther, pItem):
		eItem = int(pItem.ItemType)
		self.count(iGiver, 'deal', '%s to player %d' % (self.trades.get(eItem, 'number %d' % eItem), iOther))

	def changed(self, iPlayer, szWhat, value):
		'If this is something else than at the last look'
		bChanged = (self.seen.get((iPlayer, szWhat)) != value)
		self.seen[iPlayer, szWhat] = value
		return bChanged

	def lookAtPlayer(self, iPlayer, pPlayer, pTeam):
		if self.changed(iPlayer, 'leader', pPlayer.getLeaderType()):
			self.count(iPlayer, 'leader', '%s of %s' % (gc.getLeaderHeadInfo(pPlayer.getLeaderType()).getType(), gc.getCivilizationInfo(pPlayer.getCivilizationType()).getType()))
		aeTraits = [i for i in range(gc.getNumTraitInfos()) if pPlayer.hasTrait(i)]
		aeOld = self.seen.get((iPlayer, 'traits'), [])
		if self.changed(iPlayer, 'traits', aeTraits):
			for i in aeTraits:
				if i not in aeOld:
					self.count(iPlayer, 'trait gained', gc.getTraitInfo(i).getType())
			for i in aeOld:
				if i not in aeTraits:
					self.count(iPlayer, 'trait lost', gc.getTraitInfo(i).getType())
		for i in range(gc.getNumCivicOptionInfos()):
			if self.changed(iPlayer, 'civic %d' % i, pPlayer.getCivics(i)) and pPlayer.getCivics(i) >= 0:
				self.count(iPlayer, 'civic', gc.getCivicInfo(pPlayer.getCivics(i)).getType())
		if pPlayer.getFarthestVoyage() > self.seen.get((iPlayer, 'voyage'), 0):
			self.seen[iPlayer, 'voyage'] = pPlayer.getFarthestVoyage()
			self.count(iPlayer, 'farthest voyage', '%03d' % pPlayer.getFarthestVoyage())
		for bState, szWhat in ((pPlayer.getGold() < 0, 'in debt'), (pPlayer.getAnarchyTurns() > 0, 'of anarchy'), (pPlayer.hasBorderWalls(), 'with walls at the borders'),
				(pTeam.getNumMembers() > 1, 'in a team of several')):
			if bState:
				self.count(iPlayer, 'turns', szWhat)
		for iNumber, szWhat in ((pTeam.getNumMasters(), 'with %d masters'), (pPlayer.getNumColonies(), 'with %d vassals of its own making')):
			if iNumber > 0:
				self.count(iPlayer, 'turns', szWhat % iNumber)
		if pPlayer.getUnionPlayer() >= 0:
			self.count(iPlayer, 'turns', 'in a union with player %d' % pPlayer.getUnionPlayer())
		for i in range(gc.getNumBonusInfos()):
			if pPlayer.getSmuggledBonus(i) > 0:
				self.count(iPlayer, 'turns', 'with the smuggled ' + gc.getBonusInfo(i).getType())
		self.lookAtOthers(iPlayer, pPlayer, pTeam)
		for pUnit in allUnits(pPlayer):
			if pUnit.isAIControl():
				self.count(iPlayer, 'turns', 'of a unit that moves by itself: ' + gc.getUnitInfo(pUnit.getUnitType()).getType())
		for pCity in allCities(pPlayer):
			for szName in ('getSiegeTurns', 'getSharedFood', 'getReceivedProduction', 'getFreeCitizens'):
				if getattr(pCity, szName)() > 0:
					self.count(iPlayer, 'turns', 'of a city with ' + szName[3:])
			if pCity.getBesieger() >= 0:
				self.count(pCity.getBesieger(), 'turns', 'of a siege of a city of player %d' % iPlayer)
			if pCity.isProductionProcess():
				self.count(iPlayer, 'turns', 'of a city with ' + gc.getProcessInfo(pCity.getProductionProcess()).getType())

	def lookAtOthers(self, iPlayer, pPlayer, pTeam):
		apOthers = [pOther for pOther in livingPlayers() if pOther.getID() != iPlayer]
		for pOther in apOthers:
			(iOther, iTeam) = (pOther.getID(), pOther.getTeam())
			if pPlayer.isMarried(iOther):
				self.count(iPlayer, 'turns', 'of a marriage with player %d' % iOther)
			if pPlayer.getTributePaymentsLeft(iOther) > 0:
				self.count(iPlayer, 'turns', 'with a tribute of player %d' % iOther)
			if pTeam.isAtWar(iTeam) and pPlayer.isJustWar(iTeam):
				self.count(iPlayer, 'turns', 'of a just war')
			for pThird in apOthers:
				if pThird.getID() != iOther and pPlayer.getHireWarCitiesLeft(iTeam, pThird.getTeam()) > 0:
					self.count(iPlayer, 'turns', 'with a hired war of player %d against player %d' % (iOther, pThird.getID()))

	def lookAtMap(self):
		for i in range(gc.getNumVoteInfos()):
			if gc.getGame().isLaw(i) and gc.getGame().isVotePassed(i):
				self.count(-1, 'turns', 'of a law: ' + gc.getVoteInfo(i).getType())
		self.owners = {}
		for i in range(CyMap().numPlots()):
			pPlot = CyMap().plotByIndex(i)
			if pPlot.getOwner() >= 0:
				self.owners[pPlot.getX(), pPlot.getY()] = pPlot.getOwner()
				if pPlot.getLabyrinthWalls() != 0:
					self.count(pPlot.getOwner(), 'turns', 'of a plot with a wall of a labyrinth')
			if pPlot.getOccupier() >= 0:
				self.count(pPlot.getOccupier(), 'turns', 'of a plot that it occupies')

	def write(self):
		'The two files; the last number of what grows and shrinks'
		iTurn = gc.getGame().getGameTurn()
		for pPlayer in livingPlayers():
			if pPlayer.getNumTimeZones() > 0:
				self.counts[pPlayer.getID(), 'now', 'time zones with a city, of %d' % pPlayer.getNumTimeZones()] = [pPlayer.getNumCityTimeZones(), iTurn, iTurn]
			for i in range(gc.getNumSpecialistInfos()):
				iNumber = 0
				for pCity in allCities(pPlayer):
					iNumber += pCity.getFreeSpecialistCount(i)
				if iNumber > 0:
					self.counts[pPlayer.getID(), 'now', 'settled ' + gc.getSpecialistInfo(i).getType()] = [iNumber, iTurn, iTurn]
		szFolder = os.path.dirname(CvAutoTestConfig.LOG_PATH)
		pFile = open(os.path.join(szFolder, 'AutoTest_aiuse.tsv'), 'wb')
		aKeys = self.counts.keys()
		aKeys.sort()
		for key in aKeys:
			pFile.write('%d\t%s\t%s\t%d\t%d\t%d\r\n' % (key + tuple(self.counts[key])))
		pFile.close()
		game = gc.getGame()
		pFile = open(os.path.join(szFolder, 'AutoTest_history.tsv'), 'wb')
		for i in range(game.getNumReplayMessages()):
			szText = game.getReplayMessageText(i)
			if szText:
				pFile.write((u'%d\t%d\t%s\r\n' % (game.getReplayMessageTurn(i), int(game.getReplayMessagePlayer(i)), szText)).encode('utf-8'))
		pFile.close()
