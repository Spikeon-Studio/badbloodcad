# Solid.scale

Change the size of a solid, with one factor for each axis.

The point (0, 0, 0) does not move.

```rust
pub fn Solid.scale(a: Solid, by: Scale) -> Solid needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `a` | [`Solid`](types.md#solid) | The solid. |

## Options

Give the options as named arguments, or give one `Scale`. Give one argument or more.

| Name | Type | Default | Description |
| --- | --- | --- | --- |
| `x` | `f64` | `1.0` | The factor for the x axis. |
| `y` | `f64` | `1.0` | The factor for the y axis. |
| `z` | `f64` | `1.0` | The factor for the z axis. |

## Result

The solid. If the three factors are equal, an exact solid keeps its types of surface. If they are different, its surfaces become free-form surfaces.

## Errors

| Error | Cause |
| --- | --- |
| `transform: the matrix makes the solid flat` | A factor is 0. |

## Example

```rust
let egg = badbloodcad.sphere(d: 10.0)?.scale(z: 1.5)?
```

## See also

- [`Solid.transform`](Solid.transform.md): Apply a matrix to a solid.
- [`Solid.mirror`](Solid.mirror.md): Mirror a solid through a plane that goes through (0, 0, 0).
- [`Shape.scale`](Shape.scale.md): Change the size of a flat shape, with one factor for each axis.

[All functions](README.md)
