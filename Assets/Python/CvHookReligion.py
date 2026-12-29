## Sid Meier's Civilization 4
## CvHookReligion.py (added by Trait Workshop)
##
## A religion erased from the world (offerReligionErasure, eraseHolyCityReligions, eraseReligion)
##
## Split from CvHookUtils.py, which imports everything here (so the expressions of the XML can still call these functions,
## and the popup callbacks are still found in CvTraitInterface).
## Do not import this file directly: import CvHookUtils, which imports this file at its end (a direct import first would leave
## the names of CvHookUtils.py that need this file undefined).

from CvPythonExtensions import *
from CvHookUtils import *

gc = CyGlobalContext()

# iData1 of CyMessageControl().sendModNetMessage for the answer to the popup of offerReligionErasure (the numbers in use are
# listed in CvHookCalendar.py)
MOD_NET_MESSAGE_ERASE_RELIGION = -20261226
# The anarchy and the attitude travel in one number: anarchy * this + attitude + this / 2
RELIGION_ERASURE_ATTITUDE_BASE = 1000

def holyCityReligions(pCity):
	"The religions whose holy city is the city"
	leReligions = []
	for eReligion in range(gc.getNumReligionInfos()):
		if pCity.isHolyCityByType(eReligion):
			leReligions.append(eReligion)
	return leReligions

def stateReligionPlayers(eReligion):
	"The living players whose state religion is eReligion"
	lPlayers = []
	for iLoopPlayer in range(gc.getMAX_PLAYERS()):
		pLoopPlayer = gc.getPlayer(iLoopPlayer)
		if pLoopPlayer.isAlive() and pLoopPlayer.getStateReligion() == eReligion:
			lPlayers.append(pLoopPlayer)
	return lPlayers

def religionErasureGold(iGoldPerBuilding):
	"The gold for each building at the game speed"
	return scaleBySpeed(iGoldPerBuilding, 'Train')

def offerReligionErasure(pPlayer, pCity, iGoldPerBuilding, iAnarchyTurns, iAttitude):
	"""For PyOnCityAcquired: when the city is the holy city of a religion, the player can erase the religion from the world
	(eraseReligion): a human player is asked in a popup, the AI always does it. Returns the number of religions, e.g.
	bConquest and offerReligionErasure(pPlayer, pCity, 10, 1, -3)"""
	leReligions = holyCityReligions(pCity)
	for eReligion in leReligions:
		if not pPlayer.isHuman():
			eraseReligion(pPlayer, eReligion, iGoldPerBuilding, iAnarchyTurns, iAttitude)
			continue
		kReligion = gc.getReligionInfo(eReligion)
		szText = CyTranslator().getText("TXT_KEY_POPUP_ERASE_RELIGION", (kReligion.getTextKey(), pCity.getNameKey(), religionErasureGold(iGoldPerBuilding)))
		lszFollowers = []
		pTeam = gc.getTeam(pPlayer.getTeam())
		for pFollower in stateReligionPlayers(eReligion):
			if pFollower.getID() != pPlayer.getID() and pTeam.isHasMet(pFollower.getTeam()):
				lszFollowers.append(pFollower.getCivilizationShortDescription(0))
		if len(lszFollowers) > 0:
			szText += CyTranslator().getText("TXT_KEY_POPUP_ERASE_RELIGION_FOLLOWERS", (CyTranslator().getText("TXT_KEY_ERASE_RELIGION_SEPARATOR", ()).join(lszFollowers), iAnarchyTurns))
		popupInfo = CyPopupInfo()
		popupInfo.setButtonPopupType(ButtonPopupTypes.BUTTONPOPUP_PYTHON)
		popupInfo.setText(szText)
		popupInfo.setData1(eReligion)
		popupInfo.setData2(iGoldPerBuilding)
		popupInfo.setData3(iAnarchyTurns * RELIGION_ERASURE_ATTITUDE_BASE + iAttitude + RELIGION_ERASURE_ATTITUDE_BASE / 2)
		# The exe finds the callback only in a module of EntryPoints: CvTraitInterface imports everything here
		popupInfo.setPythonModule("CvTraitInterface")
		popupInfo.setOnClickedPythonCallback("eraseReligionCallback")
		popupInfo.addPythonButton(CyTranslator().getText("TXT_KEY_POPUP_ERASE_RELIGION_YES", (kReligion.getTextKey(), )), kReligion.getButton())
		popupInfo.addPythonButton(CyTranslator().getText("TXT_KEY_POPUP_ERASE_RELIGION_NO", ()), CyArtFileMgr().getInterfaceArtInfo("INTERFACE_BUTTONS_CANCEL").getPath())
		popupInfo.addPopup(pPlayer.getID())
	return len(leReligions)

def eraseReligionCallback(argsList):
	"The button of the popup of offerReligionErasure (only on the computer of the player): the first one goes to every computer (receiveModNetMessage)"
	if argsList[0] == 0:
		CyMessageControl().sendModNetMessage(MOD_NET_MESSAGE_ERASE_RELIGION, CyGame().getActivePlayer(), argsList[1], argsList[2], argsList[3])

def applyReligionErasure(pPlayer, eReligion, iGoldPerBuilding, iPacked):
	"The answer of the popup: the religion is erased if the player still holds its holy city, or has razed it since. Returns True if it was erased"
	if not pPlayer.isAlive():
		return False
	pHolyCity = CyGame().getHolyCity(eReligion)
	if pHolyCity is not None and not pHolyCity.isNone() and pHolyCity.getOwner() != pPlayer.getID():
		return False
	iAnarchyTurns = iPacked / RELIGION_ERASURE_ATTITUDE_BASE
	iAttitude = iPacked % RELIGION_ERASURE_ATTITUDE_BASE - RELIGION_ERASURE_ATTITUDE_BASE / 2
	return eraseReligion(pPlayer, eReligion, iGoldPerBuilding, iAnarchyTurns, iAttitude)

def eraseHolyCityReligions(pPlayer, pCity, iGoldPerBuilding, iAnarchyTurns, iAttitude):
	"""Erases every religion whose holy city is the city (eraseReligion), without asking, e.g. for PyOnBuilt of a project with
	bPrereqHolyCity: eraseHolyCityReligions(pPlayer, pCity, 10, 1, -3). Returns the number of religions erased"""
	iErased = 0
	for eReligion in holyCityReligions(pCity):
		if eraseReligion(pPlayer, eReligion, iGoldPerBuilding, iAnarchyTurns, iAttitude):
			iErased += 1
	return iErased

def eraseReligion(pPlayer, eReligion, iGoldPerBuilding, iAnarchyTurns, iAttitude):
	"""The player erases the religion from the world: it leaves every city, its buildings (ReligionType of the buildings: temples,
	monasteries, cathedrals and the shrine) and the buildings of its vote (the Apostolic Palace) are destroyed, its missionaries
	disappear, and it has no holy city any more. It cannot be founded again. The player gets iGoldPerBuilding gold (at the game
	speed) for each building destroyed. The players with the religion as their state religion lose it, have iAnarchyTurns turns
	of anarchy and change their attitude to the player by iAttitude for good. Returns False if no city had the religion"""
	if CyGame().countReligionLevels(eReligion) <= 0:
		return False
	lFollowers = stateReligionPlayers(eReligion)
	leVoteSources = []
	for eVoteSource in range(gc.getNumVoteSourceInfos()):
		if CyGame().getVoteSourceReligion(eVoteSource) == eReligion:
			leVoteSources.append(eVoteSource)
	leBuildings = []
	for eBuilding in range(gc.getNumBuildingInfos()):
		kBuilding = gc.getBuildingInfo(eBuilding)
		if kBuilding.getReligionType() == eReligion or kBuilding.getVoteSourceType() in leVoteSources:
			leBuildings.append(eBuilding)
	leMissionaries = []
	for eUnit in range(gc.getNumUnitInfos()):
		if gc.getUnitInfo(eUnit).getReligionSpreads(eReligion) > 0:
			leMissionaries.append(eUnit)

	iDestroyed = 0
	for iLoopPlayer in range(gc.getMAX_PLAYERS()):
		pLoopPlayer = gc.getPlayer(iLoopPlayer)
		if not pLoopPlayer.isAlive():
			continue
		(pLoopCity, iIter) = pLoopPlayer.firstCity(False)
		while pLoopCity is not None and not pLoopCity.isNone():
			for eBuilding in leBuildings:
				iNum = pLoopCity.getNumRealBuilding(eBuilding)
				if iNum > 0:
					pLoopCity.setNumRealBuilding(eBuilding, 0)
					iDestroyed += iNum
			pLoopCity.setHasReligion(eReligion, False, False, False)
			(pLoopCity, iIter) = pLoopPlayer.nextCity(iIter, False)
		# The numbers first: a unit may take others with it
		liUnits = []
		(pUnit, iIter) = pLoopPlayer.firstUnit(False)
		while pUnit is not None and not pUnit.isNone():
			if pUnit.getUnitType() in leMissionaries:
				liUnits.append(pUnit.getID())
			(pUnit, iIter) = pLoopPlayer.nextUnit(iIter, False)
		for iUnit in liUnits:
			pUnit = pLoopPlayer.getUnit(iUnit)
			if pUnit is not None and not pUnit.isNone():
				pUnit.kill(False, -1)
		# Also a state religion that the civics of the player keep from having an effect now
		if pLoopPlayer.getLastStateReligion() == eReligion:
			pLoopPlayer.setLastStateReligion(-1)
	CyGame().clearHolyCity(eReligion)
	for eVoteSource in leVoteSources:
		CyGame().setVoteSourceReligion(eVoteSource, -1, False)

	kReligion = gc.getReligionInfo(eReligion)
	for iLoopPlayer in range(gc.getMAX_CIV_PLAYERS()):
		if gc.getPlayer(iLoopPlayer).isAlive():
			showReligionErasure(gc.getPlayer(iLoopPlayer), "TXT_KEY_MISC_RELIGION_ERASED", (pPlayer.getNameKey(), kReligion.getTextKey()), kReligion)
	for pFollower in lFollowers:
		if pFollower.getID() == pPlayer.getID():
			continue
		if iAnarchyTurns > 0:
			pFollower.changeAnarchyTurns(iAnarchyTurns)
			showReligionErasure(pFollower, "TXT_KEY_MISC_STATE_RELIGION_ERASED", (kReligion.getTextKey(), iAnarchyTurns), kReligion)
		if pFollower.getTeam() != pPlayer.getTeam():
			pFollower.AI_changeAttitudeExtra(pPlayer.getID(), iAttitude)
	iGold = iDestroyed * religionErasureGold(iGoldPerBuilding)
	if iGold > 0:
		pPlayer.changeGold(iGold)
		showMessage(pPlayer, "TXT_KEY_MISC_RELIGION_ERASED_GOLD", (iDestroyed, iGold))
	return True

def showReligionErasure(pPlayer, szKey, tArgs, kReligion):
	"A message about the erased religion, with its icon: at once for the player who erases it, at the start of their turn for the others"
	CyInterface().addMessage(pPlayer.getID(), pPlayer.isTurnActive(), gc.getDefineINT("EVENT_MESSAGE_TIME_LONG"), CyTranslator().getText(szKey, tArgs), "AS2D_CITYRAZE", InterfaceMessageTypes.MESSAGE_TYPE_MAJOR_EVENT, kReligion.getButton(), gc.getInfoTypeForString("COLOR_WARNING_TEXT"), -1, -1, False, False)
