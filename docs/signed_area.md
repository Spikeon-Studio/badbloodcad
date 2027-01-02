# signed_area

Get the area of an outline, with a sign for its direction.

```rust
pub fn signed_area(points: Vec<(f64, f64)>) -> f64
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `points` | `Vec<(f64, f64)>` | The points (x, y) of the outline. The last point joins the first point. |

## Result

The area. It is more than 0 for a counterclockwise outline, and less than 0 for a clockwise outline.

## Kernels

You can use this function without a kernel.

## Errors

This function has no errors.

## Example

```rust
let area = badbloodcad.signed_area([(0.0, 0.0), (0.0, 5.0), (10.0, 5.0), (10.0, 0.0)])
let is_clockwise = area < 0.0
```

## See also

- [`Shape.area`](Shape.area.md): Get the area of a flat shape.
- [`turn_loops`](turn_loops.md): Turn the outline of a face counterclockwise, and its holes clockwise.
- [`Shape.to_polygons`](Shape.to_polygons.md): Get the outlines and the holes of a flat shape as polygons.

[All functions](README.md)
