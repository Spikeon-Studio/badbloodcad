# circle

Make a circle with its center at (0, 0).

```rust
pub fn circle(size: Round) -> Shape needs { Kernel } fails { Error }
```

## Options

Give the options as named arguments, or give one `Round`. Give one argument or more.

| Name | Type | Default | Description |
| --- | --- | --- | --- |
| `d` | `f64` | `1.0` | The diameter (mm). |
| `r` | `f64` | `0.0` | The radius (mm). If it is not 0, it has priority over `d`. |
| `segments` | `u32` | `0` | The number of lines for a full circle in the mesh kernel. 0 gives 64 lines. |
| `outer` | `bool` | `false` | If this is true, the lines of a circle touch the true circle from the outside. Use this for a hole. Only the mesh kernel uses it. |

## Result

The shape.

## Kernels

- **Exact:** The shape is a true circle. `segments` and `outer` have no effect.
- **Mesh:** The shape is a polygon with its corners on the true circle. With `outer`, its lines touch the true circle from the outside.

## Errors

| Error | Cause |
| --- | --- |
| `circle: Standard_ConstructionError: gp_Circ() - radius should be positive number` | The radius is less than 0, in the exact kernel. |
| `circle: Standard_ConstructionError: gp_Dir2d() - input vector has zero norm` | The radius is 0, in the exact kernel. |

## Example

```rust
let ring = badbloodcad.circle(d: 20.0)?.cut(badbloodcad.circle(d: 14.0)?)?
```

## See also

- [`square`](square.md): Make a rectangle in the xy plane.
- [`cylinder`](cylinder.md): Make a cylinder around the z axis.
- [`Shape.revolve`](Shape.revolve.md): Revolve a flat shape about the y axis.

[All functions](README.md)
