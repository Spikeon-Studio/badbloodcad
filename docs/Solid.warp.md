# Solid.warp

Move each point of the mesh of a solid with a function.

```rust
pub fn Solid.warp(a: Solid, place: ((f64, f64, f64)) -> (f64, f64, f64)) -> Solid needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `a` | [`Solid`](types.md#solid) | The solid. |
| `place` | `((f64, f64, f64)) -> (f64, f64, f64)` | The function. It gets a point (x, y, z), and gives the new point. |

## Result

A mesh.

## Errors

| Error | Cause |
| --- | --- |
| `mesh: a point is not a finite number` | The function gave a value that is not finite. |

## Notes

A flat face has points only at its corners. To make a flat face curved, call [`Solid.refine_edges`](Solid.refine_edges.md) first.

## Example

```rust
let bar = badbloodcad.cube(40.0, 5.0, 2.0)?.refine_edges(1.0)?
// bend the bar up
let bent = bar.warp({ p => (p.0, p.1, p.2 + 0.01 * p.0 * p.0) })?
```

## See also

- [`Solid.warp_poly`](Solid.warp_poly.md): Move each point of a solid with a polynomial function, and keep the solid exact.
- [`Solid.refine_edges`](Solid.refine_edges.md): Divide the edges of a mesh that are longer than a length.
- [`Shape.warp`](Shape.warp.md): Move each point of the polygons of a flat shape with a function.

[All functions](README.md)
