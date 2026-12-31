## Sid Meier's Civilization 4
## Copyright Firaxis Games 2005
from CvPythonExtensions import *
import CvUtil
import CvPediaTextWrap
import ScreenInput
import CvScreenEnums

# globals
gc = CyGlobalContext()
ArtFileMgr = CyArtFileMgr()
localText = CyTranslator()

class CvPediaCivilization:
	"Civilopedia Screen for Civilizations"

	def __init__(self, main):
		self.iCivilization = -1
		self.top = main
		
		self.X_MAIN_PANE = 50
		self.Y_MAIN_PANE = 90
		self.W_MAIN_PANE = 250
		self.H_MAIN_PANE = 210

		self.X_ICON = 98
		self.Y_ICON = 125
		self.W_ICON = 150
		self.H_ICON = 150
		self.ICON_SIZE = 64

		self.X_TECH = 330
		self.Y_TECH = 70
		self.W_TECH = 200
		self.H_TECH = 110

		self.X_BUILDING = 555
		self.Y_BUILDING = 190
		self.W_BUILDING = 200
		self.H_BUILDING = 110

		self.X_UNIT = 330
		self.Y_UNIT = 190
		self.W_UNIT = 200
		self.H_UNIT = 110

		self.X_LEADER = 555
		self.Y_LEADER = 70
		self.W_LEADER = 200
		self.H_LEADER = 110

		self.X_TEXT = self.X_MAIN_PANE
		self.Y_TEXT = self.Y_MAIN_PANE + self.H_MAIN_PANE + 20
		self.W_TEXT = 705
		self.H_TEXT = 350
		self.H_IMPROVEMENT = 110	# added by Trait Workshop
		self.H_TRAIT = 130	# added by Trait Workshop
		self.W_TRAIT_LIST = 200	# added by Trait Workshop
		# added by Trait Workshop: with a start bias, a lower icon panel raised to make room for it
		self.Y_ICON_BIAS = 100
		self.H_ICON_BIAS = 130
		self.Y_BIAS = 236
		self.H_BIAS = 62
		
	# Screen construction function
	def interfaceScreen(self, iCivilization):	
			
		self.iCivilization = iCivilization
	
		self.top.deleteAllWidgets()						
							
		screen = self.top.getScreen()
		
		bNotActive = (not screen.isActive())
		if bNotActive:
			self.top.setPediaCommonWidgets()

		# Header...
		szHeader = u"<font=4b>" + gc.getCivilizationInfo(self.iCivilization).getDescription().upper() + u"</font>"
		szHeaderId = self.top.getNextWidgetName()
		screen.setLabel(szHeaderId, "Background", szHeader, CvUtil.FONT_CENTER_JUSTIFY, self.top.X_SCREEN, self.top.Y_TITLE, 0, FontTypes.TITLE_FONT, WidgetTypes.WIDGET_GENERAL, -1, -1)
		
		# Top
		screen.setText(self.top.getNextWidgetName(), "Background", self.top.MENU_TEXT, CvUtil.FONT_LEFT_JUSTIFY, self.top.X_MENU, self.top.Y_MENU, 0, FontTypes.TITLE_FONT, WidgetTypes.WIDGET_PEDIA_MAIN, CivilopediaPageTypes.CIVILOPEDIA_PAGE_CIV, -1)

		if self.top.iLastScreen	!= CvScreenEnums.PEDIA_CIVILIZATION or bNotActive:		
			self.placeLinks(true)
			self.top.iLastScreen = CvScreenEnums.PEDIA_CIVILIZATION
		else:
			self.placeLinks(false)
			
		# Icon
		screen.addPanel( self.top.getNextWidgetName(), "", "", False, False,
		    self.X_MAIN_PANE, self.Y_MAIN_PANE, self.W_MAIN_PANE, self.H_MAIN_PANE, PanelStyles.PANEL_STYLE_BLUE50)
		# Changed by Trait Workshop: room for the start bias under the icon
		szBias = self.getStartBiasText()
		(iIconY, iIconH) = (self.Y_ICON, self.H_ICON)
		if szBias:
			(iIconY, iIconH) = (self.Y_ICON_BIAS, self.H_ICON_BIAS)
			self.placeStartBias(szBias)
		screen.addPanel(self.top.getNextWidgetName(), "", "", false, false,
		    self.X_ICON, iIconY, self.W_ICON, iIconH, PanelStyles.PANEL_STYLE_MAIN)
		screen.addDDSGFC(self.top.getNextWidgetName(), ArtFileMgr.getCivilizationArtInfo(gc.getCivilizationInfo(self.iCivilization).getArtDefineTag()).getButton(),
		    self.X_ICON + self.W_ICON/2 - self.ICON_SIZE/2, iIconY + iIconH/2 - self.ICON_SIZE/2, self.ICON_SIZE, self.ICON_SIZE, WidgetTypes.WIDGET_GENERAL, -1, -1 )

		self.placeTech()
		self.placeBuilding()
		self.placeUnit()
		self.placeLeader()
		self.placeImprovement()
		self.placeTrait()
		self.placeText()

		return

	# Added by Trait Workshop: the start bias of the civilization and its traits as a list ("Lake +30% per tile"), empty without one
	def getStartBiasText(self):
		lInfos = [gc.getCivilizationInfo(self.iCivilization)]
		for iTrait in self.getCivTraits():
			lInfos.append(gc.getTraitInfo(iTrait))
		lszItems = []
		for (szGetter, szKey) in (("getStartBiasCoastal", "TXT_KEY_START_BIAS_COASTAL"), ("getStartBiasRiver", "TXT_KEY_START_BIAS_RIVER"), ("getStartBiasLake", "TXT_KEY_START_BIAS_LAKE")):
			iValue = 0
			for info in lInfos:
				iValue += getattr(info, szGetter)()
			if iValue != 0:
				lszItems.append(localText.getText(szKey, (iValue, )))
		# the same latitudes of the civilization and a trait are one item
		lRanges = []
		dPercents = {}
		for info in lInfos:
			for i in range(info.getNumStartBiasLatitudes()):
				tRange = (info.getStartBiasLatitudeMin(i), info.getStartBiasLatitudeMax(i))
				if not dPercents.has_key(tRange):
					lRanges.append(tRange)
				dPercents[tRange] = dPercents.get(tRange, 0) + info.getStartBiasLatitudePercent(i)
		for tRange in lRanges:
			if dPercents[tRange] != 0:
				lszItems.append(CyGameTextMgr().getStartBiasLatitudeText(tRange[0], tRange[1], dPercents[tRange]))
		for (iNum, szGetter, getInfo) in ((gc.getNumTerrainInfos(), "getStartBiasTerrain", gc.getTerrainInfo), (gc.getNumFeatureInfos(), "getStartBiasFeature", gc.getFeatureInfo), (gc.getNumBonusInfos(), "getStartBiasBonus", gc.getBonusInfo)):
			for i in range(iNum):
				iValue = 0
				for info in lInfos:
					iValue += getattr(info, szGetter)(i)
				if iValue != 0:
					lszItems.append(localText.getText("TXT_KEY_START_BIAS_PLOT", (getInfo(i).getTextKey(), iValue)))
		return u", ".join(lszItems)

	# Added by Trait Workshop: the start bias under the icon
	def placeStartBias(self, szBias):
		screen = self.top.getScreen()
		szText = u"<font=2>" + localText.getText("TXT_KEY_START_BIAS_HEADING", ()) + u"\n" + szBias + u"</font>"
		screen.addMultilineText(self.top.getNextWidgetName(), szText, self.X_MAIN_PANE + 10, self.Y_BIAS, self.W_MAIN_PANE - 20, self.H_BIAS, WidgetTypes.WIDGET_GENERAL, -1, -1, CvUtil.FONT_LEFT_JUSTIFY)

	def placeTech(self):
		
		screen = self.top.getScreen()
		
		panelName = self.top.getNextWidgetName()
		screen.addPanel( panelName, localText.getText("TXT_KEY_FREE_TECHS", ()), "", false, true,
				 self.X_TECH, self.Y_TECH, self.W_TECH, self.H_TECH, PanelStyles.PANEL_STYLE_BLUE50 )
		screen.attachLabel(panelName, "", "  ")
		
		for iTech in range(gc.getNumTechInfos()):
			if (gc.getCivilizationInfo(self.iCivilization).isCivilizationFreeTechs(iTech)):
				screen.attachImageButton( panelName, "", gc.getTechInfo(iTech).getButton(), GenericButtonSizes.BUTTON_SIZE_CUSTOM, WidgetTypes.WIDGET_PEDIA_JUMP_TO_TECH, iTech, 1, False )
	
	def placeBuilding(self):
		
		screen = self.top.getScreen()
		
		panelName = self.top.getNextWidgetName()
		screen.addPanel( panelName, localText.getText("TXT_KEY_UNIQUE_BUILDINGS", ()), "", false, true,
				self.X_BUILDING, self.Y_BUILDING, self.W_BUILDING, self.H_BUILDING, PanelStyles.PANEL_STYLE_BLUE50 )
		screen.attachLabel(panelName, "", "  ")
		
		for iBuilding in range(gc.getNumBuildingClassInfos()):
			iUniqueBuilding = gc.getCivilizationInfo(self.iCivilization).getCivilizationBuildings(iBuilding);
			iDefaultBuilding = gc.getBuildingClassInfo(iBuilding).getDefaultBuildingIndex();
			if (iDefaultBuilding > -1 and iUniqueBuilding > -1 and iDefaultBuilding != iUniqueBuilding):
				screen.attachImageButton( panelName, "", gc.getBuildingInfo(iUniqueBuilding).getButton(), GenericButtonSizes.BUTTON_SIZE_CUSTOM, WidgetTypes.WIDGET_PEDIA_JUMP_TO_BUILDING, iUniqueBuilding, 1, False )
				
	def placeUnit(self):
		
		screen = self.top.getScreen()
		
		panelName = self.top.getNextWidgetName()
		screen.addPanel( panelName, localText.getText("TXT_KEY_FREE_UNITS", ()), "", false, true,
				 self.X_UNIT, self.Y_UNIT, self.W_UNIT, self.H_UNIT, PanelStyles.PANEL_STYLE_BLUE50 )
		screen.attachLabel(panelName, "", "  ")
					
		for iUnit in range(gc.getNumUnitClassInfos()):
			iUniqueUnit = gc.getCivilizationInfo(self.iCivilization).getCivilizationUnits(iUnit);
			iDefaultUnit = gc.getUnitClassInfo(iUnit).getDefaultUnitIndex();
			if (iDefaultUnit > -1 and iUniqueUnit > -1 and iDefaultUnit != iUniqueUnit):
				szButton = gc.getUnitInfo(iUniqueUnit).getButton()
				if self.top.iActivePlayer != -1:
					szButton = gc.getPlayer(self.top.iActivePlayer).getUnitButton(iUniqueUnit)
				screen.attachImageButton( panelName, "", szButton, GenericButtonSizes.BUTTON_SIZE_CUSTOM, WidgetTypes.WIDGET_PEDIA_JUMP_TO_UNIT, iUniqueUnit, 1, False )
		
	# Added by Trait Workshop: the improvements of UniqueBuilds and of the traits of the civilization
	def getUniqueImprovements(self):
		civilization = gc.getCivilizationInfo(self.iCivilization)
		lImprovements = []
		for iBuild in range(gc.getNumBuildInfos()):
			iImprovement = gc.getBuildInfo(iBuild).getImprovement()
			if iImprovement > -1 and iImprovement not in lImprovements and civilization.isBuildOfCivilization(iBuild):
				lImprovements.append(iImprovement)
		return lImprovements

	# Added by Trait Workshop: a row under the panels, only for a civilization with unique improvements
	def placeImprovement(self):
		lImprovements = self.getUniqueImprovements()
		if len(lImprovements) == 0:
			return

		screen = self.top.getScreen()

		panelName = self.top.getNextWidgetName()
		screen.addPanel( panelName, localText.getText("TXT_KEY_UNIQUE_IMPROVEMENTS", ()), "", false, true,
				 self.X_TEXT, self.Y_TEXT - 10, self.W_TEXT, self.H_IMPROVEMENT, PanelStyles.PANEL_STYLE_BLUE50 )
		screen.attachLabel(panelName, "", "  ")

		for iImprovement in lImprovements:
			screen.attachImageButton( panelName, "", gc.getImprovementInfo(iImprovement).getButton(), GenericButtonSizes.BUTTON_SIZE_CUSTOM, WidgetTypes.WIDGET_PEDIA_JUMP_TO_IMPROVEMENT, iImprovement, 1, False )

	# Added by Trait Workshop: the traits of the civilization (CivilizationInfo/Traits)
	def getCivTraits(self):
		civilization = gc.getCivilizationInfo(self.iCivilization)
		lTraits = []
		for iTrait in range(gc.getNumTraitInfos()):
			if civilization.hasTrait(iTrait):
				lTraits.append(iTrait)
		return lTraits

	# Added by Trait Workshop: the height of the rows above the history text (unique improvements, traits)
	def getRowsHeight(self):
		iHeight = 0
		if len(self.getUniqueImprovements()) > 0:
			iHeight += self.H_IMPROVEMENT
		if len(self.getCivTraits()) > 0:
			iHeight += self.H_TRAIT
		return iHeight

	# Added by Trait Workshop: a row under the unique improvements (or under the panels), only for a civilization with traits. On
	# the left the trait names (a click opens the page of the trait; the icon shows when the trait has a Button), on the
	# right the trait help (parseTraits), which scrolls when it is long
	def placeTrait(self):
		lTraits = self.getCivTraits()
		if len(lTraits) == 0:
			return

		screen = self.top.getScreen()

		iY = self.Y_TEXT - 10
		if len(self.getUniqueImprovements()) > 0:
			iY += self.H_IMPROVEMENT

		panelName = self.top.getNextWidgetName()
		screen.addPanel( panelName, localText.getText("TXT_KEY_PEDIA_CATEGORY_TRAIT", ()), "", true, false,
				 self.X_TEXT, iY, self.W_TEXT, self.H_TRAIT, PanelStyles.PANEL_STYLE_BLUE50 )

		szTable = self.top.getNextWidgetName()
		screen.addTableControlGFC(szTable, 1, self.X_TEXT + 10, iY + 35, self.W_TRAIT_LIST, self.H_TRAIT - 45, False, False, 24, 24, TableStyles.TABLE_STYLE_EMPTY)
		iRow = 0
		for iTrait in lTraits:
			szButton = gc.getTraitInfo(iTrait).getButton()
			if not szButton:
				szButton = ""
			screen.appendTableRow(szTable)
			screen.setTableText(szTable, 0, iRow, u"<font=2>" + gc.getTraitInfo(iTrait).getDescription() + u"</font>", szButton, WidgetTypes.WIDGET_PEDIA_JUMP_TO_TRAIT, iTrait, -1, CvUtil.FONT_LEFT_JUSTIFY)
			iRow += 1

		szText = u""
		for iTrait in lTraits:
			szText += CyGameTextMgr().parseTraits(iTrait, self.iCivilization, False)
		if szText.startswith(u"\n"):
			szText = szText[1:]

		iX = self.X_TEXT + 20 + self.W_TRAIT_LIST
		# Wrapped here so that the wrapped part of a line starts under the text after the bullet
		szText = CvPediaTextWrap.wrapText(szText, self.X_TEXT + self.W_TEXT - iX - 10)
		screen.addMultilineText(self.top.getNextWidgetName(), szText, iX, iY + 30, self.X_TEXT + self.W_TEXT - iX - 10, self.H_TRAIT - 35, WidgetTypes.WIDGET_GENERAL, -1, -1, CvUtil.FONT_LEFT_JUSTIFY)

	def placeLeader(self):
		
		screen = self.top.getScreen()
		
		panelName = self.top.getNextWidgetName()
		screen.addPanel( panelName, localText.getText("TXT_KEY_CONCEPT_LEADERS", ()), "", false, true,
				 self.X_LEADER, self.Y_LEADER, self.W_LEADER, self.H_LEADER, PanelStyles.PANEL_STYLE_BLUE50 )
		screen.attachLabel(panelName, "", "  ")

		for iLeader in range(gc.getNumLeaderHeadInfos()):
			civ = gc.getCivilizationInfo(self.iCivilization)
			if self.top.isLeaderOfCiv(civ, iLeader):	# Changed by Trait Workshop: the leaders of a succession too
				screen.attachImageButton( panelName, "", gc.getLeaderHeadInfo(iLeader).getButton(), GenericButtonSizes.BUTTON_SIZE_CUSTOM, WidgetTypes.WIDGET_PEDIA_JUMP_TO_LEADER, iLeader, self.iCivilization, False )
		
	def placeText(self):
		
		screen = self.top.getScreen()
		
		panelName = self.top.getNextWidgetName()
		# Changed by Trait Workshop: under the rows of the unique improvements and the traits, if there are some
		iShift = self.getRowsHeight()
		screen.addPanel( panelName, "", "", true, true,
				 self.X_TEXT, self.Y_TEXT + iShift, self.W_TEXT, self.H_TEXT - iShift, PanelStyles.PANEL_STYLE_BLUE50 )
 
		szText = gc.getCivilizationInfo(self.iCivilization).getCivilopedia()
		screen.attachMultilineText( panelName, "Text", szText, WidgetTypes.WIDGET_GENERAL, -1, -1, CvUtil.FONT_LEFT_JUSTIFY)
													
	def placeLinks(self, bRedraw):

		screen = self.top.getScreen()

		if bRedraw:	
			screen.clearListBoxGFC(self.top.LIST_ID)
		
		# sort Improvements alphabetically
		listSorted=[(0,0)]*gc.getNumCivilizationInfos()
		for j in range(gc.getNumCivilizationInfos()):
			listSorted[j] = (gc.getCivilizationInfo(j).getDescription(), j)
		listSorted.sort()	
			
		iSelected = 0
		i = 0
		for iI in range(gc.getNumCivilizationInfos()):
			if (gc.getCivilizationInfo(listSorted[iI][1]).isPlayable() and not gc.getCivilizationInfo(listSorted[iI][1]).isGraphicalOnly()):
				if (not gc.getDefineINT("CIVILOPEDIA_SHOW_ACTIVE_CIVS_ONLY") or not gc.getGame().isFinalInitialized() or gc.getGame().isCivEverActive(listSorted[iI][1])):
					if bRedraw:
						screen.appendListBoxStringNoUpdate(self.top.LIST_ID, listSorted[iI][0], WidgetTypes.WIDGET_PEDIA_JUMP_TO_CIV, listSorted[iI][1], 0, CvUtil.FONT_LEFT_JUSTIFY )
					if listSorted[iI][1] == self.iCivilization:
						iSelected = i
					i += 1
					
		if bRedraw:
			screen.updateListBox(self.top.LIST_ID)
					
		screen.setSelectedListBoxStringGFC(self.top.LIST_ID, iSelected)
			

	# Will handle the input for this screen...
	def handleInput (self, inputClass):
		return 0


