# Solid.png

Get a picture of a solid on a white background.

```rust
pub fn Solid.png(a: Solid, options: Render = Render {}) -> Vec<u8> needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `a` | [`Solid`](types.md#solid) | The solid. |

## Options

Give the options as named arguments, or give one `Render`.

| Name | Type | Default | Description |
| --- | --- | --- | --- |
| `elev` | `f64` | `25.0` | The angle of the camera above the xy plane (degrees). 0 is from the side, and 90 is from the top. |
| `azim` | `f64` | `-60.0` | The angle of the camera around the z axis (degrees). -90 is from the front. |
| `size` | `u32` | `800` | The width and the height of the picture (pixels), from 1 to 8000. |
| `color` | `view str` | `"#6aa0c8"` | The color of the solid, as `#RRGGBB`. |
| `light` | `(f64, f64, f64)` | `(0.4, -0.6, 0.8)` | The direction from the solid to the light. |

## Result

The bytes of a PNG file.

## Errors

| Error | Cause |
| --- | --- |
| `png: the solid is empty` | There is nothing to show. |
| `png: the size must be from 1 to 8000` | `size` is not in this range. |
| `color: 'blue' is not #RRGGBB` | `color` is not correct. |

## Example

```rust
let part = badbloodcad.cube(20.0, 20.0, 5.0)?.cut(badbloodcad.cylinder(h: 20.0, d: 8.0)?.translate(x: 10.0, y: 10.0)?)?
std.sys.Fs.write("part.png", part.png(size: 400)?)?
std.sys.Fs.write("top.png", part.png(size: 400, elev: 90.0, azim: -90.0, color: "#C86A6A")?)?
```

## See also

- [`png_file`](png_file.md): Get a PNG file from the colors of its pixels.
- [`Mesh.smooth_normals`](Mesh.smooth_normals.md): Get a direction for each corner of each triangle, for a picture of a smooth surface.
- [`Shape.svg`](Shape.svg.md): Get an SVG file of a flat shape, in black on a white background.

[All functions](README.md)
