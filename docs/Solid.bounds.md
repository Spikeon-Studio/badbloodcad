# Solid.bounds

Get the box that holds a solid.

```rust
pub fn Solid.bounds(a: Solid) -> Bounds needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `a` | [`Solid`](types.md#solid) | The solid. |

## Result

The smallest and the largest x, y, and z (mm).

## Errors

| Error | Cause |
| --- | --- |
| `bounds: the solid is empty` | The solid has no volume. |

## Example

```rust
let box = badbloodcad.cylinder(h: 10.0, d: 6.0)?.bounds()?
let height = box.z1 - box.z0
```

## See also

- [`Solid.align`](Solid.align.md): Move a solid, so that a side or the middle of its box is at a given position.
- [`Solid.is_empty`](Solid.is_empty.md): Find if a solid has no volume.
- [`Shape.bounds`](Shape.bounds.md): Get the box that holds a flat shape.

[All functions](README.md)
