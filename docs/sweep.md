# sweep

Move a flat shape along a path, and make the solid that it fills.

The shape is square to the path, and its point (0, 0) is on the path. The shape turns as little as it can, so a bent tube does not twist.

```rust
pub fn sweep(shape: Shape, path: Vec<(f64, f64, f64)>, options: Sweep = Sweep {}) -> Solid needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `shape` | [`Shape`](types.md#shape) | The section of the solid. |
| `path` | `Vec<(f64, f64, f64)>` | The points (x, y, z) of the path (mm). Give two or more points, or three or more for a closed path. |

## Options

Give the options as named arguments, or give one `Sweep`.

| Name | Type | Default | Description |
| --- | --- | --- | --- |
| `twist` | `f64` | `0.0` | The angle that the shape turns from the start to the end of the path (degrees). With a twist, the result is a mesh. |
| `closed` | `bool` | `false` | If this is true, the last point joins the first point, and the solid has no end faces. |
| `smooth` | `bool` | `true` | If this is true, the path of an exact solid is a smooth curve through the points. If not, it has lines with round corners. |
| `x_axis` | `Option<(f64, f64, f64)>` | `.None` | The direction of the x axis of the shape at the start. The default is the world z axis, or x if the path starts along z. |

## Result

The solid. An empty shape gives an empty solid.

## Kernels

- **Exact:** The solid is exact if the shape is exact and there is no twist. If OCCT gives no correct solid, the result is a mesh.
- **Mesh:** The solid is a mesh with straight lines between the points of the path. Use many points for a curve.

## Errors

| Error | Cause |
| --- | --- |
| `sweep: the path has too few points` | The path has fewer than two points, or fewer than three points if it is closed. |
| `sweep: two points of the path are equal` | A point is at the same position as the point before it. |
| `sweep: the path turns back on itself` | The path turns by 180 degrees at a point. |
| `sweep: x_axis is parallel to the start of the path` | `x_axis` has the same direction as the first line of the path. |

## Notes

The radius of each bend must be larger than the shape. If it is smaller, the solid goes through itself.

## Example

```rust
let wall = badbloodcad.circle(d: 6.0)?.cut(badbloodcad.circle(d: 4.0)?)?
let tube = badbloodcad.sweep(wall, [(0.0, 0.0, 0.0), (0.0, 0.0, 20.0), (15.0, 0.0, 35.0)], smooth: false)?
```

## See also

- [`Shape.extrude`](Shape.extrude.md): Extrude a flat shape up from z = 0 to the height `h`.
- [`Shape.revolve`](Shape.revolve.md): Revolve a flat shape about the y axis.
- [`loft`](loft.md): Make one solid through many flat shapes at different heights.
- [`Face.extrude_along_arc`](Face.extrude_along_arc.md): Move a face along an arc with no turn, and make the solid that it fills.

[All functions](README.md)
