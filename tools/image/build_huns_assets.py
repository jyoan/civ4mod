import argparse
from io import BytesIO
from math import cos, pi, sin
from pathlib import Path
from struct import pack_into, unpack_from
from xml.etree import ElementTree

from PIL import Image, ImageChops, ImageDraw, ImageFilter, ImageFont

from convert_buttons import OUTPUT_DIR, ROOT, compose_button, encode_dds, verify_dds


SOURCE = ROOT / "art-src/huns"
STAGED = SOURCE / "handoff/Art"
LANCZOS = Image.Resampling.LANCZOS
ATLAS = "Actions_Builds_LeaderHeads_Specialists_Atlas.dds"
SUFFIXES = (
    "FARM FISHING_BOATS WHALING_BOATS PASTURE MINE WELL OFFSHORE_PLATFORM "
    "QUARRY LUMBERMILL PLANTATION CAMP WINERY"
).split()
DIRECTIONS = "NORTH NORTHEAST EAST SOUTHEAST SOUTH SOUTHWEST WEST NORTHWEST".split()


def source(name):
    with Image.open(SOURCE / f"{name}.png") as image:
        return image.convert("RGBA")


def packed_dds(game_assets, filename):
    key = bytes(byte + 1 for byte in filename.lower().encode("ascii"))
    for archive in sorted(game_assets.glob("*.fpk")):
        with archive.open("rb") as stream:
            index = stream.read(200_000)
            position = index.find(key)
            if position < 0:
                continue
            end = position + len(key)
            # FPK v4 has optional bytes ahead of the timestamp in this installation.
            for metadata_size in (8, 9, 10, 11):
                size, offset = unpack_from("<II", index, end + metadata_size)
                if not 128 < size <= 2_000_000 or offset + size > archive.stat().st_size:
                    continue
                stream.seek(offset)
                if stream.read(4) == b"DDS ":
                    return b"DDS " + stream.read(size - 4)
    raise FileNotFoundError(filename)


def atlas_tile(atlas, x, y):
    left, top = (x - 1) * 64, (y - 1) * 64
    return atlas.crop((left, top, left + 64, top + 64))


def masked_symbol(image, box, size):
    alpha = image.getchannel("A").crop(box).point(lambda value: 0 if value < 40 else value)
    alpha = alpha.crop(alpha.getbbox())
    alpha.thumbnail(size, LANCZOS)
    return alpha


def direction_overlay(angle, label):
    scale = 4
    overlay = Image.new("RGBA", (64 * scale, 64 * scale))
    points = [(0, -17), (14, -2), (5, -2), (5, 14),
              (-5, 14), (-5, -2), (-14, -2)]
    outline = [(scale * (32 + x * cos(angle) - y * sin(angle)),
                scale * (31 + x * sin(angle) + y * cos(angle))) for x, y in points]
    draw = ImageDraw.Draw(overlay)
    draw.polygon(outline, fill="#fff2bd")
    draw.line(outline + outline[:1], fill="#2a1c0d", width=7, joint="curve")

    font = ImageFont.truetype("arialbd.ttf", 10 * scale)
    width = 14 if len(label) == 1 else 20
    draw.rounded_rectangle(((60 - width) * scale, 47 * scale, 60 * scale, 60 * scale),
                           radius=2 * scale, fill="#2a241a", outline="#f7edc4", width=scale)
    draw.text(((60 - width / 2) * scale, 53.5 * scale), label,
              font=font, fill="#fff2bd", anchor="mm")
    return overlay.resize((64, 64), LANCZOS)


def promotion_badge(kind, horse):
    badge = Image.new("RGBA", (80, 80))
    draw = ImageDraw.Draw(badge)
    draw.ellipse((1, 1, 78, 78), fill="#192435", outline="#dfb462", width=5)
    if kind == "MOUNTED":
        alpha = masked_symbol(horse, (594, 140, 972, 570), (49, 51))
        symbol = Image.new("RGBA", alpha.size, "#f0cc87")
        symbol.putalpha(alpha)
        badge.alpha_composite(symbol, ((80 - alpha.width) // 2, (80 - alpha.height) // 2))
    elif kind == "MELEE":
        draw.polygon([(54, 14), (59, 35), (34, 55), (26, 47)], fill="#eee2bc")
        draw.line((24, 43, 39, 58), fill="#cfa454", width=6)
        draw.line((29, 51, 21, 62), fill="#cfa454", width=6)
    else:
        draw.rounded_rectangle((14, 44, 66, 59), radius=6, fill="#e5c180")
        draw.polygon([(18, 45), (28, 31), (49, 31), (60, 45)], fill="#e5c180")
        draw.line((45, 33, 65, 26), fill="#e5c180", width=5)
        for x in (25, 35, 45, 55):
            draw.ellipse((x - 3, 49, x + 3, 55), fill="#635137")
    return badge.resize((20, 20), LANCZOS)


def make_buttons(game_assets):
    results = {}
    with Image.open(BytesIO(packed_dds(game_assets, ATLAS))) as image:
        atlas = image.convert("RGBA")
    builds = ElementTree.parse(ROOT / "Assets/XML/Units/CIV4BuildInfos.xml")
    originals = {entry.findtext("{*}Type"): entry.findtext("{*}Button")
                 for entry in builds.findall(".//{*}BuildInfo")}
    mark = source("HUN_FACILITY_MARK")
    mark.putalpha(mark.getchannel("A").point(lambda value: 0 if value < 28 else value))
    mark = mark.crop(mark.getbbox()).resize((22, 22), LANCZOS)
    for suffix in SUFFIXES:
        _, _, atlas_path, x, y = originals[f"BUILD_{suffix}"].split(",")
        if not atlas_path.endswith("/" + ATLAS):
            raise ValueError(atlas_path)
        base = atlas_tile(atlas, int(x), int(y))
        alpha = base.getchannel("A")
        base.alpha_composite(mark, (38, 38))
        base.putalpha(alpha)
        results[f"Builds/BUILD_HUN_{suffix}"] = base

    migration = compose_button(SOURCE / "HUN_MIGRATION_BASE.png", "full-square")
    labels = "N NE E SE S SW W NW".split()
    for index, (direction, label) in enumerate(zip(DIRECTIONS, labels)):
        button = migration.copy()
        button.alpha_composite(direction_overlay(index * pi / 4, label))
        button.putalpha(migration.getchannel("A"))
        results[f"Projects/PROJECT_HUN_MIGRATE_{direction}"] = button

    promotion_sources = SOURCE / "promotion-retake/relief"
    names = {
        "Promotions": ("PROMOTION_SCOURGE_MOUNTED", "PROMOTION_SCOURGE_MELEE",
                       "PROMOTION_SCOURGE_ARMOR", "PROMOTION_HUN_RAIDER", "PROMOTION_HUN_DISGUISE"),
        "Spells": ("SPELL_HUN_DISGUISE", "SPELL_HUN_REVEAL"),
        "Units": ("UNIT_HUN_HORSE_ARCHER", "UNIT_HUN_KNIGHT"),
        "LeaderHeads": ("LEADER_ATTILA",),
        "Civilizations": ("CIVILIZATION_HUNS",),
    }
    for category, types in names.items():
        artwork_dir = promotion_sources if category == "Promotions" else SOURCE / "final"
        for name in types:
            results[f"{category}/{name}"] = compose_button(artwork_dir / f"{name}.png", "full-square")
    return results


def encode_surface(image, fourcc, mip_count=0):
    width, height = image.size

    def compress(surface):
        with BytesIO() as buffer:
            surface.save(buffer, format="DDS", pixel_format=fourcc)
            return buffer.getvalue()

    block = 8 if fourcc == "DXT1" else 16
    top_size = ((width + 3) // 4) * ((height + 3) // 4) * block
    data = bytearray(compress(image))
    pack_into("<I", data, 20, top_size)
    if mip_count:
        flags, = unpack_from("<I", data, 8)
        pack_into("<I", data, 8, flags | 0x20000)
        pack_into("<I", data, 28, mip_count)
        pack_into("<I", data, 108, 0x401008)
        for level in range(1, mip_count):
            data.extend(compress(image.resize((width >> level, height >> level), LANCZOS))[128:])

    expected = sum(((width >> level) + 3) // 4 * (((height >> level) + 3) // 4) * block
                   for level in range(mip_count or 1))
    assert data[:4] == b"DDS " and data[84:88] == fourcc.encode("ascii")
    assert unpack_from("<5I", data, 12) == (height, width, top_size, 0, mip_count)
    assert len(data) == 128 + expected
    return bytes(data)


def non_buttons():
    happy = source("Attila_Happy").convert("RGB")
    angry = source("Attila_Angry").convert("RGB")
    mask = Image.new("L", happy.size)
    points = [(91, 105), (104, 98), (157, 95), (175, 114), (176, 134), (163, 150),
              (130, 154), (101, 148), (90, 129)]
    ImageDraw.Draw(mask).polygon([(2*x, 2*y) for x, y in points], fill=255)
    mask = mask.filter(ImageFilter.GaussianBlur(2))
    angry = Image.composite(angry, happy, mask)
    portraits = {
        STAGED / f"LeaderHeads/Attila/Attila_{name}.dds":
            encode_surface(image.resize((512, 512), LANCZOS), "DXT1")
        for name, image in (("Happy", happy), ("Angry", angry))
    }
    flag = Image.new("RGBA", (128, 128), "white")
    alpha = source("FlagDECAL_Huns").getchannel("A").point(lambda value: 255 if value >= 128 else 0)
    alpha = alpha.crop(alpha.getbbox())
    alpha.thumbnail((112, 100), LANCZOS)
    mask = Image.new("L", flag.size)
    mask.paste(alpha, ((128 - alpha.width) // 2, (128 - alpha.height) // 2))
    flag.putalpha(mask)
    portraits[STAGED / "Interface/TeamColor/FlagDECAL_Huns.dds"] = encode_surface(flag, "DXT5", 3)
    return portraits


def button_format(category):
    return "rgba32" if category in ("Builds", "Promotions") else "dxt5"


def main():
    parser = argparse.ArgumentParser(description="Assemble and verify the Huns DDS assets.")
    parser.add_argument("--dry-run", action="store_true")
    base = Path("C:/Program Files (x86)/CYBERFRONT/Sid Meier's Civilization 4(J)/Assets")
    parser.add_argument("--game-assets", type=Path, default=base)
    args = parser.parse_args()

    buttons = make_buttons(args.game_assets)
    assets = {OUTPUT_DIR / (name + ".dds"): bytes(encode_dds(button, button_format(name.split("/")[0])))
              for name, button in buttons.items()}
    assets.update(non_buttons())
    for path, data in assets.items():
        with Image.open(BytesIO(data)) as image:
            image.load()
            if path.is_relative_to(OUTPUT_DIR):
                verify_dds(data, button_format(path.parent.name))
                assert image.getchannel("A").getextrema() == (0, 255), path
        if path.exists() and path.read_bytes() != data:
            raise FileExistsError(path)
    for path, data in assets.items():
        if not args.dry_run and not path.exists():
            path.parent.mkdir(parents=True, exist_ok=True)
            with path.open("xb") as stream:
                stream.write(data)
        if not args.dry_run:
            assert path.read_bytes() == data, path
        print(path.relative_to(ROOT).as_posix())


if __name__ == "__main__":
    main()

