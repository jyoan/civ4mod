# What the players did in the last game of the AI alone, by leader: the counts of tools\autotest\CvAutoTestWatch.py (AutoTest_aiuse.tsv) and
# the history of the game (AutoTest_history.tsv), after tools\run_autotest.ps1 -World "..." -AiTurns 160 or a run with -AiTurns 30.
#
#   python -I tools\ai_report.py [folder] [word ...]
#
# Without a folder: the Logs of the game. Units, buildings, improvements, civics, promotions and fights are left out, as there are hundreds,
# but for those with one of the words in their Type: "python -I tools\ai_report.py CHINAMPA GUSUKU" shows how many of them were built.
# A number like x5 (12-150) is: 5 times, from turn 12 to turn 150. "turns" counts every second turn.

import collections
import os
import re
import sys

LOGS = os.path.join(os.path.expanduser('~'), 'Documents', 'My Games', 'Beyond the Sword(J)', 'Logs')
MANY = {'unit', 'building', 'improvement', 'promotion', 'fight won', 'fight lost', 'civic', 'hurry', 'great person', 'pillage', 'gold'}


def read_rows(path, columns):
	rows = [line.rstrip('\r\n').split('\t') for line in open(path, encoding='utf-8', errors='replace')]
	return [row for row in rows if len(row) == columns]


def main(argv):
	sys.stdout.reconfigure(encoding='utf-8')
	words = argv[1:]
	folder = words.pop(0) if words and os.path.isdir(words[0]) else LOGS
	path = os.path.join(folder, 'AutoTest_aiuse.tsv')
	if not os.path.isfile(path):
		print('there is no %s: no game of the AI alone yet' % path)
		return 1
	lines = collections.defaultdict(list)
	deals = collections.defaultdict(collections.Counter)
	names = {-1: 'the world'}
	for player, kind, what, number, first, last in read_rows(path, 6):
		player = int(player)
		if kind == 'leader' and player not in names:
			names[player] = what
		if kind == 'deal':
			deals[player][re.sub(r'^TRADE_| to player \d+$', '', what)] += int(number)
		elif kind not in MANY or any(word in what for word in words):
			lines[player].append('%s %s x%s (%s-%s)' % (kind, what, number, first, last))
	for player in sorted(names):
		print('== player %d: %s' % (player, names[player]))
		for line in lines[player]:
			print('   ' + line)
		if deals[player]:
			print('   deals: ' + ', '.join('%s x%d' % deal for deal in deals[player].most_common()))
	history = os.path.join(folder, 'AutoTest_history.tsv')
	if os.path.isfile(history):
		print('== the history: turn, player, text')
		for row in read_rows(history, 3):
			print('   %s %s %s' % tuple(row))
	return 0


if __name__ == '__main__':
	sys.exit(main(sys.argv))
