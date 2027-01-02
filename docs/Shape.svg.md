# Shape.svg

Get an SVG file of a flat shape, in black on a white background.

```rust
pub fn Shape.svg(a: Shape, options: SvgFile = SvgFile {}) -> str needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `a` | [`Shape`](types.md#shape) | The flat shape. |

## Options

Give the options as named arguments, or give one `SvgFile`.

| Name | Type | Default | Description |
| --- | --- | --- | --- |
| `unit` | `view str` | `""` | The unit of the size of the picture, for example `"mm"`. With no unit, 1 mm of the shape is one pixel. |

## Result

The text of the file. One unit of its `viewBox` is 1 mm.

## Errors

| Error | Cause |
| --- | --- |
| `svg: the shape is empty` | The shape has no area. |

## Example

```rust
let plate = badbloodcad.square(40.0, 20.0)?.cut(badbloodcad.circle(d: 8.0)?.translate(x: 20.0, y: 10.0)?)?
std.sys.write_text("plate.svg", plate.svg(unit: "mm")?)?
```

## See also

- [`svg_polygons`](svg_polygons.md): Read the outlines of an SVG file as points.
- [`Solid.section`](Solid.section.md): Cut a solid with a plane, and get the flat shape of the cut.
- [`Solid.png`](Solid.png.md): Get a picture of a solid on a white background.

[All functions](README.md)
