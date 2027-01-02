# Shape.ball_sweep

Make the space that the upper half of a ball fills when its center moves on a flat shape.

Use this for a pocket with a round top. Give an outline with an inset of `r`, and cut the result from the solid.

```rust
pub fn Shape.ball_sweep(a: Shape, r: f64) -> Solid needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `a` | [`Shape`](types.md#shape) | The flat shape. |
| `r` | `f64` | The radius of the ball (mm). |

## Result

An exact solid from z = 0 to z = `r`.

## Kernels

This function is only for the exact kernel, `Kernel.Exact`. The outline must have only lines and arcs.

## Errors

| Error | Cause |
| --- | --- |
| `ball_sweep: the radius must be more than 0` | `r` is 0 or less. |
| `ball_sweep: the shape is not exact` | The shape is a mesh. |
| `ball_sweep: an edge of the shape is not a line and not an arc` | The shape has a spline. |

## Example

```rust
let space = badbloodcad.square(20.0, 10.0)?.offset(-2.0)?.ball_sweep(2.0)?
let block = badbloodcad.cube(24.0, 14.0, 5.0)?.cut(space.translate(x: 2.0, y: 2.0)?)?
```

## See also

- [`Shape.round_top`](Shape.round_top.md): Extrude a flat shape up from z = 0, and make its top edges round.
- [`Shape.offset`](Shape.offset.md): Make a flat shape larger or smaller by a constant distance.
- [`Solid.minkowski_sum`](Solid.minkowski_sum.md): Make a solid larger by the form of a different solid.

[All functions](README.md)
