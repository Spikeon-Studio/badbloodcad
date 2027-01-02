# dxf_polygons

Read the outlines of a DXF file as points.

```rust
pub fn dxf_polygons(data: [u8], options: Dxf = Dxf {}) -> Vec<Vec<(f64, f64)>> fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `data` | `[u8]` | The bytes of the file. |

## Options

Give the options as named arguments, or give one `Dxf`.

| Name | Type | Default | Description |
| --- | --- | --- | --- |
| `segments` | `u32` | `64` | The number of lines for a full circle. |
| `gap` | `f64` | `1e-3` | The largest distance between two ends that touch (mm). |
| `spline_tolerance` | `f64` | `0.005` | The largest distance between a spline and its lines (mm). |

## Result

One list of points (x, y) for each outline, in the unit of the file.

## Kernels

You can use this function without a kernel.

## Errors

| Error | Cause |
| --- | --- |
| `dxf: no ENTITIES section` | The bytes are not a DXF file, or the file has no entities. |
| `dxf: unsupported entity types: POINT (1). Use dxf_with to read them or to ignore them` | The file has an entity of a different type. The text tells each type and its count. |
| `dxf: open outline, no segment continues at (30.000, 0.000)` | The lines do not make a closed outline. The numbers are the open end. |
| `dxf: ARC with extrusion direction -z is not supported` | An entity ARC, CIRCLE, or LWPOLYLINE is a mirror image. Its group code 230 is less than 0. |
| `dxf: LWPOLYLINE without points` | An entity LWPOLYLINE has no points. |
| `dxf: 'abc' is not a number` | A value of an entity is not a number. |
| `dxf: LINE has no group code 11` | An entity does not have a value that it must have. |
| `dxf: SPLINE with incorrect control points or weights` | An entity SPLINE has an error in its points, its knots, or its weights. |
| `dxf: SPLINE with knots that go down` | The knots of an entity SPLINE become smaller. |

## Example

```rust
let loops = badbloodcad.dxf_polygons(std.sys.Fs.read("plate.dxf")?, segments: 32)?
// a file in inches
let plate = badbloodcad.polygons(loops)?.scale(x: 25.4, y: 25.4)?
```

## See also

- [`dxf`](dxf.md): Make a flat shape from a DXF file.
- [`polygons`](polygons.md): Make a flat shape from many outlines.
- [`svg_polygons`](svg_polygons.md): Read the outlines of an SVG file as points.

[All functions](README.md)
