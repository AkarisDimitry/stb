"""Annotate real stb noise, resampling, and rectangle packing outputs."""

import argparse
import csv
from pathlib import Path
import subprocess
import tempfile

from PIL import Image, ImageDraw, ImageFont


def font(size):
    try:
        return ImageFont.truetype("DejaVuSans.ttf", size)
    except OSError:
        return ImageFont.load_default(size=size)


def render(executable, output, frames):
    output.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory() as temporary:
        directory = Path(temporary)
        subprocess.run(
            [str(executable.resolve()), str(directory), str(frames)], check=True
        )
        rows = list(csv.DictReader((directory / "atlas.csv").open()))
        packed = [r for r in rows if int(r["packed"])]
        area = sum(int(r["width"]) * int(r["height"]) for r in packed)
        utilization = area / (420 * 270)
        with Image.open(directory / "atlas.png") as image:
            atlas = image.convert("RGB")
        images = []
        for i in range(frames):
            canvas = Image.new("RGB", (1000, 646), "#202b3e")
            draw = ImageDraw.Draw(canvas)
            draw.text(
                (30, 18),
                "stb | graphics building blocks",
                font=font(30),
                fill="#edf1ff",
            )
            draw.text(
                (30, 57),
                "C library output  /  procedural texture, packing and resampling",
                font=font(17),
                fill="#a9d6f5",
            )
            draw.rounded_rectangle((20, 100, 545, 607), 12, fill="#29384f")
            draw.rounded_rectangle((560, 100, 980, 607), 12, fill="#29384f")
            draw.text((40, 118), "Fractal Perlin noise", font=font(22), fill="#a8e7d1")
            draw.text(
                (40, 146),
                "Five octaves | moving sample coordinates",
                font=font(14),
                fill="#edf1ff",
            )
            with Image.open(directory / f"field-{i:03d}.png") as image:
                canvas.paste(image.convert("RGB"), (40, 175))
            draw.text(
                (40, 453),
                "Image resizing | 480 x 270 to 120 x 68",
                font=font(16),
                fill="#f8b3d1",
            )
            with Image.open(directory / f"thumb-{i:03d}.png") as image:
                canvas.paste(image.convert("RGB").resize((210, 119)), (40, 482))
            draw.text((300, 492), "75% smaller width", font=font(16), fill="#edf1ff")
            draw.text((300, 520), "stbir_resize_uint8", font=font(13), fill="#a9d6f5")
            draw.text((580, 118), "Rectangle atlas", font=font(22), fill="#c7b9f3")
            draw.text(
                (580, 147),
                f"{len(packed)} / {len(rows)} packed  |  {utilization:.1%} occupancy",
                font=font(16),
                fill="#edf1ff",
            )
            canvas.paste(atlas.resize((380, 244), Image.Resampling.NEAREST), (580, 175))
            draw.rounded_rectangle((580, 501, 960, 527), 7, fill="#1c293a")
            draw.rounded_rectangle(
                (580, 501, 580 + int(380 * utilization), 527), 7, fill="#c7b9f3"
            )
            draw.text(
                (580, 545), "Skyline rectangle packing", font=font(16), fill="#ffc7ad"
            )
            draw.text(
                (580, 569),
                "420 x 270 atlas | one node per column",
                font=font(13),
                fill="#edf1ff",
            )
            draw.rectangle(
                (20, 627, 20 + int(960 * (i + 1) / frames), 631), fill="#a8e7d1"
            )
            images.append(canvas)
        images[frames // 4].save(output / "graphics.png", optimize=True)
        images[0].save(
            output / "graphics.gif",
            save_all=True,
            append_images=images[1:],
            duration=65,
            loop=0,
            optimize=True,
        )
        print(
            f"Packed {len(packed)}/{len(rows)} rectangles using {utilization:.1%} of available area"
        )


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--executable", type=Path, default=Path("build/stb_gallery"))
    parser.add_argument("--output", type=Path, default=Path("examples/results"))
    parser.add_argument("--frames", type=int, default=60)
    args = parser.parse_args()
    if args.frames < 2:
        parser.error("--frames must be at least two")
    render(args.executable, args.output, args.frames)
