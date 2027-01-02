# conic

Make a cone, or a cone with a flat top, around the z axis.

End 1 is the bottom, and end 2 is the top. To make a sharp point, set the diameter of one end to 0.

```rust
pub fn conic(size: Conic) -> Solid needs { Kernel } fails { Error }
```

## Options

Give the options as named arguments, or give one `Conic`. Give one argument or more.

| Name | Type | Default | Description |
| --- | --- | --- | --- |
| `h` | `f64` | `1.0` | The height (mm). |
| `d1` | `f64` | `1.0` | The diameter of the bottom (mm). |
| `d2` | `f64` | `1.0` | The diameter of the top (mm). |
| `r1` | `f64` | `0.0` | The radius of the bottom (mm). If it is not 0, it has priority over `d1`. |
| `r2` | `f64` | `0.0` | The radius of the top (mm). If it is not 0, it has priority over `d2`. |
| `center` | `bool` | `false` | If this is true, the middle of the height is at z = 0. If not, the solid starts at z = 0. |
| `segments` | `u32` | `0` | The number of flat sides in the mesh kernel. 0 gives 64 sides. |
| `outer` | `bool` | `false` | If this is true, the flat sides touch the true circle from the outside. Use this for a hole. Only the mesh kernel uses it. |

## Result

The solid.

## Kernels

- **Exact:** The side is a true cone. `segments` and `outer` have no effect.
- **Mesh:** The side has flat sides, with their corners on the true circles. With `outer`, the sides touch the true cone from the outside.

## Errors

| Error | Cause |
| --- | --- |
| `cylinder: Standard_DomainError: cone with negative or too small radius` | A radius is less than 0, in the exact kernel. |
| `cylinder: a size is not possible` | A radius is less than 0, or the height is 0 or less, in the mesh kernel. |

## Example

```rust
let funnel = badbloodcad.conic(h: 12.0, d1: 4.0, d2: 20.0)?
let point = badbloodcad.conic(h: 5.0, d1: 6.0, d2: 0.0)?
```

## See also

- [`cylinder`](cylinder.md): Make a cylinder around the z axis.
- [`Shape.extrude`](Shape.extrude.md): Extrude a flat shape up from z = 0 to the height `h`.

[All functions](README.md)
