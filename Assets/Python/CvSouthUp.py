# The south-up map, an Easter egg for Australia (added by Trait Workshop): while the capital of the player at this computer is south of the
# equator, the camera looks at the map from the north, so that the south is at the top. Only the picture on this computer turns: the camera
# is no part of the game. Called from CvEventManager.py. Python 2.4, ASCII.

from CvPythonExtensions import *

gc = CyGlobalContext()

# CIVILIZATION_TEST is there to try it in a game (test data); CIVILIZATION_AUSTRALIA does not exist yet
SOUTH_UP_CIVILIZATIONS = ['CIVILIZATION_AUSTRALIA', 'CIVILIZATION_TEST']

g_bTurned = False
g_fWanted = None	# the turn the camera has not taken yet


def isSouthOfEquator(iY):
	'CyPlot.getLatitude has no sign, so this works it out as the DLL does, without abs'
	pMap = CyMap()
	if pMap.isWrapY() and not pMap.isWrapX():	# the latitude goes along X: no north at the top of this map
		return False
	iRange = pMap.getTopLatitude() - pMap.getBottomLatitude()
	return pMap.getBottomLatitude() + float(iY * iRange) / (pMap.getGridHeight() - 1) < 0


def isSouthUp():
	ePlayer = CyGame().getActivePlayer()
	if ePlayer < 0:
		return False
	pPlayer = gc.getPlayer(ePlayer)
	eCivilization = pPlayer.getCivilizationType()
	if eCivilization < 0 or gc.getCivilizationInfo(eCivilization).getType() not in SOUTH_UP_CIVILIZATIONS:
		return False
	pCapital = pPlayer.getCapitalCity()
	return not pCapital.isNone() and isSouthOfEquator(pCapital.getY())


def update(bLoaded = False):
	"""Turns the camera when the answer of isSouthUp has changed, and after a load whenever it is true. So a player who turns the camera
	back (Ctrl+arrows) keeps it so until the next load"""
	global g_bTurned, g_fWanted
	bSouthUp = isSouthUp()
	if bSouthUp:
		if bLoaded or not g_bTurned:
			g_fWanted = 180.0
	elif g_bTurned:
		g_fWanted = 0.0
	else:
		g_fWanted = None
	g_bTurned = bSouthUp
	onGameUpdate()


def onGameUpdate():
	'The camera takes no turn while a game is being loaded, so it is tried again until it has it'
	global g_fWanted
	if g_fWanted is not None:
		CyCamera().SetBaseTurn(g_fWanted)
		if CyCamera().GetBaseTurn() == g_fWanted:
			g_fWanted = None
