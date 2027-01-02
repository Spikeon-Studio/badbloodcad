# hull_points

Make the smallest convex solid that holds all the points.

```rust
pub fn hull_points(points: Vec<(f64, f64, f64)>) -> Solid needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `points` | `Vec<(f64, f64, f64)>` | The points (x, y, z) in mm. Give four or more points that are not in one plane. |

## Result

The solid.

## Kernels

- **Exact:** The solid is exact. Each face is flat.
- **Mesh:** The solid is a mesh.

## Errors

| Error | Cause |
| --- | --- |
| `hull_points: the points are in one plane` | The points have no volume, or there are fewer than four points. |

## Example

```rust
let wedge = badbloodcad.hull_points([
    (0.0, 0.0, 0.0), (20.0, 0.0, 0.0), (20.0, 10.0, 0.0), (0.0, 10.0, 0.0),
    (0.0, 0.0, 8.0), (0.0, 10.0, 8.0),
])?
```

## See also

- [`hull`](hull.md): Make the smallest convex solid that holds all the solids.
- [`hull2d_points`](hull2d_points.md): Make the smallest convex flat shape that holds all the points.

[All functions](README.md)
