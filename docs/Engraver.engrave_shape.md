# Engraver.engrave_shape

Add the G-code that engraves each outline of a flat shape.

The tool goes along the lines, with no correction for its radius. The outlines go from the left to the right.

```rust
pub fn Engraver.engrave_shape(mut e: Engraver, a: Shape) needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `e` | [`Engraver`](types.md#engraver) | The engraver. The function adds lines to its field `gcode`. |
| `a` | [`Shape`](types.md#shape) | The shape. |

## Errors

The function has no errors of its own. An error can come only from the kernel. See [`Error`](types.md#error).

## Notes

The engraver has the speeds (mm for each minute) and the heights (mm) of the tool. You can change them between two calls. See [`Engraver`](types.md#engraver).

## Example

```rust
let e = badbloodcad.Engraver { cut_speed: 60.0, cut_z: -0.2 }
e.engrave_shape(badbloodcad.square(30.0, 10.0)?)?
std.sys.write_text("label.gcode", e.gcode)?
```

## See also

- [`Engraver.engrave_polygon`](Engraver.engrave_polygon.md): Add the G-code that engraves one outline.
- [`text`](text.md): Make a flat shape from a text in one line.
- [`Shape.offset`](Shape.offset.md): Make a flat shape larger or smaller by a constant distance.

[All functions](README.md)
