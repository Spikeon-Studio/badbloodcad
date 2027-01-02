# loft_faces

Make an exact solid through the true curves of flat shapes.

A circle stays a circle. [`loft`](loft.md) is different, because it uses the polygons of the shapes.

```rust
pub fn loft_faces(shapes: Vec<Shape>, heights: Vec<f64>, options: LoftFaces = LoftFaces {}) -> Solid needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `shapes` | [`Vec<Shape>`](types.md#shape) | The shapes. Each shape must be one outline with no holes. |
| `heights` | `Vec<f64>` | One height for each shape (mm). |

## Options

Give the options as named arguments, or give one `LoftFaces`.

| Name | Type | Default | Description |
| --- | --- | --- | --- |
| `ruled` | `bool` | `false` | If this is true, the sides are straight between two outlines. If not, the sides are smooth through all the outlines. |
| `same_edges` | `bool` | `false` | Use this if all the outlines have the same edges in the same order. Then OCCT does not divide the edges. |
| `by_corners` | `bool` | `false` | Use this if some of the outlines lose an edge at a corner, as the insets of an outline do. Two outlines do not need it. |
| `limit` | `f64` | `0.0` | The longest time for OCCT (s). With a limit, OCCT runs in a second process. 0 gives no limit. |

## Result

An exact solid.

## Kernels

This function is only for the exact kernel, `Kernel.Exact`.

## Errors

| Error | Cause |
| --- | --- |
| `loft_faces: this function needs the exact kernel` | The kernel is `Kernel.Mesh`. |
| `loft_faces: give two or more outlines, and one height for each` | There are fewer than two shapes, or the two lists do not have the same length. |
| `loft_faces: a shape is not exact` | A shape is a mesh. |
| `loft_faces: each shape of a loft must be one outline with no holes` | A shape has a hole, or has two or more parts. |
| `loft_faces: the result is not a valid solid` | The solid did not pass the checks. |
| `loft_faces: OCCT gave no result in 1 s` | OCCT needed more time than `limit`. The number is the limit in seconds. |
| `loft_faces: the outlines of the loft do not match` | `by_corners` is true, but the outlines also have different edges where no corner goes away. |
| `loft_faces: OCCT can not make the loft` | OCCT can not find which edges of two outlines go together. This can occur for an outline with a deep notch, or for three or more outlines with different numbers of edges. |

## Example

```rust
let small = badbloodcad.circle(d: 10.0)?
let large = badbloodcad.circle(d: 16.0)?
let barrel = badbloodcad.loft_faces([small, large, small], [0.0, 10.0, 20.0])?
let cones = badbloodcad.loft_faces([small, large, small], [0.0, 10.0, 20.0], ruled: true)?
```

## See also

- [`loft`](loft.md): Make one solid through many flat shapes at different heights.
- [`ruled_loft`](ruled_loft.md): Make an exact solid through polygons that have the same number of points.
- [`Shape.inset_loft`](Shape.inset_loft.md): Make a solid whose section becomes smaller by a function of the height.

[All functions](README.md)
