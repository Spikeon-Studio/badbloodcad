# Solid.project

Get the outline of a solid, as you see it from +z.

```rust
pub fn Solid.project(a: Solid) -> Shape needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `a` | [`Solid`](types.md#solid) | The solid. |

## Result

The shape. It has only polygons, so it is not exact.

## Errors

The function has no errors of its own. An error can come only from the kernel. See [`Error`](types.md#error).

## Example

```rust
let part = badbloodcad.cube(20.0, 10.0, 3.0)?.add(badbloodcad.cylinder(h: 9.0, d: 4.0)?.translate(x: 20.0, y: 5.0)?)?
let shadow = part.project()?
```

## See also

- [`Solid.slice`](Solid.slice.md): Cut a solid at a height, and get the flat shape of the cut.
- [`Solid.section`](Solid.section.md): Cut a solid with a plane, and get the flat shape of the cut.
- [`Shape.extrude`](Shape.extrude.md): Extrude a flat shape up from z = 0 to the height `h`.

[All functions](README.md)
