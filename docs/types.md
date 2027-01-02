# Types

This page gives the types that two or more functions use. The page of each function gives its options.

[All functions](README.md)

## Solid

A solid in the kernel. Functions such as [`cube`](cube.md) make it. It is exact, or it is a mesh. See [`Solid.is_exact`](Solid.is_exact.md).

The value is only a number, so you can copy it. Use it only inside the block `provide` that made it. A function does not change its solid. It gives a new solid.

## Shape

A flat shape in the xy plane. Functions such as [`square`](square.md) make it. It is exact, or it has only polygons. See [`Shape.is_exact`](Shape.is_exact.md).

You can copy it, and use it only inside the block `provide` that made it.

## Edge

An edge of an exact solid. [`Solid.edges`](Solid.edges.md) gives the edges, and [`Solid.fillet`](Solid.fillet.md) and [`Solid.chamfer`](Solid.chamfer.md) use them.

## EdgeEnd

An end of an edge, from [`Edge.ends`](Edge.ends.md).

| Field | Type | Description |
| --- | --- | --- |
| `at` | `(f64, f64, f64)` | The point (mm). |
| `direction` | `(f64, f64, f64)` | The direction of the edge at this point, from the start of the edge to its end. The length is 1. |

## Face

A face of an exact solid. [`Solid.faces`](Solid.faces.md) and [`Solid.faces_at`](Solid.faces_at.md) give the faces, and [`Solid.draft`](Solid.draft.md) uses them. [`Shape.faces`](Shape.faces.md) gives the faces of a flat shape at a place in space.

## FaceForm

The form of a face, from [`Face.form`](Face.form.md).

| Value | Description |
| --- | --- |
| `.Flat { at, direction }` | A flat face. `at` is a point of its plane. `direction` is square to the face, and it points away from the material. |
| `.Cylinder { at, direction, radius }` | A part of a cylinder. `at` is a point of the axis, and `direction` is the direction of the axis. |
| `.Other` | A different form, for example a cone or a ball. |

## Error

The error of each function that can fail.

| Field | Type | Description |
| --- | --- | --- |
| `op` | `str` | The operation that failed, for example `fillet`. |
| `message` | `str` | The cause. |

The pages show an error as `op: message`. To continue after an error, use `catch`:

```rust
let block = badbloodcad.cube(10.0, 10.0, 10.0)?
let soft = try { block.fillet(9.0, block.edges()?)? } catch {
    badbloodcad.Error { .. } => block,
}
```

A function that uses the kernel can also fail for a general cause. Then `op` is the operation, and `message` is one of these:

| Message | Cause |
| --- | --- |
| `Standard_ConstructionError` and other names with `_` | OCCT refused the operation. The message starts with the name of the error in OCCT. |
| `OCCT gave no shape` | OCCT completed the operation, but there is no result. |
| `OCCT stopped the second process` | OCCT failed in the process that has a time limit. |
| `OCCT did not start` | The library could not start OCCT. |
| `the kernel has no solid with this number` | The solid came from a different block `provide`. For a flat shape, the message has the word `shape`. |

## Mesh

The triangles of a solid. [`Solid.mesh`](Solid.mesh.md) gives it, and [`from_mesh`](from_mesh.md) makes a solid from it.

| Field | Type | Description |
| --- | --- | --- |
| `points` | `Vec<f64>` | Three numbers (x, y, z) for each point. |
| `triangles` | `Vec<u64>` | Three point numbers for each triangle. A triangle is counterclockwise, if you look at it from the outside. |

## Bounds

The box that holds a solid or a flat shape (mm). For a flat shape, `z0` and `z1` are 0.

| Field | Type | Description |
| --- | --- | --- |
| `x0`, `y0`, `z0` | `f64` | The smallest x, y, and z. |
| `x1`, `y1`, `z1` | `f64` | The largest x, y, and z. |

## Part

One object of a file with many parts. See [`save_3mf`](save_3mf.md) and [`step_assembly`](step_assembly.md).

| Field | Type | Default | Description |
| --- | --- | --- | --- |
| `name` | `str` | none | The name of the part. |
| `solid` | `Solid` | none | The solid. |
| `color` | `str` | `""` | The color as `#RRGGBB`. An empty text gives no color. |

## Curvature

The result of [`Solid.curvature`](Solid.curvature.md).

| Field | Type | Description |
| --- | --- | --- |
| `mesh` | `Mesh` | The mesh of the solid. |
| `gaussian` | `Vec<f64>` | The Gaussian curvature at each point of the mesh. |
| `mean` | `Vec<f64>` | The mean curvature at each point of the mesh. |

## Grid

The grid of [`level_set`](level_set.md).

| Field | Type | Default | Description |
| --- | --- | --- | --- |
| `edge_length` | `f64` | none | The distance between two points of the grid (mm). A smaller value gives a more accurate surface, but the function is slower. |
| `level` | `f64` | `0.0` | The surface is where the function has this value. |
| `tolerance` | `f64` | `-1.0` | The largest distance of a point from the true surface (mm). A negative value puts each point on a straight line between two values of the grid. This is fast. |

## Curve

A curve in the xy plane. [`curves_shape`](curves_shape.md) makes a shape from a list of curves.

| Value | Description |
| --- | --- |
| `.Line(a, b)` | A straight line from the point `a` to the point `b`. |
| `.Arc(center, radius, start, end)` | A part of a circle. The angles `start` and `end` are in degrees. The arc goes counterclockwise. |
| `.Through(a, b, c)` | The arc from `a` through `b` to `c`. |
| `.Circle(center, radius)` | A full circle. |
| `.Spline(spline)` | A [`Spline`](#spline). |
| `.Smooth(points, tolerance)` | A smooth curve that is not more than `tolerance` (mm) from each point. |
| `.Points(points, closed)` | Many points on a curve. If `closed` is true, the last point joins the first point. See [`fit_polyline`](fit_polyline.md). |

## Spline

A B-spline curve. If it has weights, it is a NURBS curve.

| Field | Type | Default | Description |
| --- | --- | --- | --- |
| `degree` | `u32` | none | The degree of the curve. |
| `knots` | `Vec<f64>` | none | The knots. Give a knot again for each time that the curve has it. The number of knots is the number of points + the degree + 1. |
| `points` | `Vec<(f64, f64)>` | none | The control points. |
| `weights` | `Vec<f64>` | `[]` | One weight for each point, or no weights. |

## ProfilePart

A part of the profile of [`Shape.evolve`](Shape.evolve.md). The profile starts at (0, 0). Each point is (inset, z).

| Value | Description |
| --- | --- |
| `.To(inset, z)` | A straight line to the point. |
| `.Through(a, b)` | An arc through the point `a` to the point `b`. |

## PolyPath

A path that you draw. Call [`PolyPath.move_to`](PolyPath.move_to.md), [`PolyPath.line_to`](PolyPath.line_to.md), [`PolyPath.curve_to`](PolyPath.curve_to.md), and [`PolyPath.close`](PolyPath.close.md). Then give the field [`polygons`](polygons.md) to the function [`polygons`](polygons.md).

| Field | Type | Default | Description |
| --- | --- | --- | --- |
| `segments` | `u32` | `32` | The number of lines for each curve. |
| [`polygons`](polygons.md) | `Vec<Vec<(f64, f64)>>` | `[]` | The closed outlines. |
| `open` | `Vec<(f64, f64)>` | `[]` | The points of the outline that is not closed. |
| `x`, `y` | `f64` | `0.0` | The point where the next line starts. |

## Engraver

The tool and the text of [`Engraver.engrave_shape`](Engraver.engrave_shape.md) and [`Engraver.engrave_polygon`](Engraver.engrave_polygon.md).

| Field | Type | Default | Description |
| --- | --- | --- | --- |
| `move_speed` | `f64` | `300.0` | The speed between two outlines (mm for each minute). |
| `cut_speed` | `f64` | `100.0` | The speed of a cut (mm for each minute). |
| `float_z` | `f64` | `1.0` | The height of the tool between two outlines (mm). |
| `cut_z` | `f64` | `-0.5` | The height of the tool for a cut (mm). Usually it is less than 0. |
| `gcode` | `str` | `"G90\nG21\n"` | The G-code. It starts with absolute positions (G90) in mm (G21). |

## DxfEntity

One entity of a DXF file. [`dxf_with`](dxf_with.md) gives it to your function.

| Field | Type | Description |
| --- | --- | --- |
| `kind` | `str` | The type of the entity, for example `LINE`. |
| `codes` | `Vec<(str, str)>` | The pairs of a group code and a value, in the sequence of the file. |

## DxfSpline

The curve of a SPLINE entity. [`DxfEntity.spline`](DxfEntity.spline.md) gives it, and [`DxfSpline.points_within`](DxfSpline.points_within.md) gives its points.

## SvgNode

One element of an SVG file. The names have no prefix: `href` for `xlink:href`.

| Field | Type | Default | Description |
| --- | --- | --- | --- |
| `name` | `str` | none | The type of the element, for example `path`. |
| `attributes` | `Vec<(str, str)>` | `[]` | The names and the values of the attributes. |
| `children` | `Vec<SvgNode>` | `[]` | The elements inside this element. |

## Expected

The sizes of a mesh boolean, for [`is_off`](is_off.md).

| Field | Type | Description |
| --- | --- | --- |
| `result` | `f64` | The volume or the area of the mesh result. |
| `base` | `f64` | The volume or the area of the first input as a mesh. |

## Op

The operation of a boolean, for [`is_possible`](is_possible.md): `.Add`, `.Cut`, or `.Common`.

## EdgeKind

The type of an edge, for [`Solid.edges`](Solid.edges.md).

| Value | Description |
| --- | --- |
| `.Any` | All the edges. |
| `.Convex` | The material is inside the angle, as at the edges of a block. |
| `.Concave` | The material is outside the angle, as at the bottom of a wall on a plate. |

## EdgeStyle

The form of the edges of [`Shape.extrude_edges`](Shape.extrude_edges.md): `.Round`, or `.Chamfer` for a slope of 45 degrees.

## Join

The form of the corners of [`Shape.offset`](Shape.offset.md).

| Value | Description |
| --- | --- |
| `.Miter` | A sharp corner. |
| `.Round` | A round corner. |
| `.Square` | A flat face at the distance from the corner. The result has only polygons. |

## Fill

The rule that tells which parts are inside, if the outlines of [`polygons`](polygons.md) cross each other. Go from a point to the outside, and count the outlines that you cross: +1 for a counterclockwise outline, and -1 for a clockwise outline.

| Value | The point is inside if |
| --- | --- |
| `.EvenOdd` | the number of outlines is odd. |
| `.NonZero` | the sum is not 0. |
| `.Positive` | the sum is more than 0. |
| `.Negative` | the sum is less than 0. |

## Stitch

The method that joins the points of two outlines in a [`loft`](loft.md) that is a mesh.

| Value | Description |
| --- | --- |
| `.Arc` | Join the points at the same part of the length around. |
| `.Shortest` | Use the shorter of the two possible lines. This is good for outlines with a similar form. |
