# Shape.common

Get the part that two flat shapes have in common.

```rust
pub fn Shape.common(a: Shape, b: Shape) -> Shape needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `a` | [`Shape`](types.md#shape) | The flat shape. |
| `b` | [`Shape`](types.md#shape) | The other shape. |

## Result

The common part. It is empty if the shapes do not overlap. It is exact if the two shapes are exact and OCCT gives a correct result. If not, it has only polygons.

## Errors

The function has no errors of its own. An error can come only from the kernel. See [`Error`](types.md#error).

## Example

```rust
// a shaft with a flat side
let shaft = badbloodcad.circle(d: 5.0)?.common(badbloodcad.square(5.0, 5.0)?.translate(x: -2.5, y: -3.0)?)?
```

## See also

- [`intersection_shapes`](intersection_shapes.md): Get the part that many flat shapes have in common.
- [`Shape.cut`](Shape.cut.md): Remove one flat shape from a different flat shape.
- [`Shape.add`](Shape.add.md): Join two flat shapes.

[All functions](README.md)
