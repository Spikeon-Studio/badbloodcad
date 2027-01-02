# union

Join many solids.

```rust
pub fn union(items: Vec<Solid>) -> Solid needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `items` | [`Vec<Solid>`](types.md#solid) | The solids. |

## Result

The union. An empty list gives an empty solid.

## Errors

The function has no errors of its own. An error can come only from the kernel. See [`Error`](types.md#error).

## Example

```rust
let pins: Vec<badbloodcad.Solid> = []
for x in [0.0f64, 10.0, 20.0] { pins.push(badbloodcad.cylinder(h: 8.0, d: 3.0)?.translate(x: x)?) }
pins.push(badbloodcad.cube(24.0, 4.0, 2.0)?.translate(x: -2.0, y: -2.0)?)
let comb = badbloodcad.union(pins)?
```

## See also

- [`Solid.add`](Solid.add.md): Join two solids.
- [`compose`](compose.md): Put many solids into one solid, with no boolean.
- [`join_touching`](join_touching.md): Join solids that touch only on full faces.
- [`fuse_all`](fuse_all.md): Join exact solids one after the other, with a check of each step.

[All functions](README.md)
