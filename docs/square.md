# square

Make a rectangle in the xy plane.

```rust
pub fn square(x: f64, y: f64, options: BlockOptions = BlockOptions {}) -> Shape needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `x` | `f64` | The size along the x axis (mm). |
| `y` | `f64` | The size along the y axis (mm). |

## Options

Give the options as named arguments, or give one `BlockOptions`.

| Name | Type | Default | Description |
| --- | --- | --- | --- |
| `center` | `bool` | `false` | If this is true, the middle of the rectangle is at (0, 0). If not, the rectangle starts at (0, 0). |

## Result

The shape.

## Kernels

- **Exact:** The shape is exact.
- **Mesh:** The shape is a polygon.

## Errors

The function has no errors of its own. An error can come only from the kernel. See [`Error`](types.md#error).

## Example

```rust
let base = badbloodcad.square(40.0, 20.0, center: true)?
let soft = base.offset(-3.0)?.offset(3.0, join: .Round)?
```

## See also

- [`circle`](circle.md): Make a circle with its center at (0, 0).
- [`polygon`](polygon.md): Make a flat shape from the points of one outline.
- [`cube`](cube.md): Make a block.
- [`Shape.offset`](Shape.offset.md): Make a flat shape larger or smaller by a constant distance.

[All functions](README.md)
