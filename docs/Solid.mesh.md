# Solid.mesh

Get the triangles of a solid.

```rust
pub fn Solid.mesh(a: Solid) -> Mesh needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `a` | [`Solid`](types.md#solid) | The solid. |

## Result

The points and the triangles.

## Kernels

- **Exact:** OCCT makes the triangles one time, with the tolerance at that time. See [`set_tolerance`](set_tolerance.md).
- **Mesh:** The function gives the mesh of the solid.

## Errors

The function has no errors of its own. An error can come only from the kernel. See [`Error`](types.md#error).

## Example

```rust
let m = badbloodcad.cube(10.0, 10.0, 10.0)?.mesh()?
let first = m.corner(0)
```

## See also

- [`from_mesh`](from_mesh.md): Make a solid from triangles.
- [`Solid.stl`](Solid.stl.md): Get the binary STL file of a solid.
- [`Mesh.volume`](Mesh.volume.md): Get the volume that the triangles of a mesh close.
- [`set_tolerance`](set_tolerance.md): Change the tolerances of the kernel.

[All functions](README.md)
