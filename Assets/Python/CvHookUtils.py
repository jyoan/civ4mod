## Sid Meier's Civilization 4
## CvHookUtils.py (added by Trait Workshop)
##
## Common functions for the Python expressions of the XML: the hooks of the traits (EntryPoints/CvTraitInterface.py),
## of buildings, promotions, techs, civics and units and PyCondition (EntryPoints/CvHookInterface.py), and the spells
## (EntryPoints/CvSpellInterface.py). Those modules import everything here, so an expression can call these functions
## directly, e.g. <PyOnBuilt>gainGold(pPlayer, 30)</PyOnBuilt>. Add new common functions here.
## Names are given as strings ('UNITCLASS_WARRIOR'), so the XML stays readable; tools\check_refs.ps1 checks them.
## The functions that change the game are called on every computer of a multiplayer game: use CyGame().getSorenRandNum
## for random numbers.
## The game options (CvHookGameOptions.py), the calendar great people (CvHookCalendar.py), the treaty zones (CvHookTreaty.py) and
## the erased religions (CvHookReligion.py) are in their own files, imported at the end of this one. evalHook, which evaluates the expressions, is in CvHookErrors.py.

from CvPythonExtensions import *
from CvHookErrors import *
import heapq
import cPickle

gc = CyGlobalContext()

## Values

def scaleBySpeed(iValue, szPercent):
	"iValue scaled by a percent of the game speed (CIV4GameSpeedInfo.xml). szPercent is the tag without i and Percent: 'Train' (iTrainPercent: 100 at normal speed, 150 at epic), 'Construct', 'Research', 'Growth', 'GreatPeople', 'GoldenAge', etc."
	kSpeed = gc.getGameSpeedInfo(CyGame().getGameSpeedType())
	return iValue * getattr(kSpeed, 'get' + szPercent + 'Percent')() / 100

def startEra():
	"The era the game started in (0: ancient)"
	return CyGame().getStartEra()

def isEveryTurns(iTurns):
	"True on every iTurns-th game turn"
	return CyGame().getGameTurn() % iTurns == 0

def capitalPlot(pPlayer):
	"The plot of the capital (None without a capital)"
	pCity = pPlayer.getCapitalCity()
	if pCity.isNone():
		return None
	return pCity.plot()

def isCoastalCity(pCity):
	"The city touches the sea (an ocean, not a lake)"
	return pCity.isCoastal(gc.getMIN_WATER_SIZE_FOR_OCEAN())

def isOverseasCity(pCity):
	"The city is in another region than the capital of its owner (the regions of Trait Workshop: CyPlot.isOverseas)"
	return pCity.plot().isOverseas(pCity.getOwner())

def isNewWorldCity(pCity):
	"The city is in a region where no player started (CyPlot.isNewWorld)"
	return pCity.plot().isNewWorld()

def isBuildingClassIn(eBuilding, lszBuildingClasses):
	"True if the building is of one of the building classes (['BUILDINGCLASS_GRANARY', 'BUILDINGCLASS_AQUEDUCT']), unique buildings too"
	iBuildingClass = gc.getBuildingInfo(eBuilding).getBuildingClassType()
	for szBuildingClass in lszBuildingClasses:
		if iBuildingClass == gc.getInfoTypeForString(szBuildingClass):
			return True
	return False

def isSpecialBuildingIn(eBuilding, lszSpecialBuildings):
	"True if the building is of one of the special buildings (['SPECIALBUILDING_MONASTERY', 'SPECIALBUILDING_CATHEDRAL']): the monasteries of all religions, etc."
	iSpecialBuilding = gc.getBuildingInfo(eBuilding).getSpecialBuildingType()
	for szSpecialBuilding in lszSpecialBuildings:
		if iSpecialBuilding == gc.getInfoTypeForString(szSpecialBuilding):
			return True
	return False

def countCityReligions(pCity, eExceptReligion = -1):
	"The number of religions in the city, without eExceptReligion (e.g. pPlayer.getStateReligion(): -1 without a state religion, then all count)"
	iNum = 0
	for eReligion in range(gc.getNumReligionInfos()):
		if eReligion != eExceptReligion and pCity.isHasReligion(eReligion):
			iNum += 1
	return iNum

def isUnitClassIn(pUnit, lszUnitClasses):
	"True if the unit is of one of the unit classes (['UNITCLASS_GREAT_GENERAL', 'UNITCLASS_ENGINEER']), unique units too"
	iUnitClass = pUnit.getUnitClassType()
	for szUnitClass in lszUnitClasses:
		if iUnitClass == gc.getInfoTypeForString(szUnitClass):
			return True
	return False

def isTechIn(eTech, lszTechs):
	"True if the tech is one of the techs (['TECH_WRITING', 'TECH_ALPHABET'])"
	for szTech in lszTechs:
		if eTech == gc.getInfoTypeForString(szTech):
			return True
	return False

def isCivicIn(eCivic, lszCivics):
	"True if the civic is one of the civics (['CIVIC_REPRESENTATION', 'CIVIC_UNIVERSAL_SUFFRAGE'])"
	for szCivic in lszCivics:
		if eCivic == gc.getInfoTypeForString(szCivic):
			return True
	return False

def isOnFeature(pUnit, szFeature):
	"True if the unit is on a plot with the feature ('FEATURE_FOREST')"
	return pUnit.plot().getFeatureType() == gc.getInfoTypeForString(szFeature)

def infoDescription(szInfo, eType):
	"The name of an info for messages: szInfo is the class without Cv and Info ('Tech', 'Civic', 'Era', 'Religion', 'Project'), '-' for -1"
	if eType < 0:
		return '-'
	return getattr(gc, 'get' + szInfo + 'Info')(eType).getDescription()

def cityName(pCity):
	"The name of the city for messages, '-' without a city"
	if pCity.isNone():
		return '-'
	return pCity.getName()

## Effects

def showMessage(pPlayer, szKey, tArgs = ()):
	"Shows the text (a key of the text XML with the arguments %s1, %s2... in the tuple tArgs) in the event log of the player"
	szText = CyTranslator().getText(szKey, tArgs)
	CyInterface().addMessage(pPlayer.getID(), True, gc.getEVENT_MESSAGE_TIME(), szText, "", InterfaceMessageTypes.MESSAGE_TYPE_INFO, None, gc.getInfoTypeForString("COLOR_WHITE"), -1, -1, False, False)

def gainGold(pPlayer, iGold):
	"The player gains gold (loses it when iGold is negative)"
	pPlayer.changeGold(iGold)

def gainEspionagePoints(pPlayer, iPoints):
	"The player gains espionage points against each civilization it has met (scaleBySpeed for the game speed)"
	pTeam = gc.getTeam(pPlayer.getTeam())
	for iTeam in range(gc.getMAX_CIV_TEAMS()):
		if iTeam != pPlayer.getTeam() and gc.getTeam(iTeam).isAlive() and pTeam.isHasMet(iTeam):
			pTeam.changeEspionagePointsAgainstTeam(iTeam, iPoints)

def barbarianTribute(pPlayer, iGoldPerCity, szTextKey = 'TXT_KEY_MISC_BARBARIAN_TRIBUTE'):
	"""For PyOnBeginTurn: the player gains iGoldPerCity gold for each barbarian city while at peace with the barbarians, with
	a message (szTextKey, %d1: the gold). Returns the number of those cities"""
	if gc.getTeam(pPlayer.getTeam()).isAtWar(gc.getBARBARIAN_TEAM()):
		return 0
	iCount = gc.getPlayer(gc.getBARBARIAN_PLAYER()).getNumCities()
	if iCount > 0:
		pPlayer.changeGold(iGoldPerCity * iCount)
		showMessage(pPlayer, szTextKey, (iGoldPerCity * iCount,))
	return iCount

def gainProduction(pCity, iProduction):
	"The city adds the production (hammers) to what it builds now: a unit, a building or a project (nothing for a process or nothing to build, or when pCity.isNone(), e.g. pPlot.getWorkingCity() of a plot no city can work)"
	if not pCity.isNone() and iProduction != 0:
		pCity.changeProduction(iProduction)

def gainImprovementProduction(pCity, iProduction):
	"Like gainProduction, but as the production from chopping a forest: added to the next production of the city with its production modifiers, kept while it runs a process, and shown in the production help as from replacing improvements (CyCity.changeImprovementProduction). For PyOnImprovementChanged, e.g. a farm replaced by a workshop. Nothing when pCity.isNone()"
	if not pCity.isNone() and iProduction > 0:
		pCity.changeImprovementProduction(iProduction)

def greatMerchantTradeGold(iTradeProfit):
	"The gold of a trade mission of the great merchant (the default unit of UNITCLASS_MERCHANT: iBaseTrade + iTradeMultiplier * iTradeProfit, times iUnitTradePercent of the game speed, as CvUnit::getTradeGold). iTradeProfit stands for the trade route profit of the target city, e.g. 5 (about a foreign city of size 12). For gold that follows the game speed, e.g. greatMerchantTradeGold(5) / 4"
	kUnit = gc.getUnitInfo(gc.getUnitClassInfo(gc.getInfoTypeForString('UNITCLASS_MERCHANT')).getDefaultUnitIndex())
	return scaleBySpeed(kUnit.getBaseTrade() + kUnit.getTradeMultiplier() * iTradeProfit, 'UnitTrade')

def improvementReplacedValue(eOldImprovement, eNewImprovement, szNewImprovement, dValues):
	"For PyOnImprovementChanged: when the new improvement is szNewImprovement, the value in dValues (improvement types to numbers) of the old improvement, else 0, e.g. improvementReplacedValue(eOld, eNew, 'IMPROVEMENT_WORKSHOP', {'IMPROVEMENT_FARM': 30})"
	if eOldImprovement < 0 or eNewImprovement < 0 or eNewImprovement != gc.getInfoTypeForString(szNewImprovement):
		return 0
	return dValues.get(gc.getImprovementInfo(eOldImprovement).getType(), 0)

def rewardImprovementReplaced(pPlayer, pPlot, eOld, eNew, szNewImprovement, dGoldPercents, dProductions, szGoldMessage = '', szProductionMessage = ''):
	"""For PyOnImprovementChanged: when an improvement of the player is replaced by szNewImprovement, the player gets gold
	and the city that works the plot gets production by the old improvement (improvementReplacedValue).
	dGoldPercents: percent of a quarter of the gold of a trade mission of the great merchant (greatMerchantTradeGold(5) / 4),
	e.g. {'IMPROVEMENT_TOWN': 100}. dProductions: production times the game speed ('Train'), as from chopping
	(gainImprovementProduction), e.g. {'IMPROVEMENT_FARM': 30}. szGoldMessage (text key with the old improvement and the
	gold) and szProductionMessage (text key with the city and the production) are shown to the player if given.
	Returns (gold, production)"""
	iGold = greatMerchantTradeGold(5) * improvementReplacedValue(eOld, eNew, szNewImprovement, dGoldPercents) / 400
	iProduction = scaleBySpeed(improvementReplacedValue(eOld, eNew, szNewImprovement, dProductions), 'Train')
	pCity = pPlot.getWorkingCity()
	if iGold > 0:
		gainGold(pPlayer, iGold)
		if szGoldMessage:
			showMessage(pPlayer, szGoldMessage, (infoDescription('Improvement', eOld), iGold))
	if iProduction > 0 and not pCity.isNone():
		gainImprovementProduction(pCity, iProduction)
		if szProductionMessage:
			showMessage(pPlayer, szProductionMessage, (cityName(pCity), iProduction))
	else:
		iProduction = 0
	return (iGold, iProduction)

def startGoldenAge(pPlayer, iPercent = 100):
	"The player starts a golden age of iPercent % of the usual length (at least 1 turn; like a free golden age: longer if one is going on, and the great people needed for the next one stay the same)"
	pPlayer.changeGoldenAgeTurns(max(1, pPlayer.getGoldenAgeLength() * iPercent / 100))

def extendGoldenAge(pPlayer, eTrait, iTurns):
	"""During a golden age of the player, makes it iTurns turns longer, up to the usual length of a golden age in all
	(CyPlayer.getGoldenAgeLength) for one golden age. The turns already added are kept in the counter of the trait: reset
	it when a golden age starts, <PyOnGoldenAgeStart>pPlayer.setTraitCounter(eTrait, 0)</PyOnGoldenAgeStart>.
	The player gets a message with the turns added (not the turns left: a great person is born before the turn of the golden age is counted down). Returns the number of turns added"""
	if isinstance(eTrait, str):
		eTrait = gc.getInfoTypeForString(eTrait)
	if not pPlayer.isGoldenAge():
		return 0
	iTurns = min(iTurns, pPlayer.getGoldenAgeLength() - pPlayer.getTraitCounter(eTrait))
	if iTurns <= 0:
		return 0
	pPlayer.changeGoldenAgeTurns(iTurns)
	pPlayer.changeTraitCounter(eTrait, iTurns)
	showMessage(pPlayer, 'TXT_KEY_MISC_GOLDEN_AGE_EXTENDED', (iTurns, ))
	return iTurns

def gainCircumnavigationMoves(pPlayer):
	"The team of the player gets the bonus moves of the ships of the first circumnavigation (CIRCUMNAVIGATE_FREE_MOVES), with its message. For PyOnCircumnavigated when iOrder > 1 (the first team gets them anyway). Once per player: a team of two players with the trait gets them twice"
	iMoves = gc.getDefineINT("CIRCUMNAVIGATE_FREE_MOVES")
	gc.getTeam(pPlayer.getTeam()).changeExtraMoves(DomainTypes.DOMAIN_SEA, iMoves)
	showMessage(pPlayer, 'TXT_KEY_MISC_YOU_CIRC_GLOBE', (iMoves,))

def playerData(pPlayer):
	"The dictionary the hooks keep for the player, saved with the game (pickled into the ScriptData of the player)"
	szData = pPlayer.getScriptData()
	if not szData:
		return {}
	return cPickle.loads(szData)

def savePlayerData(pPlayer, dData):
	"Saves the dictionary of playerData"
	pPlayer.setScriptData(cPickle.dumps(dData))

def playerCities(pPlayer):
	"The cities of the player as a list"
	lCities = []
	(pCity, iter) = pPlayer.firstCity(False)
	while pCity is not None and not pCity.isNone():
		lCities.append(pCity)
		(pCity, iter) = pPlayer.nextCity(iter, False)
	return lCities

def attractImmigrants(pPlayer, pPlot, iPopulation, iUnhappyPopulation, lszBonuses = [], iMinPopulation = 1, bOncePerBonus = True,
		szTextKey = 'TXT_KEY_MISC_IMMIGRANTS', szLeftTextKey = 'TXT_KEY_MISC_IMMIGRANTS_LEFT'):
	"""For OnImprovementChanged: people come for the bonus on pPlot from the civilizations the player has met. iPopulation: from
	the largest city of each of them. iUnhappyPopulation: from each of their cities with unhappy citizens (the largest one
	too). A city keeps iMinPopulation. The newcomers go one each to the cities of the player, nearest to the plot first.
	Nothing without a bonus on the plot, or with a bonus not in lszBonuses (['BONUS_GOLD']; an empty list: any).
	bOncePerBonus: a kind of bonus attracts people once a game, counted when somebody came. szTextKey (%s1: the bonus, %d2: the
	people) is shown to the player, szLeftTextKey (%s1: the civilization, %s2: the bonus, %d3: the people) to each
	civilization that lost people. Returns the number of people who came"""
	eBonus = pPlot.getBonusType(pPlayer.getTeam())
	if eBonus < 0:
		return 0
	pBonus = gc.getBonusInfo(eBonus)
	if lszBonuses and pBonus.getType() not in lszBonuses:
		return 0
	dData = playerData(pPlayer)
	lRushed = dData.get('attractImmigrants', [])
	if bOncePerBonus and pBonus.getType() in lRushed:
		return 0
	lCities = []
	for pCity in playerCities(pPlayer):
		lCities.append((plotDistance(pPlot.getX(), pPlot.getY(), pCity.getX(), pCity.getY()), pCity.getID()))
	if not lCities:
		return 0
	lCities.sort()

	pTeam = gc.getTeam(pPlayer.getTeam())
	iTotal = 0
	for ePlayer in range(gc.getMAX_CIV_PLAYERS()):
		pOther = gc.getPlayer(ePlayer)
		if not pOther.isAlive() or pOther.getTeam() == pPlayer.getTeam() or not pTeam.isHasMet(pOther.getTeam()):
			continue
		lOther = playerCities(pOther)
		pLargest = None
		for pCity in lOther:
			if pLargest is None or pCity.getPopulation() > pLargest.getPopulation():
				pLargest = pCity
		iFromPlayer = 0
		for pCity in lOther:
			iTake = 0
			if pCity.getID() == pLargest.getID():
				iTake = iPopulation
			if pCity.angryPopulation(0) > 0:
				iTake += iUnhappyPopulation
			iTake = min(iTake, pCity.getPopulation() - iMinPopulation)
			if iTake > 0:
				pCity.changePopulation(-iTake)
				iFromPlayer += iTake
		if iFromPlayer > 0:
			iTotal += iFromPlayer
			bRevealed = pPlot.isRevealed(pOther.getTeam(), False)
			szText = CyTranslator().getText(szLeftTextKey, (pPlayer.getCivilizationShortDescriptionKey(), pBonus.getTextKey(), iFromPlayer))
			CyInterface().addMessage(ePlayer, False, gc.getEVENT_MESSAGE_TIME(), szText, "AS2D_REVOLTSTART", InterfaceMessageTypes.MESSAGE_TYPE_MAJOR_EVENT, pBonus.getButton(), gc.getInfoTypeForString("COLOR_WARNING_TEXT"), pPlot.getX(), pPlot.getY(), bRevealed, bRevealed)

	# Nobody to come: the next improvement on this kind of bonus tries again
	if iTotal == 0:
		return 0
	if pBonus.getType() not in lRushed:
		dData['attractImmigrants'] = lRushed + [pBonus.getType()]
		savePlayerData(pPlayer, dData)

	for i in range(iTotal):
		pPlayer.getCity(lCities[i % len(lCities)][1]).changePopulation(1)
	szText = CyTranslator().getText(szTextKey, (pBonus.getTextKey(), iTotal))
	CyInterface().addMessage(pPlayer.getID(), False, gc.getEVENT_MESSAGE_TIME(), szText, "AS2D_GOLDAGESTART", InterfaceMessageTypes.MESSAGE_TYPE_MAJOR_EVENT, pBonus.getButton(), gc.getInfoTypeForString("COLOR_POSITIVE_TEXT"), pPlot.getX(), pPlot.getY(), True, True)
	return iTotal

def createUnits(pPlayer, szUnitClass, iNum, pPlot):
	"Creates iNum units of the unit class (the unit of the player's civilization) on the plot. Nothing without a plot."
	eUnit = pPlayer.getCivilizationUnit(gc.getInfoTypeForString(szUnitClass))
	if eUnit == -1 or pPlot is None or pPlot.isNone():
		return
	for i in range(iNum):
		pPlayer.initUnit(eUnit, pPlot.getX(), pPlot.getY(), UnitAITypes.NO_UNITAI, DirectionTypes.DIRECTION_SOUTH)

def createExecutives(pPlayer, eCorporation, iNum, pCity):
	"Creates iNum units that spread the corporation (the executive of the player's civilization) in the city"
	for iUnitClass in range(gc.getNumUnitClassInfos()):
		eUnit = pPlayer.getCivilizationUnit(iUnitClass)
		if eUnit != -1 and gc.getUnitInfo(eUnit).getCorporationSpreads(eCorporation) > 0:
			createUnits(pPlayer, gc.getUnitClassInfo(iUnitClass).getType(), iNum, pCity.plot())
			return

def createMissionaries(pPlayer, eReligion, iNum, pCity):
	"Creates iNum units that spread the religion (the missionary of the player's civilization) in the city"
	for iUnitClass in range(gc.getNumUnitClassInfos()):
		eUnit = pPlayer.getCivilizationUnit(iUnitClass)
		if eUnit != -1 and gc.getUnitInfo(eUnit).getReligionSpreads(eReligion) > 0:
			createUnits(pPlayer, gc.getUnitClassInfo(iUnitClass).getType(), iNum, pCity.plot())
			return

def foundReligionInFirstCity(pPlayer, szReligion):
	"""PyOnCityFounded: when the player founds its first city, founds the religion there with its own slot (the tech of
	the religion founds nothing afterwards). Nothing if the religion is already founded. Returns True if founded"""
	eReligion = gc.getInfoTypeForString(szReligion)
	if eReligion < 0 or pPlayer.getNumCities() != 1 or CyGame().isReligionFounded(eReligion):
		return False
	pPlayer.foundReligion(eReligion, eReligion, True)
	return True

def addBuilding(pCity, szBuildingClass):
	"The city gets the building of the building class (the building of the owner's civilization)"
	pOwner = gc.getPlayer(pCity.getOwner())
	eBuilding = pOwner.getCivilizationBuilding(gc.getInfoTypeForString(szBuildingClass))
	if eBuilding != -1:
		pCity.setNumRealBuilding(eBuilding, 1)

def addColonyBuildings(pCity, lszOverseasBuildings, lszNewWorldBuildings, bCoastalOnly):
	"""For PyOnCityFounded: a city overseas or in the New World (isOverseasCity, isNewWorldCity) gets the buildings of
	the classes in lszOverseasBuildings, and one in the New World also those in lszNewWorldBuildings (addBuilding).
	bCoastalOnly: only a coastal city (isCoastalCity), e.g.
	addColonyBuildings(pCity, ['BUILDINGCLASS_LIGHTHOUSE'], ['BUILDINGCLASS_HARBOR'], True)"""
	if bCoastalOnly and not isCoastalCity(pCity):
		return
	bNewWorld = isNewWorldCity(pCity)
	if bNewWorld or isOverseasCity(pCity):
		for szBuildingClass in lszOverseasBuildings:
			addBuilding(pCity, szBuildingClass)
	if bNewWorld:
		for szBuildingClass in lszNewWorldBuildings:
			addBuilding(pCity, szBuildingClass)

def addCulture(pCity, iCulture):
	"The city gains culture for its owner (the plots of its culture range too)"
	pCity.changeCulture(pCity.getOwner(), iCulture, True)

def countGreatPeopleBorn():
	"""The great people born so far in the cities of all the civilizations of the world, those that are gone too: the same count that makes
	the next one dearer, so without great generals and without the free ones of a technology"""
	return sum([gc.getPlayer(i).getGreatPeopleCreated() for i in range(gc.getMAX_CIV_PLAYERS()) if gc.getPlayer(i).isEverAlive()])

def addCultureForGreatPeople(pCity, iCulturePerPerson):
	"""The city gains culture for each of the great people born so far in the world (countGreatPeopleBorn), scaled by the game speed like the
	great work of an artist, and its owner gets a message. Returns the culture"""
	iPeople = countGreatPeopleBorn()
	iCulture = scaleBySpeed(iPeople * iCulturePerPerson, 'UnitGreatWork')
	if iCulture > 0:
		addCulture(pCity, iCulture)
		showMessage(gc.getPlayer(pCity.getOwner()), 'TXT_KEY_MISC_GREAT_PEOPLE_CULTURE', (iPeople, pCity.getName(), iCulture))
	return iCulture

def addPromotion(pUnit, szPromotion):
	"The unit gains the promotion"
	pUnit.setHasPromotion(gc.getInfoTypeForString(szPromotion), True)

def addRandomPromotion(pUnit, lszPromotions, szTextKey = 'TXT_KEY_MISC_RANDOM_PROMOTION'):
	"""The unit gains one of the promotions of the list that it does not have yet, and the owner gets a message. Returns the promotion,
	-1 if the unit has them all, e.g. addRandomPromotion(pUnit, ['PROMOTION_COMBAT1', 'PROMOTION_DRILL1'])"""
	leMissing = []
	for szPromotion in lszPromotions:
		ePromotion = gc.getInfoTypeForString(szPromotion)
		if ePromotion != -1 and not pUnit.isHasPromotion(ePromotion):
			leMissing.append(ePromotion)
	if len(leMissing) == 0:
		return -1
	ePromotion = leMissing[CyGame().getSorenRandNum(len(leMissing), "Random promotion")]
	pUnit.setHasPromotion(ePromotion, True)
	if szTextKey != '':
		showMessage(gc.getPlayer(pUnit.getOwner()), szTextKey, (pUnit.getNameKey(), gc.getPromotionInfo(ePromotion).getTextKey()))
	return ePromotion

def createConscripts(pPlayer, pCity, iNum):
	"Creates iNum units of what the city can conscript now (CyCity.getConscriptUnit) in the city. Returns the number of units"
	eUnit = pCity.getConscriptUnit()
	if eUnit == -1:
		return 0
	for i in range(iNum):
		pPlayer.initUnit(eUnit, pCity.getX(), pCity.getY(), UnitAITypes.NO_UNITAI, DirectionTypes.DIRECTION_SOUTH)
	return iNum

def createCityConscripts(pPlayer, iMinPopulation):
	"""In the capital and in each city of at least iMinPopulation, one unit of what that city can conscript now
	(CyCity.getConscriptUnit). The player gets a message with the number. Returns the number of units"""
	iNum = 0
	(pCity, iter) = pPlayer.firstCity(False)
	while pCity is not None and not pCity.isNone():
		if pCity.isCapital() or pCity.getPopulation() >= iMinPopulation:
			eUnit = pCity.getConscriptUnit()
			if eUnit != -1:
				pPlayer.initUnit(eUnit, pCity.getX(), pCity.getY(), UnitAITypes.UNITAI_CITY_DEFENSE, DirectionTypes.DIRECTION_SOUTH)
				iNum += 1
		(pCity, iter) = pPlayer.nextCity(iter, False)
	if iNum > 0:
		szText = CyTranslator().getText("TXT_KEY_MISC_CITY_CONSCRIPTS_CREATED", (iNum, ))
		CyInterface().addMessage(pPlayer.getID(), True, gc.getEVENT_MESSAGE_TIME(), szText, "AS2D_UNIT_BUILD_UNIT", InterfaceMessageTypes.MESSAGE_TYPE_MAJOR_EVENT, None, gc.getInfoTypeForString("COLOR_GREEN"), -1, -1, False, False)
	return iNum

def makeCityPlotHills(pCity, szTerrain):
	"The plot of the city becomes a hill of the terrain ('TERRAIN_PLAINS'), e.g. from PyOnCityFounded. A feature that cannot stay on it is removed"
	pPlot = pCity.plot()
	if not pPlot.isHills():
		pPlot.setPlotType(PlotTypes.PLOT_HILLS, True, True)
	eTerrain = gc.getInfoTypeForString(szTerrain)
	if eTerrain != -1 and pPlot.getTerrainType() != eTerrain:
		pPlot.setTerrainType(eTerrain, True, True)
	eFeature = pPlot.getFeatureType()
	if eFeature != -1 and not pPlot.canHaveFeature(eFeature):
		pPlot.setFeatureType(FeatureTypes.NO_FEATURE, -1)

def canMakeStartLake(pPlot, lStarts):
	"""Flat land without a river, a resource, an improvement or a unit, not a starting plot, and with no sea beside it (added by Trait Workshop)"""
	if pPlot.isWater() or not pPlot.isFlatlands() or pPlot.isRiver() or pPlot.isCity():
		return False
	if pPlot.getBonusType(-1) != -1 or pPlot.getImprovementType() != -1 or pPlot.getNumUnits() > 0:
		return False
	if (pPlot.getX(), pPlot.getY()) in lStarts:
		return False
	for iDX in range(-1, 2):
		for iDY in range(-1, 2):
			pLoopPlot = plotXY(pPlot.getX(), pPlot.getY(), iDX, iDY)
			if not pLoopPlot.isNone() and pLoopPlot.isWater() and not pLoopPlot.isLake():
				return False
	return True

def addStartLakes(pPlayer, iNum):
	"""For PyOnGameStart: at least iNum lake plots within the default city radius of the starting plot, e.g. addStartLakes(pPlayer, 2).
	The missing ones are made from land plots there (canMakeStartLake), those beside the starting plot first. Returns the number of
	lakes made (added by Trait Workshop)"""
	pStart = pPlayer.getStartingPlot()
	if pStart is None or pStart.isNone():
		return 0
	lStarts = []
	for iPlayer in range(gc.getMAX_CIV_PLAYERS()):
		pLoopStart = gc.getPlayer(iPlayer).getStartingPlot()
		if gc.getPlayer(iPlayer).isAlive() and pLoopStart is not None and not pLoopStart.isNone():
			lStarts.append((pLoopStart.getX(), pLoopStart.getY()))
	iLakes = 0
	lpBeside = []
	lpOthers = []
	for iDX in range(-2, 3):
		for iDY in range(-2, 3):
			if (iDX == 0 and iDY == 0) or (abs(iDX) == 2 and abs(iDY) == 2):
				continue
			pPlot = plotXY(pStart.getX(), pStart.getY(), iDX, iDY)
			if pPlot.isNone():
				continue
			if pPlot.isLake():
				iLakes += 1
			elif max(abs(iDX), abs(iDY)) == 1:
				lpBeside.append(pPlot)
			else:
				lpOthers.append(pPlot)
	iMade = 0
	for lpPlots in (lpBeside, lpOthers):
		while iLakes + iMade < iNum:
			# Checked again after each lake
			lpValid = [pPlot for pPlot in lpPlots if canMakeStartLake(pPlot, lStarts)]
			if not lpValid:
				break
			pPlot = lpValid[CyGame().getSorenRandNum(len(lpValid), "Start lake")]
			pPlot.setPlotType(PlotTypes.PLOT_OCEAN, True, True)
			iMade += 1
	return iMade

def cityBonusPlots(pCity, eBonus):
	"""The free tiles where addCityBonuses can put the resource: those beside the city, or without one the others in its radius. Not
	the tiles of other players, with an improvement or of a lake"""
	lpBeside = []
	lpOthers = []
	for i in range(pCity.getNumCityPlots()):
		pPlot = pCity.getCityIndexPlot(i)
		if pPlot is None or pPlot.isNone() or pPlot.isCity() or pPlot.isLake() or pPlot.getImprovementType() != -1:
			continue
		if pPlot.getOwner() not in (-1, pCity.getOwner()) or not pPlot.canHaveBonus(eBonus, True):
			continue
		if stepDistance(pCity.getX(), pCity.getY(), pPlot.getX(), pPlot.getY()) == 1:
			lpBeside.append(pPlot)
		else:
			lpOthers.append(pPlot)
	return lpBeside or lpOthers

def isDistantCity(pPlayer, pCity, iMinCoastalDistance):
	"""The city is on another landmass than the capital, or on the same one, on the coast and at least iMinCoastalDistance plots
	from the capital (0: only another landmass). The capital itself is never distant"""
	pCapital = pPlayer.getCapitalCity()
	if pCapital is None or pCapital.isNone() or pCapital.getID() == pCity.getID():
		return False
	if pCity.area().getID() != pCapital.area().getID():
		return True
	return iMinCoastalDistance > 0 and isCoastalCity(pCity) and plotDistance(pCity.getX(), pCity.getY(), pCapital.getX(), pCapital.getY()) >= iMinCoastalDistance

def grantNextBonus(pPlayer, eTrait, pCity, lszBonuses, iNum, iMinCoastalDistance, szTextKey = 'TXT_KEY_MISC_CITY_GRANTED_BONUS'):
	"""For PyOnCityFounded: a distant city (isDistantCity) produces iNum of the next resource of the list, each resource once in a
	game (the counter of the trait: do not use it for something else). No improvement and no tech is needed. Returns the resource, -1
	if none, e.g. grantNextBonus(pPlayer, eTrait, pCity, ['BONUS_SPICES', 'BONUS_INCENSE'], 2, 10)"""
	iGranted = pPlayer.getTraitCounter(eTrait)
	if iGranted >= len(lszBonuses) or not isDistantCity(pPlayer, pCity, iMinCoastalDistance):
		return -1
	pPlayer.changeTraitCounter(eTrait, 1)
	eBonus = gc.getInfoTypeForString(lszBonuses[iGranted])
	if eBonus == -1:
		return -1
	pCity.changeFreeBonus(eBonus, iNum)
	if szTextKey != '':
		showMessage(pPlayer, szTextKey, (pCity.getNameKey(), iNum, gc.getBonusInfo(eBonus).getTextKey()))
	return eBonus

def addCityBonuses(pCity, lszBonuses, iNum, szImprovement = '', iNumImproved = 0, szTextKey = 'TXT_KEY_MISC_CITY_BONUSES'):
	"""For PyOnCityFounded: iNum resources of the kinds in lszBonuses appear on random free tiles, beside the city if there is room
	(cityBonusPlots). Each kind comes once before any comes again, and only on its terrain (the latitude does not matter).
	The first iNumImproved of them get the improvement szImprovement at once, without its tech, e.g.
	addCityBonuses(pCity, ['BONUS_FISH', 'BONUS_CRAB', 'BONUS_CLAM'], 2, 'IMPROVEMENT_FISHING_BOATS', 1). The owner gets a message
	(szTextKey, %s1: the city, %s2: the resources; '' for none). Returns the number of resources"""
	leKinds = [gc.getInfoTypeForString(szBonus) for szBonus in lszBonuses]
	eImprovement = -1
	if szImprovement:
		eImprovement = gc.getInfoTypeForString(szImprovement)
	leLeft = []
	lszNames = []
	while len(lszNames) < iNum:
		if not leLeft:
			leLeft = list(leKinds)
			if not leLeft:
				break
		eBonus = leLeft.pop(CyGame().getSorenRandNum(len(leLeft), "City bonus kind"))
		lpPlots = cityBonusPlots(pCity, eBonus)
		if not lpPlots:
			leKinds.remove(eBonus)
			continue
		pPlot = lpPlots[CyGame().getSorenRandNum(len(lpPlots), "City bonus plot")]
		pPlot.setBonusType(eBonus)
		if len(lszNames) < iNumImproved and eImprovement != -1 and pPlot.canHaveImprovement(eImprovement, TeamTypes.NO_TEAM, False):
			pPlot.setImprovementType(eImprovement)
		lszNames.append(infoDescription('Bonus', eBonus))
	if lszNames and szTextKey:
		showMessage(gc.getPlayer(pCity.getOwner()), szTextKey, (cityName(pCity), ', '.join(lszNames)))
	return len(lszNames)

ROUTE_COST_EXISTING = 1		# a plot with a route at least as good
ROUTE_COST_PER_MOVE = 10	# a plot without it, per movement point of its terrain, feature and hills
ROUTE_COST_RIVER = 30		# crossing a river (a unit without a bridge uses all its moves there)
ROUTE_COST_RIVER_DIAGONAL = 30	# more for crossing a river diagonally, at a corner of the river

def hasRouteAtLeast(pPlot, iRouteValue):
	"The plot has a route at least as good as the value (CvRouteInfo value: road 1, railroad 2)"
	eOldRoute = pPlot.getRouteType()
	return eOldRoute != -1 and gc.getRouteInfo(eOldRoute).getValue() >= iRouteValue

def routeStepCost(pFromPlot, pPlot, iDX, iDY, iRouteValue):
	"The cost of the step to the plot for buildRouteToCapital (see the ROUTE_COST_ constants)"
	if hasRouteAtLeast(pPlot, iRouteValue):
		iCost = ROUTE_COST_EXISTING
	else:
		eFeature = pPlot.getFeatureType()
		if eFeature != -1:
			iMoves = gc.getFeatureInfo(eFeature).getMovementCost()
		else:
			iMoves = gc.getTerrainInfo(pPlot.getTerrainType()).getMovementCost()
		if pPlot.isHills():
			iMoves += gc.getDefineINT("HILLS_EXTRA_MOVEMENT")
		iCost = ROUTE_COST_PER_MOVE * iMoves
	if pFromPlot.isRiverCrossing(directionXY(iDX, iDY)):
		iCost += ROUTE_COST_RIVER
		if iDX != 0 and iDY != 0:
			iCost += ROUTE_COST_RIVER_DIAGONAL
	return iCost

def buildRouteToCapital(pCity, szRoute, iMaxDistance):
	"""Builds the route ('ROUTE_ROAD') from the city to the capital of its owner, e.g. from PyOnCityFounded, when a land
	path of at most iMaxDistance plots joins them. The techs do not matter. The path goes over land of the same area,
	not over impassable plots, and only over plots without owner or of the team of the owner. Of those paths it takes
	the cheapest one, like the path of a worker: rough terrain and river crossings (diagonal ones most) cost more,
	existing routes almost nothing (the ROUTE_COST_ constants). A plot keeps a route at least as good (CvRouteInfo
	value: a railroad stays a railroad). Returns the number of plots that got the route, -1 without a path"""
	pPlayer = gc.getPlayer(pCity.getOwner())
	pCapital = pPlayer.getCapitalCity()
	eRoute = gc.getInfoTypeForString(szRoute)
	if pCapital.isNone() or eRoute == -1:
		return -1
	iRouteValue = gc.getRouteInfo(eRoute).getValue()
	iTeam = pPlayer.getTeam()
	pStart = pCity.plot()
	iStartX = pStart.getX()
	iStartY = pStart.getY()
	iGoalX = pCapital.getX()
	iGoalY = pCapital.getY()
	iArea = pStart.getArea()
	if iStartX == iGoalX and iStartY == iGoalY:
		return 0
	if stepDistance(iStartX, iStartY, iGoalX, iGoalY) > iMaxDistance or pCapital.plot().getArea() != iArea:
		return -1
	# Dijkstra by cost over the states (x, y, number of plots), so that the cheapest path within iMaxDistance plots wins.
	# dCosts[(x, y)] is the list of (number of plots, cost) reached so far; a state is dropped if one with fewer or
	# as many plots costs as little
	dCosts = {(iStartX, iStartY): [(0, 0)]}
	dParent = {}
	lHeap = [(0, 0, iStartX, iStartY)]
	tGoal = None
	while lHeap:
		iCost, iSteps, iX, iY = heapq.heappop(lHeap)
		if iX == iGoalX and iY == iGoalY:
			tGoal = (iX, iY, iSteps)
			break
		pFromPlot = CyMap().plot(iX, iY)
		for iDX in (-1, 0, 1):
			for iDY in (-1, 0, 1):
				if iDX == 0 and iDY == 0:
					continue
				pPlot = plotXY(iX, iY, iDX, iDY)
				if pPlot.isNone() or pPlot.isWater() or pPlot.isImpassable() or pPlot.getArea() != iArea:
					continue
				if pPlot.getOwner() != -1 and pPlot.getTeam() != iTeam:
					continue
				iNewX = pPlot.getX()
				iNewY = pPlot.getY()
				iNewSteps = iSteps + 1
				if iNewSteps + stepDistance(iNewX, iNewY, iGoalX, iGoalY) > iMaxDistance:
					continue
				iNewCost = iCost + routeStepCost(pFromPlot, pPlot, iDX, iDY, iRouteValue)
				lReached = dCosts.setdefault((iNewX, iNewY), [])
				bDominated = False
				for (iOldSteps, iOldCost) in lReached:
					if iOldSteps <= iNewSteps and iOldCost <= iNewCost:
						bDominated = True
						break
				if bDominated:
					continue
				lReached.append((iNewSteps, iNewCost))
				dParent[(iNewX, iNewY, iNewSteps)] = (iX, iY, iSteps)
				heapq.heappush(lHeap, (iNewCost, iNewSteps, iNewX, iNewY))
	if tGoal is None:
		return -1
	iNum = 0
	tNode = tGoal
	while tNode[2] > 0:
		pPlot = CyMap().plot(tNode[0], tNode[1])
		if not pPlot.isCity() and not hasRouteAtLeast(pPlot, iRouteValue):
			pPlot.setRouteType(eRoute)
			iNum += 1
		tNode = dParent[tNode]
	return iNum

def gainTraitForTurns(pPlayer, szTrait, iTurns):
	"The player has the trait for iTurns turns (CyPlayer.setTraitTurns). If it is already temporary, the longer of the two counts (no stacking). Scale by game speed with scaleBySpeed(iTurns, 'GoldenAge') if wanted"
	eTrait = gc.getInfoTypeForString(szTrait)
	if eTrait == -1 or iTurns <= 0:
		return
	pPlayer.setTraitTurns(eTrait, max(pPlayer.getTraitTurns(eTrait), iTurns))

def gainTrait(pPlayer, szTrait):
	"The player gets the trait for good (CyPlayer.changeFreeTraitCount), unless the player already has it. Returns True when it was given now (also used by chooseGreatPeopleByCalendar)"
	eTrait = gc.getInfoTypeForString(szTrait)
	if eTrait == -1 or pPlayer.hasTrait(eTrait):
		return False
	pPlayer.changeFreeTraitCount(eTrait, 1)
	return True

def addTraitCounter(pPlayer, eTrait, iChange):
	"Adds iChange to the counter of the trait (CyPlayer.changeTraitCounter; eTrait of the hook, or the name of a trait as a string) and returns the new value"
	if isinstance(eTrait, str):
		eTrait = gc.getInfoTypeForString(eTrait)
	pPlayer.changeTraitCounter(eTrait, iChange)
	return pPlayer.getTraitCounter(eTrait)

def countEvery(pPlayer, eTrait, iEvery):
	"Adds 1 to the counter of the trait and returns True every iEvery-th time (the counter is then 0 again)"
	if isinstance(eTrait, str):
		eTrait = gc.getInfoTypeForString(eTrait)
	if addTraitCounter(pPlayer, eTrait, 1) >= iEvery:
		pPlayer.setTraitCounter(eTrait, 0)
		return True
	return False

def healUnit(pUnit, iPercent):
	"The unit heals iPercent of its max hit points"
	pUnit.changeDamage(-(pUnit.maxHitPoints() * iPercent / 100), PlayerTypes.NO_PLAYER)

def gainExperience(pUnit, iExperience):
	"""The unit gains iExperience experience. Not from combat: no experience modifiers, no great general points and
	no cap (promotions with iFreeXPCap only stop iFreeXPPerTurn)"""
	pUnit.changeExperience(iExperience, -1, False, False, False)

def keepExperienceOnUpgrade(pUnit):
	"""The unit counts as led by a great general of its own type (CyUnit.setLeaderUnitType), the same status as a unit
	a great general joined: an upgrade keeps all its experience instead of cutting it to MAX_EXPERIENCE_AFTER_UPGRADE,
	the upgraded unit keeps the status, and all players get the general killed message when it is killed"""
	pUnit.setLeaderUnitType(pUnit.getUnitType())

# The promotions of createPartisans: the first one at the culture level poor, all six at legendary
PARTISAN_PROMOTIONS = ['PROMOTION_COMBAT1', 'PROMOTION_COMBAT2', 'PROMOTION_COMBAT3', 'PROMOTION_COMBAT4', 'PROMOTION_COMBAT5', 'PROMOTION_COMBAT6']

def isPartisanPlot(pPlot, pPlayer):
	"A land plot where createPartisans can place a unit of the player: not impassable, no city, no unit at war with the player"
	if pPlot is None or pPlot.isNone():
		return False
	if pPlot.isWater() or pPlot.isImpassable() or pPlot.isCity():
		return False
	pTeam = gc.getTeam(pPlayer.getTeam())
	for i in range(pPlot.getNumUnits()):
		if pTeam.isAtWar(pPlot.getUnit(i).getTeam()):
			return False
	return True

def createPartisans(pPlayer, pCity, iNum, iCultureLevel):
	"""Creates iNum units of what the capital of the player can conscript now (CyCity.getConscriptUnit) on random plots next to
	the city (2 plots away if none of them is free, see isPartisanPlot). Each unit gains the Combat promotions up to the culture
	level (PARTISAN_PROMOTIONS: Combat I at poor ... Combat VI at legendary). The player gets a message. Nothing without a capital,
	a unit to conscript or a free plot. For PyOnCityLost (pCity is no longer the player's)"""
	pCapital = pPlayer.getCapitalCity()
	if pCapital is None or pCapital.isNone():
		return
	eUnit = pCapital.getConscriptUnit()
	if eUnit == -1 or iNum <= 0:
		return
	listPlots = []
	for iRange in (1, 2):
		for iDX in range(-iRange, iRange + 1):
			for iDY in range(-iRange, iRange + 1):
				if max(abs(iDX), abs(iDY)) == iRange:
					pPlot = plotXY(pCity.getX(), pCity.getY(), iDX, iDY)
					if isPartisanPlot(pPlot, pPlayer):
						listPlots.append(pPlot)
		if len(listPlots) > 0:
			break
	if len(listPlots) == 0:
		return
	listPromotions = []
	for i in range(min(iCultureLevel, len(PARTISAN_PROMOTIONS))):
		listPromotions.append(gc.getInfoTypeForString(PARTISAN_PROMOTIONS[i]))
	for i in range(iNum):
		pPlot = listPlots[CyGame().getSorenRandNum(len(listPlots), "Partisan placement")]
		pUnit = pPlayer.initUnit(eUnit, pPlot.getX(), pPlot.getY(), UnitAITypes.UNITAI_ATTACK, DirectionTypes.DIRECTION_SOUTH)
		for ePromotion in listPromotions:
			pUnit.setHasPromotion(ePromotion, True)
	szText = CyTranslator().getText("TXT_KEY_MISC_PARTISANS_CREATED", (pCity.getNameKey(), iNum))
	CyInterface().addMessage(pPlayer.getID(), True, gc.getEVENT_MESSAGE_TIME(), szText, "AS2D_UNIT_BUILD_UNIT", InterfaceMessageTypes.MESSAGE_TYPE_MAJOR_EVENT, gc.getUnitInfo(eUnit).getButton(), gc.getInfoTypeForString("COLOR_GREEN"), pCity.getX(), pCity.getY(), True, True)

def createBarbarianUnits(pCity, szUnitClass, iNum, iRange):
	"""Creates iNum barbarian units of the unit class (the unit of the barbarians' civilization), each on a random land plot within
	iRange plots of the city: not the city plot, not impassable, no city, no unit. For the random events (the thieves of a story).
	Nothing with the option No Barbarians or without a free plot. Returns the number of units created"""
	if pCity is None or pCity.isNone() or CyGame().isOption(GameOptionTypes.GAMEOPTION_NO_BARBARIANS):
		return 0
	pBarbarian = gc.getPlayer(gc.getBARBARIAN_PLAYER())
	eUnit = pBarbarian.getCivilizationUnit(gc.getInfoTypeForString(szUnitClass))
	if eUnit == -1:
		return 0
	listPlots = []
	for iDX in range(-iRange, iRange + 1):
		for iDY in range(-iRange, iRange + 1):
			pPlot = plotXY(pCity.getX(), pCity.getY(), iDX, iDY)
			if pPlot.isNone() or pPlot.isWater() or pPlot.isImpassable() or pPlot.isCity() or pPlot.getNumUnits() > 0:
				continue
			listPlots.append(pPlot)
	iCreated = 0
	while iCreated < iNum and len(listPlots) > 0:
		pPlot = listPlots.pop(CyGame().getSorenRandNum(len(listPlots), "Barbarian units of an event"))
		pBarbarian.initUnit(eUnit, pPlot.getX(), pPlot.getY(), UnitAITypes.UNITAI_ATTACK, DirectionTypes.DIRECTION_SOUTH)
		iCreated += 1
	return iCreated

def showPlotMessage(pPlayer, szKey, tArgs, szButton, pPlot):
	"As showMessage, with the button and an arrow to the plot: a click on the message shows it"
	szText = CyTranslator().getText(szKey, tArgs)
	CyInterface().addMessage(pPlayer.getID(), True, gc.getEVENT_MESSAGE_TIME(), szText, "", InterfaceMessageTypes.MESSAGE_TYPE_INFO, szButton, gc.getInfoTypeForString("COLOR_WHITE"), pPlot.getX(), pPlot.getY(), True, True)

def seenEnemyUnits(pPlot, lePlayers, eTeam):
	"How many units of these players the team sees on the plot, with the cargo of the ships"
	iCount = 0
	if pPlot.isVisible(eTeam, False):
		for i in range(pPlot.getNumUnits()):
			pUnit = pPlot.getUnit(i)
			if pUnit.getOwner() in lePlayers and not pUnit.isInvisible(eTeam, False):
				iCount += 1 + pUnit.getCargo()
	return iCount

def fleetsInOurWaters(eTeam, lePlayers):
	"The plots in the waters of the team with a ship of these players that the team sees"
	dPlots = {}
	for ePlayer in lePlayers:
		pPlayer = gc.getPlayer(ePlayer)
		(pUnit, iter) = pPlayer.firstUnit(False)
		while pUnit:
			if pUnit.getDomainType() == DomainTypes.DOMAIN_SEA:
				pPlot = pUnit.plot()
				if pPlot.isWater() and pPlot.getTeam() == eTeam and seenEnemyUnits(pPlot, [ePlayer], eTeam) > 0:
					dPlots[(pPlot.getX(), pPlot.getY())] = pPlot
			(pUnit, iter) = pPlayer.nextUnit(iter, False)
	return dPlots.values()

def summonAtEnemyFleet(pPlayer, eTrait, szUnitClass, iTurns, iMaxPerWar, iMinUnits = 1, szTextKey = 'TXT_KEY_MISC_SUMMONED_AT_FLEET', szEnemyTextKey = 'TXT_KEY_MISC_SUMMONED_AT_OUR_FLEET'):
	"""For PyOnTurnStart: in a war that others declared on the player, a unit of the class appears beside an enemy fleet in the waters of
	the player, for iTurns turns (0: it stays), at most iMaxPerWar times (the counter of the trait, 0 again when no such war is left) and
	one at a time. The plot: water without units (no lake, no ice) beside a ship of an attacker, with the most units of the attackers on
	and around it, the cargo too, but at least iMinUnits. The player (szTextKey) and the attackers around it (szEnemyTextKey) get a
	message (%s1: the unit, %s2: the other nation; '' for none). Returns True if the unit appeared"""
	eTeam = pPlayer.getTeam()
	if not gc.getTeam(eTeam).isAtDefensiveWar():
		if pPlayer.getTraitCounter(eTrait) != 0:
			pPlayer.setTraitCounter(eTrait, 0)
		return False
	eUnitClass = gc.getInfoTypeForString(szUnitClass)
	eUnit = pPlayer.getCivilizationUnit(eUnitClass)
	if eUnit == -1 or pPlayer.getTraitCounter(eTrait) >= iMaxPerWar or pPlayer.getUnitClassCount(eUnitClass) > 0:
		return False
	leAttackers = []
	for ePlayer in range(gc.getMAX_CIV_PLAYERS()):
		pLoopPlayer = gc.getPlayer(ePlayer)
		if pLoopPlayer.isAlive() and gc.getTeam(pLoopPlayer.getTeam()).isAtWar(eTeam) and gc.getTeam(pLoopPlayer.getTeam()).isWarDeclaredOn(eTeam):
			leAttackers.append(ePlayer)
	iBest = max(iMinUnits, 1)
	lpBest = []
	dSeen = {}
	for pFleetPlot in fleetsInOurWaters(eTeam, leAttackers):
		for iDX in range(-1, 2):
			for iDY in range(-1, 2):
				pPlot = plotXY(pFleetPlot.getX(), pFleetPlot.getY(), iDX, iDY)
				if pPlot.isNone() or dSeen.has_key((pPlot.getX(), pPlot.getY())):
					continue
				dSeen[(pPlot.getX(), pPlot.getY())] = True
				if not pPlot.isWater() or pPlot.isLake() or pPlot.isImpassable() or pPlot.getNumUnits() > 0:
					continue
				iUnits = 0
				for iDX2 in range(-1, 2):
					for iDY2 in range(-1, 2):
						pLoopPlot = plotXY(pPlot.getX(), pPlot.getY(), iDX2, iDY2)
						if not pLoopPlot.isNone():
							iUnits += seenEnemyUnits(pLoopPlot, leAttackers, eTeam)
				if iUnits > iBest:
					iBest = iUnits
					lpBest = []
				if iUnits == iBest:
					lpBest.append(pPlot)
	if not lpBest:
		return False
	lpBest.sort(lambda pA, pB: cmp((pA.getX(), pA.getY()), (pB.getX(), pB.getY())))
	pPlot = lpBest[CyGame().getSorenRandNum(len(lpBest), "Unit beside an enemy fleet")]
	pUnit = pPlayer.initUnit(eUnit, pPlot.getX(), pPlot.getY(), UnitAITypes.NO_UNITAI, DirectionTypes.DIRECTION_SOUTH)
	pUnit.setDuration(iTurns)
	addTraitCounter(pPlayer, eTrait, 1)
	lszNames = []
	for ePlayer in leAttackers:
		pEnemy = gc.getPlayer(ePlayer)
		bNear = False
		for iDX in range(-1, 2):
			for iDY in range(-1, 2):
				pLoopPlot = plotXY(pPlot.getX(), pPlot.getY(), iDX, iDY)
				if not pLoopPlot.isNone() and seenEnemyUnits(pLoopPlot, [ePlayer], eTeam) > 0:
					bNear = True
		if bNear:
			lszNames.append(pEnemy.getCivilizationShortDescription(0))
			if szEnemyTextKey:
				showPlotMessage(pEnemy, szEnemyTextKey, (pUnit.getName(), pPlayer.getCivilizationShortDescription(0)), pUnit.getButton(), pPlot)
	if szTextKey:
		showPlotMessage(pPlayer, szTextKey, (pUnit.getName(), ', '.join(lszNames)), pUnit.getButton(), pPlot)
	return True

def raiseLabyrinth(pPlayer, bAggressor, iOpenPercent, iGateEdges, szMessageKey = 'TXT_KEY_MISC_LABYRINTH_RAISED'):
	"""For PyOnWarDeclared: when a war is declared on the player (bAggressor false) and its land has no walls yet, the land
	becomes a labyrinth (CyPlayer.makeLabyrinth, CvLabyrinth.cpp). Walls stand on the edges between its plots, so that one way
	joins any two plots (no city is shut in; peaks and water split the land into parts), but iOpenPercent % of the other edges
	stay open. The outer edges, to other land and to water, get walls too, with a gate on one in iGateEdges of them (at least one
	on land and one on the water of each part; 0: no outer walls). Units of the teams at war with the player cannot cross a wall.
	The walls stay while the war goes on and go when the player is at peace with every civilization; a plot that changes owner
	loses its walls. A message (szMessageKey, %s1: the name of the civilization) goes to the player and to the players at war
	with it. Returns True if walls were built"""
	if bAggressor:
		return False
	if not pPlayer.makeLabyrinth(iOpenPercent, iGateEdges):
		return False
	pTeam = gc.getTeam(pPlayer.getTeam())
	szName = pPlayer.getCivilizationShortDescription(0)
	for iLoopPlayer in range(gc.getMAX_CIV_PLAYERS()):
		pLoopPlayer = gc.getPlayer(iLoopPlayer)
		if pLoopPlayer.isAlive() and (iLoopPlayer == pPlayer.getID() or pTeam.isAtWar(pLoopPlayer.getTeam())):
			showMessage(pLoopPlayer, szMessageKey, (szName,))
	return True

def stopTheWorld(pPlayer, iTurns = 1, szMessageKey = 'TXT_KEY_MISC_WORLD_STOPPED', szStoppedMessageKey = 'TXT_KEY_MISC_WORLD_STOPPED_US', iWarMultiplier = 1):
	"""The other civilizations stand still for their next iTurns turns: they are in anarchy (the Spiritual ones too) and none of their
	units can move or attack. The units still defend and heal. The units of the barbarians stop too. The civilizations at war with the
	player stand still iTurns * iWarMultiplier turns (not the barbarians). The team of the player and its vassals go on as usual.
	For PyOnBuilt of a project, or anything else that happens in the turn of the player. The turns are not scaled by the game speed:
	pass scaleBySpeed(2, 'Anarchy') for that. They are added to an anarchy that is already there, so two calls in one turn stop the
	others twice as long. Messages: szMessageKey to the player, its team and its vassals (%d1: iTurns, %d2: the turns of those at
	war), szStoppedMessageKey to the civilizations that stand still (%d1: their turns); '' for no message"""
	bSimultaneous = CyGame().isMPOption(MultiplayerOptionTypes.MPOPTION_SIMULTANEOUS_TURNS)
	for iLoopPlayer in range(gc.getMAX_PLAYERS()):
		pLoopPlayer = gc.getPlayer(iLoopPlayer)
		iStoppedTurns = iTurns
		if not pLoopPlayer.isBarbarian():
			if not pLoopPlayer.isAlive():
				continue
			if pLoopPlayer.getTeam() == pPlayer.getTeam() or gc.getTeam(pLoopPlayer.getTeam()).isVassal(pPlayer.getTeam()):
				if szMessageKey:
					showMessage(pLoopPlayer, szMessageKey, (iTurns, iTurns * iWarMultiplier))
				continue
			if gc.getTeam(pPlayer.getTeam()).isAtWar(pLoopPlayer.getTeam()):
				iStoppedTurns = iTurns * iWarMultiplier
			pLoopPlayer.changeAnarchyTurns(iStoppedTurns)
			if szStoppedMessageKey:
				showMessage(pLoopPlayer, szStoppedMessageKey, (iStoppedTurns,))
		# The timer of a unit goes down at the start of the turn of its owner, before the unit can move: 1 is what is left of a turn
		# that is over, 2 stops the next turn. With simultaneous turns the players before this one have started the turn already
		iMinTimer = 1
		if bSimultaneous and iLoopPlayer < pPlayer.getID():
			iMinTimer = 0
		(pUnit, iter) = pLoopPlayer.firstUnit(False)
		while pUnit:
			pUnit.setImmobileTimer(max(pUnit.getImmobileTimer(), iMinTimer) + iStoppedTurns)
			(pUnit, iter) = pLoopPlayer.nextUnit(iter, False)

def receiveModNetMessage(iData1, iData2, iData3, iData4, iData5):
	"The messages of this file from CvEventManager.onModNetMessage (on every computer). Returns True if the message was one of them"
	if iData1 == MOD_NET_MESSAGE_CHOOSE_GREAT_PERSON:
		# iData2: player, iData3: trait, iData4: bit of greatPeopleUnitClasses
		if iData2 >= 0 and iData2 < gc.getMAX_PLAYERS() and iData3 >= 0 and iData3 < gc.getNumTraitInfos():
			pPlayer = gc.getPlayer(iData2)
			if applyGreatPersonChoice(pPlayer, iData3, iData4):
				if greatPersonChoiceState(pPlayer, iData3)[1] > 0:
					offerGreatPersonChoice(pPlayer, iData3)
		return True
	if iData1 == MOD_NET_MESSAGE_CHOOSE_TREATY_ZONE:
		# iData2: player, iData3: trait, iData4: side
		if iData2 >= 0 and iData2 < gc.getMAX_PLAYERS() and iData3 >= 0 and iData3 < gc.getNumTraitInfos():
			applyTreatyZoneChoice(gc.getPlayer(iData2), iData3, iData4)
		return True
	if iData1 == MOD_NET_MESSAGE_CHOOSE_TREATY_TERMS:
		# iData2: founder, iData3: player of the zone, iData4: city of the founder, iData5: the terms + NUM_TREATY_TERMS *
		# (the gold + TREATY_TERMS_GOLD_LIMIT * (the building + 1))
		if iData2 >= 0 and iData2 < gc.getMAX_PLAYERS() and iData3 >= 0 and iData3 < gc.getMAX_PLAYERS() and iData5 >= 0:
			pCity = gc.getPlayer(iData2).getCity(iData4)
			iGoldAndBuilding = iData5 / NUM_TREATY_TERMS
			applyTreatyTerms(gc.getPlayer(iData3), pCity, iData5 % NUM_TREATY_TERMS, iGoldAndBuilding % TREATY_TERMS_GOLD_LIMIT, iGoldAndBuilding / TREATY_TERMS_GOLD_LIMIT - 1)
		return True
	if iData1 == MOD_NET_MESSAGE_ERASE_RELIGION:
		# iData2: player, iData3: religion, iData4: gold for each building, iData5: the anarchy and the attitude (applyReligionErasure)
		if iData2 >= 0 and iData2 < gc.getMAX_PLAYERS() and iData3 >= 0 and iData3 < gc.getNumReligionInfos() and iData5 >= 0:
			applyReligionErasure(gc.getPlayer(iData2), iData3, iData4, iData5)
		return True
	return False

def infoTypeOrNone(szType):
	"The number of the type szType ('RELIGION_JUDAISM'), -1 for None or an empty name"
	if not szType:
		return -1
	return gc.getInfoTypeForString(szType)

def excommunicate(pTarget, szVote, szVoteSource):
	"""Excommunicates pTarget without a vote (CyPlayer.excommunicate), with the values of Excommunication of the vote szVote
	('VOTE_EXCOMMUNICATE'): anarchy, the trade stopped with the voting members of szVoteSource ('DIPLOVOTE_POPE'), unhappiness,
	attitude and their decay. The religion is the religion of the vote source, or the state religion of pTarget without one
	(with neither, only the anarchy and the trade). pTarget gets a message"""
	pTarget.excommunicate(gc.getInfoTypeForString(szVote), gc.getInfoTypeForString(szVoteSource))

def startCrusade(pTarget, szVote, pLeader = None, szVoteSource = None, szReligion = None, bAtWar = False, bDeclareWar = True, iTurns = -1, bCheckCooldown = False, szMessageKey = ''):
	"""A crusade (a holy war) against pTarget without a vote (CyPlayer.startCrusade). Its effects are the tags of Crusade of
	the vote szVote: the turns, no peace, the promotion and the traits of the crusaders (CrusaderTraits), the traits of pTarget
	(TargetTraits), the attitude, the cooldown, the end when pTarget takes the religion of the crusade (bEndOnConversion).
	The vote does not have to be one a vote source can choose. The candidates: pLeader (a CyPlayer), the voting members of
	szVoteSource ('DIPLOVOTE_POPE'), the players with szReligion as their state religion, and with bAtWar the players at war
	with pTarget; None leaves one out. With bDeclareWar the candidates declare war on pTarget; the candidates at war with it are
	the crusaders. The religion of the crusade is szReligion, or the religion of szVoteSource without it. iTurns -1 is iTurns of
	the vote (both times the anarchy percent of the game speed). With bCheckCooldown nothing happens while the cooldown of an
	earlier crusade against pTarget runs. The message szMessageKey (%s1: the civilization of pTarget; empty for the default)
	goes to pTarget and the crusaders. Returns True if the crusade began"""
	eLeader = -1
	if pLeader:
		eLeader = pLeader.getID()
	return pTarget.startCrusade(gc.getInfoTypeForString(szVote), eLeader, infoTypeOrNone(szVoteSource), infoTypeOrNone(szReligion), bAtWar, bDeclareWar, iTurns, bCheckCooldown, szMessageKey)

def setMapWrap(bWrapX, bWrapY, bMeltIce):
	"""Connects the east and west edges of the map (bWrapX) and the north and south edges (bWrapY), and melts all the ice of the
	map (bMeltIce), on top of the wrapping of the map and the MapWrap of the traits (CyMap.setExtraWrap): False does not
	disconnect an edge that the map or a trait connects, nor bring back ice that a trait melts. It stays until it is called
	again (saved). The changes are those of MapWrap of the traits (the cities, their culture, the sight, the paths)"""
	CyMap().setExtraWrap(bWrapX, bWrapY, bMeltIce)

def setIndependenceMaster(pPlayer, iPeacePercent = -1, iCityPercent = -1, iEliminatePercent = -1):
	"""The master of pPlayer (the leader of the team the team of pPlayer is a vassal of) becomes the master of the war of
	independence, as the master made by FoundingOverlord (CyPlayer.setIndependenceMaster): any end of the vassal state means
	the war of independence, an AI vassal prepares it, and its result gives a golden age of iPeacePercent (peace with more war
	success), iCityPercent (peace while holding a city taken from the master) or iEliminatePercent (the master destroyed) of the
	normal length; -1 is the value of the trait with FoundingOverlord. pPlayer.declareIndependence() starts the war at once.
	Returns True if it was set"""
	pTeam = gc.getTeam(pPlayer.getTeam())
	for iTeam in range(gc.getMAX_CIV_TEAMS()):
		if iTeam != pPlayer.getTeam() and pTeam.isVassal(iTeam):
			return pPlayer.setIndependenceMaster(gc.getTeam(iTeam).getLeaderID(), iPeacePercent, iCityPercent, iEliminatePercent)
	return False

# >>> TEST DATA (tools\package.py leaves this out of the release)
def testBarbarianPact(pPlayer):
	"Test data of the barbarian tags (TRAIT_TEST_BARBARIAN_PACT): shows in the event log whether war on the barbarians can be declared, the strength of a barbarian unit when an AI unit attacks it and the chance of revolt of the barbarian cities"
	pBarbarian = gc.getPlayer(gc.getBARBARIAN_PLAYER())
	iWar = 0
	if gc.getTeam(pPlayer.getTeam()).canDeclareWar(gc.getBARBARIAN_TEAM()):
		iWar = 1
	showMessage(pPlayer, 'TXT_KEY_CLAUDE_TEST_BARBARIAN_WAR', (iWar,))

	pBarbUnit = None
	(pUnit, iter) = pBarbarian.firstUnit(False)
	while pUnit and not pBarbUnit:
		if not pUnit.isAnimal() and pUnit.baseCombatStr() > 0 and pUnit.getDomainType() == DomainTypes.DOMAIN_LAND:
			pBarbUnit = pUnit
		(pUnit, iter) = pBarbarian.nextUnit(iter, False)
	pAIUnit = None
	for iPlayer in range(gc.getMAX_CIV_PLAYERS()):
		pLoopPlayer = gc.getPlayer(iPlayer)
		if pLoopPlayer.isAlive() and not pLoopPlayer.isHuman():
			(pUnit, iter) = pLoopPlayer.firstUnit(False)
			while pUnit and not pAIUnit:
				if pUnit.baseCombatStr() > 0 and pUnit.getDomainType() == DomainTypes.DOMAIN_LAND:
					pAIUnit = pUnit
				(pUnit, iter) = pLoopPlayer.nextUnit(iter, False)
	if pBarbUnit and pAIUnit:
		# Without a plot (CyPlot()): no terrain modifiers, so the number changes only with the modifiers of the units
		showMessage(pPlayer, 'TXT_KEY_CLAUDE_TEST_BARBARIAN_STR', (pBarbUnit.getName(), pBarbUnit.baseCombatStr() * 100, pAIUnit.getName(), pBarbUnit.maxCombatStr(CyPlot(), pAIUnit)))
	else:
		showMessage(pPlayer, 'TXT_KEY_CLAUDE_TEST_BARBARIAN_NO_UNIT')

	(pCity, iter) = pBarbarian.firstCity(False)
	while pCity:
		showMessage(pPlayer, 'TXT_KEY_CLAUDE_TEST_BARBARIAN_REVOLT', (pCity.getName(), pCity.getRevoltTestProbability(pPlayer.getID())))
		(pCity, iter) = pBarbarian.nextCity(iter, False)
def testPythonApiOther(pPlayer):
	"Test data of the Python functions of the mechanisms (TRAIT_TEST_PYTHON_API): the first AI civilization the team of the player has met and is at peace with, None without one"
	pTeam = gc.getTeam(pPlayer.getTeam())
	for iPlayer in range(gc.getMAX_CIV_PLAYERS()):
		pLoopPlayer = gc.getPlayer(iPlayer)
		if pLoopPlayer.isAlive() and not pLoopPlayer.isHuman() and pLoopPlayer.getTeam() != pPlayer.getTeam():
			if pTeam.isHasMet(pLoopPlayer.getTeam()) and not pTeam.isAtWar(pLoopPlayer.getTeam()):
				return pLoopPlayer
	return None

def testPythonApiTraits(pPlayer):
	"Test data (TRAIT_TEST_PYTHON_API): the number of traits of the player"
	iCount = 0
	for iTrait in range(gc.getNumTraitInfos()):
		if pPlayer.hasTrait(iTrait):
			iCount += 1
	return iCount

def testPythonApiGained(pPlayer):
	"Test data (TRAIT_TEST_PYTHON_API, PyOnGained): calls once the functions that change another civilization, with the AI civilization of testPythonApiOther, and shows the results in the event log"
	pOther = testPythonApiOther(pPlayer)
	if not pOther:
		showMessage(pPlayer, 'TXT_KEY_CLAUDE_TEST_HOOK_LOG', ('PyOnGained', 'no AI civilization met at peace'))
		return
	iOther = pOther.getID()
	szOther = pOther.getName()

	# Lend-lease first: the excommunication stops the trade
	pCapital = pPlayer.getCapitalCity()
	pSend = None
	if not pCapital.isNone():
		pPlot = pCapital.plot()
		for i in range(pPlot.getNumUnits()):
			pUnit = pPlot.getUnit(i)
			if not pSend and pUnit.getOwner() == pPlayer.getID():
				pSend = pUnit
	if pSend:
		iUnitID = pSend.getID()
		szUnit = pSend.getName()
		pPlayer.lendLease(iOther, iUnitID)
		showMessage(pPlayer, 'TXT_KEY_CLAUDE_TEST_HOOK_LOG', ('lendLease', szUnit + ' -> ' + szOther + ', sent ' + str(pPlayer.getUnit(iUnitID).isNone())))
	else:
		showMessage(pPlayer, 'TXT_KEY_CLAUDE_TEST_HOOK_LOG', ('lendLease', 'no unit in the capital'))

	iBefore = pOther.getLiberationAttitude(pPlayer.getID())
	pOther.changeLiberationAttitude(pPlayer.getID(), 3)
	showMessage(pPlayer, 'TXT_KEY_CLAUDE_TEST_HOOK_LOG', ('changeLiberationAttitude', szOther + ' ' + str(iBefore) + ' -> ' + str(pOther.getLiberationAttitude(pPlayer.getID()))))

	iBefore = testPythonApiTraits(pPlayer)
	pPlayer.gainBasicTraitsOf(iOther, False, 'TXT_KEY_MISC_TRAIT_GAINED_BY_FRIENDLY')
	showMessage(pPlayer, 'TXT_KEY_CLAUDE_TEST_HOOK_LOG', ('gainBasicTraitsOf', szOther + ', traits ' + str(iBefore) + ' -> ' + str(testPythonApiTraits(pPlayer))))

	pJoin = None
	(pUnit, iter) = pOther.firstUnit(False)
	while pUnit and not pJoin:
		if pUnit.getDomainType() == DomainTypes.DOMAIN_LAND and not pUnit.plot().isCity() and not pUnit.isCargo() and not pUnit.hasCargo():
			pJoin = pUnit
		(pUnit, iter) = pOther.nextUnit(iter, False)
	if pJoin:
		szUnit = pJoin.getName()
		pNewUnit = pJoin.joinPlayer(pPlayer.getID())
		if pNewUnit.isNone():
			showMessage(pPlayer, 'TXT_KEY_CLAUDE_TEST_HOOK_LOG', ('joinPlayer', szUnit + ' of ' + szOther + ': None'))
		else:
			showMessage(pPlayer, 'TXT_KEY_CLAUDE_TEST_HOOK_LOG', ('joinPlayer', szUnit + ' of ' + szOther + ' -> ' + pNewUnit.getName() + ' (%d, %d), owner %s' % (pNewUnit.getX(), pNewUnit.getY(), gc.getPlayer(pNewUnit.getOwner()).getName())))
	else:
		showMessage(pPlayer, 'TXT_KEY_CLAUDE_TEST_HOOK_LOG', ('joinPlayer', szOther + ' has no land unit outside its cities'))

	pOther.excommunicate(gc.getInfoTypeForString('VOTE_EXCOMMUNICATE'), gc.getInfoTypeForString('DIPLOVOTE_POPE'))
	showMessage(pPlayer, 'TXT_KEY_CLAUDE_TEST_HOOK_LOG', ('excommunicate', szOther + ': anarchy %d, religion %s, unhappiness %d, turns left %d' % (pOther.getAnarchyTurns(), infoDescription('Religion', pOther.getExcommunicationReligion()), pOther.getExcommunicationUnhappiness(), pOther.getExcommunicationTurnsLeft())))

	# The player is excommunicated by the test vote (no anarchy, no decay); testPythonApiTurn lifts it
	excommunicate(pPlayer, 'VOTE_TEST_HOLY_WAR', 'DIPLOVOTE_POPE')
	showMessage(pPlayer, 'TXT_KEY_CLAUDE_TEST_HOOK_LOG', ('excommunicate (self)', 'religion %s, unhappiness %d' % (infoDescription('Religion', pPlayer.getExcommunicationReligion()), pPlayer.getExcommunicationUnhappiness())))

	# A holy war against the AI that the player calls (it declares war), with the state religion of the player
	szReligion = None
	if pPlayer.getStateReligion() >= 0:
		szReligion = gc.getReligionInfo(pPlayer.getStateReligion()).getType()
	bStarted = startCrusade(pOther, 'VOTE_TEST_HOLY_WAR', pPlayer, szReligion = szReligion)
	showMessage(pPlayer, 'TXT_KEY_CLAUDE_TEST_HOOK_LOG', ('startCrusade', szOther + ': %s, turns %d, religion %s, crusader %s' % (str(bStarted), pOther.getCrusadeTurns(), infoDescription('Religion', pOther.getCrusadeReligion()), str(pOther.isCrusader(pPlayer.getID())))))

	# A holy war of the AI against the player (no new war declared), with a religion of the capital that is not the state
	# religion of the player: it ends when the player takes that religion (bEndOnConversion)
	eConvert = -1
	if not pCapital.isNone():
		for eReligion in range(gc.getNumReligionInfos()):
			if eConvert < 0 and eReligion != pPlayer.getStateReligion() and pCapital.isHasReligion(eReligion):
				eConvert = eReligion
	if eConvert >= 0:
		bStarted = startCrusade(pPlayer, 'VOTE_TEST_HOLY_WAR', pOther, szReligion = gc.getReligionInfo(eConvert).getType(), bDeclareWar = False)
		showMessage(pPlayer, 'TXT_KEY_CLAUDE_TEST_HOOK_LOG', ('startCrusade (against you)', '%s, turns %d, religion %s, crusader %s' % (str(bStarted), pPlayer.getCrusadeTurns(), infoDescription('Religion', pPlayer.getCrusadeReligion()), str(pPlayer.isCrusader(iOther)))))
	else:
		showMessage(pPlayer, 'TXT_KEY_CLAUDE_TEST_HOOK_LOG', ('startCrusade (against you)', 'no religion in the capital besides the state religion'))

def testPythonApiTurn(pPlayer):
	"Test data (TRAIT_TEST_PYTHON_API, PyOnBeginTurn): changes the walls of the plot of the capital (4 steps by the game turn), transforms the improvements of the plots of the player that transform and ends the crusades, and shows the results in the event log"
	pCapital = pPlayer.getCapitalCity()
	if not pCapital.isNone():
		pPlot = pCapital.plot()
		iStep = gc.getGame().getGameTurn() % 4
		if iStep == 0:
			pPlot.setLabyrinthWall(CardinalDirectionTypes.CARDINALDIRECTION_NORTH, True)
			pPlot.setLabyrinthWall(CardinalDirectionTypes.CARDINALDIRECTION_EAST, True)
			szCall = 'setLabyrinthWall N, E'
		elif iStep == 1:
			pPlot.clearLabyrinthWalls()
			szCall = 'clearLabyrinthWalls'
		elif iStep == 2:
			pPlot.setLabyrinthWall(CardinalDirectionTypes.CARDINALDIRECTION_SOUTH, True)
			pPlot.setLabyrinthWall(CardinalDirectionTypes.CARDINALDIRECTION_WEST, True)
			szCall = 'setLabyrinthWall S, W'
		else:
			pPlayer.clearLabyrinth()
			szCall = 'clearLabyrinth'
		showMessage(pPlayer, 'TXT_KEY_CLAUDE_TEST_HOOK_LOG', (szCall, 'walls %d, north %s, south %s' % (pPlot.getLabyrinthWalls(), str(pPlot.isLabyrinthWall(CardinalDirectionTypes.CARDINALDIRECTION_NORTH)), str(pPlot.isLabyrinthWall(CardinalDirectionTypes.CARDINALDIRECTION_SOUTH)))))

	for iI in range(CyMap().numPlots()):
		pLoopPlot = CyMap().plotByIndex(iI)
		if pLoopPlot.getOwner() == pPlayer.getID():
			eImprovement = pLoopPlot.getImprovementType()
			if eImprovement != -1 and gc.getGame().getImprovementTransformTurns(eImprovement) > 0:
				bDone = pLoopPlot.transformImprovement()
				showMessage(pPlayer, 'TXT_KEY_CLAUDE_TEST_HOOK_LOG', ('transformImprovement', '(%d, %d) %s -> %s, %s' % (pLoopPlot.getX(), pLoopPlot.getY(), infoDescription('Improvement', eImprovement), infoDescription('Improvement', pLoopPlot.getImprovementType()), str(bDone))))

	# The crusades: their state every turn; on step 3 the crusades against the other players end
	iStep = gc.getGame().getGameTurn() % 4
	for iPlayer in range(gc.getMAX_CIV_PLAYERS()):
		pLoopPlayer = gc.getPlayer(iPlayer)
		if pLoopPlayer.isAlive() and pLoopPlayer.getCrusadeVote() != -1:
			szCrusaders = ''
			for iCrusader in range(gc.getMAX_CIV_PLAYERS()):
				if pLoopPlayer.isCrusader(iCrusader):
					szCrusaders += ' ' + gc.getPlayer(iCrusader).getName()
			showMessage(pPlayer, 'TXT_KEY_CLAUDE_TEST_HOOK_LOG', ('crusade', pLoopPlayer.getName() + ': turns %d, religion %s, crusaders%s' % (pLoopPlayer.getCrusadeTurns(), infoDescription('Religion', pLoopPlayer.getCrusadeReligion()), szCrusaders)))
			if iStep == 3 and iPlayer != pPlayer.getID():
				pLoopPlayer.endCrusade()
				showMessage(pPlayer, 'TXT_KEY_CLAUDE_TEST_HOOK_LOG', ('endCrusade', pLoopPlayer.getName() + ': vote %d, turns %d, cooldown %d' % (pLoopPlayer.getCrusadeVote(), pLoopPlayer.getCrusadeTurns(), pLoopPlayer.getCrusadeCooldown())))

	# The excommunication of the player (testPythonApiGained) is lifted on step 1
	if iStep == 1 and pPlayer.getExcommunicationReligion() >= 0:
		bLifted = pPlayer.liftExcommunication()
		showMessage(pPlayer, 'TXT_KEY_CLAUDE_TEST_HOOK_LOG', ('liftExcommunication', '%s, religion %s, unhappiness %d' % (str(bLifted), infoDescription('Religion', pPlayer.getExcommunicationReligion()), pPlayer.getExcommunicationUnhappiness())))

def testShowToHumans(szKey, tArgs = ()):
	"Test data: shows the text in the event log of every human player"
	for iPlayer in range(gc.getMAX_CIV_PLAYERS()):
		pLoopPlayer = gc.getPlayer(iPlayer)
		if pLoopPlayer.isAlive() and pLoopPlayer.isHuman():
			showMessage(pLoopPlayer, szKey, tArgs)

def testHolyWarTrait(pPlayer, eTrait, szHook):
	"Test data (TRAIT_TEST_HOLY_WAR_CRUSADER, TRAIT_TEST_HOLY_WAR_TARGET, PyOnGained and PyOnLost): shows to the humans that a player gained or lost a trait of the holy war"
	testShowToHumans('TXT_KEY_CLAUDE_TEST_HOOK_LOG', (szHook, gc.getTraitInfo(eTrait).getDescription() + ': ' + pPlayer.getName()))

# The edges and the ice of testPythonWrapTurn, by the game turn
TEST_WRAP_STEPS = [(True, False, False), (False, True, False), (False, False, True), (False, False, False)]

def testPythonWrapTurn(pPlayer):
	"Test data (TRAIT_TEST_PYTHON_WRAP, PyOnBeginTurn): the edges and the ice of Python change in 4 steps by the game turn (east and west, north and south, the ice only, nothing)"
	(bWrapX, bWrapY, bMeltIce) = TEST_WRAP_STEPS[gc.getGame().getGameTurn() % 4]
	setMapWrap(bWrapX, bWrapY, bMeltIce)
	showMessage(pPlayer, 'TXT_KEY_CLAUDE_TEST_HOOK_LOG', ('setMapWrap', '%s, %s, %s: the map wraps X %s, Y %s' % (str(bWrapX), str(bWrapY), str(bMeltIce), str(CyMap().isWrapX()), str(CyMap().isWrapY()))))

def testPythonWrapLost(pPlayer):
	"Test data (TRAIT_TEST_PYTHON_WRAP, PyOnLost): the edges and the ice of Python go back"
	setMapWrap(False, False, False)
	showMessage(pPlayer, 'TXT_KEY_CLAUDE_TEST_HOOK_LOG', ('setMapWrap', 'False, False, False: the map wraps X %s, Y %s' % (str(CyMap().isWrapX()), str(CyMap().isWrapY()))))

def testPythonIndependence(pPlayer):
	"""Test data (TRAIT_TEST_PYTHON_INDEPENDENCE, PyOnGained and PyOnBeginTurn): while the player is a vassal with no master of
	the war of independence (state 0 or 3), its master becomes it, with golden ages of 100, 150 and 200 percent; at the start
	of the next turn (state 1) the player declares the war of independence"""
	iState = pPlayer.getIndependenceState()
	if iState == 1:
		bDeclared = pPlayer.declareIndependence()
		showMessage(pPlayer, 'TXT_KEY_CLAUDE_TEST_HOOK_LOG', ('declareIndependence', '%s, state %d' % (str(bDeclared), pPlayer.getIndependenceState())))
	elif iState != 2 and gc.getTeam(pPlayer.getTeam()).isAVassal():
		bSet = setIndependenceMaster(pPlayer, 100, 150, 200)
		showMessage(pPlayer, 'TXT_KEY_CLAUDE_TEST_HOOK_LOG', ('setIndependenceMaster', '%s, master %d, state %d' % (str(bSet), pPlayer.getFoundingOverlord(), pPlayer.getIndependenceState())))
# <<< TEST DATA

## The parts split into their own files (they import this file, so these imports stay at the end)
from CvHookGameOptions import *
from CvHookCalendar import *
from CvHookTreaty import *
from CvHookReligion import *
