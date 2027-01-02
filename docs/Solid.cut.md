# Solid.cut

Remove one solid from a different solid.

```rust
pub fn Solid.cut(a: Solid, b: Solid) -> Solid needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `a` | [`Solid`](types.md#solid) | The solid. |
| `b` | [`Solid`](types.md#solid) | The solid to remove. |

## Result

The part of the first solid that is outside `b`. It is exact if the two solids are exact and OCCT gives a correct result. If not, it is a mesh.

## Errors

The function has no errors of its own. An error can come only from the kernel. See [`Error`](types.md#error).

## Notes

Make the cutter longer than the part. If two faces are in the same plane, the result can have a thin layer.

## Example

```rust
let plate = badbloodcad.cube(20.0, 20.0, 3.0, center: true)?
let part = plate.cut(badbloodcad.cylinder(h: 10.0, d: 5.0, center: true)?)?
```

## See also

- [`difference`](difference.md): Remove many solids from one solid.
- [`Solid.split`](Solid.split.md): Divide a solid with a different solid.
- [`Solid.common`](Solid.common.md): Get the part that two solids have in common.

[All functions](README.md)
