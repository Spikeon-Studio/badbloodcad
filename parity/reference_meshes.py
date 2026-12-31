"""The solids and the shapes of `shapes/meshes.blood`, made with badcad for Python."""
import math

import numpy as np
from badcad import (circle, compose, conic, cube, cylinder, difference, hull, hull2d, hull2d_points, hull_points, intersection,
                    level_set, polygon, sphere, square, threads)
from badcad.badcad import Solid
from badcad.contrib import extrude_edges
from OCP.BRepBuilderAPI import BRepBuilderAPI_MakeSolid
from OCP.TopAbs import TopAbs_ShapeEnum
from OCP.TopoDS import TopoDS


def round_rect(x, y, r):
    return square(x - 2 * r, y - 2 * r, center=True).offset(r, join_type='round')


def block():
    return cube(20, 12, 8) - cylinder(h=10, d=6).move(7, 6, -1)


def gyroid(x, y, z):
    return math.sin(x) * math.cos(y) + math.sin(y) * math.cos(z) + math.sin(z) * math.cos(x)


def bend(p):
    return np.column_stack([p[:, 0], p[:, 1] + 0.02 * p[:, 0] ** 2, p[:, 2]])


def as_solid(s):
    """Some exact functions of badcad give a shell with no solid: a closed `sweep`, and `minkowski_sum` and
    `minkowski_difference` for the result of a boolean."""
    if s.is_exact() and s.occ.ShapeType() == TopAbs_ShapeEnum.TopAbs_SHELL:
        return Solid(occ=BRepBuilderAPI_MakeSolid(TopoDS.Shell(s.occ)).Solid())
    return s


def star(rule):
    return polygon([(9 * math.cos(0.8 * math.pi * i), 9 * math.sin(0.8 * math.pi * i)) for i in range(5)], fill_rule=rule)


BOX = [0, 0, 0, 6, 6, 6]
SOLIDS = {
    'hull': lambda: hull(cube(10, 8, 2), cylinder(h=9, d=5).move(14, 3, 4)),
    'hull_points': lambda: hull_points([(0, 0, 0), (9, 0, 1), (0, 8, 2), (3, 3, 9), (3, 3, 3), (8, 9, 4)]),
    'sum_ball': lambda: as_solid(block().minkowski_sum(sphere(r=1.5, fn=32))),
    'less_ball': lambda: as_solid(block().minkowski_difference(sphere(r=1, fn=32))),
    'sum_block': lambda: block().minkowski_sum(cube(2, 1, 3)),
    'less_block': lambda: block().minkowski_difference(cube(2, 1, 3)),
    'smooth': lambda: cube(6, 5, 4).smooth(n=3, min_sharp_angle=120),
    'trimmed': lambda: block().trim_by_plane(1, 2, 0.5, 7),
    'split_first': lambda: block().split_by_plane(1, 0, -1, 2)[0],
    'split_second': lambda: block().split_by_plane(1, 0, -1, 2)[1],
    'inside': lambda: block().split(sphere(r=9))[0],
    'pruned': lambda: compose([block(), cube(0.05, 0.05, 0.05).move(x=30)]).prune(),
    'warped': lambda: cube(20, 4, 4).as_original().refine_to_length(2).warp_batch(bend),
    'gyroid': lambda: level_set(gyroid, BOX, 0.5),
    'fine_gyroid': lambda: level_set(gyroid, BOX, 0.7, 0.2, 0.001),
    'extrude_to': lambda: circle(r=5, fn=24).extrude_to(square(6, 4, center=True).move(x=1), 7),
    'difference': lambda: difference(block(), cube(4, 4, 4), sphere(r=3).move(x=20)),
    'intersection': lambda: intersection(block(), sphere(r=9), cube(9, 5, 9)),
}

MESH_SOLIDS = {
    'thread': threads,
    'fine_thread': lambda: threads(d=20, h=12, pitch=3, depth_ratio=0.5, trap_scale=1.6, starts=2, fn=48, pitch_fn=16, lefty=True),
    'outer_post': lambda: cylinder(h=4, d=10, fn=12, outer=True),
    'outer_cone': lambda: conic(h=4, d1=10, d2=6, fn=12, outer=True),
    'round_edges': lambda: extrude_edges(round_rect(20, 12, 3), 6, 1, fn=16),
    'sloped_edges': lambda: extrude_edges(round_rect(20, 12, 3), 6, 1, style='chamfer', fn=16),
    'one_end': lambda: extrude_edges(square(20, 12), 6, 2, bottom=False, fn=16),
}

SHAPES = {
    'section': lambda: block().section(),
    'sloped_section': lambda: block().section(normal=(1, 2, 3), origin=(8, 6, 4)),
    'turned_section': lambda: block().section(normal=(1, 0.1, 0), origin=(6, 6, 4), x_axis=(0, 1, 1)),
    'hull2d': lambda: hull2d(square(4, 4), circle(r=3).move(12, 1)),
    'hull2d_points': lambda: hull2d_points([(0, 0), (5, 1), (3, 2), (6, 7), (1, 5)]),
    'square_offset': lambda: polygon([(0, 0), (10, 0), (3, 8)]).offset(1.5, join_type='square'),
    'flat_refined': lambda: round_rect(20, 10, 2).refine_to_length(0.7),
    'flat_warped': lambda: square(20, 4).refine_to_length(1).warp(lambda p: (p[0], p[1] + 0.05 * p[0] ** 2)),
    'flat_difference': lambda: difference(square(20, 10), circle(r=3), circle(r=2).move(10, 5)),
    'flat_intersection': lambda: intersection(square(20, 10), circle(r=9), circle(r=9).move(5)),
}

MESH_SHAPES = {
    'star_odd': lambda: star('even_odd'),
    'star_full': lambda: star('non_zero'),
    'star_positive': lambda: star('positive'),
    'star_negative': lambda: star('negative'),
    'outer_circle': lambda: circle(d=10, fn=12, outer=True),
    'flat_simple': lambda: circle(r=5, fn=200).simplify(0.05),
    'long_miter': lambda: polygon([(0, 0), (10, 0), (1, 3)]).offset(1, miter_limit=8),
}


def numbers():
    a = block()
    far = sphere(r=3).move(30, 20, 4)
    ball = sphere(r=2, fn=32).calculate_curvature(0, 1)
    values = np.asarray(ball.manifold.to_mesh64().vert_properties)[:, 3:5].mean(axis=0)
    frame = square(9, 9) - square(2, 2).move(3, 3)
    return [a.surface_area(), a.min_gap(far), a.min_gap(a.move(z=9.5)), a.min_gap(far, 2), a.genus(),
            *(float(a.contains((4 * x - 1.3, 5.7, 3 * z + 0.7))) for x in range(6) for z in range(3)),
            *values, frame.num_contour(), frame.num_vert()]
