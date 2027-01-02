# Shape.decompose

Divide a flat shape into its parts.

```rust
pub fn Shape.decompose(a: Shape) -> Vec<Shape> needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `a` | [`Shape`](types.md#shape) | The flat shape. |

## Result

One shape for each part that does not touch a different part. Each part keeps its holes. An empty shape gives an empty list.

## Errors

The function has no errors of its own. An error can come only from the kernel. See [`Error`](types.md#error).

## Example

```rust
let ring = badbloodcad.circle(d: 10.0)?.cut(badbloodcad.circle(d: 6.0)?)?
let parts = ring.add(badbloodcad.circle(d: 2.0)?)?.decompose()?
```

## See also

- [`Shape.to_polygons`](Shape.to_polygons.md): Get the outlines and the holes of a flat shape as polygons.
- [`Shape.num_contour`](Shape.num_contour.md): Get the number of outlines and holes of a flat shape.
- [`Solid.decompose`](Solid.decompose.md): Divide a solid into its bodies.

[All functions](README.md)
