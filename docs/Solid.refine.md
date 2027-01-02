# Solid.refine

Divide each edge of a mesh into equal parts.

```rust
pub fn Solid.refine(a: Solid, parts: u32) -> Solid needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `a` | [`Solid`](types.md#solid) | The solid. |
| `parts` | `u32` | The number of parts for each edge, 1 or more. |

## Result

A mesh with the same surface. Each triangle becomes `parts` × `parts` triangles. An exact solid does not change. To divide its mesh, call [`Solid.as_original`](Solid.as_original.md) first.

## Errors

| Error | Cause |
| --- | --- |
| `refine: the number of parts must be 1 or more` | `parts` is 0, and the solid is a mesh. |

## Example

```rust
let fine = badbloodcad.cube(10.0, 10.0, 10.0)?.as_original()?.refine(3)?
```

## See also

- [`Solid.refine_edges`](Solid.refine_edges.md): Divide the edges of a mesh that are longer than a length.
- [`Solid.refine_to_length`](Solid.refine_to_length.md): Divide the longest edge of each triangle of a mesh, until no edge is longer than a length.
- [`Solid.smooth`](Solid.smooth.md): Make the surface of a mesh smooth.

[All functions](README.md)
