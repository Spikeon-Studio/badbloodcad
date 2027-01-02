# Solid.split

Divide a solid with a different solid.

```rust
pub fn Solid.split(a: Solid, cutter: Solid) -> (Solid, Solid) needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `a` | [`Solid`](types.md#solid) | The solid. |
| `cutter` | [`Solid`](types.md#solid) | The solid that divides. |

## Result

Two solids: the part inside `cutter`, and the part outside it.

## Errors

The function has no errors of its own. An error can come only from the kernel. See [`Error`](types.md#error).

## Example

```rust
let plate = badbloodcad.cube(20.0, 20.0, 4.0, center: true)?
let parts = plate.split(badbloodcad.cylinder(h: 10.0, d: 8.0, center: true)?)?
let plug = parts.0
let frame = parts.1
```

## See also

- [`Solid.split_by_plane`](Solid.split_by_plane.md): Divide a solid with a plane.
- [`Solid.cut`](Solid.cut.md): Remove one solid from a different solid.
- [`Solid.common`](Solid.common.md): Get the part that two solids have in common.

[All functions](README.md)
