# Shape.transform

Apply a matrix to a flat shape.

```rust
pub fn Shape.transform(a: Shape, matrix: [f64; 6]) -> Shape needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `a` | [`Shape`](types.md#shape) | The flat shape. |
| `matrix` | `[f64; 6]` | Two rows of three numbers. The first two numbers of a row are the factors for x and y. The last number is a distance (mm). |

## Result

The shape. An exact shape stays exact.

## Errors

| Error | Cause |
| --- | --- |
| `transform: the matrix makes the shape a line` | The matrix removes the area of the shape. |

## Example

```rust
// letters that lean: move x by a quarter of y
let lean = badbloodcad.square(4.0, 10.0)?.transform([1.0, 0.25, 0.0, 0.0, 1.0, 0.0])?
```

## See also

- [`Shape.scale`](Shape.scale.md): Change the size of a flat shape, with one factor for each axis.
- [`Shape.rotate`](Shape.rotate.md): Rotate a flat shape counterclockwise about a point.
- [`Solid.transform`](Solid.transform.md): Apply a matrix to a solid.

[All functions](README.md)
