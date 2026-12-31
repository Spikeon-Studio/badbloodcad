"""Compare the pictures and the SVG file that Blood wrote with those of badcad for Python."""
import tempfile
from pathlib import Path

import numpy as np
from badcad.svg import svg2polygons
from PIL import Image

from reference_files import area

OUTLINE = 0.02       # the part of the pixels of the solid that only one of the two pictures shows
COLOUR = 6           # the mean difference of the colours (0 to 255)


def cropped(path):
    """The part of the picture that shows the solid, in 300 x 300 pixels, and the pixels that show the solid."""
    rgb = np.asarray(Image.open(path).convert('RGB'), int)
    solid = (rgb < 250).any(axis=2)
    rows, columns = np.flatnonzero(solid.any(axis=1)), np.flatnonzero(solid.any(axis=0))
    box = (int(columns[0]), int(rows[0]), int(columns[-1]) + 1, int(rows[-1]) + 1)
    small = Image.fromarray(rgb.astype(np.uint8)).crop(box).resize((300, 300), Image.Resampling.BOX)
    out = np.asarray(small, int)
    return out, (out < 250).any(axis=2), (box[2] - box[0]) / (box[3] - box[1])


def check_picture(report, path, solid, options):
    """The outline of the solid, its shape, and its colours."""
    with tempfile.TemporaryDirectory() as folder:
        solid.png(f'{folder}/python.png', **options)
        python, in_python, python_ratio = cropped(f'{folder}/python.png')
    blood, in_blood, ratio = cropped(path)
    report.near('width: height', abs(ratio / python_ratio - 1), OUTLINE)
    report.near('outline', (in_blood != in_python).sum() / in_python.sum(), OUTLINE)
    both = in_blood & in_python
    report.near('colour', float(np.abs(blood - python)[both].mean()), COLOUR)


def check_svg(report, path, shape):
    """Python reads the file again. The file is in pixels (96 for 25.4 mm), and its y axis goes down."""
    loops = svg2polygons(Path(path).read_bytes())
    scale = 25.4 / 96
    want = shape.to_polygons()
    report.same('loops', len(loops), len(want))
    for blood, python in zip(sorted(area(loop) * scale**2 for loop in loops), sorted(area(loop) for loop in want)):
        report.size('volume: loop', blood, python, 1e-3)
