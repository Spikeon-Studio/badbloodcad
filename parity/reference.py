"""The shapes of the folder `shapes`, made with badcad for Python and, where possible, with the code of part-grimoire.

The keys of SOLIDS and SHAPES are the names in the Blood tests.
Use: python reference.py    Write the numbers of all the shapes to `python.json`. The Blood tests read that file.
"""
import importlib.util
import json
import math
import sys
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

import partgrimoire
import reference_files as files
import reference_meshes as meshes
import reference_sweeps as sweeps
from badcad import circle, compose, conic, cube, cylinder, loft, occt, polygon, ruled_loft, set_engine, sphere, square, union
from badcad.badcad import Solid
from partgrimoire import extrusions, fasteners, features, hardware, shell

EXAMPLES = Path(partgrimoire.__file__).parents[2] / 'examples'


def example(folder, name):
    sys.path.insert(0, str(EXAMPLES / folder))
    try:
        spec = importlib.util.spec_from_file_location(name, EXAMPLES / folder / f'{name}.py')
        module = importlib.util.module_from_spec(spec)
        spec.loader.exec_module(module)
        return module
    finally:
        sys.path.pop(0)


def demo():
    return example('demo', 'demo')


def clip():
    return example('cable-clip', 'clip')


def rounded(x, y, h, r):
    return square(x - 2 * r, y - 2 * r, center=True).offset(r, join_type='round').extrude(h)


def tray():
    return (rounded(40, 40, 15, 4) & cube(50, 50, 12, center=True).move(z=6)) - rounded(22, 22, 10, 3).move(z=3)


def tilted_cut():
    return fasteners.install('M4', at=(5, -3, 8), direction=(-1, -2, -2), length=16, recess=0.5, head='countersunk',
                             end=fasteners.HeatSetInsert(grip=4.0)).cut()


def case():
    plan = polygon([(0, 0), (90, 0), (110, 30), (90, 60), (40, 70), (0, 50)])
    return shell.Shell(plan, 30.0, wall=5.0, skin=2.0, trim=square(20, 25).move(55, 45), round=4.0,
                       cover=shell.Cover(), bosses=[(9, 9), (80, 12), (45, 58)])


def wave(d):
    pts = []
    for i in range(240):
        a = 2 * math.pi * i / 240
        r = 60 + 12 * math.cos(3 * a) + 4 * math.sin(5 * a)
        pts.append((r * math.cos(a), r * math.sin(a)))
    return polygon(pts).offset(d, 'round')


def stack():
    a = cube(30, 20, 5)
    return union([a, a.move(z=5), a.move(x=10, z=10)])


def island():
    ring = square(40, 40, center=True) - square(30, 30, center=True)
    return ring + (circle(r=6) - circle(r=4)) + circle(r=2)


def two_bodies():
    return compose([sphere(r=8), cube(10, 10, 10).move(x=12)])


def bridge():
    a = square(20, 20)
    return a + a.move(x=40) + square(30, 4).move(15, 8)


def post(h, d):
    return cylinder(h=h, d=d, center=True)


def cone():
    return conic(h=10, d1=10, d2=5, center=True)


def bracket():
    return cube(30, 20, 8) - cylinder(h=10, d=6).move(8, 10, -1)


def at_height(s, z):
    return [e for e in s.edges() if all(abs(p[2] - z) < 0.01 for p in e.points())]


def named_post():
    return cube(30, 20, 4).tag('plate') + cylinder(h=12, d=8).tag('post').move(15, 10, 3)


def round_foot():
    s = named_post()
    return s.fillet(2, s.edges(between=('plate', 'post'), kind='concave'))


def round_rect(x, y, r):
    return square(x - 2 * r, y - 2 * r, center=True).offset(r, join_type='round')


def ring(n, r):
    return [(r * math.cos(2 * math.pi * i / n), r * math.sin(2 * math.pi * i / n)) for i in range(n)]


def loft_faces(shapes, heights, **options):
    return Solid(None, occ=occt.loft_faces([s.occ for s in shapes], heights, **options))


def edge_numbers():
    s = named_post()
    foot = s.edges(between=('plate', 'post'))
    return [*sorted(e.length for e in s.edges()), len(foot[0].points()), len(foot[0].points(0.01)),
            *(len(s.edges(kind=k)) for k in (None, 'convex', 'concave'))]


SOLIDS = {
    'demo_base': lambda: demo().base(),
    'demo_cap': lambda: demo().cap(),
    'clip_base': lambda: clip().base(),
    'clip_latch': lambda: clip().latch(6.0),
    'rounded': lambda: rounded(40, 40, 15, 4),
    'tray': tray,
    'screw': lambda: hardware.screw(3, 10),
    'bolt': lambda: hardware.bolt(5, 20),
    'nut': lambda: hardware.nut(3),
    'insert': lambda: hardware.insert(4.6, 5.7),
    'strap_button': hardware.strap_button,
    'jack': hardware.jack,
    'washer': lambda: fasteners.washer('M3'),
    'socket_screw': lambda: fasteners.screw('M3', 10),
    'countersunk_screw': lambda: fasteners.screw('M4', 12, head='countersunk', bit='phillips'),
    'button_screw': lambda: fasteners.screw('M5', 16, head='button', bit='security_torx'),
    'heat_set_insert': lambda: fasteners.heat_set_insert('M3'),
    'tilted_cut': tilted_cut,
    'magnet_hole': lambda: fasteners._press_fit_hole(6.0, 3.0, (1, 0, 0)),
    'knockout': lambda: features.knockout((10, 20, 30), (0, -1, 0), 12.0, 3.0),
    'panel_hole': lambda: features.panel_hole((168, -100, 25), (0.6, -0.8, 0), 9.7, 7.0, 15.0, 0.5),
    'rail': lambda: extrusions.extrusion(50),
    'nut_slide_in': lambda: extrusions.t_nut('slide_in', 'M5'),
    'nut_drop_in': lambda: extrusions.t_nut('drop_in', 'M4'),
    'nut_rock_in': lambda: extrusions.t_nut('rock_in', 'M3'),
    'shell': lambda: case().solid(),
    'shell_cover': lambda: case().cover_plate(),
    'lug_room': lambda: shell._lug(0.0, 3.0, 0.2),
    'wave_shell': lambda: shell.slab(wave(0), 0, 50) - shell.slab(wave(-7), -1, 47),
    'stack': stack,
    'island_solid': lambda: island().extrude(8),
    'two_bodies': two_bodies,
    'sphere_cut': lambda: (cube(30, 16, 16, center=True) & sphere(r=14)) - two_bodies(),
    'near_union': lambda: cube(10, 10, 10, center=True) + cone().move(-0.0001, 5.003, 0.0015),
    'near_cut': lambda: post(10, 10) - post(10, 10).rotate(0.0001, 0, 0).move(4.999999, -5, 0),
    'near_block': lambda: post(10, 10) - cube(10, 10, 10, center=True).rotate(0, 0.001, 0).move(-5.003, -0.001, -4.99999),
    'near_common': lambda: cone() & post(10, 10).rotate(90.0001, 0, 0.0001).move(-1e-7, -4.997, 5.0000001),
    'near_mesh': lambda: post(10, 20) + post(10, 10).rotate(0, 0, 0.0001).move(-4.99999, 0.003, -4.99999),
    'mesh_only': lambda: hardware.jack().project().extrude(4) - cylinder(h=6, d=3).move(z=-1),
    'slope': lambda: cylinder(h=10, d=6).transform([[1, 0, 0.5, 2], [0, 1, -0.25, 1], [0, 0, 1, 0]]),
    'scaled': lambda: bracket().scale(0.5, 2, 1.5),
    'mirrored': lambda: bracket().mirror(1, 2, 0.5),
    'turned_about': lambda: bracket().rotate(10, 20, 30, origin=(30, 20, 8)),
    'aligned': lambda: bracket().align(xmax=5, y=0, zmin=-2),
    'taper': lambda: square(20, 10).extrude(12, scale_top=(0.5, 0.8), center=True),
    'twist': lambda: round_rect(20, 10, 2).extrude(15, fn=29, twist=60),
    'loft': lambda: loft([square(20, 20, center=True), square(12, 16, center=True), square(16, 8, center=True)], [0, 5, 12]),
}

# The solids that only the exact kernel can make.
EXACT_SOLIDS = {
    'top_fillet': lambda: (lambda s: s.fillet(2, at_height(s, 8)))(bracket()),
    'bottom_chamfer': lambda: (lambda s: s.chamfer(1.5, at_height(s, 0)))(bracket()),
    'all_fillet': lambda: (lambda s: s.fillet(1, s.edges()))(bracket()),
    'round_foot': round_foot,
    'ruled_loft': lambda: ruled_loft([ring(24, 10), ring(24, 6), ring(24, 8)], [0, 5, 12]),
    'ruled_faces': lambda: loft_faces([round_rect(30, 20, 2), round_rect(26, 16, 3)], [0, 6], ruled=True),
    'smooth_faces': lambda: loft_faces([round_rect(30, 20, 4), round_rect(20, 14, 3), round_rect(30, 20, 4)], [0, 6, 12]),
    'lost_corners': lambda: loft_faces([round_rect(30, 20, 2), round_rect(30, 20, 2).offset(-2, 'round')], [0, 2], ruled=True),
}

SHAPES = {
    'rail_profile': extrusions.profile,
    'pocket': lambda: case().pocket(),
    'island': island,
    'split': lambda: bridge().offset(-3),
    'vanished': lambda: bridge().offset(-11),
    'tray_slice': lambda: tray().slice(6),
    'jack_view': lambda: hardware.jack().project(),
    'flat_slope': lambda: round_rect(20, 10, 2).transform([[1, 0.5, 3], [0, 1, -1]]),
    'flat_scaled': lambda: round_rect(20, 10, 2).scale(0.5, 3),
    'flat_mirrored': lambda: round_rect(20, 10, 2).move(20, 5).mirror(1, 2),
    'flat_turned': lambda: round_rect(20, 10, 2).rotate(30, origin=(10, 5)),
    'flat_aligned': lambda: round_rect(20, 10, 2).align(xmin=1, ymax=-1),
}

SOLIDS |= meshes.SOLIDS | sweeps.SOLIDS
SHAPES |= meshes.SHAPES
EXACT_SOLIDS |= sweeps.EXACT_SOLIDS
EXACT_SHAPES = sweeps.EXACT_SHAPES
# The solids and the shapes that badcad makes correctly only in the mesh kernel.
MESH_SOLIDS = meshes.MESH_SOLIDS | sweeps.MESH_SOLIDS
MESH_SHAPES = meshes.MESH_SHAPES

# Lists of numbers, for functions that do not give a shape.
NUMBERS = {
    'mesh': meshes.numbers,
} | files.NUMBERS
EXACT_NUMBERS = {
    'edges': edge_numbers,
    'fits': sweeps.numbers,
}

PARTS = [
    ('base', SOLIDS['demo_base'], '#c9a54a'),
    ('cap <2> & "top"', SOLIDS['demo_cap'], '#3A3D42'),
    ('Schraube für ø3', lambda: hardware.screw(3, 10).move(15, 15, 15), None),
]

# The pictures of the function `png`: the name of the file, the solid, and the options of badcad.
PICTURES = [
    ('base', SOLIDS['demo_base'], {}),
    ('clip', SOLIDS['clip_base'], {'elev': 50, 'azim': 30, 'color': '#c9a54a', 'size': 600}),
]

NO_AREA = 1e-6       # mm2: Manifold leaves smaller loops in a view, and they are not a part of the shape


def signed_area(loop):
    return sum(x0 * y1 - x1 * y0 for (x0, y0), (x1, y1) in zip(loop, [*loop[1:], loop[0]], strict=True)) / 2


def rounded_numbers(values):
    return [float(f'{v:.12g}') for v in values]


def row(shape, flat):
    """The numbers of one shape, with the names of the struct `Row` in `python.blood`."""
    empty = shape.is_empty()
    view = shape if flat else shape.project()
    if empty:
        box = []
    elif flat:
        x0, y0, x1, y1 = shape.bounds()
        box = [x0, y0, 0, x1, y1, 0]
    else:
        box = shape.bounding_box()
    loops = [signed_area([tuple(map(float, p)) for p in loop]) for loop in view.to_polygons()]
    volume, area = rounded_numbers([0 if flat else shape.volume(), view.area()])
    return {'exact': bool(shape.is_exact()), 'empty': bool(empty), 'bodies': len(shape.decompose()), 'volume': volume, 'area': area,
            'box': rounded_numbers(box), 'loops': rounded_numbers(sorted(a for a in loops if abs(a) > NO_AREA))}


def rows(engine):
    set_engine(engine)
    exact = engine == 'occt'
    solids, shapes, numbers = ((SOLIDS | EXACT_SOLIDS, SHAPES | EXACT_SHAPES, NUMBERS | EXACT_NUMBERS) if exact else
                               (SOLIDS | MESH_SOLIDS, SHAPES | MESH_SHAPES, NUMBERS))
    return ({name: row(make(), flat) for flat, group in ((False, solids), (True, shapes)) for name, make in group.items()},
            {name: rounded_numbers(make()) for name, make in numbers.items()})


def main():
    files.copy_font()
    with ProcessPoolExecutor(2) as pool:
        exact, mesh = pool.map(rows, ('occt', 'manifold'))
    lines = [f'"{kernel}": {{\n' + ',\n'.join(f'  "{k}": {json.dumps(v)}' for k, v in table.items()) + '\n}'
             for kernel, table in (('exact', exact[0]), ('mesh', mesh[0]), ('exact_numbers', exact[1]), ('mesh_numbers', mesh[1]))]
    (Path(__file__).parent / 'python.json').write_text('{' + ', '.join(lines) + '}\n')


if __name__ == '__main__':
    main()
