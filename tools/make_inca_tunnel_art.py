r"""Make the model of the Inca tunnel from the mine of the game, without the
furnace, the minecart and their smoke and fire.

  python -I tools\make_inca_tunnel_art.py

The furnace, the rocks and the cart are pieces of one skinned mesh (Mine:1), so
the vertices of the unwanted pieces are moved to one point under the ground,
which makes their triangles invisible however the skin is drawn. The smoke and
the fire come from the effects the game attaches to the NodeFX... nodes; those
nodes get names of the same length that no effect uses, in the model and in the
animations that drive them. The file names stay (tools\make_plot_lsystem.ps1
finds the improvement by the name of the model).
"""
import importlib.util
import math
import struct
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
spec = importlib.util.spec_from_file_location('cua', str(TOOLS / 'copy_unit_art.py'))
cua = importlib.util.module_from_spec(spec)
spec.loader.exec_module(cua)

SOURCE = 'art/structures/improvements/mine/'
OUTPUT = TOOLS.parent / 'Assets' / 'Art' / 'Structures' / 'Improvements' / 'IncaTunnel'
FILES = ('Mine.nif', 'Mine.kfm', 'Mine_MD_Default.kf', 'Mine_MD_NotWorked.kf', 'Mine_MD_Off.kf',
         'Mine_MD_On.kf', 'mine.dds', 'mineWood.dds')
RENAMES = ((b'NodeFXchimneysmoke', b'NodeXXchimneysmoke'), (b'NodeFXfireplacefire', b'NodeXXfireplacefire'))


def base_file(path):
    """The file of the game: BtS, Warlords, the base game, then the base game's archives."""
    for root in cua.LOOSE:
        if (root / path).is_file():
            return (root / path).read_bytes()
    for archive in sorted((cua.GAME / 'Assets').glob('*.fpk')):
        for name, size, offset in cua.fpk_index(archive):
            if name == path.lower():
                with archive.open('rb') as stream:
                    stream.seek(offset)
                    return stream.read(size)
    raise SystemExit('not found in the game: ' + path)


def shape_data(data, offset, count):
    """Vertices and triangles of the NiTriShapeData that starts its vertex count at offset, or None."""
    try:
        p = offset + 5
        if data[offset + 4] != 1 or p + 12 * count >= len(data):
            return None
        vertices = [struct.unpack_from('<3f', data, p + 12 * i) for i in range(count)]
        start = p
        p += 12 * count
        flags = struct.unpack_from('<H', data, p)[0]
        has_normals = data[p + 2]
        p += 3
        if has_normals > 1:
            return None
        if has_normals:
            p += (36 if flags & 0xF000 else 12) * count
        cx, cy, cz, radius = struct.unpack_from('<4f', data, p)
        if not (math.isfinite(radius) and 0 < radius < 1e5):
            return None
        far = max(math.dist(v, (cx, cy, cz)) for v in vertices)
        if not far <= radius * 1.02 + 0.02 or radius > far * 1.8 + 0.1:
            return None
        p += 16
        has_colors = data[p]
        p += 1 + (16 * count if has_colors else 0)
        p += 8 * count * (flags & 0x3f) + 6
        triangles, _, has_triangles = struct.unpack_from('<HIB', data, p)
        if not has_triangles:
            return None
        tris = [struct.unpack_from('<3H', data, p + 7 + 6 * i) for i in range(triangles)]
        if not tris or max(max(t) for t in tris) >= count:
            return None
        return dict(start=start, vertices=vertices, triangles=tris)
    except (struct.error, IndexError, ValueError):
        return None


def mesh_data(data, name):
    """The geometry of the NiTriShape with this name: the k-th NiTriShapeData of the file."""
    types = cua.block_types(data)
    objects = cua.scene_objects(data)
    mesh = [o for o in objects if o['name'] == name and o['type'] == 'NiTriShape']
    if len(mesh) != 1:
        raise SystemExit('no single mesh ' + name)
    ref = struct.unpack_from('<i', data, mesh[0]['end'])[0]
    wanted = [i for i, t in enumerate(types) if t == 'NiTriShapeData'].index(ref)
    found = 0
    position = data.index(b'\n') + 1
    while position < len(data) - 40:
        count = struct.unpack_from('<H', data, position)[0]
        block = shape_data(data, position, count) if 3 <= count <= 30000 else None
        if block:
            if found == wanted:
                return block
            found += 1
            position = block['start'] + 12 * count
        else:
            position += 1
    raise SystemExit('geometry not found: ' + name)


def pieces(block):
    """Sets of vertex indices that are not joined to each other by any triangle."""
    ids = {}
    of_vertex = [ids.setdefault(tuple(round(c, 2) for c in v), len(ids)) for v in block['vertices']]
    parent = list(range(len(ids)))

    def find(i):
        while parent[i] != i:
            parent[i] = parent[parent[i]]
            i = parent[i]
        return i

    for a, b, c in block['triangles']:
        root = find(of_vertex[a])
        parent[find(of_vertex[b])] = root
        parent[find(of_vertex[c])] = root
    result = {}
    for triangle in block['triangles']:
        result.setdefault(find(of_vertex[triangle[0]]), []).append(triangle)
    return list(result.values())


def remove_furnace_and_cart(data):
    block = mesh_data(data, 'Mine:1')
    vertices = block['vertices']
    bottom = min(v[2] for v in vertices)
    removed = []
    largest = max(pieces(block), key=len)
    hill = sorted(set(i for t in largest for i in t))
    target = tuple(sum(vertices[i][axis] for i in hill) / len(hill) for axis in (0, 1)) + (bottom,)
    for piece in pieces(block):
        used = sorted(set(i for t in piece for i in t))
        low = [min(vertices[i][axis] for i in used) for axis in (0, 1)]
        high = [max(vertices[i][axis] for i in used) for axis in (0, 1)]
        # the furnace and the cart stand in front of the hill, on the left of the model
        if (low[0] + high[0]) / 2 < -12 and (low[1] + high[1]) / 2 < 0:
            removed.append((len(piece), used))
    counts = sorted((n for n, used in removed), reverse=True)
    if counts != [38, 24, 24, 18, 10, 10]:
        raise SystemExit('unexpected pieces: %s' % counts)
    data = bytearray(data)
    for _, used in removed:
        for i in used:
            struct.pack_into('<3f', data, block['start'] + 12 * i, *target)
    print('Mine.nif: %d pieces (%d triangles) removed' % (len(removed), sum(counts)))
    return bytes(data)


def clean_ground(data):
    """Removes the shadows of the furnace and the rails painted on the ground (mine.dds, DXT3).

    The blocks are changed without compressing the picture again, in every mip level: the
    shadows get alpha 0, and the colors of the rails are copied from the ground beside them.
    Coordinates are those of the 256 x 256 picture.
    """
    height, width = struct.unpack_from('<II', data, 12)
    mips = max(1, struct.unpack_from('<I', data, 28)[0])
    if data[84:88] != b'DXT3' or (width, height) != (256, 256):
        raise SystemExit('unexpected ground texture')
    shadows = ((0, 100, 32, 148), (0, 40, 16, 68))
    # (left, top, right, bottom), (offset of the ground that is copied)
    rails = (((48, 40, 76, 80), (40, 0)), ((48, 80, 76, 104), (0, 64)), ((48, 104, 76, 132), (0, 40)))
    out = bytearray(data)
    start = 128
    for level in range(mips):
        size = max(1, width >> level)
        blocks = (size + 3) // 4
        scale = 1 << level

        def block_at(bx, by):
            return start + 16 * (by * blocks + bx)

        for by in range(blocks):
            for bx in range(blocks):
                at = block_at(bx, by)
                alpha = int.from_bytes(data[at:at + 8], 'little')
                for i in range(16):
                    x, y = (4 * bx + i % 4) * scale, (4 * by + i // 4) * scale
                    if any(l <= x < r and t <= y < b for l, t, r, b in shadows):
                        alpha &= ~(15 << (4 * i))
                out[at:at + 8] = alpha.to_bytes(8, 'little')
                x, y = (4 * bx + 2) * scale, (4 * by + 2) * scale
                for (l, t, r, b), (dx, dy) in rails:
                    if l <= x < r and t <= y < b:
                        donor = block_at(bx + dx // (4 * scale), by + dy // (4 * scale))
                        out[at + 8:at + 16] = data[donor + 8:donor + 16]
        start += 16 * blocks * blocks
    return bytes(out)


def main():
    OUTPUT.mkdir(parents=True, exist_ok=True)
    for name in FILES:
        data = base_file(SOURCE + name.lower())
        if name == 'Mine.nif':
            data = remove_furnace_and_cart(data)
        if name == 'mine.dds':
            data = clean_ground(data)
        if name.endswith(('.nif', '.kf')):
            for old, new in RENAMES:
                data = data.replace(old, new)
        (OUTPUT / name).write_bytes(data)
    print('wrote %d files to %s' % (len(FILES), OUTPUT))


if __name__ == '__main__':
    main()
