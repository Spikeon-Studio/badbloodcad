"""The numbers of Python for the files (DXF, SVG, G-code), the paths, and the text."""
import re
import shutil
import subprocess
from pathlib import Path

import numpy as np
from badcad.dxf import dxf2polygons
from badcad.gcode import Engraver
from badcad.path import radpoly
from badcad.svg import svg2polygons

from badcad import circle, dxf, square, text

HERE = Path(__file__).parent
FONT = HERE.parent / 'out/font.otf'     # the Blood test reads the same font


def copy_font():
    """The font that `text` uses. The repository does not have it."""
    path = subprocess.run(['fc-match', '-f', '%{file}', 'Helvetica'], capture_output=True, text=True, check=True).stdout
    FONT.parent.mkdir(exist_ok=True)
    shutil.copyfile(path, FONT)


def flat(loops):
    return [float(v) for loop in loops for p in loop for v in (p[0], p[1])]


def area(loop):
    x, y = np.asarray(loop, dtype=float).T
    return abs(np.dot(x, np.roll(y, -1)) - np.dot(np.roll(x, -1), y)) / 2


def shape_numbers(shape):
    """The area, the box, and the area of each loop."""
    return [shape.area(), *shape.bounds(), *sorted(area(loop) for loop in shape.to_polygons())]


def gcode_numbers():
    tool = Engraver(cut_speed=80)
    tool.engrave_shape(square(20, 10) - circle(d=4, fn=12).move(10, 5))
    lines = tool.gcode().splitlines()[2:]
    numbers = [[float(v) for v in re.findall(r'-?[\d.]+', line[2:])] for line in lines]
    # the two outlines can start at each of their points
    return [len(lines), *(sum(n[0] for n in numbers), sum(n[3] for n in numbers)), *sorted({n[1] for n in numbers}), *sorted({n[2] for n in numbers})]


def plate():
    return dxf(str(HERE / 'files/plate.dxf'), fn=48)


def picture():
    return svg2polygons((HERE / 'files/picture.svg').read_bytes(), fn=6)


NUMBERS = {
    'dxf_points': lambda: flat(dxf2polygons((HERE / 'files/plate.dxf').read_text(), fn=48)),
    'dxf': lambda: shape_numbers(plate()),
    'svg_points': lambda: flat(picture()),
    'corners': lambda: flat([radpoly([(0, 0, 2), (30, 0, 5), (30, 20, 0), (12, 8, 3), (0, 20, 1)], fn=32)]),
    'gcode': gcode_numbers,
    'text': lambda: shape_numbers(text('Grimoire 42 &@', size=100)),
}
