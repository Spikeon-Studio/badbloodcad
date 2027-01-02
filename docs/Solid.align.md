# Solid.align

Move a solid, so that a side or the middle of its box is at a given position.

Give a value as `.Some(0.0)`. An axis with no value does not move.

```rust
pub fn Solid.align(a: Solid, to: Align) -> Solid needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `a` | [`Solid`](types.md#solid) | The solid. |

## Options

Give the options as named arguments, or give one `Align`. Give one argument or more.

| Name | Type | Default | Description |
| --- | --- | --- | --- |
| `xmin` | `Option<f64>` | `.None` | The position of the smallest x of the box. |
| `x` | `Option<f64>` | `.None` | The position of the middle of the box on the x axis. |
| `xmax` | `Option<f64>` | `.None` | The position of the largest x of the box. |
| `ymin` | `Option<f64>` | `.None` | The position of the smallest y of the box. |
| `y` | `Option<f64>` | `.None` | The position of the middle of the box on the y axis. |
| `ymax` | `Option<f64>` | `.None` | The position of the largest y of the box. |
| `zmin` | `Option<f64>` | `.None` | The position of the smallest z of the box. |
| `z` | `Option<f64>` | `.None` | The position of the middle of the box on the z axis. |
| `zmax` | `Option<f64>` | `.None` | The position of the largest z of the box. |

## Result

The solid at its new position. An exact solid stays exact.

## Errors

| Error | Cause |
| --- | --- |
| `bounds: the solid is empty` | The solid has no box. |

## Notes

If you give more than one value for an axis, the function uses the last one, in the sequence `xmin`, `x`, `xmax`.

## Example

```rust
let post = badbloodcad.cylinder(h: 8.0, d: 6.0)?
// the left side at x = 0, the middle at y = 0, and the top at z = 0
let placed = post.align(xmin: .Some(0.0), y: .Some(0.0), zmax: .Some(0.0))?
```

## See also

- [`Solid.translate`](Solid.translate.md): Move a solid.
- [`Solid.bounds`](Solid.bounds.md): Get the box that holds a solid.
- [`Shape.align`](Shape.align.md): Move a flat shape, so that a side or the middle of its box is at a given position.

[All functions](README.md)
