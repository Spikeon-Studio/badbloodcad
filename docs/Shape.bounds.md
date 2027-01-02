# Shape.bounds

Get the box that holds a flat shape.

```rust
pub fn Shape.bounds(a: Shape) -> Bounds needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `a` | [`Shape`](types.md#shape) | The flat shape. |

## Result

The smallest and the largest x and y (mm). `z0` and `z1` are 0.

## Errors

| Error | Cause |
| --- | --- |
| `bounds: the shape is empty` | The shape has no area. |

## Example

```rust
let box = badbloodcad.circle(d: 10.0)?.translate(x: 5.0)?.bounds()?
let width = box.x1 - box.x0
```

## See also

- [`Shape.align`](Shape.align.md): Move a flat shape, so that a side or the middle of its box is at a given position.
- [`Shape.area`](Shape.area.md): Get the area of a flat shape.
- [`Solid.bounds`](Solid.bounds.md): Get the box that holds a solid.

[All functions](README.md)
