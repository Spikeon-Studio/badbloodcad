# Solid.trim_by_plane

Keep the part of a solid that is on one side of a plane.

```rust
pub fn Solid.trim_by_plane(a: Solid, plane: Plane) -> Solid needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `a` | [`Solid`](types.md#solid) | The solid. |

## Options

Give the options as named arguments, or give one `Plane`. Give one argument or more.

| Name | Type | Default | Description |
| --- | --- | --- | --- |
| `x` | `f64` | `0.0` | The x part of the direction that is square to the plane. |
| `y` | `f64` | `0.0` | The y part of the direction that is square to the plane. |
| `z` | `f64` | `0.0` | The z part of the direction that is square to the plane. |
| `offset` | `f64` | `0.0` | The distance of the plane from (0, 0, 0) along the direction (mm). |

## Result

The part on the side that the direction points to. It is empty if the solid has no part on that side.

## Errors

| Error | Cause |
| --- | --- |
| `orient: the direction has no length, or it is parallel to x_axis` | `x`, `y`, and `z` are all 0. |

## Example

```rust
// keep the part above z = 2
let cap = badbloodcad.sphere(d: 20.0)?.trim_by_plane(z: 1.0, offset: 2.0)?
```

## See also

- [`Solid.split_by_plane`](Solid.split_by_plane.md): Divide a solid with a plane.
- [`Solid.section`](Solid.section.md): Cut a solid with a plane, and get the flat shape of the cut.

[All functions](README.md)
