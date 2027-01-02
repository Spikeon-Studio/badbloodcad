# Solid.contains

Find if a point is inside a solid.

```rust
pub fn Solid.contains(a: Solid, p: (f64, f64, f64)) -> bool needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `a` | [`Solid`](types.md#solid) | The solid. |
| `p` | `(f64, f64, f64)` | The point (x, y, z) in mm. |

## Result

True if the point is inside. Do not use this for a point on the surface, because the result can be true or false.

## Errors

The function has no errors of its own. An error can come only from the kernel. See [`Error`](types.md#error).

## Example

```rust
let pipe = badbloodcad.cylinder(h: 10.0, d: 10.0)?.cut(badbloodcad.cylinder(h: 10.0, d: 6.0)?)?
let in_wall = pipe.contains((4.0, 0.0, 5.0))?
let in_hole = pipe.contains((0.0, 0.0, 5.0))?
```

## See also

- [`Solid.min_gap`](Solid.min_gap.md): Get the smallest distance between two solids.
- [`Solid.common`](Solid.common.md): Get the part that two solids have in common.

[All functions](README.md)
