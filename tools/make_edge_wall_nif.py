r"""Make one model per picture of walls on the edges of a plot, for the bonuses BONUS_EDGE_WALL_<parts>.

  python -I tools\make_edge_wall_nif.py [NESWTU ...]

A bonus that places no art of the plot L-system is drawn by the game with the model of its art define in the middle of
the plot, beside any improvement (as iron beside a mine). So each picture of CvPlot::getEdgeWallPicture is one model: 5
blocks (Great_Wall_1Unit.nif, 37 by 37, crenels along x) 30 apart on each of its edges, turned by 90 degrees on the east
and west edges, with T the square tower of the Great Wall (Great_Wall_Tower.nif, 67 by 67) on the south west corner, and
with U one on the north east corner (a plot draws it when the plot north east of it has a bonus and so draws no walls).
The model stands at the ground height of the middle of the plot, so each edge and each corner is drawn by one plot only:
the towers of two plots on the same corner showed twice, one above the other. A plot is 180 wide, x east, y north. The
game draws the model of a bonus at about 0.9 of its size (measured on a screenshot from above, 2026-12-16: the parts stood
about a tenth nearer the middle of the plot that drew them, so a tower drawn by the plot south west of a corner and one drawn
by the plot north east of it were 18 apart), so the parts are placed at their places divided by ENGINE_SCALE. The tower file is the base: the block has the same material and texture (Great_Wall_256.dds), so the shape data
of the block is copied after it and each part is a NiTriShape under the scene root that shares the data and properties.
The models go to Assets\Art\Structures\Buildings\Great_Wall\EdgeWall_<parts>.nif, next to the texture of the game.
Without arguments it writes all 63 pictures. Run it again after changing the layout; the files are committed.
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
ENGINE_SCALE = 0.9
HALF = 90.0 / ENGINE_SCALE
STEPS = [step / ENGINE_SCALE for step in [-60.0, -30.0, 0.0, 30.0, 60.0]]
IDENTITY = (1.0, 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 1.0)
TURNED = (0.0, -1.0, 0.0, 1.0, 0.0, 0.0, 0.0, 0.0, 1.0)


def game_file(name):
    files = cua.art_files(FOLDER, cua.LOOSE, cua.GAME / 'Assets')
    key = name.lower()
    if key not in files:
        raise SystemExit(name + ' was not found in the game')
    return files[key][1]()


def parts(combination):
    """(is tower, translation, rotation) of each part."""
    result = []
    for edge in combination.replace('T', '').replace('U', ''):
        for step in STEPS:
            if edge == 'N':
                result.append((False, (step, HALF, 0.0), IDENTITY))
            elif edge == 'S':
                result.append((False, (step, -HALF, 0.0), IDENTITY))
            elif edge == 'E':
                result.append((False, (HALF, step, 0.0), TURNED))
            else:
                result.append((False, (-HALF, step, 0.0), TURNED))
    if 'T' in combination:
        result.append((True, (-HALF, -HALF, 0.0), IDENTITY))
    if 'U' in combination:
        result.append((True, (HALF, HALF, 0.0), IDENTITY))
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
    for index, (is_tower, translation, rotation) in enumerate(parts(combination)):
        data_ref = tower_data if is_tower else first
        if index == 0:
            # The shape of the file is the first part
            data = bytearray(tower)
            struct.pack_into('<12f', data, at + 2, *(tuple(translation) + tuple(rotation)))
            struct.pack_into('<i', data, shape['end'], data_ref)
            tower = bytes(data)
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
    """The pictures of CvPlot::getEdgeWallPicture: the edges in the order NESW, then T and U for the towers on the south west
    and north east corners."""
    result = []
    for mask in range(1, 64):
        result.append(''.join(e for i, e in enumerate(EDGES) if mask & (1 << i)) + ('T' if mask & 16 else '')
                      + ('U' if mask & 32 else ''))
    return result


def main():
    wanted = sys.argv[1:] or combinations()
    for combination in wanted:
        if combination not in combinations():
            raise SystemExit('not a picture (the edges in the order NESW, then T and U): ' + combination)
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
