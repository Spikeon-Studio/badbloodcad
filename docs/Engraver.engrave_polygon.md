# Engraver.engrave_polygon

Add the G-code that engraves one outline.

The tool goes to the first point, moves down, goes along all the points, goes back to the first point, and moves up.

```rust
pub fn Engraver.engrave_polygon(mut e: Engraver, points: Vec<(f64, f64)>)
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `e` | [`Engraver`](types.md#engraver) | The engraver. The function adds lines to its field `gcode`. |
| `points` | `Vec<(f64, f64)>` | The points (x, y) in mm. An empty list has no effect. |

## Kernels

You can use this function without a kernel.

## Errors

This function has no errors.

## Example

```rust
let e = badbloodcad.Engraver {}
e.engrave_polygon([(0.0, 0.0), (10.0, 0.0), (5.0, 8.0)])
```

## See also

- [`Engraver.engrave_shape`](Engraver.engrave_shape.md): Add the G-code that engraves each outline of a flat shape.

[All functions](README.md)
