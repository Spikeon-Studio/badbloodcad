# Solid.section

Cut a solid with a plane, and get the flat shape of the cut.

With no options, the plane is the xy plane.

```rust
pub fn Solid.section(a: Solid, plane: Section = Section {}) -> Shape needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `a` | [`Solid`](types.md#solid) | The solid. |

## Options

Give the options as named arguments, or give one `Section`.

| Name | Type | Default | Description |
| --- | --- | --- | --- |
| `normal` | `(f64, f64, f64)` | `(0.0, 0.0, 1.0)` | The direction that is square to the plane. |
| `origin` | `(f64, f64, f64)` | `(0.0, 0.0, 0.0)` | A point on the plane. It goes to (0, 0) of the shape. |
| `x_axis` | `Option<(f64, f64, f64)>` | `.None` | The world direction of the x axis of the shape. The default is the world x axis, or y if `normal` is near x. |

## Result

The shape. The point `origin` is at (0, 0). The shape is exact if the solid is exact.

## Errors

| Error | Cause |
| --- | --- |
| `orient: the direction has no length, or it is parallel to x_axis` | `normal` is (0, 0, 0), or it has the same direction as `x_axis`. |

## Example

```rust
let pipe = badbloodcad.cylinder(h: 20.0, d: 10.0)?.cut(badbloodcad.cylinder(h: 20.0, d: 6.0)?)?
// cut along the axis: y = 0
let walls = pipe.section(normal: (0.0, -1.0, 0.0))?
```

## See also

- [`Solid.slice`](Solid.slice.md): Cut a solid at a height, and get the flat shape of the cut.
- [`Solid.project`](Solid.project.md): Get the outline of a solid, as you see it from +z.
- [`Solid.trim_by_plane`](Solid.trim_by_plane.md): Keep the part of a solid that is on one side of a plane.

[All functions](README.md)
