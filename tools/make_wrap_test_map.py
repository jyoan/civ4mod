# Writes PublicMaps\Claude_Test_Wrap.CivBeyondSwordWBSave: a test scenario for MapWrap of the traits (CvMap::setWrap). The map
# is made with no wrapping (wrap X=0, wrap Y=0). The test AI (player 1: India with LEADER_TEST_WRAP, whose TRAIT_TEST_WRAP
# connects both edges) has only a warrior, next to two axemen of the human player: while it lives, the edges are connected
# (from the start of the game: CvGame::setFinalInitialized); when it is destroyed, they are disconnected. The human player
# (player 0: the test AI civilization, which can change its civics every turn) has a capital next to the west edge and a city
# next to the east edge, joined only by a road across the seam, and a city next to the north edge. The plots across the seams
# are plains (the east edge) and tundra (the south edge). Two polar seas (coast) touch the south and north edges with the
# ice of a map made with no north-south wrapping: the edge rows are ice, and next to the north edge the ice shuts in one plot
# of water (the gap). TRAIT_TEST_WRAP has bMeltIce, so the ice melts at the start and comes back when India is destroyed: the
# human galley moved into the gap or onto the edge row is moved out (CvMap::updateTraitWrap). Adopting the test civic
# CIVIC_TEST_WRAP (legal) connects the edges and melts the ice again. The whole map is revealed. build.bat copies PublicMaps
# into the mod folder; start it with Single Player > Play a Scenario.
#   python -I tools\make_wrap_test_map.py
# ASCII and CRLF, like the WorldBuilder saves of the game.

import os

WIDTH = 24
HEIGHT = 16
DESCRIPTION = 'Claude test: the edges of the map and the ice (destroy India, then adopt the test civic)'
PLOT_LAND = 2
PLOT_OCEAN = 3
# The polar seas: x 3 to 11, y 0 to 2 (south) and 13 to 15 (north)
SEA_X = range(3, 12)
SEA_Y = [0, 1, 2, HEIGHT - 3, HEIGHT - 2, HEIGHT - 1]
# The edge rows, a floe in the south sea, and the ice around the gap (6, 14) in the north sea
ICE = [(x, 0) for x in SEA_X] + [(x, HEIGHT - 1) for x in SEA_X] + [(6, 1), (5, 13), (6, 13), (7, 13), (5, 14), (7, 14)]
PLAYERS = [
	# (leader, civilization, color, art style, flag, start, playable, gold): the gold keeps the units of the human player from
	# going on strike (all the commerce goes to the research) and being disbanded during the test
	('LEADER_TEST_NORMAL', 'CIVILIZATION_TEST_AI', 'PLAYERCOLOR_RED', 'ARTSTYLE_SOUTH_AMERICA', 'Art/Interface/TeamColor/FlagDECAL_Dot.dds', (1, 8), 1, 1000),
	('LEADER_TEST_WRAP', 'CIVILIZATION_INDIA', 'PLAYERCOLOR_DARK_GREEN', 'ARTSTYLE_ASIAN', 'Art/Interface/TeamColor/FlagDECAL_Dragon.dds', (10, 5), 0, 0),
]
CITIES = [
	# (x, y, owner, name, population, culture): culture 600 is the culture range 3, 150 the culture range 2
	(1, 8, 0, 'Westgate', 4, 600),
	(12, 14, 0, 'Northgate', 3, 600),
	(21, 8, 0, 'Eastgate', 3, 150),
]
# The road from Westgate to Eastgate across the seam of the east and west edges
ROADS = [(0, 8), (23, 8), (22, 8)]
UNITS = [
	# (x, y, unit, owner, unit AI)
	(1, 8, 'UNIT_WARRIOR', 0, 'UNITAI_CITY_DEFENSE'),
	(12, 14, 'UNIT_WARRIOR', 0, 'UNITAI_CITY_DEFENSE'),
	(21, 8, 'UNIT_WARRIOR', 0, 'UNITAI_CITY_DEFENSE'),
	(9, 5, 'UNIT_AXEMAN', 0, 'UNITAI_ATTACK'),
	(9, 5, 'UNIT_AXEMAN', 0, 'UNITAI_ATTACK'),
	(0, 12, 'UNIT_SCOUT', 0, 'UNITAI_EXPLORE'),
	(14, 15, 'UNIT_SCOUT', 0, 'UNITAI_EXPLORE'),
	# One galley two plots from the gap, one next to the edge row of the north sea
	(8, 14, 'UNIT_GALLEY', 0, 'UNITAI_ASSAULT_SEA'),
	(10, 14, 'UNIT_GALLEY', 0, 'UNITAI_ASSAULT_SEA'),
	(10, 5, 'UNIT_WARRIOR', 1, 'UNITAI_CITY_DEFENSE'),
]


def build_plots():
	plots = {}
	for x in range(WIDTH):
		for y in range(HEIGHT):
			# Plains along the east edge and tundra along the south edge, to see the plots across the seams
			plot = PLOT_LAND
			if x in SEA_X and y in SEA_Y:
				terrain = 'TERRAIN_COAST'
				plot = PLOT_OCEAN
			elif x >= WIDTH - 2:
				terrain = 'TERRAIN_PLAINS'
			elif y <= 1:
				terrain = 'TERRAIN_TUNDRA'
			else:
				terrain = 'TERRAIN_GRASS'
			plots[(x, y)] = {'terrain': terrain, 'plot': plot, 'feature': None, 'route': None, 'units': [], 'city': None}
	for xy in ICE:
		plots[xy]['feature'] = 'FEATURE_ICE'
	for xy in ROADS:
		plots[xy]['route'] = 'ROUTE_ROAD'
	for x, y, owner, name, population, culture in CITIES:
		plots[(x, y)]['city'] = (owner, name, population, culture)
	for x, y, unit, owner, ai in UNITS:
		plots[(x, y)]['units'].append((unit, owner, ai))
	return plots


def write(path):
	lines = ['Version=11', 'BeginGame', '\tEra=ERA_ANCIENT', '\tSpeed=GAMESPEED_NORMAL', '\tCalendar=CALENDAR_DEFAULT',
		'\tGameTurn=0', '\tMaxTurns=0', '\tMaxCityElimination=0', '\tTargetScore=0', '\tStartYear=-4000',
		'\tDescription=' + DESCRIPTION,
		'\tModPath=Mods\\Trait_Workshop', 'EndGame']
	for team in range(18):
		lines += ['BeginTeam', '\tTeamID=%d' % team, '\tContactWithTeam=%d' % team]
		if team == 0:
			lines.append('\tContactWithTeam=1')
		if team == 1:
			lines.append('\tContactWithTeam=0')
		lines += ['\tRevealMap=%d' % (1 if team == 0 else 0), 'EndTeam']
	for i in range(18):
		lines += ['BeginPlayer', '\tTeam=%d' % i]
		if i < len(PLAYERS):
			leader, civ, color, style, flag, start, playable, gold = PLAYERS[i]
			lines += ['\tLeaderType=%s' % leader, '\tCivType=%s' % civ, '\tFlagDecal=%s' % flag, '\tWhiteFlag=0',
				'\tColor=%s' % color, '\tArtStyle=%s' % style, '\tPlayableCiv=%d' % playable, '\tMinorNationStatus=0',
				'\tStartingGold=%d' % gold, '\tStartingX=%d, StartingY=%d' % start, '\tStateReligion=', '\tStartingEra=ERA_ANCIENT',
				'\tRandomStartLocation=false', '\tHandicap=HANDICAP_NOBLE']
		else:
			lines += ['\tLeaderType=NONE', '\tCivType=NONE', '\tColor=NONE', '\tArtStyle=NONE', '\tHandicap=HANDICAP_NOBLE']
		lines.append('EndPlayer')
	lines += ['BeginMap', '\tgrid width=%d' % WIDTH, '\tgrid height=%d' % HEIGHT, '\ttop latitude=60', '\tbottom latitude=-60',
		'\twrap X=0', '\twrap Y=0', '\tworld size=WORLDSIZE_DUEL', '\tclimate=CLIMATE_TEMPERATE', '\tsealevel=SEALEVEL_MEDIUM',
		'\tnum plots written=%d' % (WIDTH * HEIGHT), '\tnum signs written=0', '\tRandomize Resources=false', 'EndMap']
	plots = build_plots()
	for x in range(WIDTH):
		for y in range(HEIGHT):
			p = plots[(x, y)]
			lines += ['BeginPlot', '\tx=%d,y=%d' % (x, y)]
			if p['feature']:
				lines.append('\tFeatureType=%s, FeatureVariety=0' % p['feature'])
			if p['route']:
				lines.append('\tRouteType=%s' % p['route'])
			lines += ['\tTerrainType=%s' % p['terrain'], '\tPlotType=%d' % p['plot']]
			for unit, owner, ai in p['units']:
				lines += ['\tBeginUnit', '\t\tUnitType=%s, UnitOwner=%d' % (unit, owner), '\t\tDamage=0',
					'\t\tLevel=1, Experience=0', '\t\tUnitAIType=%s' % ai, '\tEndUnit']
			if p['city']:
				owner, name, population, culture = p['city']
				lines += ['\tBeginCity', '\t\tCityOwner=%d' % owner, '\t\tCityName=%s' % name, '\t\tCityPopulation=%d' % population,
					'\t\tPlayer%dCulture=%d' % (owner, culture), '\tEndCity']
			lines.append('EndPlot')
	lines.append('### Sign Info ###')
	with open(path, 'wb') as f:
		f.write(('\r\n'.join(lines) + '\r\n').encode('ascii'))


if __name__ == '__main__':
	root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
	folder = os.path.join(root, 'PublicMaps')
	if not os.path.isdir(folder):
		os.makedirs(folder)
	path = os.path.join(folder, 'Claude_Test_Wrap.CivBeyondSwordWBSave')
	write(path)
	print('make_wrap_test_map: ' + path)
