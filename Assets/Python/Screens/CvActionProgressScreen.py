# The screen of the traits with bActionProgressScreen (added by Trait Workshop): the named Actions of the trait as goals, with how far
# each one is. The main interface has a button for the holder (CvMainInterface.updateActionProgressButton). The goals come from the
# DLL (CyPlayer.getTraitActionGoals). Python 2.4, ASCII.

from CvPythonExtensions import *
import CvUtil
import CvScreenEnums

gc = CyGlobalContext()
ArtFileMgr = CyArtFileMgr()
localText = CyTranslator()

g_aiScreenTraits = None		# the traits with bActionProgressScreen, found once


def getScreenTrait(ePlayer):
	'The first trait of the player with bActionProgressScreen, -1 for none'
	global g_aiScreenTraits
	if g_aiScreenTraits is None:
		g_aiScreenTraits = [i for i in range(gc.getNumTraitInfos()) if gc.getTraitInfo(i).isActionProgressScreen()]
	if ePlayer < 0:
		return -1
	pPlayer = gc.getPlayer(ePlayer)
	for eTrait in g_aiScreenTraits:
		if pPlayer.hasTrait(eTrait):
			return eTrait
	return -1


def countGoals(aGoals):
	'(done, all) of the goals but the final one, which needs what the others give'
	iDone = 0
	iAll = 0
	for aGoal in aGoals:
		(bDone, bFinal) = (aGoal[1], aGoal[5])
		if not bFinal:
			iAll += 1
			if bDone:
				iDone += 1
	return (iDone, iAll)


def getButtonText(ePlayer, eTrait):
	'Labors 4/12'
	(iDone, iAll) = countGoals(gc.getPlayer(ePlayer).getTraitActionGoals(eTrait, False))
	szTrait = localText.getText(str(gc.getTraitInfo(eTrait).getShortDescription()), ())
	return localText.getText("TXT_KEY_ACTION_SCREEN_BUTTON", (szTrait, iDone, iAll))


def getProgressText(aGoal):
	(bDone, iCount, iNeeded, bPercent) = aGoal[1:5]
	if bDone:
		return localText.getText("TXT_KEY_ACTION_VOYAGE_DONE", ())
	if iNeeded <= 0:
		return u"-"
	if bPercent:
		return u"%d%% / %d%%" % (iCount, iNeeded)
	return u"%d / %d" % (iCount, iNeeded)


class CvActionProgressScreen:
	def __init__(self):
		self.SCREEN_NAME = "ActionProgressScreen"
		self.BACKGROUND_ID = "ActionProgressBackground"
		self.TABLE_ID = "ActionProgressTable"
		self.DETAIL_ID = "ActionProgressDetail"

		self.W_SCREEN = 1024
		self.H_SCREEN = 768
		self.Z_TEXT = -0.3

		self.X_TABLE = 20
		self.Y_TABLE = 110
		self.W_TABLE = 630
		self.H_TABLE = 590
		self.X_RIGHT = 664
		self.W_RIGHT = 340

		self.eTrait = -1
		self.aGoals = []
		self.iSelected = 0

	def getScreen(self):
		return CyGInterfaceScreen(self.SCREEN_NAME, CvScreenEnums.ACTION_PROGRESS_SCREEN)

	def interfaceScreen(self):
		ePlayer = CyGame().getActivePlayer()
		self.eTrait = getScreenTrait(ePlayer)
		screen = self.getScreen()
		if self.eTrait < 0 or screen.isActive():
			return
		pPlayer = gc.getPlayer(ePlayer)
		pLeader = gc.getLeaderHeadInfo(pPlayer.getLeaderType())
		self.aGoals = pPlayer.getTraitActionGoals(self.eTrait, True)
		if not self.aGoals:
			return

		screen.setRenderInterfaceOnly(True)
		screen.showScreen(PopupStates.POPUPSTATE_IMMEDIATE, False)
		screen.setDimensions(screen.centerX(0), screen.centerY(0), self.W_SCREEN, self.H_SCREEN)
		screen.showWindowBackground(False)
		screen.addDDSGFC(self.BACKGROUND_ID, ArtFileMgr.getInterfaceArtInfo("MAINMENU_SLIDESHOW_LOAD").getPath(), 0, 0, self.W_SCREEN, self.H_SCREEN, WidgetTypes.WIDGET_GENERAL, -1, -1)
		screen.addPanel("ActionProgressTopBar", u"", u"", True, False, 0, 0, self.W_SCREEN, 55, PanelStyles.PANEL_STYLE_TOPBAR)
		screen.addPanel("ActionProgressBottomBar", u"", u"", True, False, 0, self.H_SCREEN - 55, self.W_SCREEN, 55, PanelStyles.PANEL_STYLE_BOTTOMBAR)
		screen.setText("ActionProgressTitle", self.BACKGROUND_ID, u"<font=4b>" + gc.getTraitInfo(self.eTrait).getDescription().upper() + u"</font>",
			CvUtil.FONT_CENTER_JUSTIFY, self.W_SCREEN / 2, 12, self.Z_TEXT, FontTypes.TITLE_FONT, WidgetTypes.WIDGET_GENERAL, -1, -1)
		screen.setText("ActionProgressExit", self.BACKGROUND_ID, u"<font=4>" + localText.getText("TXT_KEY_PEDIA_SCREEN_EXIT", ()).upper() + u"</font>",
			CvUtil.FONT_RIGHT_JUSTIFY, self.W_SCREEN - 30, self.H_SCREEN - 42, self.Z_TEXT, FontTypes.TITLE_FONT, WidgetTypes.WIDGET_CLOSE_SCREEN, -1, -1)

		# how many goals are done
		(iDone, iAll) = countGoals(self.aGoals)
		screen.setLabel("ActionProgressTotal", self.BACKGROUND_ID, u"<font=4>" + localText.getText("TXT_KEY_ACTION_SCREEN_TOTAL", (iDone, iAll)) + u"</font>",
			CvUtil.FONT_LEFT_JUSTIFY, self.X_TABLE + 4, 72, self.Z_TEXT, FontTypes.GAME_FONT, WidgetTypes.WIDGET_GENERAL, -1, -1)
		screen.addStackedBarGFC("ActionProgressBar", 220, 68, self.X_TABLE + self.W_TABLE - 220, 30, InfoBarTypes.NUM_INFOBAR_TYPES, WidgetTypes.WIDGET_GENERAL, -1, -1)
		screen.setStackedBarColors("ActionProgressBar", InfoBarTypes.INFOBAR_STORED, gc.getInfoTypeForString("COLOR_GREAT_PEOPLE_STORED"))
		for eBar in (InfoBarTypes.INFOBAR_RATE, InfoBarTypes.INFOBAR_RATE_EXTRA, InfoBarTypes.INFOBAR_EMPTY):
			screen.setStackedBarColors("ActionProgressBar", eBar, gc.getInfoTypeForString("COLOR_EMPTY"))
		screen.setBarPercentage("ActionProgressBar", InfoBarTypes.INFOBAR_STORED, float(iDone) / max(1, iAll))

		# the goals
		screen.addTableControlGFC(self.TABLE_ID, 3, self.X_TABLE, self.Y_TABLE, self.W_TABLE, self.H_TABLE, True, False, 32, 32, TableStyles.TABLE_STYLE_STANDARD)
		screen.enableSelect(self.TABLE_ID, True)
		screen.setTableColumnHeader(self.TABLE_ID, 0, localText.getText("TXT_KEY_ACTION_SCREEN_GOAL", ()), 250)
		screen.setTableColumnHeader(self.TABLE_ID, 1, localText.getText("TXT_KEY_ACTION_SCREEN_PROGRESS", ()), 130)
		screen.setTableColumnHeader(self.TABLE_ID, 2, localText.getText("TXT_KEY_ACTION_SCREEN_REWARD", ()), 250)
		for iRow in range(len(self.aGoals)):
			self.drawGoal(screen, iRow)

		# the leader
		screen.addPanel("ActionProgressLeaderPanel", u"", u"", True, False, self.X_RIGHT, 64, self.W_RIGHT, 250, PanelStyles.PANEL_STYLE_BLUE50)
		screen.addLeaderheadGFC("ActionProgressLeader", pPlayer.getLeaderType(), AttitudeTypes.ATTITUDE_PLEASED, self.X_RIGHT + 70, 72, 200, 200, WidgetTypes.WIDGET_GENERAL, -1, -1)
		screen.setLabel("ActionProgressLeaderName", self.BACKGROUND_ID, u"<font=4>" + pLeader.getDescription() + u"</font>",
			CvUtil.FONT_CENTER_JUSTIFY, self.X_RIGHT + self.W_RIGHT / 2, 282, self.Z_TEXT, FontTypes.GAME_FONT, WidgetTypes.WIDGET_GENERAL, -1, -1)

		# the goal that is looked at: at first the first one that is not done
		screen.addPanel("ActionProgressDetailPanel", u"", u"", True, False, self.X_RIGHT, 320, self.W_RIGHT, 380, PanelStyles.PANEL_STYLE_BLUE50)
		self.iSelected = 0
		for iRow in range(len(self.aGoals)):
			if not self.aGoals[iRow][1]:
				self.iSelected = iRow
				break
		self.drawDetail()

	def drawGoal(self, screen, iRow):
		aGoal = self.aGoals[iRow]
		(szName, bDone, bFinal, aiTraits, szReward) = (aGoal[0], aGoal[1], aGoal[5], aGoal[6], aGoal[7])
		screen.appendTableRow(self.TABLE_ID)
		szColor = "COLOR_WHITE"
		if bDone:
			szColor = "COLOR_GREEN"
			szName = u"%c %s" % (CyGame().getSymbolID(FontSymbols.STAR_CHAR), szName)
		elif bFinal:
			szColor = "COLOR_YELLOW"
		# the traits that it gives, or else the text of the effects
		if aiTraits:
			szReward = u", ".join([gc.getTraitInfo(eTrait).getDescription() for eTrait in aiTraits])
		aszCells = (szName, getProgressText(aGoal), szReward)
		for iColumn in range(len(aszCells)):
			szText = localText.changeTextColor(aszCells[iColumn], gc.getInfoTypeForString(szColor))
			screen.setTableText(self.TABLE_ID, iColumn, iRow, u"<font=3>" + szText + u"</font>", "", WidgetTypes.WIDGET_GENERAL, -1, -1, CvUtil.FONT_LEFT_JUSTIFY)

	def drawDetail(self):
		'The lines of the help of the selected goal, and what the traits that it gives do'
		screen = self.getScreen()
		aGoal = self.aGoals[self.iSelected]
		(aiTraits, szHelp) = (aGoal[6], aGoal[8])
		szText = szHelp
		for eTrait in aiTraits:
			szText += u"\n\n" + CyGameTextMgr().parseTraits(eTrait, CivilizationTypes.NO_CIVILIZATION, False)
		screen.deleteWidget(self.DETAIL_ID)
		screen.addMultilineText(self.DETAIL_ID, u"<font=2>" + szText + u"</font>", self.X_RIGHT + 8, 328, self.W_RIGHT - 16, 364, WidgetTypes.WIDGET_GENERAL, -1, -1, CvUtil.FONT_LEFT_JUSTIFY)

	def handleInput(self, inputClass):
		if inputClass.getFunctionName() == self.TABLE_ID:
			screen = self.getScreen()
			for iRow in range(len(self.aGoals)):
				if screen.isRowSelected(self.TABLE_ID, iRow):
					if iRow != self.iSelected:
						self.iSelected = iRow
						self.drawDetail()
					break
			return 1
		return 0

	def update(self, fDelta):
		return
