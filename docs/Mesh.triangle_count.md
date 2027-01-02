# Mesh.triangle_count

Get the number of triangles in a mesh.

```rust
pub fn Mesh.triangle_count(m: Mesh) -> u64
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `m` | [`Mesh`](types.md#mesh) | The mesh. |

## Result

The number.

## Kernels

You can use this function without a kernel.

## Errors

This function has no errors.

## Example

```rust
let m = badbloodcad.cube(10.0, 10.0, 10.0)?.mesh()?
let size = 84 + 50 * m.triangle_count()
```

## See also

- [`Solid.num_tri`](Solid.num_tri.md): Get the number of triangles in the mesh of a solid.
- [`Mesh.volume`](Mesh.volume.md): Get the volume that the triangles of a mesh close.
- [`stl_bytes`](stl_bytes.md): Get the binary STL file of a mesh.

[All functions](README.md)
