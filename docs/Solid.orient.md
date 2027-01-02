# Solid.orient

Turn and move a solid, so that its +z axis points along a direction.

```rust
pub fn Solid.orient(a: Solid, direction: (f64, f64, f64), options: Orient = Orient {}) -> Solid needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `a` | [`Solid`](types.md#solid) | The solid. |
| `direction` | `(f64, f64, f64)` | The direction (x, y, z). Its length has no effect. |

## Options

Give the options as named arguments, or give one `Orient`.

| Name | Type | Default | Description |
| --- | --- | --- | --- |
| `origin` | `(f64, f64, f64)` | `(0.0, 0.0, 0.0)` | The point that the origin of the solid goes to. |
| `x_axis` | `Option<(f64, f64, f64)>` | `.None` | The direction that the +x axis of the solid points to, as near as possible. The default is the world z axis, or x if `direction` is near z. |

## Result

The solid at its new position. An exact solid stays exact.

## Errors

| Error | Cause |
| --- | --- |
| `orient: the direction has no length, or it is parallel to x_axis` | `direction` is (0, 0, 0), or it has the same direction as `x_axis`. |

## Example

```rust
let screw = badbloodcad.cylinder(h: 12.0, d: 3.0)?
// along +x, from the point (5, 0, 4)
let side = screw.orient((1.0, 0.0, 0.0), origin: (5.0, 0.0, 4.0))?
```

## See also

- [`Solid.rotate`](Solid.rotate.md): Rotate a solid about the world axes.
- [`Solid.translate`](Solid.translate.md): Move a solid.
- [`Solid.section`](Solid.section.md): Cut a solid with a plane, and get the flat shape of the cut.

[All functions](README.md)
