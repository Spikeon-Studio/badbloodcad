# Shape.extrude_to

Extrude a flat shape to a different flat shape at the height `h`.

```rust
pub fn Shape.extrude_to(a: Shape, top: Shape, h: f64, options: BlockOptions = BlockOptions {}) -> Solid needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `a` | [`Shape`](types.md#shape) | The shape at the bottom. It must be one outline with no hole. |
| `top` | [`Shape`](types.md#shape) | The shape at the top. It must be one outline with no hole. |
| `h` | `f64` | The height (mm). |

## Options

Give the options as named arguments, or give one `BlockOptions`.

| Name | Type | Default | Description |
| --- | --- | --- | --- |
| `center` | `bool` | `false` | If this is true, the middle of the height is at z = 0. If not, the solid starts at z = 0. |

## Result

A mesh with straight sides.

## Errors

| Error | Cause |
| --- | --- |
| `extrude_to: each shape must be one outline with no hole` | A shape is empty, has a hole, or has two or more parts. |

## Example

```rust
let adapter = badbloodcad.square(20.0, 20.0, center: true)?.extrude_to(badbloodcad.circle(d: 12.0)?, 15.0)?
```

## See also

- [`loft`](loft.md): Make one solid through many flat shapes at different heights.
- [`loft_faces`](loft_faces.md): Make an exact solid through the true curves of flat shapes.
- [`Shape.extrude`](Shape.extrude.md): Extrude a flat shape up from z = 0 to the height `h`.

[All functions](README.md)
