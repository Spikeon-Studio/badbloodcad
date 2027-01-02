# Solid.rotate

Rotate a solid about the world axes.

The rotation about x is first, then the rotation about y, and then the rotation about z.

```rust
pub fn Solid.rotate(a: Solid, by: Rotation) -> Solid needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `a` | [`Solid`](types.md#solid) | The solid. |

## Options

Give the options as named arguments, or give one `Rotation`. Give one argument or more.

| Name | Type | Default | Description |
| --- | --- | --- | --- |
| `x` | `f64` | `0.0` | The angle about the x axis (degrees). |
| `y` | `f64` | `0.0` | The angle about the y axis (degrees). |
| `z` | `f64` | `0.0` | The angle about the z axis (degrees). |
| `origin` | `(f64, f64, f64)` | `(0.0, 0.0, 0.0)` | The point that the axes of the rotation go through. |

## Result

The solid at its new position. An exact solid stays exact.

## Errors

The function has no errors of its own. An error can come only from the kernel. See [`Error`](types.md#error).

## Notes

A positive angle is counterclockwise, if you look from the end of the axis to the origin.

## Example

```rust
let bar = badbloodcad.cube(20.0, 4.0, 2.0)?
let up = bar.rotate(y: -90.0)?
let turned = bar.rotate(z: 90.0, origin: (20.0, 0.0, 0.0))?
```

## See also

- [`Solid.orient`](Solid.orient.md): Turn and move a solid, so that its +z axis points along a direction.
- [`Solid.translate`](Solid.translate.md): Move a solid.
- [`Solid.transform`](Solid.transform.md): Apply a matrix to a solid.

[All functions](README.md)
