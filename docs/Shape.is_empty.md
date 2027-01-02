# Shape.is_empty

Find if a flat shape has no area.

```rust
pub fn Shape.is_empty(a: Shape) -> bool needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `a` | [`Shape`](types.md#shape) | The flat shape. |

## Result

True if the shape is empty.

## Errors

The function has no errors of its own. An error can come only from the kernel. See [`Error`](types.md#error).

## Example

```rust
let plate = badbloodcad.square(10.0, 10.0)?
// an inset of 6 mm is too large for a square of 10 mm
let is_gone = plate.offset(-6.0)?.is_empty()?
```

## See also

- [`empty_shape`](empty_shape.md): Make a flat shape with no area.
- [`Shape.area`](Shape.area.md): Get the area of a flat shape.

[All functions](README.md)
