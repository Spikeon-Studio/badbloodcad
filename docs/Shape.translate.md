# Shape.translate

Move a flat shape.

```rust
pub fn Shape.translate(a: Shape, by: Flat) -> Shape needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `a` | [`Shape`](types.md#shape) | The flat shape. |

## Options

Give the options as named arguments, or give one `Flat`. Give one argument or more.

| Name | Type | Default | Description |
| --- | --- | --- | --- |
| `x` | `f64` | `0.0` | The distance along the x axis (mm). |
| `y` | `f64` | `0.0` | The distance along the y axis (mm). |

## Result

The shape at its new position. An exact shape stays exact.

## Errors

The function has no errors of its own. An error can come only from the kernel. See [`Error`](types.md#error).

## Example

```rust
let hole = badbloodcad.circle(d: 3.0)?.translate(x: 10.0, y: 5.0)?
```

## See also

- [`Shape.align`](Shape.align.md): Move a flat shape, so that a side or the middle of its box is at a given position.
- [`Shape.rotate`](Shape.rotate.md): Rotate a flat shape counterclockwise about a point.

[All functions](README.md)
