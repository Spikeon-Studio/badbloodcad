# Shape.to_polygons

Get the outlines and the holes of a flat shape as polygons.

```rust
pub fn Shape.to_polygons(a: Shape) -> Vec<Vec<(f64, f64)>> needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `a` | [`Shape`](types.md#shape) | The flat shape. |

## Result

One list of points (x, y) for each outline and for each hole. An outline is counterclockwise, and a hole is clockwise.

## Errors

The function has no errors of its own. An error can come only from the kernel. See [`Error`](types.md#error).

## Notes

For a curve of an exact shape, the lines are not more than the tolerance `curve` from the curve. See [`set_tolerance`](set_tolerance.md).

## Example

```rust
let ring = badbloodcad.circle(d: 10.0)?.cut(badbloodcad.circle(d: 6.0)?)?
let sum: f64 = 0.0
for points in ring.to_polygons()? { sum += badbloodcad.signed_area(points) }
```

## See also

- [`polygons`](polygons.md): Make a flat shape from many outlines.
- [`signed_area`](signed_area.md): Get the area of an outline, with a sign for its direction.
- [`faces_of`](faces_of.md): Find which outlines are the holes of other outlines.
- [`Shape.num_contour`](Shape.num_contour.md): Get the number of outlines and holes of a flat shape.

[All functions](README.md)
