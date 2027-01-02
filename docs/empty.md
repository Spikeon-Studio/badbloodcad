# empty

Make a solid with no volume.

Use this as the first value of a loop that adds solids.

```rust
pub fn empty() -> Solid needs { Kernel } fails { Error }
```

## Result

The empty solid. If you add an exact solid to it, the result is exact.

## Errors

The function has no errors of its own. An error can come only from the kernel. See [`Error`](types.md#error).

## Example

```rust
let posts = badbloodcad.empty()?
for k in 0..4 {
    posts = posts.add(badbloodcad.cylinder(h: 5.0, d: 3.0)?.translate(x: k.to_f64() * 10.0)?)?
}
```

## See also

- [`union`](union.md): Join many solids.
- [`empty_shape`](empty_shape.md): Make a flat shape with no area.
- [`Solid.is_empty`](Solid.is_empty.md): Find if a solid has no volume.

[All functions](README.md)
