# hull

Make the smallest convex solid that holds all the solids.

```rust
pub fn hull(items: Vec<Solid>) -> Solid needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `items` | [`Vec<Solid>`](types.md#solid) | The solids. |

## Result

A mesh. An empty list gives an empty solid.

## Errors

The function has no errors of its own. An error can come only from the kernel. See [`Error`](types.md#error).

## Example

```rust
let ends: Vec<badbloodcad.Solid> = []
for x in [0.0f64, 20.0] { ends.push(badbloodcad.cylinder(h: 5.0, d: 8.0)?.translate(x: x)?) }
let link = badbloodcad.hull(ends)?
```

## See also

- [`hull_points`](hull_points.md): Make the smallest convex solid that holds all the points.
- [`hull2d`](hull2d.md): Make the smallest convex flat shape that holds all the shapes.
- [`union`](union.md): Join many solids.

[All functions](README.md)
