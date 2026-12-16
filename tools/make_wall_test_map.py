# Writes PublicMaps\Claude_Test_Walls.CivBeyondSwordWBSave: a test scenario for the walls on the edges of the plots
# (tools\make_edge_wall_nif.py, the bonuses BONUS_EDGE_WALL_<parts> of the module Assets\Modules\EdgeWalls: set
# ModularLoading = 1 in the .ini of the mod folder). Grassland without forests, the whole map revealed: each of the 15
# combinations of edges alone, walls of several plots that meet at a corner (an enclosure, a turn, a T junction, a crossing,
# stairs), rows on flat land and on hills next to flat land, walls around improved bonuses (corn, silk, pig, iron), drawn by
# the plots beside them (the plot south west of each draws the tower of its south west corner as its north east one), and
# in the bottom row walls beside an improvement (farm, cottage, mine, windmill, fort, none). No two plots put a wall on the
# same edge. The walls are given by edges; each plot gets the picture that CvPlot::getEdgeWallPicture would give it (the
# edges and corner towers it draws, also on a plot with no walls of its own: beside a bonus or below a hill) as its bonus.
# The picture data only: no real walls. build.bat copies PublicMaps into the mod folder; start it with Single Player > Play a Scenario.
#   python -I tools\make_wall_test_map.py
# ASCII and CRLF, like the WorldBuilder saves of the game.

import os

WIDTH = 20
HEIGHT = 18
BONUS_PREFIX = 'BONUS_EDGE_WALL_'
COMBINATIONS = ['N', 'E', 'S', 'W', 'NE', 'NS', 'NW', 'ES', 'EW', 'SW', 'NES', 'NEW', 'NSW', 'ESW', 'NESW']
PLOT_LAND = 2
PLOT_HILLS = 1
H = PLOT_HILLS
L = PLOT_LAND

# (x, y, edges, plot type, bonus, improvement); y grows to the north
WALLS = []
# y 16 and 14: each combination alone
for i, edges in enumerate(COMBINATIONS):
	WALLS.append((1 + 2 * (i % 8), 16 - 2 * (i // 8), edges, L, None))
WALLS += [
	# y 10-11: an enclosure of 2 by 2 plots
	(1, 10, 'SW', L, None), (2, 10, 'ES', L, None), (1, 11, 'NW', L, None), (2, 11, 'NE', L, None),
	# a turn from the north edge of one plot to the west edge of the plot north-east of it
	(5, 10, 'N', L, None), (6, 11, 'W', L, None),
	# a T junction: two north edges and a west edge going north from where they meet
	(8, 10, 'N', L, None), (9, 10, 'N', L, None), (9, 11, 'W', L, None),
	# a crossing: two north edges and an east edge to the north and to the south of where they meet
	(12, 10, 'NE', L, None), (13, 10, 'N', L, None), (12, 11, 'E', L, None),
	# stairs going north-east
	(15, 10, 'NW', L, None), (16, 11, 'NW', L, None), (17, 12, 'NW', L, None),
]
# y 8: a row of north edges on flat land; x 8: a column of east edges
WALLS += [(x, 8, 'N', L, None) for x in range(1, 6)]
WALLS += [(8, y, 'E', L, None) for y in range(5, 9)]
# y 6: north edges on hills and flat land; x 11: east edges on hills and flat land
WALLS += [(1 + i, 6, 'N', plot, None) for i, plot in enumerate([H, L, H, H, L, H])]
WALLS += [(11, 5 + i, 'E', plot, None) for i, plot in enumerate([H, L, H, L])]
# an enclosure of 2 by 2 plots, two of them hills
WALLS += [(14, 6, 'SW', H, None), (15, 6, 'ES', L, None), (14, 7, 'NW', L, None), (15, 7, 'NE', H, None)]
WALLS = [(x, y, edges, plot, None, None) for x, y, edges, plot, bonus in WALLS]
# y 3: all four edges on improved bonuses, drawn by the plots beside; corn and silk with fTwist
WALLS += [(1 + 2 * i, 3, 'NESW', plot, bonus, improvement) for i, (plot, bonus, improvement) in enumerate([
	(L, 'BONUS_CORN', 'IMPROVEMENT_FARM'), (L, 'BONUS_SILK', 'IMPROVEMENT_PLANTATION'), (L, 'BONUS_PIG', 'IMPROVEMENT_PASTURE'),
	(H, 'BONUS_IRON', 'IMPROVEMENT_MINE')])]
# y 1: walls beside an improvement, and a north edge of plain grassland next to the north edge of a farm
WALLS += [(1 + 2 * i, 1, 'NESW', plot, None, improvement) for i, (plot, improvement) in enumerate([
	(L, 'IMPROVEMENT_FARM'), (L, 'IMPROVEMENT_COTTAGE'), (H, 'IMPROVEMENT_MINE'), (H, 'IMPROVEMENT_WINDMILL'),
	(L, 'IMPROVEMENT_FORT'), (L, None)])]
WALLS += [(13, 1, 'N', L, None, 'IMPROVEMENT_FARM'), (14, 1, 'N', L, None, None)]


STEP = {'N': (0, 1), 'E': (1, 0), 'S': (0, -1), 'W': (-1, 0)}
OPPOSITE = {'N': 'S', 'E': 'W', 'S': 'N', 'W': 'E'}


def picture(walls, bonuses, hills, x, y):
	"""The parts that the plot draws, as CvPlot::getEdgeWallPicture (each wall is on one plot here): the edges whose wall
	it has, or whose wall is on the plot beside when that one has a bonus or is higher (hills) and this one has no bonus,
	and T and U for the towers on its south west and north east corners when it draws them (of the two plots north east
	and south west of the corner without a bonus, the lower one, the north east one when both are as high) and one of the
	four edges that meet there has a wall."""
	def own(px, py):
		return walls.get((px, py), '')

	def has(px, py, edge):
		dx, dy = STEP[edge]
		return edge in own(px, py) or OPPOSITE[edge] in own(px + dx, py + dy)

	def free(plot):
		return plot not in bonuses and 0 <= plot[0] < WIDTH and 0 <= plot[1] < HEIGHT

	def height(plot):
		return 1 if plot in hills else 0

	def edge_drawer(first, second):
		if free(second) and (first in bonuses or height(second) < height(first)):
			return second
		return first

	def corner_drawer(north_east, south_west):
		if free(south_west) and (not free(north_east) or height(south_west) < height(north_east)):
			return south_west
		if free(north_east):
			return north_east
		return None
	here = (x, y)
	result = ''
	for edge in 'NESW':
		dx, dy = STEP[edge]
		other = (x + dx, y + dy)
		if edge in own(x, y):
			drawer = edge_drawer(here, other)
		elif OPPOSITE[edge] in own(*other):
			drawer = edge_drawer(other, here)
		else:
			continue
		if drawer == here:
			result += edge
	if corner_drawer(here, (x - 1, y - 1)) == here and (has(x, y, 'W') or has(x, y, 'S') or has(x - 1, y, 'S') or has(x, y - 1, 'W')):
		result += 'T'
	if corner_drawer((x + 1, y + 1), here) == here and (has(x, y, 'N') or has(x, y, 'E') or has(x, y + 1, 'E') or has(x + 1, y, 'N')):
		result += 'U'
	return result


def build_plots():
	plots = {}
	for x in range(WIDTH):
		for y in range(HEIGHT):
			plots[(x, y)] = {'terrain': 'TERRAIN_GRASS', 'plot': PLOT_LAND, 'improvement': None, 'bonus': None, 'units': []}
	walls = {}
	bonuses = set()
	hills = set()
	for x, y, edges, plot, bonus, improvement in WALLS:
		assert (x, y) not in walls, (x, y)
		walls[(x, y)] = edges
		plots[(x, y)]['plot'] = plot
		plots[(x, y)]['bonus'] = bonus
		plots[(x, y)]['improvement'] = improvement
		if bonus:
			bonuses.add((x, y))
		if plot == PLOT_HILLS:
			hills.add((x, y))
	for (x, y), p in plots.items():
		parts = picture(walls, bonuses, hills, x, y)
		# A plot with a bonus draws nothing: the plots beside draw its edges and towers, and no wall is between two such plots
		if not parts or (x, y) in bonuses:
			assert parts == '', (x, y, parts)
			continue
		# Also a plot with no walls of its own
		p['bonus'] = BONUS_PREFIX + parts
	# No edge twice: the east edge of a plot is the west edge of the next one, its north edge the south edge of the next
	edges = {}
	for x, y, walls, plot, bonus, improvement in WALLS:
		for e in walls:
			key = {'N': (x, y, 'h'), 'S': (x, y - 1, 'h'), 'E': (x, y, 'v'), 'W': (x - 1, y, 'v')}[e]
			assert key not in edges, (x, y, e, edges.get(key))
			edges[key] = (x, y, e)
	plots[(17, 1)]['units'] = [('UNIT_SETTLER', 0, 'UNITAI_SETTLE'), ('UNIT_WARRIOR', 0, 'UNITAI_ATTACK')]
	plots[(19, 0)]['units'] = [('UNIT_SETTLER', 1, 'UNITAI_SETTLE')]
	return plots


def write(path):
	lines = ['Version=11', 'BeginGame', '\tEra=ERA_ANCIENT', '\tSpeed=GAMESPEED_NORMAL', '\tCalendar=CALENDAR_DEFAULT',
		'\tGameTurn=0', '\tMaxTurns=0', '\tMaxCityElimination=0', '\tTargetScore=0', '\tStartYear=-4000',
		'\tDescription=Claude test: walls on the edges of the plots', '\tModPath=Mods\\Trait_Workshop', 'EndGame']
	for team in range(18):
		lines += ['BeginTeam', '\tTeamID=%d' % team, '\tContactWithTeam=%d' % team]
		if team == 0:
			lines.append('\tContactWithTeam=1')
		if team == 1:
			lines.append('\tContactWithTeam=0')
		lines += ['\tRevealMap=%d' % (1 if team == 0 else 0), 'EndTeam']
	players = [
		('LEADER_QIN_SHI_HUANG', 'CIVILIZATION_CHINA', 'PLAYERCOLOR_DARK_PINK', 'ARTSTYLE_ASIAN', 'Art/Interface/TeamColor/FlagDECAL_Dragon.dds', (17, 1)),
		('LEADER_TOKUGAWA', 'CIVILIZATION_JAPAN', 'PLAYERCOLOR_RED', 'ARTSTYLE_ASIAN', 'Art/Interface/TeamColor/FlagDECAL_Dot.dds', (19, 0)),
	]
	for i in range(18):
		lines += ['BeginPlayer', '\tTeam=%d' % i]
		if i < len(players):
			leader, civ, color, style, flag, start = players[i]
			lines += ['\tLeaderType=%s' % leader, '\tCivType=%s' % civ, '\tFlagDecal=%s' % flag, '\tWhiteFlag=0',
				'\tColor=%s' % color, '\tArtStyle=%s' % style, '\tPlayableCiv=1', '\tMinorNationStatus=0', '\tStartingGold=0',
				'\tStartingX=%d, StartingY=%d' % start, '\tStateReligion=', '\tStartingEra=ERA_ANCIENT',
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
			if p['bonus']:
				lines.append('\tBonusType=%s' % p['bonus'])
			lines += ['\tTerrainType=%s' % p['terrain'], '\tPlotType=%d' % p['plot']]
			if p['improvement']:
				lines.append('\tImprovementType=%s' % p['improvement'])
			for unit, owner, ai in p['units']:
				lines += ['\tBeginUnit', '\t\tUnitType=%s, UnitOwner=%d' % (unit, owner), '\t\tDamage=0',
					'\t\tLevel=1, Experience=0', '\t\tUnitAIType=%s' % ai, '\tEndUnit']
			lines.append('EndPlot')
	lines.append('### Sign Info ###')
	with open(path, 'wb') as f:
		f.write(('\r\n'.join(lines) + '\r\n').encode('ascii'))


if __name__ == '__main__':
	root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
	folder = os.path.join(root, 'PublicMaps')
	if not os.path.isdir(folder):
		os.makedirs(folder)
	path = os.path.join(folder, 'Claude_Test_Walls.CivBeyondSwordWBSave')
	write(path)
	print('make_wall_test_map: ' + path)
