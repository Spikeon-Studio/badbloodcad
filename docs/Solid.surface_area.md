# Solid.surface_area

Get the area of the surface of a solid.

```rust
pub fn Solid.surface_area(a: Solid) -> f64 needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `a` | [`Solid`](types.md#solid) | The solid. |

## Result

The area (mm²).

## Errors

The function has no errors of its own. An error can come only from the kernel. See [`Error`](types.md#error).

## Example

```rust
let area = badbloodcad.cube(10.0, 20.0, 3.0)?.surface_area()?
```

## See also

- [`Solid.volume`](Solid.volume.md): Get the volume of a solid.
- [`Shape.area`](Shape.area.md): Get the area of a flat shape.

[All functions](README.md)
