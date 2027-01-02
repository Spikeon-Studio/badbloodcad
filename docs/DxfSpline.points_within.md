# DxfSpline.points_within

Get points on a spline of a DXF file.

```rust
pub fn DxfSpline.points_within(s: DxfSpline, tolerance: f64) -> Vec<(f64, f64)>
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `s` | [`DxfSpline`](types.md#dxfspline) | The spline. |
| `tolerance` | `f64` | The largest distance between the spline and the lines between the points. |

## Result

The points (x, y), from the start to the end of the spline, in the unit of the file.

## Kernels

You can use this function without a kernel.

## Errors

This function has no errors.

## Example

```rust
let e = badbloodcad.DxfEntity { kind: "SPLINE", codes: [
    ("71", "2"),
    ("40", "0"), ("40", "0"), ("40", "0"), ("40", "1"), ("40", "1"), ("40", "1"),
    ("10", "0"), ("20", "0"), ("10", "5"), ("20", "10"), ("10", "10"), ("20", "0"),
] }
let s = e.spline()?
let rough = s.points_within(0.5)
let fine = s.points_within(0.001)
```

## See also

- [`DxfEntity.spline`](DxfEntity.spline.md): Get the curve of a SPLINE entity.
- [`dxf`](dxf.md): Make a flat shape from a DXF file.

[All functions](README.md)
