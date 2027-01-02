# Face.normal

Get the direction that is square to a face at a point.

```rust
pub fn Face.normal(f: Face, at: (f64, f64, f64)) -> (f64, f64, f64) needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `f` | [`Face`](types.md#face) | The face. |
| `at` | `(f64, f64, f64)` | A point on the face (mm). |

## Result

The direction, with a length of 1. It points away from the material.

## Kernels

This function is only for the exact kernel, `Kernel.Exact`.

## Errors

| Error | Cause |
| --- | --- |
| `normal: the face has no direction at this point` | The point is a place with no direction, for example the tip of a cone. |

## Notes

The point must be on the face. If it is not, the function uses the nearest point of the surface.

## Example

```rust
let post = badbloodcad.cylinder(h: 10.0, d: 10.0)?
let edge = post.edges()?[0]
let start = edge.ends()?.0
for f in post.faces_at(edge)? { let direction = f.normal(start.at)? }
```

## See also

- [`Solid.faces_at`](Solid.faces_at.md): Get the two faces that meet at an edge.
- [`Face.form`](Face.form.md): Get the form of a face: flat, a cylinder, or a different form.
- [`Edge.ends`](Edge.ends.md): Get the two ends of an edge, with the direction of the edge at each end.

[All functions](README.md)
