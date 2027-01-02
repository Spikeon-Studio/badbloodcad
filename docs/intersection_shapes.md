# intersection_shapes

Get the part that many flat shapes have in common.

```rust
pub fn intersection_shapes(items: Vec<Shape>) -> Shape needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `items` | [`Vec<Shape>`](types.md#shape) | The shapes. |

## Result

The common part. An empty list gives an empty shape.

## Errors

The function has no errors of its own. An error can come only from the kernel. See [`Error`](types.md#error).

## Example

```rust
let disc = badbloodcad.circle(r: 10.0)?
let parts: Vec<badbloodcad.Shape> = []
for a in [90.0f64, 210.0, 330.0] { parts.push(disc.translate(x: 5.0)?.rotate(a)?) }
let middle = badbloodcad.intersection_shapes(parts)?
```

## See also

- [`Shape.common`](Shape.common.md): Get the part that two flat shapes have in common.
- [`union_shapes`](union_shapes.md): Join many flat shapes.
- [`intersection`](intersection.md): Get the part that many solids have in common.

[All functions](README.md)
