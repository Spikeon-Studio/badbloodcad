# Shape.simplify

Remove the points of a flat shape that are not necessary for its form.

```rust
pub fn Shape.simplify(a: Shape, epsilon: f64) -> Shape needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `a` | [`Shape`](types.md#shape) | The flat shape. |
| `epsilon` | `f64` | The largest distance that a line can move (mm). |

## Result

A shape with fewer points. An exact shape does not change.

## Errors

The function has no errors of its own. An error can come only from the kernel. See [`Error`](types.md#error).

## Example

```rust
let fine = badbloodcad.square(40.0, 4.0)?.refine_to_length(1.0)?
let small = fine.simplify(0.01)?
```

## See also

- [`Shape.refine_to_length`](Shape.refine_to_length.md): Divide the lines of a flat shape that are longer than a length into equal parts.
- [`Shape.num_vert`](Shape.num_vert.md): Get the number of points in the polygons of a flat shape.
- [`Solid.simplify`](Solid.simplify.md): Remove the points of a mesh that are not necessary for its form.

[All functions](README.md)
