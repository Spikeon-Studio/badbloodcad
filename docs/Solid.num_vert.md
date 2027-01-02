# Solid.num_vert

Get the number of points in the mesh of a solid.

```rust
pub fn Solid.num_vert(a: Solid) -> u64 needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `a` | [`Solid`](types.md#solid) | The solid. |

## Result

The number of points.

## Errors

The function has no errors of its own. An error can come only from the kernel. See [`Error`](types.md#error).

## Example

```rust
let points = badbloodcad.cube(1.0, 1.0, 1.0)?.num_vert()?
```

## See also

- [`Solid.num_edge`](Solid.num_edge.md): Get the number of edges in the mesh of a solid.
- [`Solid.num_tri`](Solid.num_tri.md): Get the number of triangles in the mesh of a solid.
- [`Solid.mesh`](Solid.mesh.md): Get the triangles of a solid.

[All functions](README.md)
