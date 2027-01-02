# Shape.scale

Change the size of a flat shape, with one factor for each axis.

The point (0, 0) does not move.

```rust
pub fn Shape.scale(a: Shape, by: FlatScale) -> Shape needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `a` | [`Shape`](types.md#shape) | The flat shape. |

## Options

Give the options as named arguments, or give one `FlatScale`. Give one argument or more.

| Name | Type | Default | Description |
| --- | --- | --- | --- |
| `x` | `f64` | `1.0` | The factor for the x axis. |
| `y` | `f64` | `1.0` | The factor for the y axis. |

## Result

The shape. An exact shape stays exact.

## Errors

| Error | Cause |
| --- | --- |
| `transform: the matrix makes the shape a line` | A factor is 0. |

## Example

```rust
let oval = badbloodcad.circle(d: 10.0)?.scale(x: 2.0)?
```

## See also

- [`Shape.transform`](Shape.transform.md): Apply a matrix to a flat shape.
- [`Shape.mirror`](Shape.mirror.md): Mirror a flat shape through a line that goes through (0, 0).
- [`Solid.scale`](Solid.scale.md): Change the size of a solid, with one factor for each axis.

[All functions](README.md)
