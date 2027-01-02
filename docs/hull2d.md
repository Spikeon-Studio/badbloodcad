# hull2d

Make the smallest convex flat shape that holds all the shapes.

```rust
pub fn hull2d(items: Vec<Shape>) -> Shape needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `items` | [`Vec<Shape>`](types.md#shape) | The shapes. |

## Result

A shape that has only polygons. An empty list gives an empty shape.

## Errors

The function has no errors of its own. An error can come only from the kernel. See [`Error`](types.md#error).

## Example

```rust
let small = badbloodcad.circle(d: 6.0)?.translate(x: 20.0)?
let arm = badbloodcad.hull2d([badbloodcad.circle(d: 12.0)?, small])?
```

## See also

- [`hull2d_points`](hull2d_points.md): Make the smallest convex flat shape that holds all the points.
- [`hull`](hull.md): Make the smallest convex solid that holds all the solids.
- [`hull_loop`](hull_loop.md): Get the corner points of the smallest convex outline that holds all the points.

[All functions](README.md)
