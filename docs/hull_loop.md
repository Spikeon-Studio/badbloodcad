# hull_loop

Get the corner points of the smallest convex outline that holds all the points.

```rust
pub fn hull_loop(points: Vec<(f64, f64)>) -> Vec<(f64, f64)>
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `points` | `Vec<(f64, f64)>` | The points (x, y). |

## Result

The corner points, counterclockwise. The list is empty if all the points are on one line.

## Kernels

You can use this function without a kernel.

## Errors

This function has no errors.

## Example

```rust
let corners = badbloodcad.hull_loop([(0.0, 0.0), (4.0, 0.0), (2.0, 1.0), (4.0, 3.0), (0.0, 3.0)])
```

## See also

- [`hull2d_points`](hull2d_points.md): Make the smallest convex flat shape that holds all the points.
- [`signed_area`](signed_area.md): Get the area of an outline, with a sign for its direction.

[All functions](README.md)
