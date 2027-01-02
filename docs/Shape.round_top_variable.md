# Shape.round_top_variable

Extrude a flat shape, and make its top edges round with a radius that changes.

The radius is `most` where it fits. It is smaller where the shape is narrow or has a small convex corner. It changes with no step.

```rust
pub fn Shape.round_top_variable(a: Shape, most: f64, height: f64, options: Variable = Variable {}) -> Solid needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `a` | [`Shape`](types.md#shape) | The flat shape. |
| `most` | `f64` | The largest radius (mm). |
| `height` | `f64` | The height of the solid (mm). |

## Options

Give the options as named arguments, or give one `Variable`.

| Name | Type | Default | Description |
| --- | --- | --- | --- |
| `share` | `f64` | `0.85` | The radius, as a part of the largest disc that fits at a place. |
| `smallest` | `f64` | `0.2` | The smallest radius (mm). |
| `slope` | `f64` | `0.3` | The largest change of the radius for each mm of the outline. |
| `step` | `f64` | `1.0` | The distance between two places where the function measures the space (mm). |
| `limit` | `f64` | `120.0` | The longest time for OCCT (s). |

## Result

An exact solid.

## Kernels

This function is only for the exact kernel, `Kernel.Exact`. OCCT can not make this solid for each outline with sharp corners.

## Errors

| Error | Cause |
| --- | --- |
| `round_top_variable: the solid is not exact` | The shape is a mesh. |
| `round_top_variable: OCCT can not make the round edges` | A radius does not fit, or it is more than the height. |
| `round_top_variable: OCCT gave no result in 1 s` | OCCT needed more time than `limit`. The number is the limit in seconds. |

## Example

```rust
let plate = badbloodcad.square(30.0, 12.0)?.offset(1.0, join: .Round)?
let soft = plate.round_top_variable(3.0, 5.0)?
```

## See also

- [`Shape.round_top`](Shape.round_top.md): Extrude a flat shape up from z = 0, and make its top edges round.
- [`Shape.inset_loft`](Shape.inset_loft.md): Make a solid whose section becomes smaller by a function of the height.

[All functions](README.md)
