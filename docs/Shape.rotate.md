# Shape.rotate

Rotate a flat shape counterclockwise about a point.

```rust
pub fn Shape.rotate(a: Shape, degrees: f64, about: About = About {}) -> Shape needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `a` | [`Shape`](types.md#shape) | The flat shape. |
| `degrees` | `f64` | The angle (degrees). |

## Options

Give the options as named arguments, or give one `About`.

| Name | Type | Default | Description |
| --- | --- | --- | --- |
| `origin` | `(f64, f64)` | `(0.0, 0.0)` | The point that does not move. |

## Result

The shape at its new position. An exact shape stays exact.

## Errors

The function has no errors of its own. An error can come only from the kernel. See [`Error`](types.md#error).

## Example

```rust
let bar = badbloodcad.square(20.0, 4.0)?
let up = bar.rotate(90.0)?
let other = bar.rotate(180.0, origin: (20.0, 0.0))?
```

## See also

- [`Shape.translate`](Shape.translate.md): Move a flat shape.
- [`Shape.mirror`](Shape.mirror.md): Mirror a flat shape through a line that goes through (0, 0).
- [`Solid.rotate`](Solid.rotate.md): Rotate a solid about the world axes.

[All functions](README.md)
