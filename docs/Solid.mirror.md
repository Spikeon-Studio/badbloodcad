# Solid.mirror

Mirror a solid through a plane that goes through (0, 0, 0).

```rust
pub fn Solid.mirror(a: Solid, normal: Axes) -> Solid needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `a` | [`Solid`](types.md#solid) | The solid. |

## Options

Give the options as named arguments, or give one `Axes`. Give one argument or more.

| Name | Type | Default | Description |
| --- | --- | --- | --- |
| `x` | `f64` | `0.0` | The x part of the direction that is square to the plane. |
| `y` | `f64` | `0.0` | The y part of the direction that is square to the plane. |
| `z` | `f64` | `0.0` | The z part of the direction that is square to the plane. |

## Result

The solid on the other side of the plane. An exact solid stays exact.

## Errors

| Error | Cause |
| --- | --- |
| `orient: the direction has no length, or it is parallel to x_axis` | `x`, `y`, and `z` are all 0. |

## Example

```rust
let left = badbloodcad.cube(10.0, 5.0, 3.0)?.translate(x: 2.0)?
let right = left.mirror(x: 1.0)?
```

## See also

- [`Solid.scale`](Solid.scale.md): Change the size of a solid, with one factor for each axis.
- [`Solid.rotate`](Solid.rotate.md): Rotate a solid about the world axes.
- [`Shape.mirror`](Shape.mirror.md): Mirror a flat shape through a line that goes through (0, 0).

[All functions](README.md)
