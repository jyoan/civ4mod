# Writes PublicMaps\Claude_Test_Walls.CivBeyondSwordWBSave: a test scenario for the walls on the edges of the plots
# (tools\plot_lsystem_mod.xml). Grassland without forests, the whole map revealed, rows of walls of the test improvements
# on flat land, on hills next to flat land, on bonuses (corn and silk turn the layout of the plot) and on other terrains;
# each improvement of WALLS has the same rows from its x. build.bat copies PublicMaps into the mod folder; start it with
# Single Player > Play a Scenario.
#   python -I tools\make_wall_test_map.py
# ASCII and CRLF, like the WorldBuilder saves of the game.

import os

WIDTH = 16
HEIGHT = 16
WALLS = [('IMPROVEMENT_TEST_WALL_N', 1)]
BONUSES = ['BONUS_CORN', 'BONUS_WHEAT', 'BONUS_SILK', 'BONUS_PIG', 'BONUS_SHEEP', 'BONUS_COW']
TERRAINS = ['TERRAIN_PLAINS', 'TERRAIN_DESERT', 'TERRAIN_TUNDRA', 'TERRAIN_SNOW']
PLOT_LAND = 2
PLOT_HILLS = 1


def build_plots():
	plots = {}
	for x in range(WIDTH):
		for y in range(HEIGHT):
			plots[(x, y)] = {'terrain': 'TERRAIN_GRASS', 'plot': PLOT_LAND, 'improvement': None, 'bonus': None, 'units': []}
	for improvement, x0 in WALLS:
		# y 13: five walls on flat land, and one alone
		for x in range(x0, x0 + 5):
			plots[(x, 13)]['improvement'] = improvement
		plots[(x0 + 7, 13)]['improvement'] = improvement
		# y 10: hills and flat land
		for i, plot in enumerate([PLOT_HILLS, PLOT_LAND, PLOT_HILLS, PLOT_HILLS, PLOT_LAND, PLOT_HILLS]):
			plots[(x0 + i, 10)]['plot'] = plot
			plots[(x0 + i, 10)]['improvement'] = improvement
		# y 7: bonuses, a plot without a bonus at each end
		for i in range(len(BONUSES) + 2):
			plots[(x0 + i, 7)]['improvement'] = improvement
			if 0 < i <= len(BONUSES):
				plots[(x0 + i, 7)]['bonus'] = BONUSES[i - 1]
		# y 4: other terrains
		for i, terrain in enumerate(TERRAINS):
			plots[(x0 + i, 4)]['terrain'] = terrain
			plots[(x0 + i, 4)]['improvement'] = improvement
	plots[(11, 1)]['units'] = [('UNIT_SETTLER', 0, 'UNITAI_SETTLE'), ('UNIT_WARRIOR', 0, 'UNITAI_ATTACK')]
	plots[(15, 0)]['units'] = [('UNIT_SETTLER', 1, 'UNITAI_SETTLE')]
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
		('LEADER_QIN_SHI_HUANG', 'CIVILIZATION_CHINA', 'PLAYERCOLOR_DARK_PINK', 'ARTSTYLE_ASIAN', 'Art/Interface/TeamColor/FlagDECAL_Dragon.dds', (11, 1)),
		('LEADER_TOKUGAWA', 'CIVILIZATION_JAPAN', 'PLAYERCOLOR_RED', 'ARTSTYLE_ASIAN', 'Art/Interface/TeamColor/FlagDECAL_Dot.dds', (15, 0)),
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
