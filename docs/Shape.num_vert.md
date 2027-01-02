# Shape.num_vert

Get the number of points in the polygons of a flat shape.

```rust
pub fn Shape.num_vert(a: Shape) -> u64 needs { Kernel } fails { Error }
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
let count = badbloodcad.square(10.0, 10.0)?.num_vert()?
```

## See also

- [`Shape.num_contour`](Shape.num_contour.md): Get the number of outlines and holes of a flat shape.
- [`Shape.simplify`](Shape.simplify.md): Remove the points of a flat shape that are not necessary for its form.
- [`Shape.to_polygons`](Shape.to_polygons.md): Get the outlines and the holes of a flat shape as polygons.

[All functions](README.md)
