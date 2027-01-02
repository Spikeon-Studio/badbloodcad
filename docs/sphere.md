# sphere

Make a ball with its center at (0, 0, 0).

```rust
pub fn sphere(size: Round) -> Solid needs { Kernel } fails { Error }
```

## Options

Give the options as named arguments, or give one `Round`. Give one argument or more.

| Name | Type | Default | Description |
| --- | --- | --- | --- |
| `d` | `f64` | `1.0` | The diameter (mm). |
| `r` | `f64` | `0.0` | The radius (mm). If it is not 0, it has priority over `d`. |
| `segments` | `u32` | `0` | The number of lines for a full circle in the mesh kernel. 0 gives 64 lines. |
| `outer` | `bool` | `false` | This has no effect on a ball. |

## Result

The solid.

## Kernels

- **Exact:** The surface is a true ball.
- **Mesh:** The surface has triangles, with their corners on the true ball.

## Errors

| Error | Cause |
| --- | --- |
| `sphere: Standard_ConstructionError` | The radius is less than 0, in the exact kernel. |
| `sphere: a size is not possible` | The radius is 0 or less, in the mesh kernel. |

## Example

```rust
let ball = badbloodcad.sphere(d: 12.0)?
let half = ball.trim_by_plane(z: 1.0)?
```

## See also

- [`cylinder`](cylinder.md): Make a cylinder around the z axis.
- [`circle`](circle.md): Make a circle with its center at (0, 0).
- [`Solid.minkowski_sum`](Solid.minkowski_sum.md): Make a solid larger by the form of a different solid.

[All functions](README.md)
