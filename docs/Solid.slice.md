# Solid.slice

Cut a solid at a height, and get the flat shape of the cut.

```rust
pub fn Solid.slice(a: Solid, z: f64) -> Shape needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `a` | [`Solid`](types.md#solid) | The solid. |
| `z` | `f64` | The height (mm). |

## Result

The shape. It is exact if the solid is exact. It is empty if the solid has no part at this height.

## Errors

The function has no errors of its own. An error can come only from the kernel. See [`Error`](types.md#error).

## Example

```rust
let cone = badbloodcad.conic(h: 10.0, d1: 10.0, d2: 0.0)?
let middle = cone.slice(5.0)?
```

## See also

- [`Solid.section`](Solid.section.md): Cut a solid with a plane, and get the flat shape of the cut.
- [`Solid.project`](Solid.project.md): Get the outline of a solid, as you see it from +z.

[All functions](README.md)
