# Shape.revolve

Revolve a flat shape about the y axis.

The x axis of the shape is the radius, and the y axis of the shape becomes the z axis of the solid.

```rust
pub fn Shape.revolve(a: Shape, by: Turn = Turn {}) -> Solid needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `a` | [`Shape`](types.md#shape) | The flat shape. |

## Options

Give the options as named arguments, or give one `Turn`.

| Name | Type | Default | Description |
| --- | --- | --- | --- |
| `z` | `f64` | `360.0` | The angle of the revolution (degrees). |
| `segments` | `u32` | `0` | The number of flat sides for a full circle in the mesh kernel. 0 gives 64 sides. |

## Result

The solid. Its axis is the z axis.

## Kernels

- **Exact:** All of the shape must have an x of 0 or more.
- **Mesh:** The function uses only the part of the shape with an x of more than 0.

## Errors

| Error | Cause |
| --- | --- |
| `revolve: a size is not possible` | The shape is empty. |
| `revolve: StdFail_NotDone: BRep_API: command not done` | The shape crosses the y axis, in the exact kernel. |
| `revolve: Standard_ConstructionError: BRepSweep_Rotation::Constructor` | The angle is 0, in the exact kernel. |

## Example

```rust
let ring = badbloodcad.circle(d: 4.0)?.translate(x: 10.0)?.revolve()?
let part = badbloodcad.square(5.0, 8.0)?.revolve(z: 90.0)?
```

## See also

- [`sweep`](sweep.md): Move a flat shape along a path, and make the solid that it fills.
- [`cylinder`](cylinder.md): Make a cylinder around the z axis.
- [`Shape.extrude`](Shape.extrude.md): Extrude a flat shape up from z = 0 to the height `h`.

[All functions](README.md)
