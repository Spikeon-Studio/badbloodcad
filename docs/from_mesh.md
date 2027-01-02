# from_mesh

Make a solid from triangles.

The function joins points at the same position. Thus each triangle can have its own three points. If the triangles look to the inside, the function turns them.

```rust
pub fn from_mesh(m: Mesh) -> Solid needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `m` | [`Mesh`](types.md#mesh) | The mesh. It must be closed. |

## Result

A mesh. A mesh with no triangles gives an empty solid.

## Errors

| Error | Cause |
| --- | --- |
| `mesh: the mesh is not a closed manifold` | The mesh has a hole. |
| `mesh: a triangle does not have 3 points of the mesh` | A number in `triangles` is not the number of a point. |
| `mesh: a point is not a finite number` | A coordinate is not finite. |

## Example

```rust
let m = badbloodcad.Mesh {
    points: [0.0, 0.0, 0.0, 10.0, 0.0, 0.0, 0.0, 10.0, 0.0, 0.0, 0.0, 10.0],
    triangles: [0, 2, 1, 0, 1, 3, 1, 2, 3, 2, 0, 3],
}
let corner = badbloodcad.from_mesh(m)?
```

## See also

- [`load_stl`](load_stl.md): Make a solid from a binary STL file.
- [`Solid.mesh`](Solid.mesh.md): Get the triangles of a solid.
- [`Mesh.is_closed`](Mesh.is_closed.md): Find if a mesh has no hole.

[All functions](README.md)
