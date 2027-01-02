# ruled_loft

Make an exact solid through polygons that have the same number of points.

The point with the number i of a polygon joins the point with the number i of the next polygon.

```rust
pub fn ruled_loft(rings: Vec<Vec<(f64, f64)>>, heights: Vec<f64>) -> Solid needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `rings` | `Vec<Vec<(f64, f64)>>` | The polygons. Each polygon is a list of points (x, y) in mm. |
| `heights` | `Vec<f64>` | One height for each polygon (mm). |

## Result

An exact solid with straight sides.

## Kernels

This function is only for the exact kernel, `Kernel.Exact`.

## Errors

| Error | Cause |
| --- | --- |
| `ruled_loft: this function needs the exact kernel` | The kernel is `Kernel.Mesh`. |
| `loft: StdFail_NotDone: BRep_API: command not done` | OCCT can not make a solid from these points. |
| `ruled_loft: give two or more outlines, and one height for each` | There are fewer than two polygons, or the two lists do not have the same length. |
| `ruled_loft: each ring must have the same number of points` | The polygons do not have the same number of points. |

## Example

```rust
let low: Vec<(f64, f64)> = [(0.0, 0.0), (20.0, 0.0), (20.0, 20.0), (0.0, 20.0)]
let high: Vec<(f64, f64)> = [(5.0, 5.0), (15.0, 5.0), (15.0, 15.0), (5.0, 15.0)]
let foot = badbloodcad.ruled_loft([low, high], [0.0, 10.0])?
```

## See also

- [`loft`](loft.md): Make one solid through many flat shapes at different heights.
- [`loft_faces`](loft_faces.md): Make an exact solid through the true curves of flat shapes.

[All functions](README.md)
