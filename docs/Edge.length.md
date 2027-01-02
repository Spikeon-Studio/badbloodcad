# Edge.length

Get the length of an edge.

```rust
pub fn Edge.length(e: Edge) -> f64 needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `e` | [`Edge`](types.md#edge) | The edge. |

## Result

The length (mm).

## Kernels

This function is only for the exact kernel, `Kernel.Exact`.

## Errors

The function has no errors of its own. An error can come only from the kernel. See [`Error`](types.md#error).

## Example

```rust
let edges = badbloodcad.cube(20.0, 10.0, 5.0)?.edges()?
let sum: f64 = 0.0
for e in edges { sum += e.length()? }
```

## See also

- [`Edge.points`](Edge.points.md): Get points along an edge, from its start to its end.
- [`Solid.edges`](Solid.edges.md): Find the edges of an exact solid.

[All functions](README.md)
