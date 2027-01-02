# difference_shapes

Remove many flat shapes from one flat shape.

```rust
pub fn difference_shapes(base: Shape, cutters: Vec<Shape>) -> Shape needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `base` | [`Shape`](types.md#shape) | The shape to cut. |
| `cutters` | [`Vec<Shape>`](types.md#shape) | The shapes to remove. |

## Result

The part of `base` that is outside all the cutters. An empty list gives `base`.

## Errors

The function has no errors of its own. An error can come only from the kernel. See [`Error`](types.md#error).

## Example

```rust
let hole = badbloodcad.circle(d: 3.0)?
let plate = badbloodcad.difference_shapes(badbloodcad.square(30.0, 10.0)?, [
    hole.translate(x: 5.0, y: 5.0)?,
    hole.translate(x: 25.0, y: 5.0)?,
])?
```

## See also

- [`Shape.cut`](Shape.cut.md): Remove one flat shape from a different flat shape.
- [`union_shapes`](union_shapes.md): Join many flat shapes.
- [`difference`](difference.md): Remove many solids from one solid.

[All functions](README.md)
