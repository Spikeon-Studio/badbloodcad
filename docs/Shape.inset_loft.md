# Shape.inset_loft

Make a solid whose section becomes smaller by a function of the height.

Use this for a round edge with a radius that is larger than the radius of a convex corner. A fillet can not make such an edge.

```rust
pub fn Shape.inset_loft(a: Shape, profile: (f64) -> (f64, f64), options: InsetLoft = InsetLoft {}) -> Solid needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `a` | [`Shape`](types.md#shape) | The flat shape. |
| `profile` | `(f64) -> (f64, f64)` | The function. It gets a number from 0 to 1, and gives the height and the inset (z, inset) in mm. The heights must go in one direction. |

## Options

Give the options as named arguments, or give one `InsetLoft`.

| Name | Type | Default | Description |
| --- | --- | --- | --- |
| `levels` | `u32` | `37` | The number of insets. Use two or more. |
| `limit` | `f64` | `60.0` | The longest time for one loft of OCCT (s). |

## Result

An exact solid. Its sides are straight between two insets.

## Kernels

This function is only for the exact kernel, `Kernel.Exact`.

## Errors

| Error | Cause |
| --- | --- |
| `inset_loft: use two or more levels` | `levels` is less than 2. |
| `inset_loft: can not make the part between z = 0.0 and z = 0.0625: this function needs the exact kernel` | The kernel could not make one part of the solid. The text gives its heights and the cause. |
| `inset_loft: the shape has no area after an inset of 2.0 mm` | The inset is too large for the shape. The number is the inset that failed. |
| `inset_loft: the volume is 90.0, but the insets give 100.0 to 120.0` | The solid did not pass the check of its volume. The numbers are in mm³. |
| `inset_loft: the mesh of the solid has a hole` | The solid did not pass the check of its mesh. |

## Example

```rust
let plate = badbloodcad.square(30.0, 20.0)?
// a quarter of a circle with the radius 3, on top of a wall with the height 2
let dome = plate.inset_loft({ u =>
    let a = u * std.f64.PI / 2.0
    (2.0 + 3.0 * std.f64.sin(a), 3.0 - 3.0 * std.f64.cos(a))
}, levels: 9)?
```

## See also

- [`Shape.round_top`](Shape.round_top.md): Extrude a flat shape up from z = 0, and make its top edges round.
- [`Shape.evolve`](Shape.evolve.md): Move a profile around the outline of a flat shape, and make the solid that the profile closes.
- [`loft_faces`](loft_faces.md): Make an exact solid through the true curves of flat shapes.

[All functions](README.md)
