# Shape.align

Move a flat shape, so that a side or the middle of its box is at a given position.

Give a value as `.Some(0.0)`. An axis with no value does not move.

```rust
pub fn Shape.align(a: Shape, to: FlatAlign) -> Shape needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `a` | [`Shape`](types.md#shape) | The flat shape. |

## Options

Give the options as named arguments, or give one `FlatAlign`. Give one argument or more.

| Name | Type | Default | Description |
| --- | --- | --- | --- |
| `xmin` | `Option<f64>` | `.None` | The position of the smallest x of the box. |
| `x` | `Option<f64>` | `.None` | The position of the middle of the box on the x axis. |
| `xmax` | `Option<f64>` | `.None` | The position of the largest x of the box. |
| `ymin` | `Option<f64>` | `.None` | The position of the smallest y of the box. |
| `y` | `Option<f64>` | `.None` | The position of the middle of the box on the y axis. |
| `ymax` | `Option<f64>` | `.None` | The position of the largest y of the box. |

## Result

The shape at its new position. An exact shape stays exact.

## Errors

| Error | Cause |
| --- | --- |
| `bounds: the shape is empty` | The shape has no box. |

## Notes

If you give more than one value for an axis, the function uses the last one, in the sequence `xmin`, `x`, `xmax`.

## Example

```rust
let tab = badbloodcad.square(6.0, 4.0)?.align(x: .Some(0.0), ymax: .Some(-1.0))?
```

## See also

- [`Shape.translate`](Shape.translate.md): Move a flat shape.
- [`Shape.bounds`](Shape.bounds.md): Get the box that holds a flat shape.
- [`Solid.align`](Solid.align.md): Move a solid, so that a side or the middle of its box is at a given position.

[All functions](README.md)
