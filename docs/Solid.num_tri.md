# Solid.num_tri

Get the number of triangles in the mesh of a solid.

```rust
pub fn Solid.num_tri(a: Solid) -> u64 needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `a` | [`Solid`](types.md#solid) | The solid. |

## Result

The number of triangles.

## Errors

The function has no errors of its own. An error can come only from the kernel. See [`Error`](types.md#error).

## Example

```rust
let triangles = badbloodcad.cube(1.0, 1.0, 1.0)?.num_tri()?
```

## See also

- [`Solid.num_vert`](Solid.num_vert.md): Get the number of points in the mesh of a solid.
- [`Solid.num_edge`](Solid.num_edge.md): Get the number of edges in the mesh of a solid.
- [`Mesh.triangle_count`](Mesh.triangle_count.md): Get the number of triangles in a mesh.

[All functions](README.md)
