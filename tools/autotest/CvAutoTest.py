# The automated tests inside the game (added by Trait Workshop): an event manager that runs the cases of CvAutoTestCases.py, ends the
# turns by itself, writes the results to a log, and then lets the AI play alone for some turns. The branch with the real civilizations
# has the cases for them in a second file, CvAutoTestCivs.py.
# Only in the mod that tools\make_autotest_mod.py makes, never in the released mod. Python 2.4, ASCII.
#
# A case is a function with yields that gets a Case (see below):
#   yield 0         goes on in the next slice of the game (a mission is done by then)
#   yield N         ends N turns of the human player and goes on after them
#   yield RELOAD    saves the game, loads it again and goes on. Get every player, city, unit and plot again after it: those from before
#                   the load do not exist any more, and the game crashes if one of them is used
#   yield RESTART   goes back to the start of the tests, to do the same again with or without a trait. The same goes for the objects
# An exception ends only its own case. Before every case the game goes back to its start with a quick load, so that a case may leave
# anything behind; a function with the attribute "clean" set (function.clean = True) says that it leaves nothing and saves this time.
# There the random numbers begin with the same seed every time (CvAutoTestConfig.SEED, run_autotest.ps1 -Seed): a case that fails does so
# again, and one that passes with a few other seeds does not hang on the luck of the AIs.
#
# The log (CvAutoTestConfig.LOG_PATH) is written line by line, so it is complete after a crash too. The first run ends with END.
# After it the game waits for requests: Python code in the file CvAutoTestConfig.REQUEST_PATH, with everything of CvAutoTestCases.py
# and the functions of Runner.readRequest. The cases and this file are read again from the repository, so both can be corrected
# while the game runs.
#
# While the cases run, the popups of the game wait (setPausedPopups): one that is open, as the picture of a new era, takes the focus,
# and then the game neither saves nor loads. Those that the Python of the mod opens go to the log instead (WatchedPopup). One that is open
# all the same (what a new city shall produce) gets a click from tools\run_autotest.ps1 for each line PRESS of the log. After the last case
# the game goes back to its start, and the popups come again.

import os
import sys
import time
import traceback
from CvPythonExtensions import *
import CvAdvisorUtils
import CvEventManager
import CvHookUtils
import CvAutoTestConfig

gc = CyGlobalContext()

RELOAD = 'reload'
RESTART = 'restart'

START_SLICES = 40		# slices of the game between its start and the first case
TURN_SLICES = 2			# slices between the start of a turn and what is done in it
LOAD_SLICES = 8			# slices after a save or a load
PRESS_SLICES = 8		# slices for a click on a popup
PRESSES = 40			# so many clicks at most: each vote leaves two popups
WAIT_SECONDS = 60.0		# nothing has come for so long: the case ends with an error


def findType(szType):
	'The number of an Info, an error if there is none'
	eType = gc.getInfoTypeForString(szType)
	if eType < 0:
		raise ValueError('there is no ' + szType)
	return eType


def findCases(names, aCases):
	'The functions of the cases: names of a case or of a list of cases (CASES has all of them), or the functions themselves'
	aFunctions = []
	for case in aCases:
		if isinstance(case, str):
			case = names[case]
		if isinstance(case, list):
			aFunctions += case
		else:
			aFunctions.append(case)
	return aFunctions


def readFile(szPath):
	pFile = open(szPath, 'rb')
	szData = pFile.read()
	pFile.close()
	return szData


def writeFile(szPath, szData):
	pFile = open(szPath, 'wb')
	pFile.write(szData)
	pFile.close()


class Log:
	'Lines with the seconds since the start'
	def __init__(self, szPath):
		self.fStart = time.clock()
		self.file = open(szPath, 'ab')

	def write(self, szText):
		if isinstance(szText, unicode):
			szText = szText.encode('utf-8')
		self.file.write('%8.2f  %s\r\n' % (time.clock() - self.fStart, szText))
		self.file.flush()


class WatchedPopup:
	'In place of CyPopupInfo in the Python of the mod while the cases run: the popup goes to the log'
	def __init__(self):
		self.szText = u''
		self.aButtons = []

	def __getattr__(self, szName):
		if szName[:2] == '__':
			raise AttributeError(szName)
		return lambda *aArguments: None

	def setText(self, szText):
		self.szText = szText

	def addPythonButton(self, szText, szArt):
		self.aButtons.append(szText)

	def addPopup(self, iPlayer):
		szPopup = u'popup of player %d: %s [%s]' % (iPlayer, self.szText.split(u'\n')[0], u', '.join(self.aButtons))
		if szPopup not in self.runner.aPopups:
			self.runner.aPopups.append(szPopup)
			self.runner.write(u'  ' + szPopup)


class Case:
	'What a case works with: the checks, and the civics that it changes'
	def __init__(self, runner, szName):
		self.runner = runner
		self.szName = szName
		self.iPassed = 0
		self.iFailed = 0
		self.aOldCivics = []
		self.aBuilt = []		# (improvement, x, y) of every improvement built since the start of the case

	def note(self, szText):
		self.runner.write(u'  note %s' % (szText,))

	def check(self, szWhat, value, expected):
		bPassed = (value == expected)
		if bPassed:
			self.iPassed += 1
			self.runner.write(u'  ok   %s: %s' % (szWhat, value))
		else:
			self.iFailed += 1
			self.runner.write(u'  FAIL %s: %s, expected %s' % (szWhat, value, expected))
		return bPassed

	def adopt(self, iPlayer, szCivic):
		'The player has the civic at once, without anarchy, until the end of the case'
		pPlayer = gc.getPlayer(iPlayer)
		eCivic = findType(szCivic)
		eOption = gc.getCivicInfo(eCivic).getCivicOptionType()
		self.aOldCivics.insert(0, (iPlayer, eOption, pPlayer.getCivics(eOption)))
		pPlayer.setCivics(eOption, eCivic)

	def restore(self):
		for iPlayer, eOption, eCivic in self.aOldCivics:
			gc.getPlayer(iPlayer).setCivics(eOption, eCivic)
		self.aOldCivics = []

	def getMessages(self, szText):
		'The messages of the hooks since the start of the case that have the text in them'
		return [szLine for szLine in self.runner.aMessages if szLine.find(szText) >= 0]


class Runner:
	'Generators that yield the number of slices of the game to wait'
	def __init__(self):
		self.log = None
		self.steps = None
		self.bInside = False	# a step is running: a load can call the update again
		self.iWaitSlices = 0
		self.case = None
		self.aQueue = []		# the cases to run
		self.aResults = []		# (name of the case, result)
		self.events = {}		# the number of the events of every kind
		self.aMessages = []
		self.aPopups = []
		self.bBase = False		# there is a save of the start
		self.bDirty = False		# the game is not as in it
		self.iSeed = CvAutoTestConfig.SEED
		self.bNoPopups = False	# the cases run
		self.write('the event manager of the tests is loaded')

	def write(self, szText):
		if self.log is None:
			self.log = Log(CvAutoTestConfig.LOG_PATH)
		self.log.write(szText)

	def seeEvent(self, szEvent):
		'The first event of every kind goes to the log, to see how far the start of the game has come'
		if szEvent not in self.events:
			self.events[szEvent] = 0
			self.write('first event ' + szEvent)
		self.events[szEvent] += 1

	def countEvents(self, szEvent):
		return self.events.get(szEvent, 0)

	def start(self):
		'The game has started'
		game = gc.getGame()
		self.write('GAME turn %d, active player %d, map %dx%d' % (game.getGameTurn(), game.getActivePlayer(), CyMap().getGridWidth(), CyMap().getGridHeight()))
		self.watchMessages()
		self.steps = self.run()
		self.iWaitSlices = START_SLICES

	def watchMessages(self):
		'The messages of the hooks (showMessage of CvHookUtils.py) go to the log too, and a case can look for them'
		import CvTraitInterface
		import CvHookInterface
		import CvSpellInterface
		showMessage = CvHookUtils.showMessage
		def watchedMessage(pPlayer, szKey, tArgs = ()):
			szText = CyTranslator().getText(szKey, tArgs)
			self.aMessages.append(szText)
			self.write(u'  message to player %d: %s' % (pPlayer.getID(), szText))
			showMessage(pPlayer, szKey, tArgs)
		for module in (CvHookUtils, CvTraitInterface, CvHookInterface, CvSpellInterface):
			module.showMessage = watchedMessage

	def update(self):
		'Every slice of the game'
		if self.steps is None or self.bInside:
			return
		if self.bNoPopups:
			CyInterface().setPausedPopups(True)		# in every slice: a load could start the popups again
			self.endTalk()
		if self.iWaitSlices > 0:
			self.iWaitSlices -= 1
			return
		self.bInside = True
		try:
			self.iWaitSlices = self.steps.next()
		except:
			self.writeError(traceback.format_exc())
			self.writeEnd()
			self.steps = self.waitForRequests()
		self.bInside = False

	def writeError(self, szError):
		for szLine in szError.splitlines():
			self.write('  ERROR ' + szLine)

	def endTalk(self):
		'An AI that comes to talk opens the screen of the diplomacy, which has the focus'
		if CyDiplomacy().getWhoTradingWith() >= 0:
			self.write('  player %d has come to talk: the screen is closed' % CyDiplomacy().getWhoTradingWith())
			CyDiplomacy().closeScreen()

	def holdPopups(self, bHold):
		'The popups of the game wait, and those of the Python of the mod go to the log'
		self.bNoPopups = bHold
		CyInterface().setPausedPopups(bHold)
		WatchedPopup.runner = self
		(old, new) = (WatchedPopup, CyPopupInfo)
		if bHold:
			(old, new) = (CyPopupInfo, WatchedPopup)
		for module in sys.modules.values():
			szName = getattr(module, '__name__', 'CvAutoTest')
			if szName != 'CvAutoTest' and szName != 'CvPythonExtensions' and getattr(module, 'CyPopupInfo', None) is old:
				module.CyPopupInfo = new

	#### Waiting

	def waitFor(self, szWhat, function):
		fEnd = time.clock() + WAIT_SECONDS
		while not function():
			if time.clock() > fEnd:
				raise RuntimeError('waited %d seconds for %s' % (WAIT_SECONDS, szWhat))
			yield 0

	def isHumanTurn(self, iTurn):
		game = gc.getGame()
		return game.getGameTurn() >= iTurn and gc.getPlayer(game.getActivePlayer()).isTurnActive()

	def endTurns(self, iTurns):
		for iI in range(iTurns):
			iTurn = gc.getGame().getGameTurn() + 1
			self.keepBusy()
			CyMessageControl().sendTurnComplete()
			for iSlices in self.waitFor('turn %d' % iTurn, lambda: self.isHumanTurn(iTurn)):
				yield iSlices
			yield TURN_SLICES

	#### Saving and loading: the quick save of the game, whose file is changed for the save of the start

	def getQuickSaves(self):
		return [os.path.join(CvAutoTestConfig.QUICK_FOLDER, szName) for szName in os.listdir(CvAutoTestConfig.QUICK_FOLDER)]

	def control(self, eControl, szEvent):
		'A control of the game that ends with an event'
		if CyInterface().isFocused():
			bHold = self.bNoPopups
			self.holdPopups(False)		# one that waits has the focus too
			for iTry in range(PRESSES):
				self.endTalk()
				if CyInterface().isFocused():
					self.write('PRESS a button of the popup')
					yield PRESS_SLICES
			self.holdPopups(bHold)
			if CyInterface().isFocused():
				raise RuntimeError('no %s: a popup is open, or something else has the focus' % szEvent)
		iBefore = self.countEvents(szEvent)
		gc.getGame().doControl(int(eControl))
		for iSlices in self.waitFor('the event ' + szEvent, lambda: self.countEvents(szEvent) > iBefore):
			yield iSlices
		yield LOAD_SLICES

	def save(self):
		return self.control(ControlTypes.CONTROL_QUICK_SAVE, 'OnSave')

	def load(self):
		return self.control(ControlTypes.CONTROL_QUICK_LOAD, 'OnLoad')

	def saveBase(self):
		for szPath in self.getQuickSaves():
			os.remove(szPath)		# tools\run_autotest.ps1 has kept those of the player
		for iSlices in self.save():
			yield iSlices
		writeFile(CvAutoTestConfig.BASE_PATH, readFile(self.getQuickSaves()[0]))
		self.bBase = True
		self.write('saved the start of the tests')

	def loadBase(self):
		if self.bBase:
			writeFile(self.getQuickSaves()[0], readFile(CvAutoTestConfig.BASE_PATH))
			for iSlices in self.load():
				yield iSlices
		self.setSeed()
		self.bDirty = False

	def setSeed(self):
		gc.getGame().getSorenRand().init(self.iSeed)

	#### The runs

	def run(self):
		'The first run: every case, then the game of the AI alone'
		if CvAutoTestConfig.USE_SAVES:
			for iSlices in self.saveBase():
				yield iSlices
		self.setSeed()
		names = self.loadCases()
		self.aQueue = findCases(names, CvAutoTestConfig.FIRST_CASES or ['CASES'])
		if CvAutoTestConfig.AI_TURNS > 0:
			self.aQueue.append(self.aiGame)
		for iSlices in self.runCases():
			yield iSlices
		self.writeEnd()
		self.showEnd()
		for iSlices in self.waitForRequests():
			yield iSlices

	def loadCases(self):
		'The names of CvAutoTestCases.py, and of CvAutoTestCivs.py when it is there, read again every time. The second file uses those of the first'
		names = {'__name__': 'CvAutoTestCases'}
		for szPath in CvAutoTestConfig.CASES_PATHS:
			if os.path.isfile(szPath):
				execfile(szPath, names)
		return names

	def keepBusy(self):
		"""Some technologies and endless warriors for the human player, so that no popup asks for them: it would open at the start of a
		turn anyway. No technology of a religion, whose founder can get a popup too"""
		pPlayer = gc.getPlayer(gc.getGame().getActivePlayer())
		aeReligious = [gc.getReligionInfo(eReligion).getTechPrereq() for eReligion in range(gc.getNumReligionInfos())]
		bClear = (pPlayer.getCurrentResearch() in aeReligious)
		if bClear or pPlayer.getLengthResearchQueue() < 3:
			for eTech in range(gc.getNumTechInfos()):
				if eTech not in aeReligious and pPlayer.canResearch(eTech, False) and (bClear or not pPlayer.isResearchingTech(eTech)):
					pPlayer.pushResearch(eTech, bClear)
					bClear = False
		(pCity, iIter) = pPlayer.firstCity(False)
		while pCity:
			if not pCity.isProduction():
				pCity.pushOrder(OrderTypes.ORDER_TRAIN, findType('UNIT_WARRIOR'), -1, True, False, True, False)
			(pCity, iIter) = pPlayer.nextCity(iIter, False)

	def runCases(self):
		self.aResults = []
		if len(self.aQueue) == 0:
			return
		self.holdPopups(True)
		yield 0
		while len(self.aQueue) > 0:
			for iSlices in self.runCase(self.aQueue.pop(0)):
				yield iSlices
		try:
			if self.bDirty:
				for iSlices in self.loadBase():
					yield iSlices
		except:
			self.writeError(traceback.format_exc())
		self.holdPopups(False)

	def runCase(self, function):
		self.case = Case(self, function.__name__)
		self.aMessages = []
		self.aPopups = []
		szResult = 'ERROR'
		try:
			if self.bDirty:
				for iSlices in self.loadBase():
					yield iSlices
			self.write('CASE %s, turn %d, seed %d' % (function.__name__, gc.getGame().getGameTurn(), self.iSeed))
			if not getattr(function, 'clean', False):
				self.bDirty = True
			for step in function(self.case):
				if step == RELOAD:
					for iSlices in self.save():
						yield iSlices
					for iSlices in self.load():
						yield iSlices
				elif step == RESTART:
					if not self.bBase:
						raise RuntimeError('there is no save of the start')
					for iSlices in self.loadBase():
						yield iSlices
					self.bDirty = True
				elif step > 0:
					for iSlices in self.endTurns(step):
						yield iSlices
				else:
					yield 0
			if self.case.iFailed > 0 or self.case.iPassed == 0:	# a case that checks nothing has not passed
				szResult = 'FAIL'
			else:
				szResult = 'PASS'
		except:
			self.writeError(traceback.format_exc())
			self.bDirty = True
		self.aResults.append((self.case.szName, szResult))
		self.write('RESULT %s %s (%d ok, %d failed)' % (szResult, self.case.szName, self.case.iPassed, self.case.iFailed))
		if not self.bDirty:
			self.case.restore()
		self.case = None

	def noteBuilt(self, iImprovement, iX, iY):
		if self.case is not None:
			self.case.aBuilt.append((iImprovement, iX, iY))

	def count(self, szResult):
		return len([1 for szName, szThis in self.aResults if szThis == szResult])

	def writeEnd(self):
		self.write('END %d cases: %d passed, %d failed, %d errors, %d not run' % (len(self.aResults), self.count('PASS'), self.count('FAIL'), self.count('ERROR'), len(self.aQueue)))

	def showEnd(self):
		'"The automated test is over. Passed %d, failed %d, errors %d. Please quit the game." in Japanese'
		szText = u'\u81ea\u52d5\u30c6\u30b9\u30c8\u304c\u7d42\u308f\u308a\u307e\u3057\u305f\u3002\u5408\u683c %d\u3001\u4e0d\u5408\u683c %d\u3001\u30a8\u30e9\u30fc %d\u3002\u30b2\u30fc\u30e0\u3092\u7d42\u4e86\u3057\u3066\u304f\u3060\u3055\u3044\u3002' % (self.count('PASS'), self.count('FAIL'), self.count('ERROR'))
		CyInterface().addMessage(gc.getGame().getActivePlayer(), True, 3600, szText, '', InterfaceMessageTypes.MESSAGE_TYPE_MAJOR_EVENT, None, gc.getInfoTypeForString('COLOR_GREEN'), -1, -1, False, False)

	#### The requests

	def waitForRequests(self):
		while True:
			if os.path.isfile(CvAutoTestConfig.REQUEST_PATH):
				self.write('REQUEST')
				try:
					self.readRequest()
					for iSlices in self.runCases():
						yield iSlices
				except:
					self.writeError(traceback.format_exc())
				self.writeEnd()
			yield 2

	def readRequest(self):
		'Runs the code of the request, which can use these functions'
		szRunning = CvAutoTestConfig.REQUEST_PATH + '.running'
		if os.path.isfile(szRunning):
			os.remove(szRunning)
		os.rename(CvAutoTestConfig.REQUEST_PATH, szRunning)
		import CvAutoTest
		execfile(CvAutoTestConfig.RUNNER_PATH, CvAutoTest.__dict__)
		self.__class__ = CvAutoTest.Runner
		self.iSeed = CvAutoTestConfig.SEED
		names = self.loadCases()
		self.aQueue = []
		self.aResults = []

		def run(*aCases):
			'Runs these cases after the code: names of cases or of lists of them, or functions of the request itself'
			self.aQueue += findCases(names, aCases)

		def seed(iSeed):
			'Other random numbers for the cases of this request'
			self.iSeed = iSeed
			self.setSeed()

		def show(*aValues):
			'Writes the values to the log, in one line'
			szLine = u'  show'
			for value in aValues:
				if not isinstance(value, unicode):
					value = str(value)
				szLine += u' ' + value
			self.write(szLine)

		def runAI(iTurns):
			'After the cases the AI plays alone for so many turns'
			CvAutoTestConfig.AI_TURNS = iTurns
			self.aQueue.append(self.aiGame)

		names['seed'] = seed
		names['run'] = run
		names['runAI'] = runAI
		names['show'] = show
		names['runner'] = self
		execfile(szRunning, names)

	#### The game of the AI alone

	def aiGame(self, t):
		'The last case of the first run: the AI plays alone in the observe mode of the mod (CvGame::startObserveMode)'
		game = gc.getGame()
		csv = open(CvAutoTestConfig.CSV_PATH, 'wb')
		csv.write('turn,seconds,player,civilization,leader,score,cities,population,units,power,techs,gold,wars\r\n')
		game.startObserveMode()
		game.setObserveContinuous(True)
		iFirst = game.getGameTurn()
		iTurn = iFirst
		fStart = time.clock()
		fTurn = fStart
		while iTurn - iFirst < CvAutoTestConfig.AI_TURNS and fTurn - fStart < CvAutoTestConfig.AI_SECONDS:
			iTurn += 1
			for iSlices in self.waitFor('turn %d of the AI' % iTurn, lambda: game.getGameTurn() >= iTurn):
				yield iSlices
			fNow = time.clock()
			self.writePlayers(csv, iTurn, fNow - fTurn)
			fTurn = fNow
		game.setObserveContinuous(False)
		csv.close()
		self.write('AI %d turns in %.1f seconds' % (iTurn - iFirst, fTurn - fStart))
		t.check('the AI has played alone', iTurn > iFirst, True)

	def writePlayers(self, csv, iTurn, fSeconds):
		for iPlayer in range(gc.getMAX_CIV_PLAYERS()):
			pPlayer = gc.getPlayer(iPlayer)
			if not pPlayer.isAlive() or pPlayer.getNumCities() + pPlayer.getNumUnits() == 0:
				continue
			pTeam = gc.getTeam(pPlayer.getTeam())
			iTechs = len([1 for eTech in range(gc.getNumTechInfos()) if pTeam.isHasTech(eTech)])
			iWars = len([1 for iTeam in range(gc.getMAX_CIV_TEAMS()) if iTeam != pPlayer.getTeam() and gc.getTeam(iTeam).isAlive() and pTeam.isAtWar(iTeam)])
			csv.write('%d,%.3f,%d,%s,%s,%d,%d,%d,%d,%d,%d,%d,%d\r\n' % (iTurn, fSeconds, iPlayer,
				gc.getCivilizationInfo(pPlayer.getCivilizationType()).getType(), gc.getLeaderHeadInfo(pPlayer.getLeaderType()).getType(),
				gc.getGame().getPlayerScore(iPlayer), pPlayer.getNumCities(), pPlayer.getTotalPopulation(), pPlayer.getNumUnits(),
				pPlayer.getPower(), iTechs, pPlayer.getGold(), iWars))
		csv.flush()


class AutoTestEventManager(CvEventManager.CvEventManager):
	'The event manager of the mod, without what waits for a click, and with the runner of the tests'
	def __init__(self):
		CvEventManager.CvEventManager.__init__(self)
		self.runner = Runner()

	def handleEvent(self, argsList):
		self.runner.seeEvent(argsList[0])
		return CvEventManager.CvEventManager.handleEvent(self, argsList)

	def onGameStart(self, argsList):
		'As in the mod, without the popup "Dawn of Man"'
		CvHookUtils.checkHookExpressions()
		CyInterface().setSoundSelectionReady(True)
		CvAdvisorUtils.resetNoLiberateCities()
		self.runner.start()

	def onGameUpdate(self, argsList):
		self.runner.update()

	def onBeginGameTurn(self, argsList):
		'Without the list of the best civilizations'
		return

	def onEndPlayerTurn(self, argsList):
		'Without the popup for the first civics and the advice'
		CvAdvisorUtils.resetAdvisorNags()

	def onCityBuilt(self, argsList):
		'Without the popup for the name of the city'
		return

	def onImprovementBuilt(self, argsList):
		CvEventManager.CvEventManager.onImprovementBuilt(self, argsList)
		iImprovement, iX, iY = argsList
		self.runner.noteBuilt(iImprovement, iX, iY)
