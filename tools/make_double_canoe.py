r"""Make the Hawaiian double-hulled canoe from a canoe of CivGoldEmpires.

  python -I tools\make_double_canoe.py

The source is the one-man canoe of the mod CivGoldEmpires
(Art\Units\Flavor\galley_canoe_aztec), which moves with the animations of the
galley. Its hull and its paddler are drawn twice, side by side, and a deck,
cross beams, a mast, a boom and a crab claw sail are added as new meshes under
the bone of the hull, so they rock and sink with it. The sail texture is drawn
here only when it is missing, so a painted one survives. Needs Pillow.
"""
import importlib.util
import io
import math
import random
import struct
from pathlib import Path

from PIL import Image, ImageDraw

TOOLS = Path(__file__).resolve().parent
spec = importlib.util.spec_from_file_location('cua', str(TOOLS / 'copy_unit_art.py'))
cua = importlib.util.module_from_spec(spec)
spec.loader.exec_module(cua)

SOURCE_MOD = 'CivGoldEmpires'
SOURCE = 'Flavor/galley_canoe_aztec'
OUTPUT = TOOLS.parent / 'Assets' / 'Art' / 'Units' / 'DoubleCanoe'
# own names: the game keeps textures by their file name
RENAMES = {'canoe.dds': 'DoubleCanoe.dds', 'scout_128.dds': 'DoubleCanoePaddler_128.dds'}
SAIL_TEXTURE = 'DoubleCanoeSail.dds'
HULL_BONE = 'Bone_Galley_Hull'
HULL_OFFSET = 52.0
IDENTITY = (1.0, 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 1.0)


def add(a, b):
    return (a[0] + b[0], a[1] + b[1], a[2] + b[2])


def sub(a, b):
    return (a[0] - b[0], a[1] - b[1], a[2] - b[2])


def mul(a, s):
    return (a[0] * s, a[1] * s, a[2] * s)


def dot(a, b):
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2]


def cross(a, b):
    return (a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0])


def unit(a):
    length = math.sqrt(dot(a, a))
    return mul(a, 1.0 / length) if length > 1e-9 else (0.0, 0.0, 1.0)


def wood_uv(along, across):
    """The planks of the canoe texture; the grain runs along v. Lower down the
    texture has a see-through ornament that the game paints in the team color."""
    return (0.05 + across / 220.0, 0.17 + (along + 200.0) / 700.0)


class Mesh:
    def __init__(self):
        self.vertices = []
        self.normals = []
        self.uvs = []
        self.triangles = []

    def quad(self, corners, uvs, outward):
        """A flat face; the corners are turned counterclockwise as seen from outward."""
        normal = unit(cross(sub(corners[2], corners[0]), sub(corners[3], corners[1])))
        if dot(normal, outward) < 0:
            corners, uvs, normal = corners[::-1], uvs[::-1], mul(normal, -1)
        first = len(self.vertices)
        self.vertices += corners
        self.uvs += uvs
        self.normals += [normal] * 4
        self.triangles += [(first, first + 1, first + 2), (first, first + 2, first + 3)]

    def box(self, low, high):
        """A beam or a plank; the grain follows its longest side."""
        size = sub(high, low)
        long_axis = max(range(3), key=lambda i: size[i])
        for axis in range(3):
            first, second = [i for i in range(3) if i != axis]
            if second == long_axis:
                first, second = second, first
            for side in (low, high):
                corners, uvs = [], []
                for a, b in ((0, 0), (1, 0), (1, 1), (0, 1)):
                    point = [0.0, 0.0, 0.0]
                    point[axis] = side[axis]
                    point[first] = (low, high)[a][first]
                    point[second] = (low, high)[b][second]
                    corners.append(tuple(point))
                    uvs.append(wood_uv(point[first], point[second] - low[second]))
                outward = [0.0, 0.0, 0.0]
                outward[axis] = -1.0 if side is low else 1.0
                self.quad(corners, uvs, tuple(outward))

    def pole(self, path, side, radius):
        """A square pole along a path; side is a direction across every part of it."""
        rings = []
        for i, point in enumerate(path):
            forward = unit(sub(path[min(i + 1, len(path) - 1)], path[max(i - 1, 0)]))
            up = unit(cross(forward, side))
            rings.append([add(point, add(mul(side, a * radius), mul(up, b * radius)))
                          for a, b in ((1, 1), (-1, 1), (-1, -1), (1, -1))])
        length = 0.0
        for i in range(len(path) - 1):
            step = math.dist(path[i], path[i + 1])
            for j in range(4):
                k = (j + 1) % 4
                corners = [rings[i][j], rings[i][k], rings[i + 1][k], rings[i + 1][j]]
                uvs = [wood_uv(length - 160, 0), wood_uv(length - 160, 2 * radius),
                       wood_uv(length + step - 160, 2 * radius), wood_uv(length + step - 160, 0)]
                self.quad(corners, uvs, sub(mul(add(corners[0], corners[1]), 0.5), path[i]))
            length += step
        for end, towards in ((0, 1), (len(path) - 1, len(path) - 2)):
            self.quad(rings[end], [wood_uv(0, 0), wood_uv(0, 8), wood_uv(8, 8), wood_uv(8, 0)],
                      sub(path[end], path[towards]))

    def sheet(self, grid, uvs):
        """A curved surface from rows of points, with a face of its own on each side."""
        rows, columns = len(grid), len(grid[0])
        normals = [[(0.0, 0.0, 0.0)] * columns for _ in range(rows)]
        faces = []
        for r in range(rows - 1):
            for c in range(columns - 1):
                for face in (((r, c), (r, c + 1), (r + 1, c + 1)), ((r, c), (r + 1, c + 1), (r + 1, c))):
                    a, b, d = [grid[i][j] for i, j in face]
                    normal = cross(sub(b, a), sub(d, a))
                    if dot(normal, normal) < 1e-6:
                        continue
                    faces.append(face)
                    for i, j in face:
                        normals[i][j] = add(normals[i][j], normal)
        for sign in (1, -1):
            first = len(self.vertices)
            for r in range(rows):
                for c in range(columns):
                    normal = unit(mul(normals[r][c], sign))
                    # the two sides are a little apart so they never fight
                    self.vertices.append(add(grid[r][c], mul(normal, 0.3)))
                    self.normals.append(normal)
                    self.uvs.append(uvs[r][c])
            for face in faces:
                triangle = [first + i * columns + j for i, j in face]
                self.triangles.append(tuple(triangle if sign > 0 else triangle[::-1]))

    def block(self):
        """The NiTriShapeData of this mesh."""
        low = [min(v[i] for v in self.vertices) for i in range(3)]
        high = [max(v[i] for v in self.vertices) for i in range(3)]
        center = tuple((a + b) / 2 for a, b in zip(low, high))
        radius = max(math.dist(v, center) for v in self.vertices)
        out = struct.pack('<iHBBB', 0, len(self.vertices), 0, 0, 1)
        out += b''.join(struct.pack('<3f', *v) for v in self.vertices)
        out += struct.pack('<HB', 1, 1)  # one set of texture coordinates, with normals
        out += b''.join(struct.pack('<3f', *n) for n in self.normals)
        out += struct.pack('<4fB', center[0], center[1], center[2], radius, 0)
        out += b''.join(struct.pack('<2f', *uv) for uv in self.uvs)
        out += struct.pack('<Hi', 0, -1)
        out += struct.pack('<HIB', len(self.triangles), 3 * len(self.triangles), 1)
        out += b''.join(struct.pack('<3H', *t) for t in self.triangles)
        return out + struct.pack('<H', 0)


def deck_mesh():
    mesh = Mesh()
    inner = HULL_OFFSET - 8
    for y in (-104, -38, 38, 104):
        mesh.box((-HULL_OFFSET - 22, y - 4, 13), (HULL_OFFSET + 22, y + 4, 21))
    # planks with small gaps between them
    width = 2 * inner / 7
    for i in range(7):
        mesh.box((-inner + i * width + 0.6, -58, 21), (-inner + (i + 1) * width - 0.6, 58, 25))
    for x in (-inner + 2, inner - 2):
        mesh.box((x - 2.5, -64, 25), (x + 2.5, 64, 30))
    return mesh


MAST = (0.0, -34.0)
ANGLE = math.radians(24)
ALONG = (math.sin(ANGLE), math.cos(ANGLE), 0.0)     # towards the stern, across the deck
ASIDE = (math.cos(ANGLE), -math.sin(ANGLE), 0.0)


def rig_point(along, height, aside=0.0):
    return add((MAST[0], MAST[1], height), add(mul(ALONG, along), mul(ASIDE, aside)))


def boom_point(t):
    """The curved boom of the crab claw sail, from the foot of the mast up and aft."""
    tack, bend, tip = (5.0, 38.0), (156.0, 80.0), (142.0, 250.0)
    return tuple((1 - t) ** 2 * tack[i] + 2 * t * (1 - t) * bend[i] + t * t * tip[i] for i in range(2))


def rig_meshes():
    spars = Mesh()
    spars.pole([rig_point(0, 24), rig_point(-1, 125), rig_point(-6, 236)], ASIDE, 4.0)
    spars.pole([rig_point(*boom_point(i / 14.0)) for i in range(15)], ASIDE, 2.6)

    rows, columns = 15, 11
    grid, uvs = [], []
    for r in range(rows):
        t = r / (rows - 1.0)
        mast = (5.0 - 8.0 * t, 38.0 + 193.0 * t)
        boom = boom_point(t)
        line, coords = [], []
        for c in range(columns):
            s = c / (columns - 1.0)
            along = mast[0] + (boom[0] - mast[0]) * s
            height = mast[1] + (boom[1] - mast[1]) * s
            height -= 102.0 * math.sin(math.pi * s) * t ** 2  # the hollow between the claws
            belly = 17.0 * math.sin(math.pi * s) * math.sin(math.pi * 0.85 * t)
            line.append(rig_point(along, height, belly))
            coords.append((s, 1.0 - t))
        grid.append(line)
        uvs.append(coords)
    sail = Mesh()
    sail.sheet(grid, uvs)
    return spars, sail


def sail_texture():
    """A sail of woven pandanus leaves with a band of red triangles, as a DXT1 DDS."""
    size = 256
    rng = random.Random(1810)
    image = Image.new('RGB', (size, size))
    pixels = image.load()
    cells = [[rng.randint(-9, 9) for _ in range(size // 5 + 1)] for _ in range(size // 5 + 1)]
    for y in range(size):
        for x in range(size):
            weave = (7 if (x // 5 + y // 5) % 2 else -7) + cells[x // 5][y // 5]
            seam = -34 if x % 51 < 3 or y % 64 < 3 else 0
            pixels[x, y] = tuple(max(0, min(255, c + weave + seam)) for c in (205, 174, 118))
    draw = ImageDraw.Draw(image)
    red, dark = (140, 48, 30), (78, 44, 24)
    for top, height in ((44, 26), (150, 18)):
        draw.rectangle((0, top - 5, size, top - 2), fill=dark)
        draw.rectangle((0, top + height + 2, size, top + height + 5), fill=dark)
        for x in range(0, size, 32):
            draw.polygon((x, top + height, x + 16, top, x + 32, top + height), fill=red)

    levels = []
    side = size
    while side >= 4:
        stream = io.BytesIO()
        image.resize((side, side), Image.LANCZOS).save(stream, 'DDS', pixel_format='DXT1')
        levels.append(stream.getvalue())
        side //= 2
    head = bytearray(levels[0][:128])
    if head[84:88] != b'DXT1':
        raise SystemExit('Pillow did not write DXT1')
    struct.pack_into('<I', head, 8, struct.unpack_from('<I', head, 8)[0] | 0x20000)
    struct.pack_into('<I', head, 28, len(levels))
    struct.pack_into('<I', head, 108, struct.unpack_from('<I', head, 108)[0] | 0x400008)
    return bytes(head) + b''.join(level[128:] for level in levels)


def find_object(data, name):
    found = [o for o in cua.scene_objects(data) if o['name'] == name]
    if len(found) != 1:
        raise SystemExit('no single object ' + name)
    return found[0]


def read_shape(data, name):
    """(translation, rotation, scale, property refs, data ref) of a mesh."""
    obj = find_object(data, name)
    at = obj['flags_at']
    values = struct.unpack_from('<13f', data, at + 2)
    count = struct.unpack_from('<I', data, at + 54)[0]
    properties = struct.unpack_from('<%di' % count, data, at + 58)
    return (values[:3], values[3:12], values[12], properties,
            struct.unpack_from('<i', data, obj['end'])[0])


def tri_shape(name, translation, rotation, scale, properties, data_ref):
    return (cua.prefixed(name) + struct.pack('<IiH', 0, -1, 0)
            + struct.pack('<13f', *(tuple(translation) + tuple(rotation) + (scale,)))
            + struct.pack('<I%di' % len(properties), len(properties), *properties)
            + struct.pack('<iiiB', -1, data_ref, -1, 0))


def move(data, name, offset):
    data = bytearray(data)
    at = find_object(bytes(data), name)['flags_at'] + 2
    struct.pack_into('<3f', data, at, *add(struct.unpack_from('<3f', data, at), offset))
    return bytes(data)


def header(data):
    """(offset of the block count, block count, type names, end of the type indices)."""
    count_at = data.index(b'\n') + 10
    count = struct.unpack_from('<I', data, count_at)[0]
    types = struct.unpack_from('<H', data, count_at + 4)[0]
    pos = count_at + 6
    names = []
    for _ in range(types):
        length = struct.unpack_from('<I', data, pos)[0]
        names.append(data[pos + 4:pos + 4 + length].decode('ascii'))
        pos += 4 + length
    return count_at, count, names, pos + 2 * count


def add_children(data, node, refs):
    obj = find_object(data, node)
    count = struct.unpack_from('<I', data, obj['end'])[0]
    after = obj['end'] + 4 + 4 * count
    return (data[:obj['end']] + struct.pack('<I', count + len(refs)) + data[obj['end'] + 4:after]
            + struct.pack('<%di' % len(refs), *refs) + data[after:])


def append_blocks(data, blocks):
    """Adds (type, content) blocks before the footer and enters them in the header."""
    count_at, count, names, indices_end = header(data)
    if data[-8:] != struct.pack('<Ii', 1, 0):
        raise SystemExit('unexpected footer')
    data = data[:-8] + b''.join(content for _, content in blocks) + data[-8:]
    indices = b''.join(struct.pack('<H', names.index(kind)) for kind, _ in blocks)
    data = data[:indices_end] + indices + data[indices_end:]
    return data[:count_at] + struct.pack('<I', count + len(blocks)) + data[count_at + 4:]


def texture_blocks(data, texture):
    """The NiTexturingProperty and NiSourceTexture of the hull, to be copied for the sail."""
    name = cua.prefixed(texture)
    if data.count(name) != 1:
        raise SystemExit('the hull texture is not named once')
    start = data.index(name) - 13
    source = data[start:start + 13 + len(name) + 18]
    prop = data[start - 48:start]
    types = cua.block_types(data)
    if types[struct.unpack_from('<i', prop, 21)[0]] != 'NiSourceTexture':
        raise SystemExit('unexpected texturing property')
    return prop, source


def build(data):
    data = move(data, 'Cube', (-HULL_OFFSET, 0, 0))
    data = move(data, 'Scout_Man:1', (-HULL_OFFSET, 92, 0))
    hull = read_shape(data, 'Cube')
    paddler = read_shape(data, 'Scout_Man:1')
    wood = hull[3]
    prop, source = texture_blocks(data, RENAMES['canoe.dds'])

    first = header(data)[1]
    blocks = []

    def new_block(kind, content):
        blocks.append((kind, content))
        return first + len(blocks) - 1

    meshes = []
    second = add(hull[0], (2 * HULL_OFFSET, 0, 0))
    meshes.append(new_block('NiTriShape', tri_shape('Cube02', second, *hull[1:])))
    other = add(paddler[0], (2 * HULL_OFFSET, -196, 0))
    meshes.append(new_block('NiTriShape', tri_shape('Scout_Man:2', other, *paddler[1:])))

    # the sail keeps the material of the hull and has a texture of its own
    sail_source = source.replace(cua.prefixed(RENAMES['canoe.dds']), cua.prefixed(SAIL_TEXTURE))
    source_ref = first + len(blocks) + 1
    prop_ref = new_block('NiTexturingProperty', prop[:21] + struct.pack('<i', source_ref) + prop[25:])
    new_block('NiSourceTexture', sail_source)
    types = cua.block_types(data)
    sail_props = [prop_ref if types[ref] == 'NiTexturingProperty' else ref for ref in wood]

    spars, sail = rig_meshes()
    for name, mesh, properties in (('Deck', deck_mesh(), wood), ('Spars', spars, wood),
                                   ('Sail', sail, sail_props)):
        data_ref = new_block('NiTriShapeData', mesh.block())
        meshes.append(new_block('NiTriShape', tri_shape(name, (0, 0, 0), IDENTITY, 1.0,
                                                        properties, data_ref)))

    data = add_children(data, HULL_BONE, meshes)
    return append_blocks(data, blocks)


def main():
    files = cua.source_files(SOURCE, SOURCE_MOD)
    if 'canoe.nif' not in files:
        raise SystemExit('the canoe of %s was not found' % SOURCE_MOD)
    OUTPUT.mkdir(parents=True, exist_ok=True)
    wanted = [key for key in files
              if key in ('canoe.nif', 'galley.kfm', 'fx_canoe_plainarrow.nif', 'archer_arrow.dds')
              or (key.startswith('galley_md_') and key.endswith('.kf'))]
    for key in sorted(wanted):
        name, read = files[key]
        data = read()
        if key == 'canoe.nif':
            for old, new in RENAMES.items():
                data = data.replace(cua.prefixed(old), cua.prefixed(new))
            data = build(data)
        if key == 'galley.kfm':
            # the game also loads the model named here; the folder of the source has
            # no Galley.nif, and the unit would raise an error where it is drawn
            old = cua.prefixed('Galley.nif')
            if data.count(old) != 1:
                raise SystemExit('galley.kfm does not name Galley.nif once')
            data = data.replace(old, cua.prefixed('canoe.nif'))
        (OUTPUT / name).write_bytes(data)
    for old, new in RENAMES.items():
        if not (OUTPUT / new).exists():
            (OUTPUT / new).write_bytes(files[old][1]())
    if not (OUTPUT / SAIL_TEXTURE).exists():
        (OUTPUT / SAIL_TEXTURE).write_bytes(sail_texture())
    print('wrote %d files to %s' % (len(wanted) + len(RENAMES) + 1, OUTPUT))


if __name__ == '__main__':
    main()
