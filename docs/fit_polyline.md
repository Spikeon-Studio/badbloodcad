# fit_polyline

Change points on a smooth curve into arcs and lines.

Use this for an outline with many points, so that an exact solid has a small number of faces. Arcs are better than splines for the offsets and the fillets of OCCT.

```rust
pub fn fit_polyline(points: Vec<(f64, f64)>, options: Fit = Fit {}) -> Vec<Curve>
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `points` | `Vec<(f64, f64)>` | The points (x, y) in mm, in sequence. |

## Options

Give the options as named arguments, or give one `Fit`.

| Name | Type | Default | Description |
| --- | --- | --- | --- |
| `closed` | `bool` | `false` | If this is true, the last point joins the first point. |
| `tolerance` | `f64` | `0.005` | The largest distance from a point to its curve (mm). |
| `corner` | `f64` | `25.0` | A turn of more than this angle stays a corner (degrees). |
| `min_points` | `u64` | `4` | A group of fewer points than this stays lines. |

## Result

The curves, in the sequence of the points. Give them to [`curves_shape`](curves_shape.md).

## Kernels

You can use this function without a kernel.

## Errors

This function has no errors.

## Example

```rust
let points: Vec<(f64, f64)> = []
for k in 0..90 {
    let a = k.to_f64() * 4.0 * std.f64.PI / 180.0
    points.push((20.0 * std.f64.cos(a), 12.0 * std.f64.sin(a)))
}
let curves = badbloodcad.fit_polyline(points, closed: true, tolerance: 0.02)
let oval = badbloodcad.curves_shape(curves)?
```

## See also

- [`fit_splines`](fit_splines.md): Change points on a smooth curve into splines and lines.
- [`curves_shape`](curves_shape.md): Make an exact flat shape from lines, arcs, circles, and splines.
- [`polygon`](polygon.md): Make a flat shape from the points of one outline.

[All functions](README.md)
