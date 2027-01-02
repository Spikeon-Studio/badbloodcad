# Shape.extrude_twisted

Extrude a flat shape that turns while it goes up, and keep the solid exact.

```rust
pub fn Shape.extrude_twisted(a: Shape, h: f64, degrees: f64) -> Solid needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `a` | [`Shape`](types.md#shape) | The flat shape. It must be exact. It turns around the point (0, 0). |
| `h` | `f64` | The height (mm). |
| `degrees` | `f64` | The angle that the top turns. An angle of more than 0 is counterclockwise, as you see it from +z. |

## Result

An exact solid from z = 0 to the height `h`. The shape keeps its holes.

## Kernels

This function is only for the exact kernel, `Kernel.Exact`.

## Errors

| Error | Cause |
| --- | --- |
| `extrude_twisted: this function needs the exact kernel` | The kernel is `Kernel.Mesh`. |
| `extrude_twisted: the shape is not exact` | The shape has only polygons. |
| `extrude_twisted: the height must be more than 0` | `h` is 0 or less. |
| `extrude_twisted: OCCT gives no solid` | OCCT can not turn the shape along the height. |
| `extrude_twisted: the result is not a valid solid` | The solid goes through itself. |

## Notes

[`Shape.extrude`](Shape.extrude.md) with the option `twist` makes a mesh. It is faster, and it also works for a shape that is not exact.


## Example

```rust
let star = badbloodcad.square(20.0, 20.0, center: true)?.add(badbloodcad.square(20.0, 20.0, center: true)?.rotate(45.0)?)?
let knob = star.extrude_twisted(15.0, 30.0)?
```

## See also

- [`Shape.extrude`](Shape.extrude.md): Extrude a flat shape up from z = 0 to the height `h`.
- [`Face.extrude_along_arc`](Face.extrude_along_arc.md): Move a face along an arc with no turn, and make the solid that it fills.
- [`sweep`](sweep.md): Move a flat shape along a path, and make the solid that it fills.

[All functions](README.md)
