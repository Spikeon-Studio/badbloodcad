# Shape.warp

Move each point of the polygons of a flat shape with a function.

```rust
pub fn Shape.warp(a: Shape, place: ((f64, f64)) -> (f64, f64)) -> Shape needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `a` | [`Shape`](types.md#shape) | The flat shape. |
| `place` | `((f64, f64)) -> (f64, f64)` | The function. It gets a point (x, y), and gives the new point. |

## Result

A shape that has only polygons.

## Errors

The function has no errors of its own. An error can come only from the kernel. See [`Error`](types.md#error).

## Notes

A straight line has points only at its ends. To make it curved, call [`Shape.refine_to_length`](Shape.refine_to_length.md) first.

## Example

```rust
let strip = badbloodcad.square(40.0, 4.0)?.refine_to_length(1.0)?
let wave = strip.warp({ p => (p.0, p.1 + 3.0 * std.f64.sin(p.0 / 5.0)) })?
```

## See also

- [`Shape.refine_to_length`](Shape.refine_to_length.md): Divide the lines of a flat shape that are longer than a length into equal parts.
- [`Shape.transform`](Shape.transform.md): Apply a matrix to a flat shape.
- [`Solid.warp`](Solid.warp.md): Move each point of the mesh of a solid with a function.

[All functions](README.md)
