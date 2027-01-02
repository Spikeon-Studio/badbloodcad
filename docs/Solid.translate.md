# Solid.translate

Move a solid.

```rust
pub fn Solid.translate(a: Solid, by: Axes) -> Solid needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `a` | [`Solid`](types.md#solid) | The solid. |

## Options

Give the options as named arguments, or give one `Axes`. Give one argument or more.

| Name | Type | Default | Description |
| --- | --- | --- | --- |
| `x` | `f64` | `0.0` | The distance along the x axis (mm). |
| `y` | `f64` | `0.0` | The distance along the y axis (mm). |
| `z` | `f64` | `0.0` | The distance along the z axis (mm). |

## Result

The solid at its new position. An exact solid stays exact.

## Errors

The function has no errors of its own. An error can come only from the kernel. See [`Error`](types.md#error).

## Example

```rust
let post = badbloodcad.cylinder(h: 5.0, d: 4.0)?.translate(x: 10.0, z: 3.0)?
```

## See also

- [`Solid.align`](Solid.align.md): Move a solid, so that a side or the middle of its box is at a given position.
- [`Solid.rotate`](Solid.rotate.md): Rotate a solid about the world axes.
- [`Solid.orient`](Solid.orient.md): Turn and move a solid, so that its +z axis points along a direction.

[All functions](README.md)
