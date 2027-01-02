# round_corners

Make the corners of an outline round. Each corner has its own radius.

```rust
pub fn round_corners(points: Vec<(f64, f64, f64)>, options: RoundCorners = RoundCorners {}) -> Vec<(f64, f64)> fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `points` | `Vec<(f64, f64, f64)>` | The corners of the outline: x, y, and the radius (mm). The radius 0 keeps the corner sharp. |

## Options

Give the options as named arguments, or give one `RoundCorners`.

| Name | Type | Default | Description |
| --- | --- | --- | --- |
| `segments` | `u32` | `24` | The number of lines for a full circle. |

## Result

The points of the outline, with an arc at each round corner. Each arc touches the two lines of its corner.

## Kernels

You can use this function without a kernel.

## Errors

| Error | Cause |
| --- | --- |
| `round_corners: the radius at point 0 or at the point after it is too large` | The arcs of two corners need more than the full length of the line between them. The number tells which point. |

## Example

```rust
let outline = badbloodcad.round_corners([(0.0, 0.0, 0.0), (20.0, 0.0, 5.0), (20.0, 10.0, 2.0), (0.0, 10.0, 0.0)])?
let plate = badbloodcad.polygon(outline)?.extrude(3.0)?
```

## See also

- [`polygon`](polygon.md): Make a flat shape from the points of one outline.
- [`Shape.offset`](Shape.offset.md): Make a flat shape larger or smaller by a constant distance.
- [`Solid.fillet`](Solid.fillet.md): Make edges of an exact solid round.

[All functions](README.md)
