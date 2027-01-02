# PolyPath.line_to

Add a straight line to a path.

```rust
pub fn PolyPath.line_to(mut p: PolyPath, to: (f64, f64))
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `p` | [`PolyPath`](types.md#polypath) | The path. The function changes it. |
| `to` | `(f64, f64)` | The end of the line (x, y) in mm. The line starts at the end of the line before it. |

## Kernels

You can use this function without a kernel.

## Errors

This function has no errors.

## Example

```rust
let p = badbloodcad.PolyPath {}
p.move_to((0.0, 0.0))
p.line_to((30.0, 0.0))
p.line_to((0.0, 10.0))
p.close()
let wedge = badbloodcad.polygons(p.polygons)?.extrude(5.0)?
```

## See also

- [`PolyPath.move_to`](PolyPath.move_to.md): Start the next outline of a path at a point.
- [`PolyPath.curve_to`](PolyPath.curve_to.md): Add a Bezier curve to a path.
- [`PolyPath.close`](PolyPath.close.md): Join the last point of the open outline with its first point.

[All functions](README.md)
