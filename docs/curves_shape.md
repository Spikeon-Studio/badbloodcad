# curves_shape

Make an exact flat shape from lines, arcs, circles, and splines.

The curves make closed outlines. The sequence of the curves has no effect. An outline inside a different outline is a hole. An outline that does not close is not in the shape.

```rust
pub fn curves_shape(curves: Vec<Curve>, options: Joined = Joined {}) -> Shape needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `curves` | [`Vec<Curve>`](types.md#curve) | The curves. |

## Options

Give the options as named arguments, or give one `Joined`.

| Name | Type | Default | Description |
| --- | --- | --- | --- |
| `join` | `f64` | `1e-3` | The largest gap between the ends of two curves (mm). |
| `largest` | `bool` | `false` | If this is true, the shape has only the outline with the largest area. |

## Result

An exact shape.

## Kernels

This function is only for the exact kernel, `Kernel.Exact`.

## Errors

| Error | Cause |
| --- | --- |
| `curves_shape: this function needs the exact kernel` | The kernel is `Kernel.Mesh`. |
| `curves_shape: give one weight for each point, or no weights` | The list `weights` of a spline does not have the correct length. |
| `curves_shape: the number of knots must be the number of points + the degree + 1` | The list `knots` of a spline does not have the correct length. |
| `curves_shape: a smooth curve needs two or more points` | A curve `.Smooth` has fewer than two points. |
| `curves_shape: OCCT found no curve near the points` | OCCT can not make the curve of a `.Smooth`. |

## Notes

The first curve of an outline is its first edge. This is important for `same_edges` of [`loft_faces`](loft_faces.md).

## Example

```rust
// a slot with the length 20 and the width 6
let slot = badbloodcad.curves_shape([
    .Line((0.0, 0.0), (14.0, 0.0)),
    .Through((14.0, 0.0), (17.0, 3.0), (14.0, 6.0)),
    .Line((14.0, 6.0), (0.0, 6.0)),
    .Arc((0.0, 3.0), 3.0, 90.0, 270.0),
])?
```

## See also

- [`polygons`](polygons.md): Make a flat shape from many outlines.
- [`fit_polyline`](fit_polyline.md): Change points on a smooth curve into arcs and lines.
- [`fit_splines`](fit_splines.md): Change points on a smooth curve into splines and lines.
- [`loft_faces`](loft_faces.md): Make an exact solid through the true curves of flat shapes.

[All functions](README.md)
