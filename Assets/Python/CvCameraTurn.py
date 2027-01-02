# Ctrl+Left and Ctrl+Right turn the camera by 45 degrees, all the way round (added by Trait Workshop): eight times and the north is at the top
# again. The command of the game for the same keys stops at 45 degrees to either side, and does nothing on the south-up map (CvSouthUp.py).
# The yield icons go with the turn (CyMap.setYieldIconTurn). Only the picture on this computer turns: the camera is no part of the game.
# Called from CvEventManager.py. Python 2.4, ASCII.

import time
from CvPythonExtensions import *

STEP = 45
HELD = 1.2			# seconds without a repeat of a held key, after which its release has been missed

g_iKey = -1			# the key that is held, which turns the camera only once
g_fLastDown = 0.0


def getTurn():
	'The turn of the camera in whole degrees, 0 to 359: GetBaseTurn goes from -180 to 180 and is off by a little'
	return int(round(CyCamera().GetBaseTurn())) % 360


def setTurn(fTurn):
	'The screen takes a turn of the camera only with the next change of the camera: setting the zoom it has again is one that moves nothing'
	pCamera = CyCamera()
	pCamera.SetBaseTurn(fTurn)
	pCamera.SetZoom(pCamera.GetZoom())
	updateYieldIcons()


def updateYieldIcons():
	fTurn = float(getTurn())
	if CyMap().getYieldIconTurn() != fTurn:
		CyMap().setYieldIconTurn(fTurn)


def onGameUpdate():
	'A load or another script may have turned the camera'
	updateYieldIcons()


def isRepeat(key):
	'True for the key downs that a held key sends after the first one'
	global g_iKey, g_fLastDown
	fNow = time.clock()
	bRepeat = (key == g_iKey and fNow - g_fLastDown < HELD)
	g_iKey = key
	g_fLastDown = fNow
	return bRepeat


def onKbdEvent(eventType, key, bCtrl, bShift, bAlt):
	'True when the key is used up here: the game would turn the camera in its own way'
	global g_iKey
	if eventType == 7:		# a key is let go
		if key == g_iKey:
			g_iKey = -1
		return False
	if eventType != 6 or not bCtrl or bShift or bAlt or CyInterface().isFocused():
		return False
	if key == int(InputTypes.KB_RIGHT):
		iChange = STEP
	elif key == int(InputTypes.KB_LEFT):
		iChange = -STEP
	else:
		return False
	if not isRepeat(key):
		setTurn(float((int(round(getTurn() / float(STEP))) * STEP + iChange) % 360))
	return True
