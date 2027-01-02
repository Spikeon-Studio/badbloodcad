# level_set

Make a solid from a function of a point. The solid is where the value of the function is more than `grid.level`.

Use this for a surface that has a formula, for example a gyroid. The solid stops at the sides of the box.

```rust
pub fn level_set(box: Bounds, grid: Grid, value: ((f64, f64, f64)) -> f64) -> Solid needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `box` | [`Bounds`](types.md#bounds) | The space that the function examines. |
| `grid` | [`Grid`](types.md#grid) | The distance between two points of the grid, the level, and the tolerance. |
| `value` | `((f64, f64, f64)) -> f64` | The function. It gets a point (x, y, z), and gives a number. |

## Result

A mesh.

## Errors

| Error | Cause |
| --- | --- |
| `level_set: the box and the edge length must be larger than 0` | A side of the box or `edge_length` is 0 or less. |
| `level_set: the function gave a value that is not a number` | `value` gave a value that is not finite. |
| `level_set: the surface did not reach the tolerance` | A point of the surface is not within `grid.tolerance` after all the tries. |

## Notes

A smaller `edge_length` gives a more accurate surface, but the function is slower.

## Example

```rust
let box = badbloodcad.Bounds { x0: -6.0, y0: -6.0, z0: -6.0, x1: 6.0, y1: 6.0, z1: 6.0 }
let grid = badbloodcad.Grid { edge_length: 0.5 }
let ball = badbloodcad.level_set(box, grid, { p => 25.0 - p.0 * p.0 - p.1 * p.1 - p.2 * p.2 })?
```

## See also

- [`Solid.warp`](Solid.warp.md): Move each point of the mesh of a solid with a function.
- [`from_mesh`](from_mesh.md): Make a solid from triangles.

[All functions](README.md)
