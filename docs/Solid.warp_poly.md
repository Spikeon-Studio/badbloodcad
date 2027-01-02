# Solid.warp_poly

Move each point of a solid with a polynomial function, and keep the solid exact.

```rust
pub fn Solid.warp_poly(a: Solid, degree: u32, f: ((f64, f64, f64)) -> (f64, f64, f64)) -> Solid needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `a` | [`Solid`](types.md#solid) | The solid. |
| `degree` | `u32` | The largest degree of the polynomials, 1 or more. |
| `f` | `((f64, f64, f64)) -> (f64, f64, f64)` | The function. It gets a point (x, y, z), and gives the new point. Each coordinate of the result must be a polynomial of x, y, and z with this degree or less. |

## Result

An exact solid stays exact, and each of its faces becomes a spline surface. For a mesh, or if the function is not such a polynomial, the result is that of [`Solid.warp`](Solid.warp.md).

## Errors

| Error | Cause |
| --- | --- |
| `warp_poly: the degree must be 1 or more` | `degree` is 0. |
| `mesh: a point is not a finite number` | The function gives NaN or infinity. |

## Example

```rust
let bar = badbloodcad.cube(40.0, 5.0, 2.0)?.refine_edges(1.0)?
let bent = bar.warp_poly(2, { p => (p.0, p.1, p.2 + 0.01 * p.0 * p.0) })?
```

## See also

- [`Solid.warp`](Solid.warp.md): Move each point of the mesh of a solid with a function.
- [`Solid.transform`](Solid.transform.md): Apply a matrix to a solid.

[All functions](README.md)
