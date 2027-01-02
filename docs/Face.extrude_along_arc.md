# Face.extrude_along_arc

Move a face along an arc with no turn, and make the solid that it fills.

Each section of the solid is parallel to the face. [`sweep`](sweep.md) turns the section, so that it is square to the path.

```rust
pub fn Face.extrude_along_arc(f: Face, start: (f64, f64, f64), middle: (f64, f64, f64), end: (f64, f64, f64)) -> Solid needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `f` | [`Face`](types.md#face) | The face, from [`Shape.faces`](Shape.faces.md) or from [`Solid.faces`](Solid.faces.md). |
| `start` | `(f64, f64, f64)` | The start of the arc (mm). |
| `middle` | `(f64, f64, f64)` | A point on the arc (mm). |
| `end` | `(f64, f64, f64)` | The end of the arc (mm). |

## Result

An exact solid. The face keeps its holes. The face starts at its own place, and only the direction of the arc is important.

## Kernels

This function is only for the exact kernel, `Kernel.Exact`.

## Errors

| Error | Cause |
| --- | --- |
| `extrude_along_arc: the three points are in one line` | The points do not make an arc. |
| `extrude_along_arc: OCCT gives no solid` | OCCT can not move the face along the arc. |
| `extrude_along_arc: the result is not a valid solid` | The solid goes through itself. |

## Example

```rust
let end = badbloodcad.square(20.0, 5.0)?.faces([0.0, 0.0, 1.0, 0.0, 1.0, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0, 0.0])?[0]
let arch = end.extrude_along_arc((0.0, 0.0, 0.0), (50.0, 0.0, 4.0), (100.0, 0.0, 0.0))?
```

## See also

- [`Face.extrude`](Face.extrude.md): Move a face along a vector, and make the solid that it fills.
- [`Shape.faces`](Shape.faces.md): Get the faces of a flat shape at a place in space.
- [`sweep`](sweep.md): Move a flat shape along a path, and make the solid that it fills.

[All functions](README.md)
