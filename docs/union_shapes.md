# union_shapes

Join many flat shapes.

```rust
pub fn union_shapes(items: Vec<Shape>) -> Shape needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `items` | [`Vec<Shape>`](types.md#shape) | The shapes. |

## Result

The union. An empty list gives an empty shape.

## Errors

The function has no errors of its own. An error can come only from the kernel. See [`Error`](types.md#error).

## Example

```rust
let bar = badbloodcad.square(20.0, 4.0, center: true)?
let star = badbloodcad.union_shapes([bar, bar.rotate(60.0)?, bar.rotate(120.0)?])?
```

## See also

- [`Shape.add`](Shape.add.md): Join two flat shapes.
- [`difference_shapes`](difference_shapes.md): Remove many flat shapes from one flat shape.
- [`union`](union.md): Join many solids.

[All functions](README.md)
