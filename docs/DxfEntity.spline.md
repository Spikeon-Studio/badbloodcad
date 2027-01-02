# DxfEntity.spline

Get the curve of a SPLINE entity.

[`dxf`](dxf.md) reads the splines of a file without this function. Use it for your own function in [`dxf_with`](dxf_with.md).

```rust
pub fn DxfEntity.spline(e: DxfEntity) -> DxfSpline fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `e` | [`DxfEntity`](types.md#dxfentity) | The entity. |

## Result

The spline.

## Kernels

You can use this function without a kernel.

## Errors

| Error | Cause |
| --- | --- |
| `dxf: SPLINE without control points (badbloodcad does not read a spline with only fit points)` | The entity has no group code 10. |
| `dxf: SPLINE has 2 knots for 3 control points of degree 2` | The number of knots is not correct. The numbers are those of the entity. |
| `dxf: SPLINE with incorrect control points or weights` | A y value or a weight is not there, or a weight is not more than 0. |
| `dxf: SPLINE with knots that go down` | A knot is less than the knot before it. |

## Example

```rust
let e = badbloodcad.DxfEntity { kind: "SPLINE", codes: [
    ("71", "2"),
    ("40", "0"), ("40", "0"), ("40", "0"), ("40", "1"), ("40", "1"), ("40", "1"),
    ("10", "0"), ("20", "0"), ("10", "5"), ("20", "10"), ("10", "10"), ("20", "0"),
] }
let points = e.spline()?.points_within(0.01)
```

## See also

- [`DxfSpline.points_within`](DxfSpline.points_within.md): Get points on a spline of a DXF file.
- [`dxf_with`](dxf_with.md): Make a flat shape from a DXF file, with your own function for the entities that `dxf` does not read.
- [`curves_shape`](curves_shape.md): Make an exact flat shape from lines, arcs, circles, and splines.

[All functions](README.md)
