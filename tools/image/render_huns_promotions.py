import argparse
from io import BytesIO
from pathlib import Path

from PIL import Image, ImageChops, ImageDraw, ImageFilter

from convert_buttons import OUTPUT_DIR, ROOT, compose_button, encode_dds, verify_dds


SOURCE = ROOT / "art-src/huns/promotion-retake/relief"
SCALE = 16
NAVY = "#102750"
GOLD = "#ffc443"
CREAM = "#fff0a7"
WHITE = "#ffffff"


class Emblem:
    def __init__(self, background=NAVY):
        self.background = background
        self.image = Image.new("RGB", (64 * SCALE, 64 * SCALE), background)
        self.draw = ImageDraw.Draw(self.image)

    @staticmethod
    def points(coords):
        return [(round(x * SCALE), round(y * SCALE)) for x, y in coords]

    def polygon(self, coords, color):
        self.draw.polygon(self.points(coords), fill=color)

    def ellipse(self, box, color):
        self.draw.ellipse(self.points(((box[0], box[1]), (box[2], box[3]))), fill=color)

    def line(self, coords, width, color):
        self.draw.line(self.points(coords), fill=color, width=round(width * SCALE), joint="curve")
        radius = width / 2
        for x, y in (coords[0], coords[-1]):
            self.ellipse((x - radius, y - radius, x + radius, y + radius), color)


def finish(icon, colors):
    artwork = icon.image
    backdrop = Image.new("RGB", (64, 64))
    backdrop.putdata([
        tuple(round(dark + (light - dark) * max(0, 1 - ((x-26)**2 + (y-24)**2) / 1600))
              for dark, light in zip((4, 13, 34), (22, 55, 100)))
        for y in range(64) for x in range(64)
    ])
    backdrop = backdrop.resize(artwork.size, Image.Resampling.BICUBIC)
    background = ImageChops.difference(artwork, Image.new("RGB", artwork.size, icon.background))
    occupied = background.convert("L").point(lambda value: 255 if value else 0)
    shadow = ImageChops.offset(occupied, SCALE, 2 * SCALE).filter(ImageFilter.GaussianBlur(SCALE))
    backdrop.paste("#040916", mask=shadow)
    backdrop.paste(artwork, mask=occupied)

    for color, top, bottom in colors:
        difference = ImageChops.difference(artwork, Image.new("RGB", artwork.size, color))
        mask = difference.convert("L").point(lambda value: 255 if value == 0 else 0)
        highlight = ImageChops.subtract(mask, ImageChops.offset(mask, 2 * SCALE, 2 * SCALE))
        shade = ImageChops.subtract(mask, ImageChops.offset(mask, -2 * SCALE, -2 * SCALE))
        backdrop.paste(bottom, mask=shade)
        backdrop.paste(top, mask=highlight)
    return backdrop


def cubic(start, control_a, control_b, end):
    return [tuple((1-t)**3*a + 3*(1-t)**2*t*b + 3*(1-t)*t*t*c + t**3*d
                  for a, b, c, d in zip(start, control_a, control_b, end))
            for t in (step / 24 for step in range(25))]


def scourge(kind):
    icon = Emblem()
    lash = cubic((17, 45), (31, 34), (4, 29), (15, 19))
    lash += cubic((15, 19), (25, 10), (42, 30), (53, 13))[1:]
    icon.line(lash, 8, GOLD)
    icon.line([(19, 42), (11, 54)], 11, GOLD)

    if kind == "MOUNTED":
        icon.polygon([(35, 57), (38, 46), (45, 40), (45, 34), (50, 38),
                      (55, 38), (55, 43), (61, 49), (58, 54), (51, 51),
                      (48, 57), (52, 60), (36, 60)], WHITE)
    elif kind == "MELEE":
        icon.polygon([(53, 36), (59, 33), (60, 40), (48, 53), (42, 47)], WHITE)
        icon.line([(41, 46), (51, 55)], 4, WHITE)
        icon.line([(45, 50), (37, 59)], 6, WHITE)
    else:
        icon.line([(39, 54), (55, 54)], 12, WHITE)
        icon.polygon([(39, 49), (41, 39), (51, 38), (55, 49)], WHITE)
        icon.line([(48, 41), (59, 34)], 5, WHITE)
        icon.line([(40, 54), (54, 54)], 4, NAVY)
    return finish(icon, [(GOLD, "#fff1a3", "#d58520")])


def raider():
    icon = Emblem()
    icon.polygon([(8, 46), (42, 18), (36, 14), (58, 9), (54, 30), (48, 25),
                  (15, 54)], "#3576af")
    # Galloping horse. Use stout, round strokes for the tail and legs.
    icon.line([(22, 32), (14, 29), (8, 35)], 5, GOLD)
    icon.line([(26, 38), (19, 47), (9, 51)], 5, GOLD)
    icon.line([(28, 39), (30, 48), (22, 54)], 5, GOLD)
    icon.line([(43, 37), (52, 40), (57, 47)], 5, GOLD)
    icon.line([(42, 40), (47, 46), (54, 52)], 5, GOLD)
    icon.ellipse((18, 27, 47, 43), GOLD)
    icon.polygon([(32, 35), (39, 24), (44, 22), (47, 17), (51, 20),
                  (51, 25), (58, 31), (56, 36), (51, 36), (46, 32),
                  (45, 38), (39, 42)], GOLD)
    return finish(icon, [(GOLD, "#fff1a3", "#d58520"),
                         ("#3576af", "#66abda", "#225182")])


def disguise():
    icon = Emblem()
    icon.line([(13, 10), (13, 54)], 6, CREAM)
    cloth = [(14, 12), (30, 12), (43, 16), (56, 14), (56, 48),
             (43, 50), (29, 46), (14, 46)]
    icon.polygon(cloth, "#10111b")
    icon.draw.line(icon.points(cloth + cloth[:1]), fill="#edc88b", width=4 * SCALE, joint="curve")
    icon.line([(25, 32), (46, 42)], 4, WHITE)
    icon.line([(46, 32), (25, 42)], 4, WHITE)
    for x, y in ((25, 32), (46, 32), (25, 42), (46, 42)):
        icon.ellipse((x-2.5, y-2.5, x+2.5, y+2.5), WHITE)
    icon.ellipse((25, 17, 46, 35), WHITE)
    icon.polygon([(29, 29), (42, 29), (41, 36), (30, 36)], WHITE)
    icon.ellipse((28, 24, 33, 29), "#10111b")
    icon.ellipse((38, 24, 43, 29), "#10111b")
    return finish(icon, [(CREAM, "#fff7c6", "#c59240")])


def verify_existing(path):
    data = path.read_bytes()
    verify_dds(data, "dxt5" if data[84:88] == b"DXT5" else "rgba32")


def main():
    parser = argparse.ArgumentParser(description="Render the five Huns promotion retakes.")
    mode = parser.add_mutually_exclusive_group(required=True)
    mode.add_argument("--dry-run", action="store_true")
    mode.add_argument("--replace", action="store_true", help="Replace only the five promotion DDS files")
    args = parser.parse_args()
    images = {f"PROMOTION_SCOURGE_{kind}": scourge(kind) for kind in ("MOUNTED", "MELEE", "ARMOR")}
    images.update(PROMOTION_HUN_RAIDER=raider(), PROMOTION_HUN_DISGUISE=disguise())
    if args.dry_run:
        for name, image in images.items():
            assert image.size == (1024, 1024)
            path = OUTPUT_DIR / "Promotions" / f"{name}.dds"
            verify_existing(path)
            print(path.relative_to(ROOT))
        return

    SOURCE.mkdir(parents=True, exist_ok=True)
    buttons = {}
    for name, image in images.items():
        path = SOURCE / f"{name}.png"
        if path.exists():
            with Image.open(path) as saved:
                if saved.tobytes() != image.tobytes():
                    raise FileExistsError(path)
        else:
            with path.open("xb") as output:
                image.save(output, format="PNG")
        button = compose_button(path, "full-square")
        data = bytes(encode_dds(button, "rgba32"))
        with Image.open(BytesIO(data)) as decoded:
            if decoded.getchannel("A").getextrema() != (0, 255):
                raise ValueError(f"Unexpected alpha: {name}")
        buttons[name] = data

    destinations = {OUTPUT_DIR / "Promotions" / f"{name}.dds": data
                    for name, data in buttons.items()}
    for path in destinations:
        if not path.is_file() or path.is_symlink():
            raise ValueError(f"Expected an existing regular file: {path}")
        verify_existing(path)
    for path, data in destinations.items():
        # Write in place so that the existing destination ACL is preserved.
        with path.open("r+b") as output:
            output.write(data)
        if path.read_bytes() != data:
            raise ValueError(f"Verification failed: {path}")
        print(path.relative_to(ROOT))


if __name__ == "__main__":
    main()

