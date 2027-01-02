# Solid.chamfer

Cut edges of an exact solid at 45 degrees.

```rust
pub fn Solid.chamfer(a: Solid, distance: f64, edges: Vec<Edge>) -> Solid needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `a` | [`Solid`](types.md#solid) | The solid. |
| `distance` | `f64` | The size of the cut on each of the two faces (mm). |
| `edges` | [`Vec<Edge>`](types.md#edge) | The edges, from [`Solid.edges`](Solid.edges.md) of this solid. An empty list gives the solid with no change. |

## Result

An exact solid.

## Kernels

This function is only for the exact kernel, `Kernel.Exact`.

## Errors

| Error | Cause |
| --- | --- |
| `chamfer: the solid is not exact` | The solid is a mesh. |
| `chamfer: Standard_Failure: There are no suitable edges for chamfer or fillet` | The edges are not from this solid. |
| `chamfer: OCCT can not make it: the size can be too large for a face` | The distance is 0 or less, or it does not fit on a face. |

## Example

```rust
let post = badbloodcad.cylinder(h: 10.0, d: 8.0)?
let pin = post.chamfer(1.0, post.edges()?)?
```

## See also

- [`Solid.fillet`](Solid.fillet.md): Make edges of an exact solid round.
- [`Solid.edges`](Solid.edges.md): Find the edges of an exact solid.
- [`Shape.extrude_edges`](Shape.extrude_edges.md): Extrude a flat shape, and make the edges at the top and at the bottom round or sloped.

[All functions](README.md)
