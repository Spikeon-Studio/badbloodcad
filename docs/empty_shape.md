# empty_shape

Make a flat shape with no area.

Use this as the first value of a loop that adds shapes.

```rust
pub fn empty_shape() -> Shape needs { Kernel } fails { Error }
```

## Result

The empty shape.

## Errors

The function has no errors of its own. An error can come only from the kernel. See [`Error`](types.md#error).

## Example

```rust
let holes = badbloodcad.empty_shape()?
for k in 0..3 { holes = holes.add(badbloodcad.circle(d: 3.0)?.translate(x: k.to_f64() * 8.0)?)? }
```

## See also

- [`union_shapes`](union_shapes.md): Join many flat shapes.
- [`empty`](empty.md): Make a solid with no volume.
- [`Shape.is_empty`](Shape.is_empty.md): Find if a flat shape has no area.

[All functions](README.md)
