# fit_splines

Change points on a smooth curve into splines and lines.

Use this for a smooth surface. For the offsets and the fillets of OCCT, [`fit_polyline`](fit_polyline.md) is better.

```rust
pub fn fit_splines(points: Vec<(f64, f64)>, options: Fit = Fit {}) -> Vec<Curve> needs { Kernel } fails { Error }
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

The curves, in the sequence of the points. Give them to [`curves_shape`](curves_shape.md). If one spline is not near all the points of a group, the function divides the group.

## Kernels

- **Exact:** The function gives the curves.
- **Mesh:** The function gives the same curves, but [`curves_shape`](curves_shape.md) is only for the exact kernel.

## Errors

The function has no errors of its own. An error can come only from the kernel. See [`Error`](types.md#error).

## Example

```rust
let points: Vec<(f64, f64)> = []
for k in 0..90 {
    let a = k.to_f64() * 4.0 * std.f64.PI / 180.0
    points.push((20.0 * std.f64.cos(a), 12.0 * std.f64.sin(a)))
}
let curves = badbloodcad.fit_splines(points, closed: true, tolerance: 0.02)?
let oval = badbloodcad.curves_shape(curves)?
```

## See also

- [`fit_polyline`](fit_polyline.md): Change points on a smooth curve into arcs and lines.
- [`curves_shape`](curves_shape.md): Make an exact flat shape from lines, arcs, circles, and splines.

[All functions](README.md)
