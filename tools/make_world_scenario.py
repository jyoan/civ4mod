# A scenario on the map of the Earth of BtS (PublicMaps\Earth1000AD) for a game of the AI alone: without the cities, units, roads and
# improvements of that scenario, with other resources in every game, and with the leaders one asks for. To see whether the AI uses the
# mechanisms of the mod on an ordinary map. Not started by itself: tools\make_autotest_mod.py --world calls it, for run_autotest.ps1 -World.
#
# The leaders are LEADER_ and CIVILIZATION_ without these words, up to 17, each with a place to start if one wants: MAUI HAWAII 53 57. The
# same leader can be there several times. Player 0 belongs to the human: Suleiman, who leaves the game when the AI begins to play alone.

import os
import re

EARTH = os.path.join('PublicMaps', 'Earth1000AD.CivBeyondSwordWBSave')
WIDTH, HEIGHT = 124, 68
PLAYERS = 18
WATCHER = ('LEADER_SULEIMAN', 'CIVILIZATION_OTTOMAN', None)
# The lines of a plot that stay: its form, terrain, feature and rivers
KEEP = re.compile(r'\s*(x=|isNOfRiver|isWOfRiver|RiverWEDirection|RiverNSDirection|FeatureType|TerrainType|PlotType)')


def read(path):
	return open(path, 'rb').read().decode('latin-1').replace('\r\n', '\n').replace('\r', '\n')


def infos(repo, name, kind):
	"""The Infos of a file of Assets\\XML\\Civilizations by their Type"""
	text = re.sub(r'(?s)<!--.*?-->', '', read(os.path.join(repo, 'Assets', 'XML', 'Civilizations', name)))
	return {re.search(r'<Type>(\w+)</Type>', info).group(1): info for info in re.findall(r'(?s)<%s>.*?</%s>' % (kind, kind), text)}


def read_leaders(world, civilizations):
	"""[(leader, civilization, place or None)] of "MAUI HAWAII 53 57, DIDO CARTHAGE" """
	players = [WATCHER]
	for part in world.split(','):
		words = part.split()
		if len(words) not in (2, 4):
			raise SystemExit('ERROR: "%s" is not LEADER CIVILIZATION or LEADER CIVILIZATION x y' % part.strip())
		leader, civilization = 'LEADER_' + words[0], 'CIVILIZATION_' + words[1]
		if '<LeaderName>%s</LeaderName>' % leader not in civilizations.get(civilization, ''):
			raise SystemExit('ERROR: %s is no leader of %s in this branch' % (leader, civilization))
		players.append((leader, civilization, (int(words[2]), int(words[3])) if len(words) == 4 else None))
	if len(players) > PLAYERS:
		raise SystemExit('ERROR: %d leaders, at most %d' % (len(players) - 1, PLAYERS - 1))
	return players


def make(repo, bts, world):
	"""The text of the scenario, with \\n"""
	civilizations = infos(repo, 'CIV4CivilizationInfos.xml', 'CivilizationInfo')
	players = read_leaders(world, civilizations)
	lines = ['Version=11', 'BeginGame', '\tEra=ERA_ANCIENT', '\tSpeed=GAMESPEED_QUICK', '\tCalendar=CALENDAR_DEFAULT', '\tOption=GAMEOPTION_NO_EVENTS',
		'\tOption=GAMEOPTION_AGGRESSIVE_AI', '\tVictory=VICTORY_CONQUEST', '\tGameTurn=0', '\tMaxTurns=0', '\tMaxCityElimination=0', '\tTargetScore=0',
		'\tStartYear=-4000', '\tDescription=A game of the AI alone', '\tModPath=Mods\\Trait_Workshop', 'EndGame']
	for i in range(PLAYERS):
		lines += ['BeginTeam', '\tTeamID=%d' % i]
		if i < len(players):
			free = re.search(r'(?s)<FreeTechs>.*?</FreeTechs>', civilizations[players[i][1]])
			lines += ['\tTech=' + tech for tech in re.findall(r'<TechType>(TECH_\w+)</TechType>', free.group() if free else '')]
		lines += ['\tContactWithTeam=%d' % i, '\tRevealMap=0', 'EndTeam']
	for i in range(PLAYERS):
		lines += ['BeginPlayer', '\tTeam=%d' % i]
		if i < len(players):
			leader, civilization, place = players[i]
			color, style = [re.search(r'<%s>(.*?)</%s>' % (tag, tag), civilizations[civilization]).group(1) for tag in ('DefaultPlayerColor', 'ArtStyleType')]
			lines += ['\tLeaderType=' + leader, '\tCivType=' + civilization, '\tColor=' + color, '\tArtStyle=' + style, '\tPlayableCiv=%d' % (i == 0),
				'\tMinorNationStatus=0', '\tStartingGold=0', '\tStateReligion=', '\tStartingEra=ERA_ANCIENT']
			if place:
				lines.append('\tStartingX=%d, StartingY=%d' % place)
			lines.append('\tRandomStartLocation=%s' % ('false' if place else 'true'))
		else:
			lines += ['\tLeaderType=NONE', '\tCivType=NONE', '\tColor=NONE', '\tArtStyle=NONE']
		lines += ['\tHandicap=HANDICAP_NOBLE', 'EndPlayer']
	plots = re.findall(r'(?ms)^BeginPlot\s*\n(.*?)^EndPlot', read(os.path.join(bts, EARTH)))
	lines += ['BeginMap', '\tgrid width=%d' % WIDTH, '\tgrid height=%d' % HEIGHT, '\ttop latitude=90', '\tbottom latitude=-90', '\twrap X=1', '\twrap Y=0',
		'\tworld size=WORLDSIZE_HUGE', '\tclimate=CLIMATE_TEMPERATE', '\tsealevel=SEALEVEL_MEDIUM', '\tnum plots written=%d' % len(plots),
		'\tnum signs written=0', '\tRandomize Resources=true', 'EndMap']
	for plot in plots:
		plot = re.sub(r'(?ms)^\s*Begin(Unit|City)\b.*?^\s*End\1\b', '', plot)
		lines += ['BeginPlot'] + ['\t' + line.strip() for line in plot.split('\n') if KEEP.match(line)] + ['EndPlot']
	return '\n'.join(lines) + '\n'
