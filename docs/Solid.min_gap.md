# Solid.min_gap

Get the smallest distance between two solids.

```rust
pub fn Solid.min_gap(a: Solid, b: Solid, options: Search = Search {}) -> f64 needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `a` | [`Solid`](types.md#solid) | The solid. |
| `b` | [`Solid`](types.md#solid) | The other solid. |

## Options

Give the options as named arguments, or give one `Search`.

| Name | Type | Default | Description |
| --- | --- | --- | --- |
| `search_length` | `f64` | `0.0` | The largest distance that the function looks for (mm). 0 gives no limit. |

## Result

The distance (mm). It is 0 if the solids touch or overlap. If the distance is more than `search_length`, the result is `search_length`.

## Errors

| Error | Cause |
| --- | --- |
| `bounds: the solid is empty` | One of the solids is empty. |

## Notes

The function uses the meshes of the solids. Thus the result for a round surface can have an error of about the tolerance.

## Example

```rust
let post = badbloodcad.cylinder(h: 10.0, d: 6.0)?
let wall = badbloodcad.cube(2.0, 20.0, 10.0)?.translate(x: 3.4, y: -10.0)?
let gap = post.min_gap(wall)?
```

## See also

- [`Solid.is_empty`](Solid.is_empty.md): Find if a solid has no volume.
- [`Solid.contains`](Solid.contains.md): Find if a point is inside a solid.
- [`set_tolerance`](set_tolerance.md): Change the tolerances of the kernel.

[All functions](README.md)
