# W, A, S and D move the camera (added by Trait Workshop), while the spare checkbox of the options screen for mods is on (isOn). The four
# keys then do not do what they do otherwise (next unit, automate, sentry, destroy): the XML gives the last three a second key (V, X, J), and
# Enter does what W does. Only the picture on this computer moves: the camera is no part of the game. Called from CvEventManager.py.
# It needs USE_ON_UPDATE_CALLBACK 1 (Assets\XML\PythonCallbackDefines.xml), to move at every frame. Python 2.4, ASCII.

import math
from CvPythonExtensions import *

gc = CyGlobalContext()

SPEED = 0.6			# of the distance from the camera to what it looks at, in one second: faster when zoomed out
SILENCE = 1.2		# seconds without a repeat of a held key, after which its release has been missed

g_aHeld = {}		# key -> (right, up) of the screen
g_fSilent = 0.0
g_fTurn = None		# the turn of the camera, watched once the camera has been moved here


def getMoves():
	return {int(InputTypes.KB_W): (0, 1), int(InputTypes.KB_S): (0, -1), int(InputTypes.KB_A): (-1, 0), int(InputTypes.KB_D): (1, 0)}


def canMove():
	'Not on a city screen, and not while a screen or a popup has the focus (typing); the game then keeps the key downs to itself anyway'
	pInterface = CyInterface()
	return not (pInterface.isCityScreenUp() or pInterface.isFocused())


def isOn():
	"""The spare checkbox of the options screen (USE_MODDERS_PLAYEROPTION_1 in GlobalDefinesAlt.xml). The game keeps it in the profile of
	the player, so the define is asked too: without the checkbox, a value saved earlier does nothing"""
	ePlayer = CyGame().getActivePlayer()
	if ePlayer < 0 or not gc.getDefineINT("USE_MODDERS_PLAYEROPTION_1"):
		return False
	return gc.getPlayer(ePlayer).isOption(PlayerOptionTypes.PLAYEROPTION_MODDER_1)


def onKbdEvent(eventType, key, bCtrl, bShift, bAlt):
	'True when the key is used up here'
	global g_fSilent
	if eventType == 7:		# a key is let go
		if key in g_aHeld:
			del g_aHeld[key]
		return False
	if eventType != 6:
		return False
	aMoves = getMoves()
	if key not in aMoves or bCtrl or bShift or bAlt or not isOn() or not canMove():
		return False
	g_aHeld[key] = aMoves[key]
	g_fSilent = 0.0
	return True


def release():
	g_aHeld.clear()


def refreshTurn():
	"""After a move by a script the game takes a new turn of the camera (Ctrl+arrows) only with the next change of the camera: setting the
	zoom it has again is one that moves nothing"""
	global g_fTurn
	pCamera = CyCamera()
	fTurn = pCamera.GetBaseTurn()
	if fTurn != g_fTurn:
		g_fTurn = fTurn
		pCamera.SetZoom(pCamera.GetZoom())


def onUpdate(fDelta):
	global g_fSilent, g_fTurn
	if g_fTurn is not None:
		refreshTurn()
	if not g_aHeld:
		return
	g_fSilent += fDelta
	if g_fSilent > SILENCE or not canMove():
		release()
		return
	iRight = sum([kMove[0] for kMove in g_aHeld.values()])
	iUp = sum([kMove[1] for kMove in g_aHeld.values()])
	if not (iRight or iUp):
		return
	pCamera = CyCamera()
	if g_fTurn is None:
		g_fTurn = pCamera.GetBaseTurn()
	kPosition = pCamera.GetCurrentPosition()
	kLookAt = NiPoint3()
	pCamera.GetLookAt(kLookAt)
	# up on the screen is from the camera to what it looks at, so a turned camera and a map with the south at the top work too
	(fX, fY, fZ) = (kLookAt.x - kPosition.x, kLookAt.y - kPosition.y, kLookAt.z - kPosition.z)
	fFlat = math.sqrt(fX * fX + fY * fY)
	if fFlat <= 0:
		return
	(fUpX, fUpY) = (fX / fFlat, fY / fFlat)
	fStep = SPEED * math.sqrt(fX * fX + fY * fY + fZ * fZ) * fDelta / math.sqrt(iRight * iRight + iUp * iUp)
	pCamera.Translate(NiPoint3((iRight * fUpY + iUp * fUpX) * fStep, (iUp * fUpY - iRight * fUpX) * fStep, 0.0))
