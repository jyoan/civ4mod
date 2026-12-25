# Writes PublicMaps\Claude_Test_Edge.CivBeyondSwordWBSave: a test scenario for MapWrap/bUnitsWrapX, bUnitsWrapY of the traits
# (CvMap::updateUnitsWrap): the units of one player cross the edges of the map, and nothing else does. The map is the one of
# make_wrap_test_map.py (no wrapping, polar seas with ice at the north and south edges), with other units. The human player
# (player 0) gets the trait with the test civic CIVIC_TEST_EDGE (legal), which also lets its ships pass the ice. India
# (player 1, no trait) has a city near the south edge and a warrior on the edge row, next to the human axemen across the edge.
# The whole map is revealed. build.bat copies PublicMaps into the mod folder; start it with Single Player > Play a Scenario.
#   python -I tools\make_edge_test_map.py
# ASCII and CRLF, like the WorldBuilder saves of the game.

import os
import sys

sys.dont_write_bytecode = True
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import make_wrap_test_map as wrap_map

wrap_map.DESCRIPTION = 'Claude test: units across the edges of the map (adopt the test civic)'
wrap_map.PLAYERS[1] = ('LEADER_TEST_NORMAL', 'CIVILIZATION_INDIA', 'PLAYERCOLOR_DARK_GREEN', 'ARTSTYLE_ASIAN',
	'Art/Interface/TeamColor/FlagDECAL_Dragon.dds', (18, 2), 0, 0)
wrap_map.CITIES.append((18, 2, 1, 'Southgate', 3, 600))
wrap_map.UNITS[:] = [
	# (x, y, unit, owner, unit AI)
	(1, 8, 'UNIT_WARRIOR', 0, 'UNITAI_CITY_DEFENSE'),
	(12, 14, 'UNIT_WARRIOR', 0, 'UNITAI_CITY_DEFENSE'),
	(21, 8, 'UNIT_WARRIOR', 0, 'UNITAI_CITY_DEFENSE'),
	# A scout next to the west edge and one on the north edge row
	(0, 12, 'UNIT_SCOUT', 0, 'UNITAI_EXPLORE'),
	(14, 15, 'UNIT_SCOUT', 0, 'UNITAI_EXPLORE'),
	# Axemen on the north edge row, across from the warrior of India
	(16, 15, 'UNIT_AXEMAN', 0, 'UNITAI_ATTACK'),
	(16, 15, 'UNIT_AXEMAN', 0, 'UNITAI_ATTACK'),
	# A galley in the north sea, with a settler and an axeman to land beyond the edge
	(10, 14, 'UNIT_GALLEY', 0, 'UNITAI_ASSAULT_SEA'),
	(12, 14, 'UNIT_SETTLER', 0, 'UNITAI_SETTLE'),
	(12, 14, 'UNIT_AXEMAN', 0, 'UNITAI_ATTACK'),
	(18, 2, 'UNIT_ARCHER', 1, 'UNITAI_CITY_DEFENSE'),
	(18, 2, 'UNIT_ARCHER', 1, 'UNITAI_CITY_DEFENSE'),
	(16, 0, 'UNIT_WARRIOR', 1, 'UNITAI_CITY_DEFENSE'),
]


if __name__ == '__main__':
	root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
	folder = os.path.join(root, 'PublicMaps')
	if not os.path.isdir(folder):
		os.makedirs(folder)
	path = os.path.join(folder, 'Claude_Test_Edge.CivBeyondSwordWBSave')
	wrap_map.write(path)
	print('make_edge_test_map: ' + path)
