import argparse
from io import BytesIO
from pathlib import Path
from struct import Struct
from struct import error as StructError

from PIL import Image


ROOT = Path(__file__).resolve().parents[2]
DEFAULT_PSD = (
    Path("C:/Program Files (x86)/CYBERFRONT/Sid Meier's Civilization 4(J)")
    / "Beyond the Sword(J)/Mods/Fall from Heaven 2"
    / "Assets/Art/Interface/Buttons/buttontemplate.psd"
)
SIZE = (64, 64)
MASK_NAME = "button_mask_square.png"
LAYERS = {
    b"Layer 3": "button_frame_square.png",
    b"Layer 7": "button_bg_blue.png",
    b"Layer 8": "button_bg_red.png",
}


def read_values(stream, layout):
    fields = Struct(">" + layout)
    return fields.unpack(stream.read(fields.size))


def decode_packbits_row(data):
    row = bytearray()
    pos = 0
    while pos < len(data):
        control = data[pos]
        pos += 1
        if control < 128:
            count = control + 1
            if pos + count > len(data):
                raise ValueError("Truncated PackBits literal")
            row.extend(data[pos:pos + count])
            pos += count
        elif control > 128:
            if pos == len(data):
                raise ValueError("Truncated PackBits repeat")
            row.extend(bytes([data[pos]]) * (257 - control))
            pos += 1
    return row


def decode_channel(data):
    channel = BytesIO(data)
    compression, = read_values(channel, "H")
    width, height = SIZE
    if compression == 0:
        pixels = channel.read()
    elif compression == 1:
        lengths = read_values(channel, f"{height}H")
        rows = [decode_packbits_row(channel.read(length)) for length in lengths]
        if any(len(row) != width for row in rows) or channel.tell() != len(data):
            raise ValueError("Unexpected PackBits channel dimensions")
        pixels = b"".join(rows)
    else:
        raise ValueError(f"Unsupported PSD channel compression: {compression}")
    if len(pixels) != width * height:
        raise ValueError("Unexpected PSD channel length")
    return Image.frombytes("L", SIZE, pixels)


def read_template_layers(data):
    stream = BytesIO(data)
    signature, version, channels, height, width, depth, mode = read_values(
        stream, "4sH6xHIIHH"
    )
    if (signature, version, channels, height, width, depth, mode) != (
        b"8BPS", 1, 4, 64, 64, 8, 3
    ):
        raise ValueError("Expected a 64 x 64, 8-bit RGB button template PSD")

    # Skip color mode data and image resources.
    for _ in range(2):
        length, = read_values(stream, "I")
        stream.seek(length, 1)

    section_size, layer_info_size, layer_count = read_values(stream, "IIh")
    if not 2 <= layer_info_size <= section_size - 4 or abs(layer_count) != 7:
        raise ValueError("Unexpected PSD layer info")
    layer_info_end = stream.tell() - 2 + layer_info_size

    records = []
    for _ in range(abs(layer_count)):
        bounds = read_values(stream, "4i")
        channel_count, = read_values(stream, "H")
        channels = [read_values(stream, "hI") for _ in range(channel_count)]
        stream.seek(12, 1)  # Blend mode, opacity, clipping and flags.
        extra_size, = read_values(stream, "I")
        extra = BytesIO(stream.read(extra_size))
        for _ in range(2):  # Layer mask data and blending ranges.
            length, = read_values(extra, "I")
            extra.seek(length, 1)
        name_size, = read_values(extra, "B")
        name = extra.read(name_size)
        records.append((name, bounds, channels))

    images = {}
    for name, bounds, channels in records:
        selected = name in LAYERS
        if selected and (
            bounds != (0, 0, 64, 64)
            or sorted(channel_id for channel_id, _ in channels) != [-1, 0, 1, 2]
            or LAYERS[name] in images
        ):
            raise ValueError(f"Unexpected template layer: {name!r}")
        bands = {}
        for channel_id, length in channels:
            if stream.tell() + length > layer_info_end:
                raise ValueError("PSD channel extends beyond layer info")
            if selected:
                bands[channel_id] = decode_channel(stream.read(length))
            else:
                stream.seek(length, 1)
        if selected:
            images[LAYERS[name]] = Image.merge(
                "RGBA", tuple(bands[channel_id] for channel_id in (0, 1, 2, -1))
            )
    if images.keys() != set(LAYERS.values()):
        raise ValueError("Required frame or background layer is missing")
    return images


def main():
    parser = argparse.ArgumentParser(description="Extract Civ4 square button templates.")
    parser.add_argument("--psd", type=Path, default=DEFAULT_PSD, help="Input template PSD")
    parser.add_argument("--dry-run", action="store_true", help="Validate without writing")
    args = parser.parse_args()

    try:
        data = args.psd.read_bytes()
        images = read_template_layers(data)
        with Image.open(BytesIO(data)) as composite:
            if composite.mode != "RGBA" or composite.size != SIZE:
                raise ValueError("Expected a 64 x 64 composite with an alpha channel")
            mask = Image.new("RGBA", SIZE, "white")
            mask.putalpha(composite.getchannel("A"))
        images[MASK_NAME] = mask

        output_dir = ROOT / "art-src" / "templates"
        outputs = {output_dir / name: image for name, image in sorted(images.items())}
        for path in outputs:
            status = "exists" if path.exists() or path.is_symlink() else "new"
            print(f"{path.relative_to(ROOT)} ({status})")
        if any(path.exists() or path.is_symlink() for path in outputs):
            raise FileExistsError("One or more output paths already exist")
        if args.dry_run:
            return

        output_dir.mkdir(exist_ok=True)
        for path, image in outputs.items():
            with BytesIO() as png:
                image.save(png, format="PNG")
                with path.open("xb") as output:
                    output.write(png.getbuffer())
    except (OSError, ValueError, SyntaxError, EOFError, StructError) as error:
        parser.exit(1, f"Error: {error}\n")


if __name__ == "__main__":
    main()
