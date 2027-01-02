# hull2d_points

Make the smallest convex flat shape that holds all the points.

```rust
pub fn hull2d_points(points: Vec<(f64, f64)>) -> Shape needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `points` | `Vec<(f64, f64)>` | The points (x, y) in mm. Give three or more points that are not on one line. |

## Result

The shape.

## Kernels

- **Exact:** The shape is exact.
- **Mesh:** The shape is a polygon.

## Errors

| Error | Cause |
| --- | --- |
| `hull2d_points: the points are on one line` | The points have no area. |

## Example

```rust
let plate = badbloodcad.hull2d_points([(0.0, 0.0), (20.0, 0.0), (10.0, 4.0), (10.0, 15.0)])?
```

## See also

- [`hull2d`](hull2d.md): Make the smallest convex flat shape that holds all the shapes.
- [`hull_loop`](hull_loop.md): Get the corner points of the smallest convex outline that holds all the points.
- [`hull_points`](hull_points.md): Make the smallest convex solid that holds all the points.

[All functions](README.md)
