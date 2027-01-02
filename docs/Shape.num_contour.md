# Shape.num_contour

Get the number of outlines and holes of a flat shape.

```rust
pub fn Shape.num_contour(a: Shape) -> u64 needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `a` | [`Shape`](types.md#shape) | The flat shape. |

## Result

The number.

## Errors

The function has no errors of its own. An error can come only from the kernel. See [`Error`](types.md#error).

## Example

```rust
let ring = badbloodcad.circle(d: 10.0)?.cut(badbloodcad.circle(d: 6.0)?)?
let count = ring.num_contour()?
```

## See also

- [`Shape.num_vert`](Shape.num_vert.md): Get the number of points in the polygons of a flat shape.
- [`Shape.to_polygons`](Shape.to_polygons.md): Get the outlines and the holes of a flat shape as polygons.
- [`Shape.decompose`](Shape.decompose.md): Divide a flat shape into its parts.

[All functions](README.md)
