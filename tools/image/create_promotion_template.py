import argparse
from io import BytesIO
from math import hypot
from pathlib import Path
from random import Random

from PIL import Image, ImageDraw


OUTPUT_DIR = Path(__file__).resolve().parents[2] / "art-src" / "templates"
SIZE = 64
SCALE = 8
CANVAS = SIZE * SCALE
CENTER = CANVAS / 2
OUTER_RADIUS = 30.5 * SCALE
FRAME_WIDTH = 3 * SCALE
OUTPUT_NAMES = (
    "button_frame_circle.png",
    "button_mask_circle.png",
    "button_bg_promotion.png",
)


def draw_circle(draw, radius, fill):
    low = round(CENTER - radius)
    high = round(CENTER + radius) - 1
    draw.ellipse((low, low, high, high), fill=fill)


def draw_templates():
    alpha = Image.new("L", (CANVAS, CANVAS))
    draw_circle(ImageDraw.Draw(alpha), OUTER_RADIUS, 255)

    frame = Image.new("RGBA", alpha.size)
    draw = ImageDraw.Draw(frame)
    draw_circle(draw, OUTER_RADIUS, (28, 36, 63, 255))
    draw_circle(draw, OUTER_RADIUS - 0.75 * SCALE, (95, 104, 142, 255))
    draw_circle(draw, OUTER_RADIUS - 2 * SCALE, (37, 49, 78, 255))
    draw_circle(draw, OUTER_RADIUS - FRAME_WIDTH, (0, 0, 0, 0))

    # Interpolate seeded texture before shading the high-resolution background.
    random = Random(41)
    texture = Image.frombytes("L", (32, 32), random.randbytes(32 * 32))
    grain = texture.resize(alpha.size, Image.Resampling.BICUBIC).tobytes()
    pixels = bytearray()
    for y in range(CANVAS):
        for x in range(CANVAS):
            distance = hypot(x + 0.5 - CENTER, y + 0.5 - CENTER)
            light = max(0, 1 - distance / OUTER_RADIUS)
            variation = (grain[y * CANVAS + x] - 128) / 22
            pixels.extend((
                round(8 + 7 * light + variation),
                round(41 + 29 * light + variation),
                round(85 + 49 * light + variation),
            ))
    background = Image.frombytes("RGB", alpha.size, bytes(pixels))
    background.putalpha(alpha)

    small_mask = Image.new("RGBA", (SIZE, SIZE), "white")
    small_mask.putalpha(alpha.resize((SIZE, SIZE), Image.Resampling.LANCZOS))
    return (
        frame.resize((SIZE, SIZE), Image.Resampling.LANCZOS),
        small_mask,
        background.resize((SIZE, SIZE), Image.Resampling.LANCZOS),
    )


def main():
    parser = argparse.ArgumentParser(description="Create circular Civ4 button templates.")
    parser.add_argument("--dry-run", action="store_true", help="List outputs without writing")
    args = parser.parse_args()
    outputs = [OUTPUT_DIR / name for name in OUTPUT_NAMES]
    existing = [path.exists() or path.is_symlink() for path in outputs]
    for path, exists in zip(outputs, existing, strict=True):
        print(f"{path} ({'exists' if exists else 'new'})", flush=True)
    if any(existing):
        parser.exit(1, "Error: One or more output paths already exist\n")
    if args.dry_run:
        return

    try:
        encoded = []
        for image in draw_templates():
            with BytesIO() as buffer:
                image.save(buffer, format="PNG")
                encoded.append(buffer.getvalue())
        OUTPUT_DIR.mkdir(exist_ok=True)
        for path, data in zip(outputs, encoded, strict=True):
            with path.open("xb") as output:
                output.write(data)
    except OSError as error:
        parser.exit(1, f"Error: {error}\n")


if __name__ == "__main__":
    main()
