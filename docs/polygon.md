# polygon

Make a flat shape from the points of one outline.

```rust
pub fn polygon(points: Vec<(f64, f64)>, options: Filled = Filled {}) -> Shape needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `points` | `Vec<(f64, f64)>` | The points (x, y) in mm. The last point joins the first point. With the default fill rule, the direction of the points has no effect. |

## Options

Give the options as named arguments, or give one `Filled`.

| Name | Type | Default | Description |
| --- | --- | --- | --- |
| `fill` | [`Fill`](types.md#fill) | `.EvenOdd` | The rule that tells which parts are inside. The default makes a loop inside another loop a hole. |
| `smooth` | `bool` | `false` | If this is true, points on a curve become arcs. An arc is not more than 0.005 mm from its points. Use it only with the fill rule `.EvenOdd`. The mesh kernel does not use it. |

## Result

The shape.

## Kernels

- **Exact:** The shape is exact.
- **Mesh:** The shape is a polygon. `smooth` has no effect.

## Errors

| Error | Cause |
| --- | --- |
| `polygons: smooth is only for the fill rule EvenOdd` | `smooth` is true, and `fill` is not `.EvenOdd`. |

## Example

```rust
let arrow = badbloodcad.polygon([(0.0, 0.0), (10.0, 5.0), (0.0, 10.0), (3.0, 5.0)])?
```

## See also

- [`polygons`](polygons.md): Make a flat shape from many outlines.
- [`curves_shape`](curves_shape.md): Make an exact flat shape from lines, arcs, circles, and splines.
- [`round_corners`](round_corners.md): Make the corners of an outline round.
- [`hull2d_points`](hull2d_points.md): Make the smallest convex flat shape that holds all the points.

[All functions](README.md)
