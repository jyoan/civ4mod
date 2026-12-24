r"""Copy a unit's 3D art from the game into the mod, renaming textures and hiding parts.

  python -I tools\copy_unit_art.py GreatPeople/Merchant HanFeizi
      --rename Great_Merchant_128.dds=HanFeizi_128.dds
      --hide Merchant_Camel --hide-texture Camel_

The first argument is a folder under the game's Art\Units, the second one is the
new folder under Assets\Art\Units. Files are looked up as the game does: BtS,
Warlords, the base game, then the base game's .fpk archives. Textures already in
the destination are kept, so painted ones survive a second run.

With --mod NAME the folder is taken from that mod of BtS\Mods (loose files, then
its .fpk archives). Textures that only the mod has in Art\Shared (the particle
textures of an effect) are copied next to the model.

  python -I tools\copy_unit_art.py Summons/Djinn Genie --mod "Fall from Heaven 2"

With --erase U0,V0,U1,V1 a rectangle (0 to 1) of the texture stored inside the
model becomes transparent, for parts of the only mesh. The typhoon is the air
elemental without its arms:

  python -I tools\copy_unit_art.py "Summons/Air Elemental" Typhoon --mod "Fall from Heaven 2"
      --erase 0,0,0.55,0.385 --erase 0,0.385,0.2,0.41 --erase 0.55,0,1,0.15
"""
import argparse
import math
import re
import struct
from pathlib import Path

GAME = Path(r"C:\Program Files (x86)\CYBERFRONT\Sid Meier's Civilization 4(J)")
LOOSE = [GAME / r"Beyond the Sword(J)\Assets", GAME / r"Warlords(J)\Assets", GAME / "Assets"]
MOD_UNITS = Path(__file__).resolve().parent.parent / "Assets" / "Art" / "Units"

NODE_TYPES = ('NiNode', 'NiBillboardNode', 'NiSwitchNode', 'NiLODNode', 'NiSortAdjustNode')
MESH_TYPES = ('NiTriShape', 'NiTriStrips')
OBJECT_TYPES = NODE_TYPES + MESH_TYPES + (
    'NiCamera', 'NiPointLight', 'NiAmbientLight', 'NiDirectionalLight', 'NiSpotLight',
    'NiParticleSystem', 'NiMeshParticleSystem', 'NiTextureEffect')


def fpk_index(path):
    """Yields (name, size, offset). Names are stored with every byte plus one."""
    with path.open('rb') as stream:
        version, magic, _, count = struct.unpack('<I4sBI', stream.read(13))
        assert version == 4 and magic == b'FPK_', path
        for _ in range(count):
            length = struct.unpack('<I', stream.read(4))[0]
            name = bytes(byte - 1 for byte in stream.read(length)).decode('cp932')
            stream.read(-length % 4)
            _, size, offset = struct.unpack('<QII', stream.read(16))
            yield name.lower().replace('\\', '/'), size, offset


def mod_assets(mod):
    return GAME / r'Beyond the Sword(J)\Mods' / mod / 'Assets'


def source_files(folder, mod=None):
    """{lower case file name: (name, function returning the content)}; the first hit wins."""
    return art_files('Art/Units/' + folder, [mod_assets(mod)] if mod else LOOSE,
        mod_assets(mod) if mod else GAME / 'Assets')


def art_files(folder, loose, archives):
    """The files of an Art folder in the loose roots, then in the .fpk archives of a folder."""
    files = {}
    for root in loose:
        directory = root / folder
        if directory.is_dir():
            for path in directory.iterdir():
                if path.is_file():
                    files.setdefault(path.name.lower(), (path.name, path.read_bytes))
    prefix = (folder + '/').lower().replace('\\', '/')
    for archive in sorted(archives.glob('*.fpk')):
        for name, size, offset in fpk_index(archive):
            if name.startswith(prefix) and '/' not in name[len(prefix):]:
                def read(archive=archive, size=size, offset=offset):
                    with archive.open('rb') as stream:
                        stream.seek(offset)
                        return stream.read(size)
                files.setdefault(name[len(prefix):], (name[len(prefix):], read))
    return files


def block_types(data):
    pos = data.index(b'\n') + 1
    version, _, _, blocks = struct.unpack_from('<IBII', data, pos)
    assert version == 0x14000004, 'not a Civ4 NIF (20.0.0.4)'
    pos += 13
    count = struct.unpack_from('<H', data, pos)[0]
    pos += 2
    names = []
    for _ in range(count):
        length = struct.unpack_from('<I', data, pos)[0]
        names.append(data[pos + 4:pos + 4 + length].decode('ascii'))
        pos += 4 + length
    return [names[i & 0x7fff] for i in struct.unpack_from('<%dH' % blocks, data, pos)]


def try_object(data, pos, blocks, shortest):
    """Reads a scene object (NiAVObject) that starts at pos, or returns None."""
    try:
        length = struct.unpack_from('<I', data, pos)[0]
        if not shortest <= length <= 80:
            return None
        name = data[pos + 4:pos + 4 + length]
        if len(name) != length or any(c < 32 for c in name):
            return None
        pos += 4 + length
        extra = struct.unpack_from('<I', data, pos)[0]
        if extra > 8:
            return None
        pos += 4 + 4 * extra
        controller = struct.unpack_from('<i', data, pos)[0]
        if not -1 <= controller < blocks:
            return None
        flags_at = pos + 4
        values = struct.unpack_from('<13f', data, flags_at + 2)
        rotation = values[3:12]
        for i in range(3):
            for j in range(3):
                dot = sum(rotation[3 * i + k] * rotation[3 * j + k] for k in range(3))
                if not math.isfinite(dot) or abs(dot - (i == j)) > 0.01:
                    return None
        if not 0.001 < values[12] < 1000:
            return None
        pos = flags_at + 54
        count = struct.unpack_from('<I', data, pos)[0]
        if count > 16:
            return None
        properties = struct.unpack_from('<%di' % count, data, pos + 4)
        pos += 4 + 4 * count
        collision = struct.unpack_from('<i', data, pos)[0]
        if not -1 <= collision < blocks or any(not 0 <= r < blocks for r in properties):
            return None
        return dict(name=name.decode('ascii'), flags_at=flags_at, end=pos + 4)
    except struct.error:
        return None


def scene_objects(data):
    """NIF 20.0.0.4 has no block sizes, so the objects are found by their layout."""
    types = block_types(data)
    wanted = [t for t in types if t in OBJECT_TYPES]
    # Unnamed objects are tried only when needed: skin data has the same layout.
    for shortest in (1, 0):
        found = []
        pos = data.index(b'\n') + 1
        while pos < len(data) - 70:
            obj = try_object(data, pos, len(types), shortest)
            if obj:
                found.append(obj)
                pos = obj['end']
            else:
                pos += 1
        if len(found) == len(wanted):
            for obj, kind in zip(found, wanted):
                obj['type'] = kind
            return found
    raise SystemExit('scene objects could not be matched with the header')


def hide(data, names, prefixes):
    """Sets the hidden flag on named objects and on meshes that use a texture."""
    data = bytearray(data)
    objects = scene_objects(bytes(data))
    hidden = []
    for index, obj in enumerate(objects):
        match = obj['name'] in names
        if not match and prefixes and obj['type'] in MESH_TYPES:
            # A mesh is followed by its own properties, up to the next object.
            end = objects[index + 1]['flags_at'] if index + 1 < len(objects) else len(data)
            textures = re.findall(rb'[\w\- ]+\.dds', bytes(data[obj['flags_at']:end]))
            match = any(t.startswith(p.encode('ascii')) for t in textures for p in prefixes)
        if match:
            flags = struct.unpack_from('<H', data, obj['flags_at'])[0]
            struct.pack_into('<H', data, obj['flags_at'], flags | 1)
            hidden.append(obj['name'] or '(unnamed %s)' % obj['type'])
    return bytes(data), hidden


def erase(data, rectangles):
    """Clears the pixels of rectangles (u0, v0, u1, v1) in every size of the texture inside the model."""
    for start in range(len(data) - 24):
        width, height, first, _, _, second = struct.unpack_from('<6I', data, start)
        if first == 0 and 16 <= width <= 4096 and 16 <= height <= 4096 and second == width * height * 4:
            break
    else:
        raise SystemExit('no uncompressed texture inside the model')
    sizes = []
    pos = start
    while not sizes or min(sizes[-1][:2]) > 1:
        sizes.append(struct.unpack_from('<3I', data, pos))
        pos += 12
    if struct.unpack_from('<I', data, pos)[0] != sizes[-1][2] + 4:
        raise SystemExit('the texture inside the model has another format')
    pos += 8    # the number of bytes, and of faces
    data = bytearray(data)
    for width, height, offset in sizes:
        for u0, v0, u1, v1 in rectangles:
            left, right = round(u0 * width), round(u1 * width)
            for y in range(round(v0 * height), round(v1 * height)):
                row = pos + offset + y * width * 4
                data[row + left * 4:row + right * 4] = bytes((right - left) * 4)
    return bytes(data)


def prefixed(name):
    return struct.pack('<I', len(name)) + name.encode('ascii')


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('source')
    parser.add_argument('dest')
    parser.add_argument('--rename', action='append', default=[], metavar='OLD.dds=NEW.dds')
    parser.add_argument('--hide', action='append', default=[], metavar='OBJECT')
    parser.add_argument('--hide-texture', action='append', default=[], metavar='PREFIX')
    parser.add_argument('--erase', action='append', default=[], metavar='U0,V0,U1,V1')
    parser.add_argument('--mod', help='take the files from this mod of BtS\\Mods')
    args = parser.parse_args()

    renames = dict(item.split('=') for item in args.rename)
    files = source_files(args.source, args.mod)
    if not files:
        raise SystemExit('no files in Art/Units/' + args.source)
    output = MOD_UNITS / args.dest
    output.mkdir(parents=True, exist_ok=True)

    textures = set()
    for key, (name, read) in sorted(files.items()):
        if not key.endswith(('.nif', '.kfm', '.kf')):
            continue
        data = read()
        if key.endswith('.nif'):
            textures.update(t.decode('ascii') for t in re.findall(rb'[\w\- ]+\.dds', data))
            for old, new in renames.items():
                data = data.replace(prefixed(old), prefixed(new))
            if args.hide or args.hide_texture:
                data, hidden = hide(data, args.hide, args.hide_texture)
                print('%s: hidden %s' % (name, ', '.join(hidden) or 'nothing'))
            if args.erase:
                data = erase(data, [[float(x) for x in item.split(',')] for item in args.erase])
        (output / name).write_bytes(data)

    unused = set(renames) - textures
    if unused:
        raise SystemExit('not referenced by any model: ' + ', '.join(sorted(unused)))
    for texture in sorted(textures):
        new = renames.get(texture, texture)
        if texture.lower() not in files:
            shared = {}
            if args.mod and texture.lower() not in art_files('Art/Shared', LOOSE, GAME / 'Assets'):
                shared = art_files('Art/Shared', [mod_assets(args.mod)], mod_assets(args.mod))
            if texture.lower() in shared:
                (output / texture).write_bytes(shared[texture.lower()][1]())
                print('%s: copied from the shared art of the mod' % texture)
            else:
                print('%s: not in the source folder (shared texture)' % texture)
        elif (output / new).exists():
            print('%s: kept' % new)
        else:
            (output / new).write_bytes(files[texture.lower()][1]())
            print('%s: copied' % new)


if __name__ == '__main__':
    main()
