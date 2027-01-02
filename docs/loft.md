# loft

Make one solid through many flat shapes at different heights.

The outlines can have different numbers of points. The sides are straight between two outlines.

```rust
pub fn loft(shapes: Vec<Shape>, heights: Vec<f64>, options: Loft = Loft {}) -> Solid needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `shapes` | [`Vec<Shape>`](types.md#shape) | The shapes, from the bottom to the top. Each shape must be one outline with no holes. |
| `heights` | `Vec<f64>` | One height for each shape (mm). The heights must increase. |

## Options

Give the options as named arguments, or give one `Loft`.

| Name | Type | Default | Description |
| --- | --- | --- | --- |
| `stitch` | [`Stitch`](types.md#stitch) | `.Arc` | The method that joins the points of two outlines. It has an effect only if the result is a mesh. |

## Result

The solid.

## Kernels

- **Exact:** The solid is exact, and `stitch` has no effect. If OCCT can not find which edges of two outlines go together, the solid is a mesh, and [`is_exact`](Solid.is_exact.md) gives false. This can occur for an outline with a deep notch, for example a shape like an L.
- **Mesh:** The solid is a mesh. `stitch` selects the method that joins the points.

## Errors

| Error | Cause |
| --- | --- |
| `loft: give two or more outlines, and one height for each` | There are fewer than two shapes, or the two lists do not have the same length. |
| `loft: the heights must increase` | A height is not more than the height before it. |
| `loft: each shape must be one outline with no holes` | A shape is empty, has a hole, or has two or more parts. |

## Example

```rust
let bottom = badbloodcad.square(20.0, 20.0, center: true)?
let adapter = badbloodcad.loft([bottom, badbloodcad.circle(d: 10.0)?], [0.0, 15.0])?
let vase = badbloodcad.loft([bottom, badbloodcad.circle(d: 10.0)?, bottom], [0.0, 15.0, 30.0])?
```

## See also

- [`loft_faces`](loft_faces.md): Make an exact solid through the true curves of flat shapes.
- [`ruled_loft`](ruled_loft.md): Make an exact solid through polygons that have the same number of points.
- [`Shape.extrude_to`](Shape.extrude_to.md): Extrude a flat shape to a different flat shape at the height `h`.

[All functions](README.md)
