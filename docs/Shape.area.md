# Shape.area

Get the area of a flat shape.

```rust
pub fn Shape.area(a: Shape) -> f64 needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `a` | [`Shape`](types.md#shape) | The flat shape. |

## Result

The area (mm²), without the holes. An empty shape has the area 0.

## Errors

The function has no errors of its own. An error can come only from the kernel. See [`Error`](types.md#error).

## Example

```rust
let area = badbloodcad.square(20.0, 10.0)?.cut(badbloodcad.square(5.0, 5.0)?)?.area()?
```

## See also

- [`Shape.bounds`](Shape.bounds.md): Get the box that holds a flat shape.
- [`signed_area`](signed_area.md): Get the area of an outline, with a sign for its direction.
- [`Solid.surface_area`](Solid.surface_area.md): Get the area of the surface of a solid.

[All functions](README.md)
