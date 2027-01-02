# Shape.faces

Get the faces of a flat shape at a place in space.

Use the faces to divide a solid, or to make a solid that goes along any direction.

```rust
pub fn Shape.faces(a: Shape, place: [f64; 12] = IN_PLACE) -> Vec<Face> needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `a` | [`Shape`](types.md#shape) | The flat shape. It must be exact. |
| `place` | `[f64; 12]` | The matrix that puts the shape at its place: 3 rows of 4 numbers. The last number of a row is a distance (mm). The default changes nothing. |

## Result

The faces, one for each part of the shape.

## Kernels

This function is only for the exact kernel, `Kernel.Exact`.

## Errors

| Error | Cause |
| --- | --- |
| `faces: this function needs the exact kernel` | The kernel is `Kernel.Mesh`. |
| `faces: the shape is not exact` | The shape has only polygons. |

## Example

```rust
// a wall that stands at x = 10: the x axis of the shape goes along y, and its y axis goes along z
let wall = badbloodcad.square(50.0, 50.0, center: true)?.faces([0.0, 0.0, 1.0, 10.0, 1.0, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0, 0.0])?
```

## See also

- [`Solid.split_by_faces`](Solid.split_by_faces.md): Divide a solid with faces.
- [`Face.extrude`](Face.extrude.md): Move a face along a vector, and make the solid that it fills.
- [`Solid.faces`](Solid.faces.md): Get the faces of an exact solid.

[All functions](README.md)
