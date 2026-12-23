# Writes PublicMaps\Claude_Test_V3.CivBeyondSwordWBSave: one test scenario for the features that were added to v3 on 2026-12-22 to
# 2026-12-24 without a check in the game: iAIWeight of the improvements, iAIValue of the Actions, the likes and dislikes of the
# leaders, iNonMilitaryProductionModifier, ImprovementSpecialistThresholds, SpecialistGreatPeoplePoints, iDebtTurns,
# IgnoreTechPrereqs/Techs, RivalTechCosts and SmuggleBonuses. The steps and the expected values are in docs/test-data.md; the numbers
# of the signs on the map are the numbers of the steps.
# The human player (player 0: the test AI civilization, which can change its civics every turn) starts with everything that the AI
# India (player 1: LEADER_TEST_NORMAL) likes or dislikes: the civic, the state religion, wheat and corn. The capital has 3 farms and
# 2 mines, a great scientist and a worker in training. A spy stands on the silk and one on the dye of India. Player 2 (the test AI
# civilization as well) has two spies on their way to the spices and the incense of the human player, and knows Compass.
# build.bat copies PublicMaps into the mod folder; start it with Single Player > Play a Scenario.
#   python -I tools\make_v3_test_map.py
# ASCII and CRLF, like the WorldBuilder saves of the game.

import os

WIDTH = 26
HEIGHT = 14
PLOT_HILLS = 1
PLOT_LAND = 2
OPTIONS = ['GAMEOPTION_NO_BARBARIANS', 'GAMEOPTION_NO_EVENTS']
PLAYERS = [
	{'leader': 'LEADER_TOKUGAWA', 'civ': 'CIVILIZATION_TEST_AI', 'color': 'PLAYERCOLOR_RED', 'style': 'ARTSTYLE_SOUTH_AMERICA',
		'flag': 'Art/Interface/TeamColor/FlagDECAL_Dot.dds', 'start': (5, 7), 'playable': 1, 'gold': 10, 'religion': 'RELIGION_BUDDHISM',
		'civics': [('CIVICOPTION_LEGAL', 'CIVIC_TEST_UNIT_UPKEEP')],
		'techs': ['TECH_AGRICULTURE', 'TECH_HUNTING', 'TECH_MINING', 'TECH_MYSTICISM', 'TECH_THE_WHEEL', 'TECH_ALPHABET'],
		'contact': [1, 2], 'espionage': {1: 2000}, 'ever': 1000},
	{'leader': 'LEADER_TEST_NORMAL', 'civ': 'CIVILIZATION_INDIA', 'color': 'PLAYERCOLOR_DARK_GREEN', 'style': 'ARTSTYLE_ASIAN',
		'flag': 'Art/Interface/TeamColor/FlagDECAL_Dragon.dds', 'start': (14, 7), 'playable': 0, 'gold': 0, 'religion': '',
		'civics': [], 'techs': ['TECH_MYSTICISM', 'TECH_MINING'], 'contact': [0], 'espionage': {}, 'ever': 100},
	# Many points over the time: the spies are seldom caught (CvUnit::getSpyInterceptPercent)
	{'leader': 'LEADER_MANSA_MUSA', 'civ': 'CIVILIZATION_TEST_AI', 'color': 'PLAYERCOLOR_YELLOW', 'style': 'ARTSTYLE_SOUTH_AMERICA',
		'flag': 'Art/Interface/TeamColor/FlagDECAL_Sun.dds', 'start': (21, 7), 'playable': 0, 'gold': 0, 'religion': '',
		'civics': [], 'techs': ['TECH_AGRICULTURE', 'TECH_HUNTING', 'TECH_MYSTICISM', 'TECH_ALPHABET', 'TECH_COMPASS'],
		'contact': [0], 'espionage': {0: 2000}, 'ever': 10000},
]
CITIES = [
	# (x, y, owner, name, population, religion, unit in production): the culture 600 is the culture range 3
	(5, 7, 0, 'Testburg', 5, 'RELIGION_BUDDHISM', 'UNIT_WORKER'),
	(14, 7, 1, 'Delhi', 4, None, None),
	(21, 7, 2, 'Timbuktu', 4, None, None),
]
CULTURE = 600
# Plains in the south of the capital of the human player: the automated worker does not build IMPROVEMENT_TEST_EVENTS there
PLAINS = [(x, y) for x in range(2, 9) for y in range(0, 7)]
HILLS = [(4, 6), (5, 6)]
# (x, y): (improvement, bonus, road)
IMPROVED = {
	(4, 7): ('IMPROVEMENT_FARM', 'BONUS_WHEAT', True),
	(6, 7): ('IMPROVEMENT_FARM', 'BONUS_CORN', True),
	(5, 8): ('IMPROVEMENT_FARM', None, False),
	(4, 6): ('IMPROVEMENT_MINE', None, False),
	(5, 6): ('IMPROVEMENT_MINE', None, False),
	(12, 7): ('IMPROVEMENT_PLANTATION', 'BONUS_SILK', False),
	(14, 5): (None, 'BONUS_DYE', False),
	(8, 8): (None, 'BONUS_SPICES', False),
	(2, 6): (None, 'BONUS_INCENSE', False),
}
UNITS = [
	# (x, y, unit, owner, unit AI)
	(5, 7, 'UNIT_WARRIOR', 0, 'UNITAI_CITY_DEFENSE'),
	(5, 7, 'UNIT_SCIENTIST', 0, 'UNITAI_SCIENTIST'),
	(5, 9, 'UNIT_WORKER', 0, 'UNITAI_WORKER'),
	(12, 7, 'UNIT_SPY', 0, 'UNITAI_SPY'),
	(14, 5, 'UNIT_SPY', 0, 'UNITAI_SPY'),
	(14, 7, 'UNIT_ARCHER', 1, 'UNITAI_CITY_DEFENSE'),
	(14, 7, 'UNIT_ARCHER', 1, 'UNITAI_CITY_DEFENSE'),
	(21, 7, 'UNIT_ARCHER', 2, 'UNITAI_CITY_DEFENSE'),
	(21, 7, 'UNIT_ARCHER', 2, 'UNITAI_CITY_DEFENSE'),
	# 2 turns to the spices, 8 turns to the incense
	(10, 9, 'UNIT_SPY', 2, 'UNITAI_SPY'),
	(10, 5, 'UNIT_SPY', 2, 'UNITAI_SPY'),
]
SIGNS = [
	# (x, y, text)
	(15, 8, '1: attitude'),
	(12, 7, '3: silk'),
	(14, 5, '3: dye'),
	(4, 6, '4: 3 farms and 2 mines'),
	(8, 8, '6: spices'),
	(2, 6, '6: incense'),
	(6, 9, '8: worker'),
]


def team_lines(team):
	lines = ['BeginTeam', '\tTeamID=%d' % team]
	player = PLAYERS[team] if team < len(PLAYERS) else None
	if player:
		lines += ['\tTech=%s' % tech for tech in player['techs']]
		lines += ['\tEspionageTeam=%d, EspionageAmount=%d' % item for item in sorted(player['espionage'].items())]
		lines.append('\tEspionageEverAmount=%d' % player['ever'])
	lines.append('\tContactWithTeam=%d' % team)
	if player:
		lines += ['\tContactWithTeam=%d' % other for other in player['contact']]
	lines += ['\tRevealMap=%d' % (1 if player else 0), 'EndTeam']
	return lines


def player_lines(i):
	lines = ['BeginPlayer', '\tTeam=%d' % i]
	if i < len(PLAYERS):
		player = PLAYERS[i]
		lines += ['\tLeaderType=%s' % player['leader'], '\tCivType=%s' % player['civ'], '\tFlagDecal=%s' % player['flag'], '\tWhiteFlag=0',
			'\tColor=%s' % player['color'], '\tArtStyle=%s' % player['style'], '\tPlayableCiv=%d' % player['playable'],
			'\tMinorNationStatus=0', '\tStartingGold=%d' % player['gold'], '\tStartingX=%d, StartingY=%d' % player['start'],
			'\tStateReligion=%s' % player['religion'], '\tStartingEra=ERA_ANCIENT', '\tRandomStartLocation=false']
		lines += ['\tCivicOption=%s, Civic=%s' % civic for civic in player['civics']]
	else:
		lines += ['\tLeaderType=NONE', '\tCivType=NONE', '\tColor=NONE', '\tArtStyle=NONE']
	lines += ['\tHandicap=HANDICAP_NOBLE', 'EndPlayer']
	return lines


def plot_lines(x, y):
	improvement, bonus, road = IMPROVED.get((x, y), (None, None, False))
	lines = ['BeginPlot', '\tx=%d,y=%d' % (x, y)]
	if bonus:
		lines.append('\tBonusType=%s' % bonus)
	if improvement:
		lines.append('\tImprovementType=%s' % improvement)
	if road:
		lines.append('\tRouteType=ROUTE_ROAD')
	lines += ['\tTerrainType=%s' % ('TERRAIN_PLAINS' if (x, y) in PLAINS else 'TERRAIN_GRASS'),
		'\tPlotType=%d' % (PLOT_HILLS if (x, y) in HILLS else PLOT_LAND)]
	for unit_x, unit_y, unit, owner, ai in UNITS:
		if (unit_x, unit_y) == (x, y):
			lines += ['\tBeginUnit', '\t\tUnitType=%s, UnitOwner=%d' % (unit, owner), '\t\tDamage=0', '\t\tLevel=1, Experience=0',
				'\t\tUnitAIType=%s' % ai, '\tEndUnit']
	for city_x, city_y, owner, name, population, religion, production in CITIES:
		if (city_x, city_y) == (x, y):
			lines += ['\tBeginCity', '\t\tCityOwner=%d' % owner, '\t\tCityName=%s' % name, '\t\tCityPopulation=%d' % population]
			if production:
				lines.append('\t\tProductionUnit=%s' % production)
			lines.append('\t\tBuildingType=BUILDING_PALACE')
			if religion:
				lines += ['\t\tReligionType=%s' % religion, '\t\tHolyCityReligionType=%s' % religion]
			lines += ['\t\tPlayer%dCulture=%d' % (owner, CULTURE), '\tEndCity']
	lines.append('EndPlot')
	return lines


def write(path):
	lines = ['Version=11', 'BeginGame', '\tEra=ERA_ANCIENT', '\tSpeed=GAMESPEED_NORMAL', '\tCalendar=CALENDAR_DEFAULT']
	lines += ['\tOption=%s' % option for option in OPTIONS]
	lines += ['\tGameTurn=0', '\tMaxTurns=0', '\tMaxCityElimination=0', '\tTargetScore=0', '\tStartYear=-4000',
		'\tDescription=Claude test: the features added to v3 in December 2026 (the steps are in docs/test-data.md)',
		'\tModPath=Mods\\Trait_Workshop', 'EndGame']
	for team in range(18):
		lines += team_lines(team)
	for i in range(18):
		lines += player_lines(i)
	lines += ['BeginMap', '\tgrid width=%d' % WIDTH, '\tgrid height=%d' % HEIGHT, '\ttop latitude=60', '\tbottom latitude=-60',
		'\twrap X=0', '\twrap Y=0', '\tworld size=WORLDSIZE_DUEL', '\tclimate=CLIMATE_TEMPERATE', '\tsealevel=SEALEVEL_MEDIUM',
		'\tnum plots written=%d' % (WIDTH * HEIGHT), '\tnum signs written=%d' % len(SIGNS), '\tRandomize Resources=false', 'EndMap']
	for x in range(WIDTH):
		for y in range(HEIGHT):
			lines += plot_lines(x, y)
	lines.append('### Sign Info ###')
	for x, y, text in SIGNS:
		lines += ['BeginSign', '\tplotX=%d' % x, '\tplotY=%d' % y, '\tplayerType=-1', '\tcaption=%s' % text, 'EndSign']
	with open(path, 'wb') as f:
		f.write(('\r\n'.join(lines) + '\r\n').encode('ascii'))


if __name__ == '__main__':
	root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
	folder = os.path.join(root, 'PublicMaps')
	if not os.path.isdir(folder):
		os.makedirs(folder)
	path = os.path.join(folder, 'Claude_Test_V3.CivBeyondSwordWBSave')
	write(path)
	print('make_v3_test_map: ' + path)
