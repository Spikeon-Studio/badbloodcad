# Mesh.tidy

Join the points of a mesh that are at the same position, and remove the triangles with no area or no volume.

The kernel does this for the mesh of each exact solid. Use this function for a mesh from a different source, for example from [`read_stl`](read_stl.md).

```rust
pub fn Mesh.tidy(m: Mesh) -> Mesh
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `m` | [`Mesh`](types.md#mesh) | The mesh. |

## Result

The new mesh. Points that are nearer than 0.00002 mm become one point.

## Kernels

You can use this function without a kernel.

## Errors

This function has no errors.

## Example

```rust
// two triangles that do not share their points
let square = badbloodcad.Mesh {
    points: [0.0, 0.0, 0.0, 5.0, 0.0, 0.0, 5.0, 5.0, 0.0, 0.0, 0.0, 0.0, 5.0, 5.0, 0.0, 0.0, 5.0, 0.0],
    triangles: [0, 1, 2, 3, 4, 5],
}
let small = square.tidy()
```

## See also

- [`from_mesh`](from_mesh.md): Make a solid from triangles.
- [`read_stl`](read_stl.md): Read the triangles of a binary STL file.
- [`Mesh.is_closed`](Mesh.is_closed.md): Find if a mesh has no hole.

[All functions](README.md)
