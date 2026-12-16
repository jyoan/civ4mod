# Writes PublicMaps\Claude_Test_Labyrinth.CivBeyondSwordWBSave: a test scenario for the labyrinth (CvLabyrinth.cpp,
# CvHookUtils.raiseLabyrinth). The test AI (player 1) has the test civic CIVIC_TEST_LABYRINTH (TRAIT_TEST_LABYRINTH) and two
# cities: one west of a range of peaks that splits its land from the south sea to the north edge of the map, with a lake and
# hills, and one east of it, reached only by sea. The human player (player 0) has a coastal city with a galley and units, and a
# stack of units on the land between the two civilizations. The land of the AI has improvements and bonuses: the walls show
# beside a farm or a cottage (as the bonus of the picture), beside an unimproved bonus (in place of the improvement), in place
# of the pasture of an improved bonus, and beside a mine on iron that the player cannot see yet. Declare war on the AI in the
# diplomacy screen: its land becomes a labyrinth. The whole map is revealed. build.bat copies PublicMaps into the mod folder; start it with Single Player > Play a
# Scenario.
#   python -I tools\make_labyrinth_test_map.py
# ASCII and CRLF, like the WorldBuilder saves of the game.

import os

WIDTH = 26
HEIGHT = 18
PLOT_PEAK = 0
PLOT_HILLS = 1
PLOT_LAND = 2
PLOT_OCEAN = 3
PEAK_X = 17
LAKE = (12, 12)
HILLS = [(14, 7), (15, 11), (11, 8)]
CITIES = [
	# (x, y, owner, name, population, culture)
	(3, 3, 0, 'Xianyang', 3, 20),
	(13, 9, 1, 'Knossos', 4, 150),
	(21, 9, 1, 'Phaistos', 3, 150),
]
IMPROVEMENTS = [
	# (x, y, improvement, bonus)
	(12, 9, 'IMPROVEMENT_FARM', None),
	(14, 9, 'IMPROVEMENT_FARM', None),
	(13, 11, 'IMPROVEMENT_FARM', None),
	(13, 8, 'IMPROVEMENT_COTTAGE', None),
	(12, 10, 'IMPROVEMENT_COTTAGE', None),
	(15, 8, 'IMPROVEMENT_COTTAGE', None),
	(14, 7, 'IMPROVEMENT_MINE', None),
	(11, 8, 'IMPROVEMENT_MINE', 'BONUS_IRON'),
	(14, 10, 'IMPROVEMENT_FARM', 'BONUS_WHEAT'),
	(15, 9, 'IMPROVEMENT_PASTURE', 'BONUS_COW'),
	(12, 11, None, 'BONUS_PIG'),
	(20, 9, 'IMPROVEMENT_FARM', None),
	(21, 10, 'IMPROVEMENT_FARM', None),
	(22, 9, 'IMPROVEMENT_COTTAGE', None),
	(21, 8, 'IMPROVEMENT_PASTURE', 'BONUS_SHEEP'),
	(22, 10, None, 'BONUS_CORN'),
]
UNITS = [
	# (x, y, unit, owner, unit AI)
	(3, 3, 'UNIT_GALLEY', 0, 'UNITAI_ASSAULT_SEA'),
	(3, 3, 'UNIT_AXEMAN', 0, 'UNITAI_ATTACK'),
	(3, 3, 'UNIT_AXEMAN', 0, 'UNITAI_ATTACK'),
	(3, 3, 'UNIT_WARRIOR', 0, 'UNITAI_CITY_DEFENSE'),
	(8, 9, 'UNIT_WARRIOR', 0, 'UNITAI_ATTACK'),
	(8, 9, 'UNIT_WARRIOR', 0, 'UNITAI_ATTACK'),
	(8, 9, 'UNIT_AXEMAN', 0, 'UNITAI_ATTACK'),
	(8, 9, 'UNIT_AXEMAN', 0, 'UNITAI_ATTACK'),
	(8, 9, 'UNIT_SCOUT', 0, 'UNITAI_EXPLORE'),
	(8, 6, 'UNIT_WARRIOR', 0, 'UNITAI_ATTACK'),
	(8, 12, 'UNIT_WARRIOR', 0, 'UNITAI_ATTACK'),
	(13, 9, 'UNIT_WARRIOR', 1, 'UNITAI_CITY_DEFENSE'),
	(21, 9, 'UNIT_WARRIOR', 1, 'UNITAI_CITY_DEFENSE'),
]


def build_plots():
	plots = {}
	for x in range(WIDTH):
		for y in range(HEIGHT):
			# The south sea (y 0 to 2) and the east sea (the last column); the rest is grassland
			if y <= 2 or x == WIDTH - 1:
				plot = {'terrain': 'TERRAIN_COAST', 'plot': PLOT_OCEAN}
			else:
				plot = {'terrain': 'TERRAIN_GRASS', 'plot': PLOT_LAND}
			plot['units'] = []
			plot['city'] = None
			plot['improvement'] = None
			plot['bonus'] = None
			plots[(x, y)] = plot
	# The range of peaks from the south sea to the north edge
	for y in range(3, HEIGHT):
		plots[(PEAK_X, y)]['plot'] = PLOT_PEAK
	plots[LAKE]['terrain'] = 'TERRAIN_COAST'
	plots[LAKE]['plot'] = PLOT_OCEAN
	for xy in HILLS:
		plots[xy]['plot'] = PLOT_HILLS
	for x, y, owner, name, population, culture in CITIES:
		plots[(x, y)]['city'] = (owner, name, population, culture)
	for x, y, unit, owner, ai in UNITS:
		plots[(x, y)]['units'].append((unit, owner, ai))
	for x, y, improvement, bonus in IMPROVEMENTS:
		assert plots[(x, y)]['plot'] != PLOT_PEAK and plots[(x, y)]['city'] is None, (x, y)
		plots[(x, y)]['improvement'] = improvement
		plots[(x, y)]['bonus'] = bonus
	return plots


def write(path):
	lines = ['Version=11', 'BeginGame', '\tEra=ERA_ANCIENT', '\tSpeed=GAMESPEED_NORMAL', '\tCalendar=CALENDAR_DEFAULT',
		'\tGameTurn=0', '\tMaxTurns=0', '\tMaxCityElimination=0', '\tTargetScore=0', '\tStartYear=-4000',
		'\tDescription=Claude test: the labyrinth (declare war on the test AI)', '\tModPath=Mods\\Trait_Workshop', 'EndGame']
	for team in range(18):
		lines += ['BeginTeam', '\tTeamID=%d' % team, '\tContactWithTeam=%d' % team]
		if team == 0:
			lines.append('\tContactWithTeam=1')
		if team == 1:
			lines.append('\tContactWithTeam=0')
		lines += ['\tRevealMap=%d' % (1 if team == 0 else 0), 'EndTeam']
	players = [
		('LEADER_QIN_SHI_HUANG', 'CIVILIZATION_CHINA', 'PLAYERCOLOR_DARK_PINK', 'ARTSTYLE_ASIAN', 'Art/Interface/TeamColor/FlagDECAL_Dragon.dds', (3, 3), []),
		('LEADER_TEST_NORMAL', 'CIVILIZATION_TEST_AI', 'PLAYERCOLOR_RED', 'ARTSTYLE_SOUTH_AMERICA', 'Art/Interface/TeamColor/FlagDECAL_Dot.dds', (13, 9),
			[('CIVICOPTION_LEGAL', 'CIVIC_TEST_LABYRINTH')]),
	]
	for i in range(18):
		lines += ['BeginPlayer', '\tTeam=%d' % i]
		if i < len(players):
			leader, civ, color, style, flag, start, civics = players[i]
			lines += ['\tLeaderType=%s' % leader, '\tCivType=%s' % civ, '\tFlagDecal=%s' % flag, '\tWhiteFlag=0',
				'\tColor=%s' % color, '\tArtStyle=%s' % style, '\tPlayableCiv=1', '\tMinorNationStatus=0', '\tStartingGold=0',
				'\tStartingX=%d, StartingY=%d' % start, '\tStateReligion=', '\tStartingEra=ERA_ANCIENT',
				'\tRandomStartLocation=false']
			lines += ['\tCivicOption=%s, Civic=%s' % civic for civic in civics]
			lines.append('\tHandicap=HANDICAP_NOBLE')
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
			if p['bonus']:
				lines.append('\tBonusType=%s' % p['bonus'])
			lines += ['\tTerrainType=%s' % p['terrain'], '\tPlotType=%d' % p['plot']]
			if p['improvement']:
				lines.append('\tImprovementType=%s' % p['improvement'])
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
	path = os.path.join(folder, 'Claude_Test_Labyrinth.CivBeyondSwordWBSave')
	write(path)
	print('make_labyrinth_test_map: ' + path)
