# Solid.tag

Give a name to all the faces of an exact solid.

The faces keep the name in a boolean, a move, a fillet, and a chamfer. Then [`Solid.edges`](Solid.edges.md) can find where two parts meet.

```rust
pub fn Solid.tag(a: Solid, name: str) -> Solid needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `a` | [`Solid`](types.md#solid) | The solid. |
| `name` | `str` | The name. It must not be empty. |

## Result

The same solid with the name.

## Kernels

This function is only for the exact kernel, `Kernel.Exact`.

## Errors

| Error | Cause |
| --- | --- |
| `tag: the name is empty` | `name` has no characters. |
| `tag: the solid is not exact` | The solid is a mesh. |

## Example

```rust
let base = badbloodcad.cube(20.0, 20.0, 5.0)?.tag("base")?
let wall = badbloodcad.cube(20.0, 4.0, 20.0)?.tag("wall")?
let part = base.add(wall)?
let corner = part.edges(between: ("base", "wall"), kind: .Concave)?
```

## See also

- [`Solid.edges`](Solid.edges.md): Find the edges of an exact solid.
- [`Solid.fillet`](Solid.fillet.md): Make edges of an exact solid round.

[All functions](README.md)
