# Shape.is_exact

Find if a flat shape has exact curves.

```rust
pub fn Shape.is_exact(a: Shape) -> bool needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `a` | [`Shape`](types.md#shape) | The flat shape. |

## Result

True if the shape is exact, and false if it has only polygons.

## Kernels

- **Exact:** The first shapes are exact. A shape becomes polygons if a function makes only polygons, or if OCCT gives no correct result.
- **Mesh:** The first shapes are polygons, so the result is false.

## Errors

The function has no errors of its own. An error can come only from the kernel. See [`Error`](types.md#error).

## Example

```rust
let disc = badbloodcad.circle(d: 10.0)?
let hull = badbloodcad.hull2d([disc, disc.translate(x: 20.0)?])?
let has_true_arcs = hull.is_exact()?
```

## See also

- [`Solid.is_exact`](Solid.is_exact.md): Find if a solid has exact surfaces.
- [`Shape.num_vert`](Shape.num_vert.md): Get the number of points in the polygons of a flat shape.

[All functions](README.md)
