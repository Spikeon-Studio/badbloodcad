# Solid.refine_to_length

Divide the longest edge of each triangle of a mesh, until no edge is longer than a length.

This gives triangles with a better form than [`Solid.refine_edges`](Solid.refine_edges.md) if the triangles are long and thin.

```rust
pub fn Solid.refine_to_length(a: Solid, length: f64) -> Solid needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `a` | [`Solid`](types.md#solid) | The solid. |
| `length` | `f64` | The largest length of an edge (mm). |

## Result

A mesh with the same surface. An exact solid does not change. To divide its mesh, call [`Solid.as_original`](Solid.as_original.md) first.

## Errors

| Error | Cause |
| --- | --- |
| `refine_to_length: the length must be more than 0` | `length` is 0 or less, and the solid is a mesh. |

## Example

```rust
let bar = badbloodcad.cube(40.0, 5.0, 2.0)?.as_original()?.refine_to_length(2.0)?
```

## See also

- [`Solid.refine_edges`](Solid.refine_edges.md): Divide the edges of a mesh that are longer than a length.
- [`Solid.refine`](Solid.refine.md): Divide each edge of a mesh into equal parts.
- [`Shape.refine_to_length`](Shape.refine_to_length.md): Divide the lines of a flat shape that are longer than a length into equal parts.

[All functions](README.md)
