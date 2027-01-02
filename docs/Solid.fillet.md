# Solid.fillet

Make edges of an exact solid round.

```rust
pub fn Solid.fillet(a: Solid, radius: f64, edges: Vec<Edge>) -> Solid needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `a` | [`Solid`](types.md#solid) | The solid. |
| `radius` | `f64` | The radius (mm). |
| `edges` | [`Vec<Edge>`](types.md#edge) | The edges, from [`Solid.edges`](Solid.edges.md) of this solid. An empty list gives the solid with no change. |

## Result

An exact solid.

## Kernels

This function is only for the exact kernel, `Kernel.Exact`.

## Errors

| Error | Cause |
| --- | --- |
| `fillet: the solid is not exact` | The solid is a mesh. |
| `fillet: Standard_Failure: There are no suitable edges for chamfer or fillet` | The edges are not from this solid. |
| `fillet: OCCT can not make it: the size can be too large for a face` | The radius is 0 or less, or it does not fit on a face. |

## Example

```rust
let block = badbloodcad.cube(20.0, 10.0, 5.0)?
let soft = block.fillet(1.0, block.edges()?)?
```

## See also

- [`Solid.chamfer`](Solid.chamfer.md): Cut edges of an exact solid at 45 degrees.
- [`Solid.edges`](Solid.edges.md): Find the edges of an exact solid.
- [`Shape.round_top`](Shape.round_top.md): Extrude a flat shape up from z = 0, and make its top edges round.

[All functions](README.md)
