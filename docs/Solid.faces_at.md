# Solid.faces_at

Get the two faces that meet at an edge.

```rust
pub fn Solid.faces_at(a: Solid, edge: Edge) -> Vec<Face> needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `a` | [`Solid`](types.md#solid) | The solid. |
| `edge` | [`Edge`](types.md#edge) | An edge, from [`Solid.edges`](Solid.edges.md) of this solid. |

## Result

The two faces. If the edge is not from this solid, the result is empty.

## Kernels

This function is only for the exact kernel, `Kernel.Exact`.

## Errors

| Error | Cause |
| --- | --- |
| `faces_at: the solid is not exact` | The solid is a mesh. |

## Example

```rust
let block = badbloodcad.cube(10.0, 10.0, 10.0)?
let pair = block.faces_at(block.edges()?[0])?
```

## See also

- [`Solid.edges`](Solid.edges.md): Find the edges of an exact solid.
- [`Face.normal`](Face.normal.md): Get the direction that is square to a face at a point.
- [`Solid.faces`](Solid.faces.md): Get the faces of an exact solid.

[All functions](README.md)
