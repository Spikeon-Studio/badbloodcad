# PolyPath.curve_to

Add a Bezier curve to a path.

The curve becomes straight lines. The field `segments` of the path gives the number of lines.

```rust
pub fn PolyPath.curve_to(mut p: PolyPath, points: Vec<(f64, f64)>)
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `p` | [`PolyPath`](types.md#polypath) | The path. The function changes it. |
| `points` | `Vec<(f64, f64)>` | The control points, and then the end of the curve (x, y) in mm. Give one control point for a quadratic curve, and two control points for a cubic curve. An empty list has no effect. |

## Kernels

You can use this function without a kernel.

## Errors

This function has no errors.

## Example

```rust
let p = badbloodcad.PolyPath { segments: 16 }
p.move_to((0.0, 0.0))
p.line_to((20.0, 0.0))
p.curve_to([(20.0, 15.0), (0.0, 15.0), (0.0, 0.0)])
p.close()
let leaf = badbloodcad.polygons(p.polygons)?
```

## See also

- [`PolyPath.move_to`](PolyPath.move_to.md): Start the next outline of a path at a point.
- [`PolyPath.line_to`](PolyPath.line_to.md): Add a straight line to a path.
- [`fit_polyline`](fit_polyline.md): Change points on a smooth curve into arcs and lines.

[All functions](README.md)
