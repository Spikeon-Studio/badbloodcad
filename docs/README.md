# Functions of badbloodcad

This folder has one page for each public function. Each page has the signature, the parameters, the result, the errors, and an example. The page [Types](types.md) gives the types that the functions use.

## How to use a function

Put the name of the library before a function or a type: `badbloodcad.cube(10.0, 10.0, 5.0)?`. A function with the name [`Solid.cut`](Solid.cut.md) is a method, so you write `body.cut(hole)?`.

- **Units:** a length is in mm, and an angle is in degrees.
- **Options:** give an option as a named argument, for example `center: true`. If you do not give it, the function uses the default value.
- **Errors:** most functions can fail with an [`Error`](types.md#error). Put `?` after the call to give the error to the caller.
- **Values:** a function does not change its solid or its shape. It gives a new one.

## The two kernels

The kernel makes the shapes. A program selects it with `provide`:

```rust
provide { badbloodcad.Kernel.Exact } {
    let post = badbloodcad.cylinder(h: 20.0, d: 8.0)?
    std.sys.Fs.write("post.step", post.step()?)?
}
```

- `Kernel.Exact` uses OpenCascade (OCCT). The first shapes are exact: a cylinder has a true round side. You can write a STEP file, and you can select edges.
- `Kernel.Mesh` uses Manifold. The first shapes have only triangles and polygons. It is faster, but it has no STEP files and no edges.

An exact solid can become a mesh. This occurs if a function makes only a mesh, or if OCCT gives no correct result. [`Solid.is_exact`](Solid.is_exact.md) tells you which type you have. The section "Kernels" of a page tells how the two kernels are different for that function.

## Functions

### First solids

| Function | Description |
| --- | --- |
| [`cube`](cube.md) | Make a block. |
| [`cylinder`](cylinder.md) | Make a cylinder around the z axis. |
| [`conic`](conic.md) | Make a cone, or a cone with a flat top, around the z axis. |
| [`sphere`](sphere.md) | Make a ball with its center at (0, 0, 0). |
| [`threads`](threads.md) | Make a post with a thread, for example for a bolt or for the thread in a nut. |
| [`level_set`](level_set.md) | Make a solid from a function of a point. |
| [`hull`](hull.md) | Make the smallest convex solid that holds all the solids. |
| [`hull_points`](hull_points.md) | Make the smallest convex solid that holds all the points. |
| [`empty`](empty.md) | Make a solid with no volume. |

### Solids from flat shapes

| Function | Description |
| --- | --- |
| [`Shape.extrude`](Shape.extrude.md) | Extrude a flat shape up from z = 0 to the height `h`. |
| [`Shape.extrude_twisted`](Shape.extrude_twisted.md) | Extrude a flat shape that turns while it goes up, and keep the solid exact. |
| [`Shape.extrude_to`](Shape.extrude_to.md) | Extrude a flat shape to a different flat shape at the height `h`. |
| [`Shape.extrude_edges`](Shape.extrude_edges.md) | Extrude a flat shape, and make the edges at the top and at the bottom round or sloped. |
| [`Shape.revolve`](Shape.revolve.md) | Revolve a flat shape about the y axis. |
| [`Shape.round_top`](Shape.round_top.md) | Extrude a flat shape up from z = 0, and make its top edges round. |
| [`Shape.round_top_variable`](Shape.round_top_variable.md) | Extrude a flat shape, and make its top edges round with a radius that changes. |
| [`Shape.inset_loft`](Shape.inset_loft.md) | Make a solid whose section becomes smaller by a function of the height. |
| [`Shape.evolve`](Shape.evolve.md) | Move a profile around the outline of a flat shape, and make the solid that the profile closes. |
| [`Shape.ball_sweep`](Shape.ball_sweep.md) | Make the space that the upper half of a ball fills when its center moves on a flat shape. |
| [`loft`](loft.md) | Make one solid through many flat shapes at different heights. |
| [`ruled_loft`](ruled_loft.md) | Make an exact solid through polygons that have the same number of points. |
| [`loft_faces`](loft_faces.md) | Make an exact solid through the true curves of flat shapes. |
| [`sweep`](sweep.md) | Move a flat shape along a path, and make the solid that it fills. |
| [`Face.extrude`](Face.extrude.md) | Move a face along a vector, and make the solid that it fills. |
| [`Face.extrude_along_arc`](Face.extrude_along_arc.md) | Move a face along an arc with no turn, and make the solid that it fills. |

### Join, cut, and divide solids

| Function | Description |
| --- | --- |
| [`Solid.add`](Solid.add.md) | Join two solids. |
| [`Solid.cut`](Solid.cut.md) | Remove one solid from a different solid. |
| [`Solid.common`](Solid.common.md) | Get the part that two solids have in common. |
| [`union`](union.md) | Join many solids. |
| [`difference`](difference.md) | Remove many solids from one solid. |
| [`intersection`](intersection.md) | Get the part that many solids have in common. |
| [`compose`](compose.md) | Put many solids into one solid, with no boolean. |
| [`join_touching`](join_touching.md) | Join solids that touch only on full faces. |
| [`fuse_all`](fuse_all.md) | Join exact solids one after the other, with a check of each step. |
| [`Solid.split`](Solid.split.md) | Divide a solid with a different solid. |
| [`Solid.split_by_plane`](Solid.split_by_plane.md) | Divide a solid with a plane. |
| [`Solid.split_by_faces`](Solid.split_by_faces.md) | Divide a solid with faces. |
| [`Solid.trim_by_plane`](Solid.trim_by_plane.md) | Keep the part of a solid that is on one side of a plane. |
| [`Solid.minkowski_sum`](Solid.minkowski_sum.md) | Make a solid larger by the form of a different solid. |
| [`Solid.minkowski_difference`](Solid.minkowski_difference.md) | Make a solid smaller by the form of a different solid. |

### Move and change solids

| Function | Description |
| --- | --- |
| [`Solid.translate`](Solid.translate.md) | Move a solid. |
| [`Solid.rotate`](Solid.rotate.md) | Rotate a solid about the world axes. |
| [`Solid.scale`](Solid.scale.md) | Change the size of a solid, with one factor for each axis. |
| [`Solid.mirror`](Solid.mirror.md) | Mirror a solid through a plane that goes through (0, 0, 0). |
| [`Solid.transform`](Solid.transform.md) | Apply a matrix to a solid. |
| [`Solid.align`](Solid.align.md) | Move a solid, so that a side or the middle of its box is at a given position. |
| [`Solid.orient`](Solid.orient.md) | Turn and move a solid, so that its +z axis points along a direction. |
| [`Solid.warp`](Solid.warp.md) | Move each point of the mesh of a solid with a function. |
| [`Solid.warp_poly`](Solid.warp_poly.md) | Move each point of a solid with a polynomial function, and keep the solid exact. |

### Edges

| Function | Description |
| --- | --- |
| [`Solid.edges`](Solid.edges.md) | Find the edges of an exact solid. |
| [`Solid.tag`](Solid.tag.md) | Give a name to all the faces of an exact solid. |
| [`Solid.fillet`](Solid.fillet.md) | Make edges of an exact solid round. |
| [`Solid.chamfer`](Solid.chamfer.md) | Cut edges of an exact solid at 45 degrees. |
| [`Edge.length`](Edge.length.md) | Get the length of an edge. |
| [`Edge.points`](Edge.points.md) | Get points along an edge, from its start to its end. |
| [`Edge.ends`](Edge.ends.md) | Get the two ends of an edge, with the direction of the edge at each end. |

### Faces

| Function | Description |
| --- | --- |
| [`Solid.faces`](Solid.faces.md) | Get the faces of an exact solid. |
| [`Shape.faces`](Shape.faces.md) | Get the faces of a flat shape at a place in space. |
| [`Solid.faces_at`](Solid.faces_at.md) | Get the two faces that meet at an edge. |
| [`Face.form`](Face.form.md) | Get the form of a face: flat, a cylinder, or a different form. |
| [`Face.normal`](Face.normal.md) | Get the direction that is square to a face at a point. |
| [`Solid.draft`](Solid.draft.md) | Lean faces of an exact solid by an angle. |

### Flat shapes from solids

| Function | Description |
| --- | --- |
| [`Solid.section`](Solid.section.md) | Cut a solid with a plane, and get the flat shape of the cut. |
| [`Solid.slice`](Solid.slice.md) | Cut a solid at a height, and get the flat shape of the cut. |
| [`Solid.project`](Solid.project.md) | Get the outline of a solid, as you see it from +z. |

### Measure solids

| Function | Description |
| --- | --- |
| [`Solid.volume`](Solid.volume.md) | Get the volume of a solid. |
| [`Solid.surface_area`](Solid.surface_area.md) | Get the area of the surface of a solid. |
| [`Solid.bounds`](Solid.bounds.md) | Get the box that holds a solid. |
| [`Solid.is_empty`](Solid.is_empty.md) | Find if a solid has no volume. |
| [`Solid.is_exact`](Solid.is_exact.md) | Find if a solid has exact surfaces. |
| [`Solid.decompose`](Solid.decompose.md) | Divide a solid into its bodies. |
| [`Solid.contains`](Solid.contains.md) | Find if a point is inside a solid. |
| [`Solid.min_gap`](Solid.min_gap.md) | Get the smallest distance between two solids. |
| [`Solid.num_vert`](Solid.num_vert.md) | Get the number of points in the mesh of a solid. |
| [`Solid.num_edge`](Solid.num_edge.md) | Get the number of edges in the mesh of a solid. |
| [`Solid.num_tri`](Solid.num_tri.md) | Get the number of triangles in the mesh of a solid. |
| [`Solid.genus`](Solid.genus.md) | Get the number of holes that go through a solid. |
| [`Solid.original_id`](Solid.original_id.md) | Get the number that the kernel gave to an original solid. |
| [`Solid.precision`](Solid.precision.md) | Get the tolerance of the mesh of a solid. |
| [`Solid.curvature`](Solid.curvature.md) | Get the curvature at each point of the mesh of a solid. |

### Change the mesh of a solid

| Function | Description |
| --- | --- |
| [`Solid.mesh`](Solid.mesh.md) | Get the triangles of a solid. |
| [`from_mesh`](from_mesh.md) | Make a solid from triangles. |
| [`Solid.as_original`](Solid.as_original.md) | Make a new original mesh from a solid. |
| [`Solid.refine`](Solid.refine.md) | Divide each edge of a mesh into equal parts. |
| [`Solid.refine_edges`](Solid.refine_edges.md) | Divide the edges of a mesh that are longer than a length. |
| [`Solid.refine_to_length`](Solid.refine_to_length.md) | Divide the longest edge of each triangle of a mesh, until no edge is longer than a length. |
| [`Solid.simplify`](Solid.simplify.md) | Remove the points of a mesh that are not necessary for its form. |
| [`Solid.smooth`](Solid.smooth.md) | Make the surface of a mesh smooth. |
| [`Solid.prune`](Solid.prune.md) | Remove the small bodies of a solid. |

### First flat shapes

| Function | Description |
| --- | --- |
| [`square`](square.md) | Make a rectangle in the xy plane. |
| [`circle`](circle.md) | Make a circle with its center at (0, 0). |
| [`polygon`](polygon.md) | Make a flat shape from the points of one outline. |
| [`polygons`](polygons.md) | Make a flat shape from many outlines. |
| [`curves_shape`](curves_shape.md) | Make an exact flat shape from lines, arcs, circles, and splines. |
| [`text`](text.md) | Make a flat shape from a text in one line. |
| [`hull2d`](hull2d.md) | Make the smallest convex flat shape that holds all the shapes. |
| [`hull2d_points`](hull2d_points.md) | Make the smallest convex flat shape that holds all the points. |
| [`empty_shape`](empty_shape.md) | Make a flat shape with no area. |

### Join and cut flat shapes

| Function | Description |
| --- | --- |
| [`Shape.add`](Shape.add.md) | Join two flat shapes. |
| [`Shape.cut`](Shape.cut.md) | Remove one flat shape from a different flat shape. |
| [`Shape.common`](Shape.common.md) | Get the part that two flat shapes have in common. |
| [`union_shapes`](union_shapes.md) | Join many flat shapes. |
| [`difference_shapes`](difference_shapes.md) | Remove many flat shapes from one flat shape. |
| [`intersection_shapes`](intersection_shapes.md) | Get the part that many flat shapes have in common. |

### Move and change flat shapes

| Function | Description |
| --- | --- |
| [`Shape.translate`](Shape.translate.md) | Move a flat shape. |
| [`Shape.rotate`](Shape.rotate.md) | Rotate a flat shape counterclockwise about a point. |
| [`Shape.scale`](Shape.scale.md) | Change the size of a flat shape, with one factor for each axis. |
| [`Shape.mirror`](Shape.mirror.md) | Mirror a flat shape through a line that goes through (0, 0). |
| [`Shape.transform`](Shape.transform.md) | Apply a matrix to a flat shape. |
| [`Shape.align`](Shape.align.md) | Move a flat shape, so that a side or the middle of its box is at a given position. |
| [`Shape.offset`](Shape.offset.md) | Make a flat shape larger or smaller by a constant distance. |
| [`Shape.warp`](Shape.warp.md) | Move each point of the polygons of a flat shape with a function. |
| [`Shape.refine_to_length`](Shape.refine_to_length.md) | Divide the lines of a flat shape that are longer than a length into equal parts. |
| [`Shape.simplify`](Shape.simplify.md) | Remove the points of a flat shape that are not necessary for its form. |

### Measure flat shapes

| Function | Description |
| --- | --- |
| [`Shape.area`](Shape.area.md) | Get the area of a flat shape. |
| [`Shape.bounds`](Shape.bounds.md) | Get the box that holds a flat shape. |
| [`Shape.is_empty`](Shape.is_empty.md) | Find if a flat shape has no area. |
| [`Shape.is_exact`](Shape.is_exact.md) | Find if a flat shape has exact curves. |
| [`Shape.decompose`](Shape.decompose.md) | Divide a flat shape into its parts. |
| [`Shape.to_polygons`](Shape.to_polygons.md) | Get the outlines and the holes of a flat shape as polygons. |
| [`Shape.num_contour`](Shape.num_contour.md) | Get the number of outlines and holes of a flat shape. |
| [`Shape.num_vert`](Shape.num_vert.md) | Get the number of points in the polygons of a flat shape. |

### Points, curves, and paths

| Function | Description |
| --- | --- |
| [`round_corners`](round_corners.md) | Make the corners of an outline round. |
| [`fit_polyline`](fit_polyline.md) | Change points on a smooth curve into arcs and lines. |
| [`fit_splines`](fit_splines.md) | Change points on a smooth curve into splines and lines. |
| [`hull_loop`](hull_loop.md) | Get the corner points of the smallest convex outline that holds all the points. |
| [`signed_area`](signed_area.md) | Get the area of an outline, with a sign for its direction. |
| [`turn_loops`](turn_loops.md) | Turn the outline of a face counterclockwise, and its holes clockwise. |
| [`faces_of`](faces_of.md) | Find which outlines are the holes of other outlines. |
| [`PolyPath.move_to`](PolyPath.move_to.md) | Start the next outline of a path at a point. |
| [`PolyPath.line_to`](PolyPath.line_to.md) | Add a straight line to a path. |
| [`PolyPath.curve_to`](PolyPath.curve_to.md) | Add a Bezier curve to a path. |
| [`PolyPath.close`](PolyPath.close.md) | Join the last point of the open outline with its first point. |

### Triangles

| Function | Description |
| --- | --- |
| [`Mesh.triangle_count`](Mesh.triangle_count.md) | Get the number of triangles in a mesh. |
| [`Mesh.volume`](Mesh.volume.md) | Get the volume that the triangles of a mesh close. |
| [`Mesh.corner`](Mesh.corner.md) | Get the position of one corner of a triangle. |
| [`Mesh.normals`](Mesh.normals.md) | Get the direction to the outside for each triangle of a mesh. |
| [`Mesh.smooth_normals`](Mesh.smooth_normals.md) | Get a direction for each corner of each triangle, for a picture of a smooth surface. |
| [`Mesh.is_closed`](Mesh.is_closed.md) | Find if a mesh has no hole. |
| [`Mesh.tidy`](Mesh.tidy.md) | Join the points of a mesh that are at the same position, and remove the triangles with no area or no volume. |

### Write files

| Function | Description |
| --- | --- |
| [`Solid.stl`](Solid.stl.md) | Get the binary STL file of a solid. |
| [`stl_bytes`](stl_bytes.md) | Get the binary STL file of a mesh. |
| [`Solid.step`](Solid.step.md) | Get the STEP file of an exact solid. |
| [`step_assembly`](step_assembly.md) | Get the STEP file of an assembly with many parts. |
| [`save_3mf`](save_3mf.md) | Get a 3MF file with one object for each part. |
| [`Solid.png`](Solid.png.md) | Get a picture of a solid on a white background. |
| [`png_file`](png_file.md) | Get a PNG file from the colors of its pixels. |
| [`Shape.svg`](Shape.svg.md) | Get an SVG file of a flat shape, in black on a white background. |
| [`Engraver.engrave_shape`](Engraver.engrave_shape.md) | Add the G-code that engraves each outline of a flat shape. |
| [`Engraver.engrave_polygon`](Engraver.engrave_polygon.md) | Add the G-code that engraves one outline. |

### Read files

| Function | Description |
| --- | --- |
| [`read_step`](read_step.md) | Make a solid from a STEP file. |
| [`load_stl`](load_stl.md) | Make a solid from a binary STL file. |
| [`read_stl`](read_stl.md) | Read the triangles of a binary STL file. |
| [`dxf`](dxf.md) | Make a flat shape from a DXF file. |
| [`dxf_with`](dxf_with.md) | Make a flat shape from a DXF file, with your own function for the entities that `dxf` does not read. |
| [`dxf_polygons`](dxf_polygons.md) | Read the outlines of a DXF file as points. |
| [`DxfEntity.get`](DxfEntity.get.md) | Get the text of a group code of a DXF entity. |
| [`DxfEntity.number`](DxfEntity.number.md) | Get the number of a group code of a DXF entity. |
| [`DxfEntity.numbers`](DxfEntity.numbers.md) | Get all the numbers of a group code of a DXF entity. |
| [`DxfEntity.point`](DxfEntity.point.md) | Get a point from two group codes of a DXF entity. |
| [`DxfEntity.is_closed`](DxfEntity.is_closed.md) | Find if a DXF entity is a closed curve. |
| [`DxfEntity.spline`](DxfEntity.spline.md) | Get the curve of a SPLINE entity. |
| [`DxfSpline.points_within`](DxfSpline.points_within.md) | Get points on a spline of a DXF file. |
| [`svg_polygons`](svg_polygons.md) | Read the outlines of an SVG file as points. |
| [`SvgNode.get`](SvgNode.get.md) | Get an attribute of an SVG element. |
| [`SvgNode.with_id`](SvgNode.with_id.md) | Find an SVG element by its `id`. |
| [`SvgNode.is_hidden`](SvgNode.is_hidden.md) | Find if an SVG element is hidden. |

### Tolerance, colors, and checks

| Function | Description |
| --- | --- |
| [`set_tolerance`](set_tolerance.md) | Change the tolerances of the kernel. |
| [`checked_color`](checked_color.md) | Examine a color, and change it to capital letters. |
| [`color_values`](color_values.md) | Get the red, green, and blue values of a color. |
| [`is_possible`](is_possible.md) | Find if the size of the result of a boolean is possible. |
| [`is_off`](is_off.md) | Find if the size of an exact result does not agree with the size of the mesh result. |
