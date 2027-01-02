# Face.extrude

Move a face along a vector, and make the solid that it fills.

The vector can have a slope to the face.

```rust
pub fn Face.extrude(f: Face, by: (f64, f64, f64)) -> Solid needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `f` | [`Face`](types.md#face) | The face, from [`Shape.faces`](Shape.faces.md) or from [`Solid.faces`](Solid.faces.md). |
| `by` | `(f64, f64, f64)` | The vector (mm). |

## Result

An exact solid. The face keeps its holes.

## Kernels

This function is only for the exact kernel, `Kernel.Exact`.

## Errors

| Error | Cause |
| --- | --- |
| `extrude_face: the vector is parallel to the face, or it has no length` | The solid has no volume. |

## Example

```rust
let rib = badbloodcad.square(3.0, 10.0)?
let lean = rib.faces()?[0].extrude((8.0, 0.0, 20.0))?
```

## See also

- [`Shape.faces`](Shape.faces.md): Get the faces of a flat shape at a place in space.
- [`Face.extrude_along_arc`](Face.extrude_along_arc.md): Move a face along an arc with no turn, and make the solid that it fills.
- [`Shape.extrude`](Shape.extrude.md): Extrude a flat shape up from z = 0 to the height `h`.

[All functions](README.md)
