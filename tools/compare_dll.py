# Do two versions of the DLL play the same game, and how long do the turns take? For changes that must not change what happens (speed).
#
#   python -I tools\compare_dll.py SAVE[,SAVE...] TURNS NEW.dll [OLD.dll]
#
# Plays TURNS turns of the AI alone from every save with each DLL (run_autotest.ps1 -CodeFile -Dll) and writes the state of the game at every
# turn: the random numbers, every player, team, unit, city and plot. Then it compares the states, and the seconds of the turns. With one DLL it
# only measures. The saves are those of a game with run_autotest.ps1 -World (Logs\AutoTest_turn150.CivBeyondSwordSave ...): they fit only the
# Assets\ they were made with. With --repo FOLDER the mod is made from another folder (the one with the Assets\ of the save).
# First try: give it a DLL with a known difference, and see that it finds it.
# Results: Logs\AutoTest_state_1.txt, _2.txt.  Exit code 1: the states are not the same.

import os
import subprocess
import sys

LOGS = os.path.join(os.path.expanduser('~'), 'Documents', 'My Games', 'Beyond the Sword(J)', 'Logs')

# Python 2.4, runs in the game
CODE = r'''
import time
import CvAutoTest

def writeState(pFile, szSave, iTurn):
	L = ['=== turn %d of %s' % (iTurn, szSave)]
	game = gc.getGame()
	for i in xrange(gc.getMAX_PLAYERS()):
		p = gc.getPlayer(i)
		if not p.isAlive():
			continue
		pTeam = gc.getTeam(p.getTeam())
		L.append('player %d gold %d score %d power %d research %d rate %d civics %s wars %s techs %d attitudes %s' % (i, p.getGold(), game.getPlayerScore(i),
			p.getPower(), p.getCurrentResearch(), p.getCommercePercent(1), [p.getCivics(e) for e in xrange(gc.getNumCivicOptionInfos())],
			[t for t in xrange(gc.getMAX_TEAMS()) if pTeam.isAtWar(t)], len([1 for e in xrange(gc.getNumTechInfos()) if pTeam.isHasTech(e)]),
			[p.AI_getAttitude(j) for j in xrange(gc.getMAX_CIV_PLAYERS()) if j != i and gc.getPlayer(j).isAlive()]))
		L.append('progress %d %s' % (i, [pTeam.getResearchProgress(e) for e in xrange(gc.getNumTechInfos())]))
		(u, it) = p.firstUnit(False)
		while u:
			L.append('unit %d %d type %d at %d %d damage %d xp %d moves %d level %d ai %d group %d' % (i, u.getID(), u.getUnitType(), u.getX(), u.getY(),
				u.getDamage(), u.getExperience(), u.getMoves(), u.getLevel(), u.getUnitAIType(), u.getGroupID()))
			(u, it) = p.nextUnit(it, False)
		(c, it) = p.firstCity(False)
		while c:
			L.append('city %d %d at %d %d pop %d food %d production %d order %d %d culture %d buildings %d happy %d %d great %d' % (i, c.getID(), c.getX(), c.getY(),
				c.getPopulation(), c.getFood(), c.getProduction(), c.getProductionUnit(), c.getProductionBuilding(), c.getCulture(i), c.getNumBuildings(),
				c.happyLevel(), c.unhappyLevel(0), c.getGreatPeopleProgress()))
			(c, it) = p.nextCity(it, False)
	for i in xrange(CyMap().numPlots()):
		q = CyMap().plotByIndex(i)
		L.append('plot %d owner %d improvement %d route %d feature %d' % (i, q.getOwner(), q.getImprovementType(), q.getRouteType(), q.getFeatureType()))
	L.append('random %d' % game.getSorenRandNum(60000, 'state check'))
	pFile.write('\n'.join(L) + '\n')
	pFile.flush()

def replay(t):
	if not runner.getQuickSaves():
		for iSlices in runner.save():
			yield iSlices
	game = gc.getGame()
	pFile = open(OUT, 'wb')
	for szPath in SAVES:
		CvAutoTest.writeFile(runner.getQuickSaves()[0], CvAutoTest.readFile(szPath))
		for iSlices in runner.load():
			yield iSlices
		t.check('the AI plays alone in this save', bool(game.isObserveMode()), True)
		iFirst = game.getGameTurn()
		game.setObserveContinuous(True)
		for iTurn in range(iFirst + 1, iFirst + 1 + TURNS):
			fStart = time.clock()
			for iSlices in runner.waitFor('turn %d' % iTurn, lambda: game.getGameTurn() >= iTurn, 300):
				yield iSlices
			show('seconds', iTurn, '%.3f' % (time.clock() - fStart))
			writeState(pFile, szPath.split('\\')[-1], iTurn)
		game.setObserveContinuous(False)
	pFile.close()

run(replay)
'''


def play(number, repo, saves, turns, dll):
	out = os.path.join(LOGS, 'AutoTest_state_%d.txt' % number)
	code = os.path.join(LOGS, 'AutoTest_replay.py')
	if os.path.isfile(out):
		os.remove(out)
	with open(code, 'w', encoding='utf-8', newline='\n') as stream:
		stream.write('SAVES = %r\nTURNS = %d\nOUT = %r\n%s' % (saves, turns, out, CODE))
	command = ['powershell', '-NoProfile', '-ExecutionPolicy', 'Bypass', '-File', os.path.join(repo, 'tools', 'run_autotest.ps1'), '-CodeFile', code,
		'-Dll', dll, '-Seconds', '3600', '-Close']
	result = subprocess.run(command, capture_output=True, text=True, errors='replace')
	seconds = [float(line.split()[-1]) for line in result.stdout.splitlines() if ' show seconds ' in line]
	if len(seconds) != turns * len(saves):
		print(result.stdout[-3000:])
		sys.exit('compare_dll: the game with %s did not play all the turns' % dll)
	return out, seconds


def differences(first, second):
	"""The first turn with a difference: its name, the lines that only the first state has, those of the second"""
	one, two = [open(path, encoding='ascii', errors='replace').read().split('=== turn ')[1:] for path in (first, second)]
	for a, b in zip(one, two):
		if a != b:
			left, right = a.split('\n'), b.split('\n')
			gone, new = set(left) - set(right), set(right) - set(left)
			return left[0], [line for line in left if line in gone], [line for line in right if line in new]
	return None


def main(argv):
	repo = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
	if '--repo' in argv:
		i = argv.index('--repo')
		repo = os.path.abspath(argv[i + 1])
		del argv[i:i + 2]
	if len(argv) not in (3, 4):
		sys.exit(__doc__ or 'compare_dll.py SAVE[,SAVE...] TURNS NEW.dll [OLD.dll]')
	saves, turns, dlls = [os.path.abspath(path) for path in argv[0].split(',')], int(argv[1]), [os.path.abspath(path) for path in argv[2:]]
	results = []
	for number, dll in enumerate(dlls, 1):
		out, seconds = play(number, repo, saves, turns, dll)
		results.append((out, seconds))
		print('%s: %.1f seconds for %d turns (%s)' % (dll, sum(seconds), len(seconds), ' '.join('%.1f' % value for value in seconds)), flush=True)
	if len(results) < 2:
		return 0
	found = differences(results[0][0], results[1][0])
	if found is None:
		print('the same state in all %d turns; the time is %.0f %% of the second one' % (len(results[0][1]), 100.0 * sum(results[0][1]) / sum(results[1][1])))
		return 0
	turn, first, second = found
	print('NOT THE SAME from turn %s: %d lines of the first and %d of the second' % (turn, len(first), len(second)))
	for name, lines in (('first', first), ('second', second)):
		for line in lines[:12]:
			print('  %s: %s' % (name, line[:220]))
	return 1


if __name__ == '__main__':
	sys.exit(main(sys.argv[1:]))
