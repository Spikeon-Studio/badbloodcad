# Shape.extrude_edges

Extrude a flat shape, and make the edges at the top and at the bottom round or sloped.

The side faces follow the shape. The convex corners of the shape also get the radius.

```rust
pub fn Shape.extrude_edges(a: Shape, h: f64, radius: f64, options: EndEdges = EndEdges {}) -> Solid needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `a` | [`Shape`](types.md#shape) | The flat shape. |
| `h` | `f64` | The full height (mm). |
| `radius` | `f64` | The radius of the round edges, or the size of the slope (mm). If the two ends have such edges, it must be less than half of the height. |

## Options

Give the options as named arguments, or give one `EndEdges`.

| Name | Type | Default | Description |
| --- | --- | --- | --- |
| `style` | [`EdgeStyle`](types.md#edgestyle) | `.Round` | The form of the edges: `.Round`, or `.Chamfer` for a slope of 45 degrees. |
| `top` | `bool` | `true` | If this is false, the top keeps its sharp edges. |
| `bottom` | `bool` | `true` | If this is false, the bottom keeps its sharp edges, for example for the face on the print bed. |
| `segments` | `u32` | `0` | The number of lines for a full circle in a mesh. 0 gives the default number. |

## Result

The solid. With round edges, the result of an exact shape is exact. With `.Chamfer`, the result is a mesh.

## Errors

| Error | Cause |
| --- | --- |
| `extrude_edges: the radius must be more than 0 and less than half of the height` | The radius is not in this range. If `top` or `bottom` is false, the radius can be more than half of the height. |

## Example

```rust
let plate = badbloodcad.square(30.0, 20.0)?
let soft = plate.extrude_edges(6.0, 1.5)?
let flat_bottom = plate.extrude_edges(6.0, 1.5, style: .Chamfer, bottom: false)?
```

## See also

- [`Shape.round_top`](Shape.round_top.md): Extrude a flat shape up from z = 0, and make its top edges round.
- [`Solid.fillet`](Solid.fillet.md): Make edges of an exact solid round.
- [`Solid.chamfer`](Solid.chamfer.md): Cut edges of an exact solid at 45 degrees.

[All functions](README.md)
