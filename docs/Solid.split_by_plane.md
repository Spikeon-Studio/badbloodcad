# Solid.split_by_plane

Divide a solid with a plane.

```rust
pub fn Solid.split_by_plane(a: Solid, plane: Plane) -> (Solid, Solid) needs { Kernel } fails { Error }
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

Two solids. The first solid is on the side that the direction points to. If the plane does not touch the solid, one of the two is empty.

## Errors

| Error | Cause |
| --- | --- |
| `orient: the direction has no length, or it is parallel to x_axis` | `x`, `y`, and `z` are all 0. |

## Example

```rust
let ball = badbloodcad.sphere(d: 20.0)?
let halves = ball.split_by_plane(z: 1.0)?
```

## See also

- [`Solid.trim_by_plane`](Solid.trim_by_plane.md): Keep the part of a solid that is on one side of a plane.
- [`Solid.split`](Solid.split.md): Divide a solid with a different solid.
- [`join_touching`](join_touching.md): Join solids that touch only on full faces.
- [`Solid.split_by_faces`](Solid.split_by_faces.md): Divide a solid with faces.

[All functions](README.md)
