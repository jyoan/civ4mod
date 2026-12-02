import argparse
from io import BytesIO
from pathlib import Path
import re
from struct import pack_into, unpack_from

from PIL import Image, ImageChops


ROOT = Path(__file__).resolve().parents[2]
SOURCE_DIR = ROOT / "art-src"
TEMPLATE_DIR = SOURCE_DIR / "templates"
OUTPUT_DIR = ROOT / "Assets/Art/Interface/Buttons"
GRAPHICS_LIST = ROOT / "docs/graphics-list.md"
SIZE = (64, 64)
ART_SIZE = (56, 56)
DEFAULT_FORMAT = "rgba32"
DEFAULT_TEMPLATE = "full-square"
TYPE_NAME = re.compile(r"[A-Z][A-Z0-9]*(?:_[A-Z0-9]+)+")
TEMPLATES = {
    "square-blue": ("square", "blue"),
    "square-red": ("square", "red"),
    "circle-promotion": ("circle", "promotion"),
    "full-square": ("square", None),
    "resize-only": (None, None),
}


def read_png(path, template=False):
    with Image.open(path) as image:
        if image.format != "PNG":
            raise ValueError(f"Expected a PNG: {path.name}")
        if template and (image.size != SIZE or image.mode != "RGBA"):
            raise ValueError(f"Expected a 64 x 64 RGBA template: {path.name}")
        return image.convert("RGBA")


def compose_button(source, template):
    shape, palette = TEMPLATES[template]
    artwork = read_png(source)
    if shape is None:
        return artwork.resize(SIZE, Image.Resampling.LANCZOS)

    frame = read_png(TEMPLATE_DIR / f"button_frame_{shape}.png", template=True)
    mask = read_png(TEMPLATE_DIR / f"button_mask_{shape}.png", template=True)
    if palette is None:
        button = artwork.resize(SIZE, Image.Resampling.LANCZOS)
    else:
        button = read_png(TEMPLATE_DIR / f"button_bg_{palette}.png", template=True)
        artwork.thumbnail(ART_SIZE, Image.Resampling.LANCZOS)
        offset = ((SIZE[0] - artwork.width) // 2, (SIZE[1] - artwork.height) // 2)
        button.alpha_composite(artwork, dest=offset)

    button.alpha_composite(frame)
    alpha = mask.getchannel("A")
    if palette is None:
        alpha = ImageChops.multiply(button.getchannel("A"), alpha)
    button.putalpha(alpha)
    return button


def verify_dds(data, dds_format=DEFAULT_FORMAT):
    if len(data) < 128 or data[:4] != b"DDS ":
        raise ValueError("Invalid DDS magic or truncated header")
    size, flags, height, width, pitch_or_size, depth, mipmaps = unpack_from("<7I", data, 4)
    pixel_size, pixel_flags, fourcc = unpack_from("<II4s", data, 76)
    caps, = unpack_from("<I", data, 108)
    if size != 124 or pixel_size != 32 or (width, height) != SIZE:
        raise ValueError("Unexpected DDS header size or image dimensions")
    if mipmaps > 1 or flags & 0x20000 or caps & 0x400000:
        raise ValueError("DDS contains mipmap metadata")
    if dds_format == "rgba32":
        bit_count, red, green, blue, alpha = unpack_from("<5I", data, 88)
        if (pixel_flags, fourcc, bit_count, red, green, blue, alpha) != (
            0x41, b"\0" * 4, 32, 0x00FF0000, 0x0000FF00, 0x000000FF, 0xFF000000
        ):
            raise ValueError("Expected a legacy uncompressed DDS with 8-bit RGBA channels")
        if flags != 0x100F or depth or mipmaps or caps != 0x1000:
            raise ValueError("Expected a single uncompressed 2D DDS surface")
        if pitch_or_size != 256 or len(data) != 16512:
            raise ValueError("Expected a 256-byte pitch and a 16,512-byte RGBA32 DDS")
        return

    if not pixel_flags & 0x4 or fourcc != b"DXT5":
        raise ValueError("Expected a legacy DDS with FourCC DXT5")
    block_bytes = ((width + 3) // 4) * ((height + 3) // 4) * 16
    if not flags & 0x80000 or pitch_or_size != block_bytes or len(data) != 128 + block_bytes:
        raise ValueError("Unexpected BC3 payload size")


def encode_dds(button, dds_format=DEFAULT_FORMAT):
    with BytesIO() as buffer:
        if dds_format == "rgba32":
            button.save(buffer, format="DDS")
        else:
            button.save(buffer, format="DDS", pixel_format="DXT5")
        data = bytearray(buffer.getvalue())
    if dds_format == "dxt5":
        # Pillow 12.2.0 writes an incorrect linear size for the compressed surface.
        width, height = SIZE
        pack_into("<I", data, 20, ((width + 3) // 4) * ((height + 3) // 4) * 16)
    verify_dds(data, dds_format)
    return data


def verify_reload(stream, expected_pixels=None):
    with Image.open(stream) as image:
        image.load()
        if (image.format, image.size, image.mode) != ("DDS", SIZE, "RGBA"):
            raise ValueError("Expected a 64 x 64 RGBA DDS on reload")
        if expected_pixels is not None and image.tobytes() != expected_pixels:
            raise ValueError("Decoded RGBA32 pixels differ from the input pixels")


def display_path(path):
    return (path.relative_to(ROOT) if path.is_relative_to(ROOT) else path).as_posix()


def print_row(cells):
    escaped = [str(cell).replace("|", r"\|").replace("\n", " ") for cell in cells]
    print("| " + " | ".join(escaped) + " |")


def main():
    parser = argparse.ArgumentParser(description="Convert Civ4 PNG sources to DDS buttons.")
    scope = parser.add_mutually_exclusive_group(required=True)
    scope.add_argument("--all", action="store_true", help="Convert all top-level PNG files")
    scope.add_argument("--type", metavar="TYPE", help="Convert a single Type")
    parser.add_argument("--source-dir", type=Path, default=SOURCE_DIR, help="PNG input directory")
    parser.add_argument("--output-dir", type=Path, default=OUTPUT_DIR, help="DDS output directory")
    parser.add_argument("--template", choices=TEMPLATES, default=DEFAULT_TEMPLATE,
                        help="Button template (default: %(default)s)")
    parser.add_argument("--format", choices=("dxt5", "rgba32"), default=DEFAULT_FORMAT,
                        help="DDS pixel format (default: %(default)s)")
    parser.add_argument("--dry-run", action="store_true", help="Validate without writing DDS files")
    parser.add_argument("--skip-existing", action="store_true", help="Skip existing output paths")
    args = parser.parse_args()
    if args.type and not TYPE_NAME.fullmatch(args.type):
        parser.error("--type must be an uppercase Civ4 Type name")

    try:
        output_dir = args.output_dir.resolve()
        if output_dir != OUTPUT_DIR and not output_dir.is_relative_to(SOURCE_DIR):
            raise ValueError("Output directory must be in art-src or be Assets/Art/Interface/Buttons")
        if output_dir.exists() and not output_dir.is_dir():
            raise NotADirectoryError(str(output_dir))
        documented = set(TYPE_NAME.findall(GRAPHICS_LIST.read_text(encoding="utf-8-sig")))
        sources = sorted(
            path for path in args.source_dir.resolve().iterdir()
            if path.is_file() and path.suffix.lower() == ".png"
            and (args.all or path.stem == args.type)
        )
    except (OSError, ValueError) as error:
        parser.exit(1, f"Error: {error}\n")
    if not sources:
        parser.exit(1, "Error: No matching source PNG files\n")

    print_row(("Source", "Output", "Template", "Format", "Listed in graphics-list.md", "Result"))
    print_row(("---", "---", "---", "---", "---", "---"))
    failed = False
    for source in sources:
        name = source.stem
        template = args.template
        destination = output_dir / f"{name}.dds"
        try:
            if not TYPE_NAME.fullmatch(name):
                raise ValueError("File stem is not an uppercase Civ4 Type name")
            if destination.exists() or destination.is_symlink():
                raise FileExistsError("Output already exists")
            button = compose_button(source, template)
            data = encode_dds(button, args.format)
            expected_pixels = button.tobytes() if args.format == "rgba32" else None
            result = "Ready (dry-run)"
            if args.dry_run:
                with BytesIO(data) as preview:
                    verify_reload(preview, expected_pixels)
            else:
                output_dir.mkdir(parents=True, exist_ok=True)
                with destination.open("x+b") as output:
                    output.write(data)
                    output.seek(0)
                    verify_dds(output.read(), args.format)
                    output.seek(0)
                    verify_reload(output, expected_pixels)
                result = "Success (DDS header and reload verified)"
                if expected_pixels is not None:
                    result = "Success (DDS header and exact RGBA round trip verified)"
        except FileExistsError as error:
            if args.skip_existing and (destination.exists() or destination.is_symlink()):
                result = "Skipped (output already exists)"
            else:
                result = f"Failed: {error}"
                failed = True
        except (OSError, ValueError, SyntaxError) as error:
            result = f"Failed: {error}"
            failed = True
        print_row((
            display_path(source),
            display_path(destination),
            template,
            args.format,
            "Yes" if name in documented else "No",
            result,
        ))
    return int(failed)


if __name__ == "__main__":
    raise SystemExit(main())
