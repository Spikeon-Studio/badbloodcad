# Shape.cut

Remove one flat shape from a different flat shape.

```rust
pub fn Shape.cut(a: Shape, b: Shape) -> Shape needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `a` | [`Shape`](types.md#shape) | The flat shape. |
| `b` | [`Shape`](types.md#shape) | The shape to remove. |

## Result

The part of the first shape that is outside `b`. It is exact if the two shapes are exact and OCCT gives a correct result. If not, it has only polygons.

## Errors

The function has no errors of its own. An error can come only from the kernel. See [`Error`](types.md#error).

## Example

```rust
let washer = badbloodcad.circle(d: 12.0)?.cut(badbloodcad.circle(d: 6.4)?)?
```

## See also

- [`difference_shapes`](difference_shapes.md): Remove many flat shapes from one flat shape.
- [`Shape.add`](Shape.add.md): Join two flat shapes.
- [`Shape.common`](Shape.common.md): Get the part that two flat shapes have in common.

[All functions](README.md)
