import argparse
from io import BytesIO
from pathlib import Path
from struct import pack, unpack_from

from PIL import Image, ImageFilter, ImageStat


ROOT = Path(__file__).resolve().parents[2]
SOURCE = ROOT / "art-src/huns/FlagDECAL_Huns.png"
OUTPUT = ROOT / "art-src/huns/flag-retake/Art/Interface/TeamColor/FlagDECAL_Huns.dds"
SIZES = (128, 64, 32, 16, 8, 4, 2, 1)
WHITE_COLOR_BLOCK = pack("<HHI", 0xFFFF, 0xFFFF, 0)


def dds_header(size, levels):
    blocks = (size + 3) // 4
    flags = 0xA1007 if levels > 1 else 0x81007
    caps = 0x401008 if levels > 1 else 0x1000
    return b"DDS " + pack(
        "<7I44xII4s20xI16x",
        124, flags, size, size, blocks * blocks * 16, 0,
        levels if levels > 1 else 0, 32, 4, b"DXT3", caps,
    )


def opaque_interior(alpha):
    silhouette = alpha.point(lambda value: 255 if value >= 128 else 0)
    return silhouette.filter(ImageFilter.MinFilter(3))


def alpha_level(source, size):
    alpha = source.resize((size, size), Image.Resampling.LANCZOS)
    if size == SIZES[0]:
        alpha.paste(255, mask=opaque_interior(alpha))
    return alpha.point(lambda value: ((value + 8) // 17) * 17)


def bc2_blocks(alpha):
    size = alpha.width
    blocks = bytearray()
    pixels = alpha.load()
    for top in range(0, size, 4):
        for left in range(0, size, 4):
            packed_alpha = 0
            for row in range(4):
                for column in range(4):
                    x, y = min(left + column, size - 1), min(top + row, size - 1)
                    nibble = pixels[x, y] // 17
                    packed_alpha |= nibble << (4 * (4 * row + column))
            blocks.extend(pack("<Q", packed_alpha))
            blocks.extend(WHITE_COLOR_BLOCK)
    return bytes(blocks)


def verify(data, levels):
    if len(data) != 22000 or data[:4] != b"DDS " or data[84:88] != b"DXT3":
        raise ValueError("Expected a 22,000-byte legacy DXT3 DDS")
    if unpack_from("<7I", data, 4) != (124, 0xA1007, 128, 128, 16384, 0, 8):
        raise ValueError("Unexpected DDS dimensions or mipmap header")

    offset = 128
    for alpha in levels:
        size = alpha.width
        length = 16 * ((size + 3) // 4) ** 2
        # Pillow opens the top-level surface. Decode each mip as an individual DDS.
        stream = data if size == SIZES[0] else dds_header(size, 1) + data[offset:offset + length]
        with Image.open(BytesIO(stream)) as decoded:
            if decoded.size != alpha.size or decoded.mode != "RGBA":
                raise ValueError(f"Invalid decoded mip level: {size}")
            if decoded.convert("RGB").getextrema() != ((255, 255),) * 3:
                raise ValueError(f"Nonwhite RGB in the {size}x{size} mip")
            read_alpha = decoded.getchannel("A")
            if read_alpha.tobytes() != alpha.tobytes():
                raise ValueError(f"Unexpected decoded alpha in the {size}x{size} mip")
            if size == SIZES[0]:
                interior = opaque_interior(read_alpha)
                if ImageStat.Stat(read_alpha, interior).extrema != [(255, 255)]:
                    raise ValueError("Partial alpha remains inside the horse silhouette")
                values = [value for value, count in enumerate(read_alpha.histogram()) if count]
                if len(values) < 10 or any(value % 17 for value in values):
                    raise ValueError(f"Insufficient DXT3 alpha levels: {values}")
                print("128x128 decoded alpha:", ", ".join(map(str, values)))
        offset += length
    if offset != len(data):
        raise ValueError("Unexpected extra DDS data")


def main():
    parser = argparse.ArgumentParser(description="Convert the Huns flag to verified DXT3.")
    parser.add_argument("--dry-run", action="store_true")
    args = parser.parse_args()
    with Image.open(SOURCE) as image:
        if image.format != "PNG" or image.size != (1024, 1024) or "A" not in image.getbands():
            raise ValueError("Expected a 1024x1024 PNG with alpha")
        source = image.getchannel("A")

    levels = [alpha_level(source, size) for size in SIZES]
    data = dds_header(128, len(levels)) + b"".join(bc2_blocks(alpha) for alpha in levels)
    verify(data, levels)
    if OUTPUT.exists():
        if OUTPUT.read_bytes() != data:
            raise FileExistsError(OUTPUT)
    elif not args.dry_run:
        OUTPUT.parent.mkdir(parents=True, exist_ok=True)
        with OUTPUT.open("xb") as stream:
            stream.write(data)
    if not args.dry_run:
        saved = OUTPUT.read_bytes()
        if saved != data:
            raise ValueError("Saved DDS differs from the encoded DDS")
        verify(saved, levels)
    print(OUTPUT.relative_to(ROOT).as_posix())


if __name__ == "__main__":
    main()

