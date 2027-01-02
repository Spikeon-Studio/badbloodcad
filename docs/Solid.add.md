# Solid.add

Join two solids.

```rust
pub fn Solid.add(a: Solid, b: Solid) -> Solid needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `a` | [`Solid`](types.md#solid) | The solid. |
| `b` | [`Solid`](types.md#solid) | The solid to add. |

## Result

The union. It is exact if the two solids are exact and OCCT gives a correct result. If not, it is a mesh.

## Errors

The function has no errors of its own. An error can come only from the kernel. See [`Error`](types.md#error).

## Example

```rust
let plate = badbloodcad.cube(20.0, 20.0, 3.0)?
let part = plate.add(badbloodcad.cylinder(h: 10.0, d: 6.0)?.translate(x: 10.0, y: 10.0)?)?
```

## See also

- [`union`](union.md): Join many solids.
- [`join_touching`](join_touching.md): Join solids that touch only on full faces.
- [`compose`](compose.md): Put many solids into one solid, with no boolean.
- [`Solid.cut`](Solid.cut.md): Remove one solid from a different solid.

[All functions](README.md)
