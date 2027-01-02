# Shape.add

Join two flat shapes.

```rust
pub fn Shape.add(a: Shape, b: Shape) -> Shape needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `a` | [`Shape`](types.md#shape) | The flat shape. |
| `b` | [`Shape`](types.md#shape) | The shape to add. |

## Result

The union. It is exact if the two shapes are exact and OCCT gives a correct result. If not, it has only polygons.

## Errors

The function has no errors of its own. An error can come only from the kernel. See [`Error`](types.md#error).

## Example

```rust
let key = badbloodcad.circle(d: 10.0)?.add(badbloodcad.square(20.0, 4.0)?.translate(y: -2.0)?)?
```

## See also

- [`union_shapes`](union_shapes.md): Join many flat shapes.
- [`Shape.cut`](Shape.cut.md): Remove one flat shape from a different flat shape.
- [`Shape.common`](Shape.common.md): Get the part that two flat shapes have in common.

[All functions](README.md)
