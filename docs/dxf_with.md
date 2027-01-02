# dxf_with

Make a flat shape from a DXF file, with your own function for the entities that [`dxf`](dxf.md) does not read.

```rust
pub fn dxf_with(data: [u8], other: (DxfEntity) -> Vec<Vec<(f64, f64)>>, options: Dxf = Dxf {}) -> Shape needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `data` | `[u8]` | The bytes of the file. |
| `other` | [`(DxfEntity) -> Vec<Vec<(f64, f64)>>`](types.md#dxfentity) | The function for an entity of a different type. It gives the paths of the entity. A path with equal first and last points is closed. An empty list ignores the entity. |

## Options

Give the options as named arguments, or give one `Dxf`.

| Name | Type | Default | Description |
| --- | --- | --- | --- |
| `segments` | `u32` | `64` | The number of lines for a full circle. |
| `gap` | `f64` | `1e-3` | The largest distance between two ends that touch (mm). |
| `spline_tolerance` | `f64` | `0.005` | The largest distance between a spline and its lines (mm). |

## Result

The shape, in the unit of the file.

## Errors

| Error | Cause |
| --- | --- |
| `dxf: no ENTITIES section` | The bytes are not a DXF file, or the file has no entities. |
| `dxf: open outline, no segment continues at (30.000, 0.000)` | The lines do not make a closed outline. The numbers are the open end. |
| `dxf: ARC with extrusion direction -z is not supported` | An entity ARC, CIRCLE, or LWPOLYLINE is a mirror image. Its group code 230 is less than 0. |
| `dxf: LWPOLYLINE without points` | An entity LWPOLYLINE has no points. |
| `dxf: 'abc' is not a number` | A value of an entity is not a number. |
| `dxf: LINE has no group code 11` | An entity does not have a value that it must have. |
| `dxf: SPLINE with incorrect control points or weights` | An entity SPLINE has an error in its points, its knots, or its weights. |
| `dxf: SPLINE with knots that go down` | The knots of an entity SPLINE become smaller. |

## Example

```rust
let data = std.sys.Fs.read("plate_with_points.dxf")?
// ignore the other entities
let plate = badbloodcad.dxf_with(data, { _ => [] })?
// put a square hole with the size 2 at each POINT
let drilled = badbloodcad.dxf_with(data, { e =>
    if e.kind != "POINT" { return [] }
    let (x, y) = e.point("10", "20") ?? (0.0, 0.0)
    [[(x - 1.0, y - 1.0), (x + 1.0, y - 1.0), (x + 1.0, y + 1.0), (x - 1.0, y + 1.0), (x - 1.0, y - 1.0)]]
})?
```

## See also

- [`dxf`](dxf.md): Make a flat shape from a DXF file.
- [`DxfEntity.point`](DxfEntity.point.md): Get a point from two group codes of a DXF entity.
- [`DxfEntity.get`](DxfEntity.get.md): Get the text of a group code of a DXF entity.
- [`DxfEntity.spline`](DxfEntity.spline.md): Get the curve of a SPLINE entity.

[All functions](README.md)
