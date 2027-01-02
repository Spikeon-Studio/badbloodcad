# Shape.refine_to_length

Divide the lines of a flat shape that are longer than a length into equal parts.

```rust
pub fn Shape.refine_to_length(a: Shape, length: f64) -> Shape needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `a` | [`Shape`](types.md#shape) | The flat shape. |
| `length` | `f64` | The largest length of a line (mm). |

## Result

A shape that has only polygons, with the same form.

## Errors

| Error | Cause |
| --- | --- |
| `refine_to_length: the length must be more than 0` | `length` is 0 or less. |

## Example

```rust
let strip = badbloodcad.square(40.0, 4.0)?.refine_to_length(1.0)?
```

## See also

- [`Shape.warp`](Shape.warp.md): Move each point of the polygons of a flat shape with a function.
- [`Shape.simplify`](Shape.simplify.md): Remove the points of a flat shape that are not necessary for its form.
- [`Solid.refine_to_length`](Solid.refine_to_length.md): Divide the longest edge of each triangle of a mesh, until no edge is longer than a length.

[All functions](README.md)
