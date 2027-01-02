# Shape.extrude

Extrude a flat shape up from z = 0 to the height `h`.

```rust
pub fn Shape.extrude(a: Shape, h: f64, options: Extrude = Extrude {}) -> Solid needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `a` | [`Shape`](types.md#shape) | The flat shape. |
| `h` | `f64` | The height (mm). |

## Options

Give the options as named arguments, or give one `Extrude`.

| Name | Type | Default | Description |
| --- | --- | --- | --- |
| `twist` | `f64` | `0.0` | The angle that the top turns (degrees). With a twist, the result is a mesh. |
| `slices` | `u32` | `0` | The number of sections between the bottom and the top of a twist. 0 gives about one step for each 6 degrees. |
| `scale_top` | `(f64, f64)` | `(1.0, 1.0)` | The size of the top, as a factor for x and y. (0, 0) makes a point. |
| `center` | `bool` | `false` | If this is true, the middle of the height is at z = 0. If not, the solid starts at z = 0. |

## Result

The solid. It is exact if the shape is exact and there is no twist.

## Errors

| Error | Cause |
| --- | --- |
| `extrude: a size is not possible` | The shape is empty, or the height is 0 or less in a mesh. |
| `extrude: Standard_ConstructionError: BRepSweep_Translation::Constructor` | The height is 0, in the exact kernel. |

## Example

```rust
let tile = badbloodcad.square(20.0, 10.0)?.extrude(3.0)?
let tower = badbloodcad.square(10.0, 10.0, center: true)?.extrude(30.0, twist: 90.0)?
let roof = badbloodcad.square(10.0, 10.0, center: true)?.extrude(6.0, scale_top: (0.0, 0.0))?
```

## See also

- [`Shape.extrude_edges`](Shape.extrude_edges.md): Extrude a flat shape, and make the edges at the top and at the bottom round or sloped.
- [`Shape.extrude_to`](Shape.extrude_to.md): Extrude a flat shape to a different flat shape at the height `h`.
- [`Shape.revolve`](Shape.revolve.md): Revolve a flat shape about the y axis.
- [`loft`](loft.md): Make one solid through many flat shapes at different heights.
- [`Shape.extrude_twisted`](Shape.extrude_twisted.md): Extrude a flat shape that turns while it goes up, and keep the solid exact.

[All functions](README.md)
