"""The solids and the shapes of `shapes/sweeps.blood`, made with badcad for Python."""
import math

import numpy as np
from badcad import (circle, conic, cube, curves_shape, cylinder, join_touching, occt, polygons, sphere, square, sweep)
from badcad.badcad import Solid
from reference_meshes import as_solid


def round_rect(x, y, r):
    return square(x - 2 * r, y - 2 * r, center=True).offset(r, join_type='round')


def tube():
    return square(4, 4, center=True) - square(2, 2, center=True)


def hoop(r, n):
    return [(r * math.cos(2 * math.pi * i / n), r * math.sin(2 * math.pi * i / n), 0) for i in range(n)]


def spiral():
    return [(8 * math.cos(0.2 * i), 8 * math.sin(0.2 * i), 0.3 * i) for i in range(50)]


def wave():
    """A closed outline with many points."""
    angles = [2 * math.pi * i / 240 for i in range(240)]
    return [((60 + 12 * math.cos(3 * a) + 4 * math.sin(5 * a)) * math.cos(a),
             (60 + 12 * math.cos(3 * a) + 4 * math.sin(5 * a)) * math.sin(a)) for a in angles]


def ell():
    return square(20, 12) - square(10, 6).move(10, 6)


def quarter(u):
    a = u * math.pi / 2
    return 4 * math.sin(a), 4 - 4 * math.cos(a)


def bent(p):
    return np.column_stack([p[:, 0], p[:, 1] + 0.02 * p[:, 0] ** 2, p[:, 2]])


def slices(s, n):
    """The parts of a solid between n heights."""
    out = []
    for z in np.linspace(0, 6, n + 1)[1:-1]:
        s, low = s.split_by_plane(0, 0, 1, z)
        out.append(low)
    return [*out, s]


def arcs():
    return [('arc', (10, 0), 3, 270, 90), ('line', (0, 3), (10, 3)), ('circle', (0, 0), 1), ('line', (10, -3), (0, -3)),
            ('arc', (0, 0), 3, 90, 270)]


def spline():
    w = math.sqrt(0.5)
    return [('spline', 2, [0, 0, 0, 1, 1, 1], [(4, 0), (4, 4), (0, 4)], [1, w, 1]), ('line', (0, 4), (0, 0)), ('line', (0, 0), (4, 0))]


SOLIDS = {
    'sweep_line': lambda: sweep(tube(), [(1, 0, 0), (1, 5, 0), (1, 9, 0)]),
    'sweep_ring': lambda: as_solid(sweep(square(4, 4, center=True), hoop(10, 72), closed=True)),
    'sweep_spiral': lambda: sweep(circle(r=1.5), spiral()),
    'sweep_turned': lambda: sweep(square(3, 1), [(0, 0, 0), (0, 0, 2)], x_axis=(0, 1, 0)),
    'sweep_twist': lambda: sweep(square(3, 1, center=True), [(0, 0, 0.5 * i) for i in range(41)], twist=180),
    'joined': lambda: join_touching(slices(cube(20, 12, 6) - cylinder(h=8, d=6).move(7, 6, -1), 3)),
    'smooth_wave': lambda: polygons([wave()], smooth=True).extrude(5),
}

# An exact closed sweep of badcad fills the hole of the shape.
MESH_SOLIDS = {
    'sweep_tube': lambda: sweep(tube(), hoop(10, 72), closed=True),
}

EXACT_SOLIDS = {
    'fused': lambda: Solid(occ=occt.fuse_all([cube(5, 5, 5).occ, cube(5, 5, 5).move(x=3, y=2).occ, sphere(r=3).occ])),
    'ball_square': lambda: square(6, 4).ball_sweep(1.5),
    'ball_plate': lambda: round_rect(20, 12, 3).ball_sweep(2),
    'ball_ell': lambda: ell().ball_sweep(1.5),
    'round_plate': lambda: round_rect(20, 12, 3).round_top(2, height=5),
    'round_ell': lambda: ell().round_top(1, height=3),
    'round_walls': lambda: (square(20, 10) - circle(r=3).move(10, 5)).round_top(1, height=4, walls=circle(r=3).move(10, 5)),
    'evolve_in': lambda: round_rect(20, 12, 3).evolve([(1, 2)]),
    'evolve_out': lambda: ell().evolve([(-1, 2)]),
    'evolve_steps': lambda: round_rect(20, 12, 3).evolve([(0, 2), ((0.3, 2.7), (1, 3))]),
    'evolve_round': lambda: circle(r=5).evolve(round_r=1),
    'inset_loft': lambda: round_rect(24, 18, 2).inset_loft(quarter, levels=9),
    'warp_poly': lambda: (cube(20, 4, 4) - cylinder(h=6, d=2).move(10, 2, -1)).warp_poly(bent),
    'warp_round': lambda: (sphere(r=3) + conic(h=6, d1=4, d2=1)).warp_poly(bent),
}

EXACT_SHAPES = {
    'curves': lambda: curves_shape(arcs()),
    'largest_curve': lambda: curves_shape(arcs(), largest=True),
    'spline': lambda: curves_shape(spline()),
    'many_points': lambda: curves_shape([('poly', wave(), True)]),
}


def numbers():
    """The numbers of curves that the search finds, and their lengths."""
    out = []
    for arc in (True, False):
        for points in (wave(), [(5 * math.cos(math.pi * i / 30), 5 * math.sin(math.pi * i / 30)) for i in range(60)]):
            edges = occt.fit_polyline(points, True, arcs=arc)
            out += [len(edges), sum(occt.edge_length(e) for e in edges)]
    return out
