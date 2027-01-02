# Shape.offset

Make a flat shape larger or smaller by a constant distance.

```rust
pub fn Shape.offset(a: Shape, delta: f64, options: OffsetOptions = OffsetOptions {}) -> Shape needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `a` | [`Shape`](types.md#shape) | The flat shape. |
| `delta` | `f64` | The distance (mm). A value of more than 0 makes the shape larger, and a value of less than 0 makes it smaller. |

## Options

Give the options as named arguments, or give one `OffsetOptions`.

| Name | Type | Default | Description |
| --- | --- | --- | --- |
| `join` | [`Join`](types.md#join) | `.Miter` | The form of the corners: `.Miter` for sharp corners, `.Round`, or `.Square` for a flat face at each corner. `.Square` makes a mesh. |
| `miter_limit` | `f64` | `2.0` | A sharp corner becomes flat if it is longer than this factor of the distance. Only the mesh kernel uses it. |
| `segments` | `u32` | `0` | The number of lines for a full circle at round corners. 0 gives 64 lines. Only the mesh kernel uses it. |

## Result

The shape. If `delta` makes the shape too small, the result is empty.

## Kernels

- **Exact:** An exact shape stays exact, but not with `.Square`. `miter_limit` and `segments` have no effect.
- **Mesh:** The result is a polygon.

## Errors

The function has no errors of its own. An error can come only from the kernel. See [`Error`](types.md#error).

## Example

```rust
let wall = badbloodcad.square(30.0, 20.0)?
let inside = wall.offset(-2.0)?
let ring = wall.cut(inside)?
let soft = wall.offset(3.0, join: .Round)?
```

## See also

- [`Shape.extrude_edges`](Shape.extrude_edges.md): Extrude a flat shape, and make the edges at the top and at the bottom round or sloped.
- [`Shape.inset_loft`](Shape.inset_loft.md): Make a solid whose section becomes smaller by a function of the height.
- [`Solid.minkowski_sum`](Solid.minkowski_sum.md): Make a solid larger by the form of a different solid.

[All functions](README.md)
