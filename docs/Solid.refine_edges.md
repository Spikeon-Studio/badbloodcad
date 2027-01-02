# Solid.refine_edges

Divide the edges of a mesh that are longer than a length.

```rust
pub fn Solid.refine_edges(a: Solid, max_length: f64) -> Solid needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `a` | [`Solid`](types.md#solid) | The solid. |
| `max_length` | `f64` | The largest length of an edge (mm). |

## Result

A mesh with the same surface. An exact solid does not change. To divide its mesh, call [`Solid.as_original`](Solid.as_original.md) first.

## Errors

| Error | Cause |
| --- | --- |
| `refine_edges: the length must be more than 0` | `max_length` is 0 or less, and the solid is a mesh. |

## Example

```rust
let bar = badbloodcad.cube(40.0, 5.0, 2.0)?.as_original()?.refine_edges(1.0)?
```

## See also

- [`Solid.refine_to_length`](Solid.refine_to_length.md): Divide the longest edge of each triangle of a mesh, until no edge is longer than a length.
- [`Solid.refine`](Solid.refine.md): Divide each edge of a mesh into equal parts.
- [`Solid.warp`](Solid.warp.md): Move each point of the mesh of a solid with a function.

[All functions](README.md)
