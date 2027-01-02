# Shape.round_top

Extrude a flat shape up from z = 0, and make its top edges round.

The radius of each convex corner of the outline must be more than `r`. If a corner is too small, use [`Shape.round_top_variable`](Shape.round_top_variable.md) or [`Shape.inset_loft`](Shape.inset_loft.md).

```rust
pub fn Shape.round_top(a: Shape, r: f64, options: RoundTop = RoundTop {}) -> Solid needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `a` | [`Shape`](types.md#shape) | The flat shape. |
| `r` | `f64` | The radius of the round edges (mm). |

## Options

Give the options as named arguments, or give one `RoundTop`.

| Name | Type | Default | Description |
| --- | --- | --- | --- |
| `height` | `f64` | `0.0` | The height of the solid (mm). 0 gives the height `r`. |
| `walls` | [`Option<Shape>`](types.md#shape) | `.None` | If you give a shape here, only the top edges on the outline of this shape become round. |

## Result

An exact solid.

## Kernels

This function is only for the exact kernel, `Kernel.Exact`.

## Errors

| Error | Cause |
| --- | --- |
| `round_top: the shape is not exact` | The shape is a mesh. |
| `round_top: Standard_ConstructionError: BRepSweep_Translation::Constructor` | `r` and `height` are 0. |
| `round_top: OCCT can not make the round edges: the radius can be too large for a corner` | The radius does not fit at a corner or in a narrow part of the shape. |
| `round_top: OCCT gave a wrong solid` | The solid did not pass the check. |

## Example

```rust
let plate = badbloodcad.square(30.0, 20.0)?.offset(4.0, join: .Round)?
let lid = plate.round_top(2.0, height: 5.0)?
```

## See also

- [`Shape.extrude_edges`](Shape.extrude_edges.md): Extrude a flat shape, and make the edges at the top and at the bottom round or sloped.
- [`Shape.round_top_variable`](Shape.round_top_variable.md): Extrude a flat shape, and make its top edges round with a radius that changes.
- [`Shape.inset_loft`](Shape.inset_loft.md): Make a solid whose section becomes smaller by a function of the height.

[All functions](README.md)
