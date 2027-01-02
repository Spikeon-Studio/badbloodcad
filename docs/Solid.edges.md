# Solid.edges

Find the edges of an exact solid.

The result has only the edges between two faces that are not smooth. Thus it does not have the line where a round face touches a flat face.

```rust
pub fn Solid.edges(a: Solid, filter: EdgeFilter = EdgeFilter {}) -> Vec<Edge> needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `a` | [`Solid`](types.md#solid) | The solid. |

## Options

Give the options as named arguments, or give one `EdgeFilter`.

| Name | Type | Default | Description |
| --- | --- | --- | --- |
| `between` | `(str, str)` | `("", "")` | Two names from [`Solid.tag`](Solid.tag.md). The result has only the edges where a face with the first name meets a face with the second name. Two empty names select all the edges. |
| `kind` | [`EdgeKind`](types.md#edgekind) | `.Any` | The edges to select: `.Any`, `.Convex`, or `.Concave`. |
| `turn` | `f64` | `0.0` | The result has only the edges where the surface turns more than this angle (degrees). An edge of a block turns 90 degrees. |

## Result

The edges. Give them to [`Solid.fillet`](Solid.fillet.md) or to [`Solid.chamfer`](Solid.chamfer.md).

## Kernels

This function is only for the exact kernel, `Kernel.Exact`. A mesh has no edges.

## Errors

| Error | Cause |
| --- | --- |
| `edges: the solid is not exact` | The solid is a mesh. |
| `edges: give two names, or no name` | Only one of the two names is empty. |

## Notes

To select the edges inside one part, give the same name two times.

## Example

```rust
let plate = badbloodcad.cube(30.0, 30.0, 4.0)?.tag("plate")?
let post = badbloodcad.cylinder(h: 20.0, d: 8.0)?.translate(x: 15.0, y: 15.0)?.tag("post")?
let part = plate.add(post)?
// make the corner where the post meets the plate round
let strong = part.fillet(2.0, part.edges(between: ("plate", "post"), kind: .Concave)?)?
```

## See also

- [`Solid.tag`](Solid.tag.md): Give a name to all the faces of an exact solid.
- [`Solid.fillet`](Solid.fillet.md): Make edges of an exact solid round.
- [`Solid.chamfer`](Solid.chamfer.md): Cut edges of an exact solid at 45 degrees.

[All functions](README.md)
