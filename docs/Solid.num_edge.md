# Solid.num_edge

Get the number of edges in the mesh of a solid.

These are the edges of the triangles. For the edges of an exact solid, use [`Solid.edges`](Solid.edges.md).

```rust
pub fn Solid.num_edge(a: Solid) -> u64 needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `a` | [`Solid`](types.md#solid) | The solid. |

## Result

The number of edges.

## Errors

The function has no errors of its own. An error can come only from the kernel. See [`Error`](types.md#error).

## Example

```rust
let edges = badbloodcad.cube(1.0, 1.0, 1.0)?.num_edge()?
```

## See also

- [`Solid.num_vert`](Solid.num_vert.md): Get the number of points in the mesh of a solid.
- [`Solid.num_tri`](Solid.num_tri.md): Get the number of triangles in the mesh of a solid.
- [`Solid.edges`](Solid.edges.md): Find the edges of an exact solid.

[All functions](README.md)
