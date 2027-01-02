# cylinder

Make a cylinder around the z axis.

```rust
pub fn cylinder(size: Cylinder) -> Solid needs { Kernel } fails { Error }
```

## Options

Give the options as named arguments, or give one `Cylinder`. Give one argument or more.

| Name | Type | Default | Description |
| --- | --- | --- | --- |
| `h` | `f64` | `1.0` | The height (mm). |
| `d` | `f64` | `1.0` | The diameter (mm). |
| `r` | `f64` | `0.0` | The radius (mm). If it is not 0, it has priority over `d`. |
| `center` | `bool` | `false` | If this is true, the middle of the height is at z = 0. If not, the solid starts at z = 0. |
| `segments` | `u32` | `0` | The number of flat sides in the mesh kernel. 0 gives 64 sides. |
| `outer` | `bool` | `false` | If this is true, the flat sides touch the true circle from the outside. Use this for a hole. Only the mesh kernel uses it. |

## Result

The solid.

## Kernels

- **Exact:** The side is a true cylinder. `segments` and `outer` have no effect.
- **Mesh:** The side has flat sides, with their corners on the true circle. Thus the solid is smaller than the true cylinder. With `outer`, it is larger.

## Errors

| Error | Cause |
| --- | --- |
| `cylinder: Standard_ConstructionError` | The radius is less than 0, in the exact kernel. |
| `cylinder: a size is not possible` | The radius or the height is 0 or less, in the mesh kernel. |

## Example

```rust
let post = badbloodcad.cylinder(h: 10.0, d: 5.0)?
let plate = badbloodcad.cube(20.0, 20.0, 4.0, center: true)?
let hole = badbloodcad.cylinder(h: 10.0, d: 3.2, center: true, outer: true)?
let part = plate.cut(hole)?
```

## See also

- [`conic`](conic.md): Make a cone, or a cone with a flat top, around the z axis.
- [`sphere`](sphere.md): Make a ball with its center at (0, 0, 0).
- [`Shape.extrude`](Shape.extrude.md): Extrude a flat shape up from z = 0 to the height `h`.

[All functions](README.md)
