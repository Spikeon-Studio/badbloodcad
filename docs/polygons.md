# polygons

Make a flat shape from many outlines.

With the default fill rule, an outline inside a different outline is a hole.

```rust
pub fn polygons(loops: Vec<Vec<(f64, f64)>>, options: Filled = Filled {}) -> Shape needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `loops` | `Vec<Vec<(f64, f64)>>` | The outlines. Each outline is a list of points (x, y) in mm. |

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
- **Mesh:** The shape has polygons. `smooth` has no effect.

## Errors

| Error | Cause |
| --- | --- |
| `polygons: smooth is only for the fill rule EvenOdd` | `smooth` is true, and `fill` is not `.EvenOdd`. |

## Example

```rust
let frame = badbloodcad.polygons([
    [(0.0, 0.0), (20.0, 0.0), (20.0, 20.0), (0.0, 20.0)],
    [(5.0, 5.0), (15.0, 5.0), (15.0, 15.0), (5.0, 15.0)],
])?
```

## See also

- [`polygon`](polygon.md): Make a flat shape from the points of one outline.
- [`Shape.to_polygons`](Shape.to_polygons.md): Get the outlines and the holes of a flat shape as polygons.
- [`dxf_polygons`](dxf_polygons.md): Read the outlines of a DXF file as points.
- [`svg_polygons`](svg_polygons.md): Read the outlines of an SVG file as points.

[All functions](README.md)
