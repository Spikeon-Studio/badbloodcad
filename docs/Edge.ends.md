# Edge.ends

Get the two ends of an edge, with the direction of the edge at each end.

```rust
pub fn Edge.ends(e: Edge) -> (EdgeEnd, EdgeEnd) needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `e` | [`Edge`](types.md#edge) | The edge. |

## Result

The start and the end, each as an [`EdgeEnd`](types.md#edgeend). The two ends of a closed edge, for example a circle, are at the same point.

## Kernels

This function is only for the exact kernel, `Kernel.Exact`.

## Errors

The function has no errors of its own. An error can come only from the kernel. See [`Error`](types.md#error).

## Notes

Two edges make one smooth curve if they have an end at the same point with the same direction there.

## Example

```rust
let edge = badbloodcad.cube(10.0, 10.0, 10.0)?.edges()?[0]
let (start, end) = edge.ends()?
let same = start.direction == end.direction // a straight edge has one direction
```

## See also

- [`Edge.points`](Edge.points.md): Get points along an edge, from its start to its end.
- [`Solid.edges`](Solid.edges.md): Find the edges of an exact solid.
- [`Solid.faces_at`](Solid.faces_at.md): Get the two faces that meet at an edge.

[All functions](README.md)
