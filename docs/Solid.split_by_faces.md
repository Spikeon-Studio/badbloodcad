# Solid.split_by_faces

Divide a solid with faces.

All the faces divide the solid at the same time, so walls that cross make one part for each space between them.

```rust
pub fn Solid.split_by_faces(a: Solid, faces: Vec<Face>) -> Vec<Solid> needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `a` | [`Solid`](types.md#solid) | The solid. It must be exact. |
| `faces` | [`Vec<Face>`](types.md#face) | The faces, from [`Shape.faces`](Shape.faces.md). An empty list gives the solid with no change. |

## Result

The parts. They touch with no gap, and they keep the names from [`Solid.tag`](Solid.tag.md). A face that does not go through the full solid does not divide it.

## Kernels

This function is only for the exact kernel, `Kernel.Exact`.

## Errors

| Error | Cause |
| --- | --- |
| `split_by_faces: the solid is not exact` | The solid is a mesh. |
| `split_by_faces: OCCT gives no correct parts` | A part is not valid, or the parts do not have the volume of the solid. |

## Example

```rust
let plate = badbloodcad.cube(100.0, 60.0, 5.0)?
let wall = badbloodcad.square(200.0, 200.0, center: true)?
let parts = plate.split_by_faces(wall.faces([0.0, 0.0, 1.0, 50.0, 1.0, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0, 0.0])?)? // 2 parts
```

## See also

- [`Shape.faces`](Shape.faces.md): Get the faces of a flat shape at a place in space.
- [`Solid.split_by_plane`](Solid.split_by_plane.md): Divide a solid with a plane.
- [`Solid.split`](Solid.split.md): Divide a solid with a different solid.

[All functions](README.md)
