# svg_polygons

Read the outlines of an SVG file as points.

The function reads all the elements `path`, with their transforms, and the elements `use`. It ignores all other elements, for example `rect`.

```rust
pub fn svg_polygons(data: [u8], options: Svg = Svg {}) -> Vec<Vec<(f64, f64)>> fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `data` | `[u8]` | The bytes of the file. |

## Options

Give the options as named arguments, or give one `Svg`.

| Name | Type | Default | Description |
| --- | --- | --- | --- |
| `segments` | `u32` | `8` | The number of lines for each curve. |
| `close_paths` | `bool` | `true` | If this is true, the function joins the last point of an open path with its first point. If not, an open path has no effect. |

## Result

One list of points (x, y) for each outline. The unit is the pixel: 96 pixels for 25.4 mm. The y axis goes down.

## Kernels

You can use this function without a kernel.

## Errors

| Error | Cause |
| --- | --- |
| `svg: the file is not valid XML` | The bytes are not an XML file. |
| `svg: the XML elements do not match` | An element does not have its end. |
| `svg: the first element is 'html', not 'svg'` | The file is a different type of XML file. |
| `svg: no element has the id 'a'` | The file has a link to an element that is not there. |
| `svg: 'use' with the link 'a.svg', which is not in the file` | The link of an element `use` does not start with `#`. |
| `svg: the path 'M0 0 L5' is not correct` | The attribute `d` of an element `path` has an error. The text has a maximum of 60 characters of the path. |
| `svg: the transform 'turn(4)' is not correct` | The attribute `transform` has an error. |
| `svg: the viewBox '0 0 5' is not correct` | The attribute `viewBox` does not have 4 numbers, or a size is not more than 0. |
| `svg: '4 parrots' is not a length` | A position or a size is not a number with a unit of SVG. |
| `svg: more than 100 elements are inside each other, or an element uses itself` | The file has too many levels, or a link goes in a circle. |

## Notes

The example shows how to change the unit to mm and how to turn the y axis up.

## Example

```rust
let loops = badbloodcad.svg_polygons(std.sys.Fs.read("logo.svg")?)?
let logo = badbloodcad.polygons(loops)?.scale(x: 25.4 / 96.0, y: -25.4 / 96.0)?
```

## See also

- [`polygons`](polygons.md): Make a flat shape from many outlines.
- [`Shape.svg`](Shape.svg.md): Get an SVG file of a flat shape, in black on a white background.
- [`dxf_polygons`](dxf_polygons.md): Read the outlines of a DXF file as points.

[All functions](README.md)
