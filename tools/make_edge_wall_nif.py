r"""Make one model per combination of walls on the edges of a plot, for the bonuses BONUS_EDGE_WALL_<edges>.

  python -I tools\make_edge_wall_nif.py [NESW ...]

A bonus that places no art of the plot L-system is drawn by the game with the model of its art define in the middle of
the plot, beside any improvement (as iron beside a mine). So each combination is one model: the square tower of the
Great Wall (Great_Wall_Tower.nif, 67 by 67) on each corner of a walled edge and 5 blocks (Great_Wall_1Unit.nif, 37 by
37, crenels along x) 30 apart between them, turned by 90 degrees on the east and west edges. A plot is 180 wide, x east,
y north. The tower file is the base: the block has the same material and texture (Great_Wall_256.dds), so the shape data
of the block is copied after it and each part is a NiTriShape under the scene root that shares the data and properties.
The models go to Assets\Art\Structures\Buildings\Great_Wall\EdgeWall_<edges>.nif, next to the texture of the game.
Without arguments it writes all 15 combinations. Run it again after changing the layout; the files are committed.
"""
import importlib.util
import struct
import sys
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
spec = importlib.util.spec_from_file_location('mdc', str(TOOLS / 'make_double_canoe.py'))
mdc = importlib.util.module_from_spec(spec)
try:
    spec.loader.exec_module(mdc)
except ImportError:
    raise SystemExit('make_double_canoe.py needs Pillow')
cua = mdc.cua

FOLDER = 'Art/Structures/Buildings/Great_Wall'
OUTPUT = TOOLS.parent / 'Assets' / FOLDER
EDGES = 'NESW'
HALF = 90.0
STEPS = [-60.0, -30.0, 0.0, 30.0, 60.0]
IDENTITY = (1.0, 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 1.0)
TURNED = (0.0, -1.0, 0.0, 1.0, 0.0, 0.0, 0.0, 0.0, 1.0)
CORNERS = {'N': [(-1, 1), (1, 1)], 'E': [(1, 1), (1, -1)], 'S': [(1, -1), (-1, -1)], 'W': [(-1, -1), (-1, 1)]}


def game_file(name):
    files = cua.art_files(FOLDER, cua.LOOSE, cua.GAME / 'Assets')
    key = name.lower()
    if key not in files:
        raise SystemExit(name + ' was not found in the game')
    return files[key][1]()


def parts(combination):
    """(is tower, translation, rotation) of each part."""
    result = []
    for edge in combination:
        for step in STEPS:
            if edge == 'N':
                result.append((False, (step, HALF, 0.0), IDENTITY))
            elif edge == 'S':
                result.append((False, (step, -HALF, 0.0), IDENTITY))
            elif edge == 'E':
                result.append((False, (HALF, step, 0.0), TURNED))
            else:
                result.append((False, (-HALF, step, 0.0), TURNED))
    corners = []
    for edge in combination:
        for corner in CORNERS[edge]:
            if corner not in corners:
                corners.append(corner)
    for x, y in corners:
        result.append((True, (x * HALF, y * HALF, 0.0), IDENTITY))
    return result


def shape_data(nif):
    """The NiTriShapeData block of a Great Wall part: the last block, after the material."""
    if cua.block_types(nif)[-1] != 'NiTriShapeData' or nif[-8:] != struct.pack('<Ii', 1, 0):
        raise SystemExit('unexpected Great Wall model')
    tower = game_file('Great_Wall_Tower.nif')
    start = 0
    while nif[start] == tower[start]:
        start += 1
    # The models are the same up to the vertex count, after the group id of the data
    return nif[start - 4:-8]


def build(combination, tower, block_data):
    shape = mdc.find_object(tower, 'BUILDING')
    at = shape['flags_at']
    flags = struct.unpack_from('<H', tower, at)[0]
    count = struct.unpack_from('<I', tower, at + 54)[0]
    properties = struct.unpack_from('<%di' % count, tower, at + 58)
    tower_data = struct.unpack_from('<i', tower, shape['end'])[0]
    first = mdc.header(tower)[1]
    blocks = [('NiTriShapeData', block_data)]
    children = []
    towers = 0
    for is_tower, translation, rotation in parts(combination):
        data_ref = tower_data if is_tower else first
        if is_tower and towers == 0:
            # The shape of the file is the first tower
            data = bytearray(tower)
            struct.pack_into('<3f', data, at + 2, *translation)
            tower = bytes(data)
            towers += 1
            continue
        content = (cua.prefixed('BUILDING') + struct.pack('<IiH', 0, -1, flags)
                   + struct.pack('<13f', *(tuple(translation) + tuple(rotation) + (1.0,)))
                   + struct.pack('<I%di' % len(properties), len(properties), *properties)
                   + struct.pack('<iiiB', -1, data_ref, -1, 0))
        children.append(first + len(blocks))
        blocks.append(('NiTriShape', content))
    data = mdc.add_children(tower, 'Scene Root', children)
    return mdc.append_blocks(data, blocks)


def combinations():
    result = []
    for mask in range(1, 16):
        result.append(''.join(e for i, e in enumerate(EDGES) if mask & (1 << i)))
    return result


def main():
    wanted = sys.argv[1:] or combinations()
    for combination in wanted:
        if combination not in combinations():
            raise SystemExit('not a combination of the edges in the order NESW: ' + combination)
    tower = game_file('Great_Wall_Tower.nif')
    block_data = shape_data(game_file('Great_Wall_1Unit.nif'))
    OUTPUT.mkdir(parents=True, exist_ok=True)
    for combination in wanted:
        data = build(combination, tower, block_data)
        cua.scene_objects(data)
        (OUTPUT / ('EdgeWall_%s.nif' % combination)).write_bytes(data)
    print('make_edge_wall_nif: %d models in %s' % (len(wanted), OUTPUT))


if __name__ == '__main__':
    main()
