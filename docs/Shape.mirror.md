# Shape.mirror

Mirror a flat shape through a line that goes through (0, 0).

```rust
pub fn Shape.mirror(a: Shape, normal: Flat) -> Shape needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `a` | [`Shape`](types.md#shape) | The flat shape. |

## Options

Give the options as named arguments, or give one `Flat`. Give one argument or more.

| Name | Type | Default | Description |
| --- | --- | --- | --- |
| `x` | `f64` | `0.0` | The x part of the direction that is square to the line. |
| `y` | `f64` | `0.0` | The y part of the direction that is square to the line. |

## Result

The shape on the other side of the line. An exact shape stays exact.

## Errors

| Error | Cause |
| --- | --- |
| `orient: the direction has no length, or it is parallel to x_axis` | `x` and `y` are both 0. |

## Example

```rust
let half = badbloodcad.polygon([(0.0, 0.0), (8.0, 0.0), (0.0, 12.0)])?
let whole = half.add(half.mirror(x: 1.0)?)?
```

## See also

- [`Shape.scale`](Shape.scale.md): Change the size of a flat shape, with one factor for each axis.
- [`Shape.rotate`](Shape.rotate.md): Rotate a flat shape counterclockwise about a point.
- [`Solid.mirror`](Solid.mirror.md): Mirror a solid through a plane that goes through (0, 0, 0).

[All functions](README.md)
