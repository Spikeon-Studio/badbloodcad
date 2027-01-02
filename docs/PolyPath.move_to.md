# PolyPath.move_to

Start the next outline of a path at a point.

If the path has an open outline, the function closes it first.

```rust
pub fn PolyPath.move_to(mut p: PolyPath, to: (f64, f64))
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `p` | [`PolyPath`](types.md#polypath) | The path. The function changes it. |
| `to` | `(f64, f64)` | The point (x, y) in mm. |

## Kernels

You can use this function without a kernel.

## Errors

This function has no errors.

## Example

```rust
let p = badbloodcad.PolyPath {}
p.move_to((0.0, 0.0))
p.line_to((20.0, 0.0))
p.line_to((20.0, 20.0))
p.line_to((0.0, 20.0))
// this closes the square, and starts a triangle inside it
p.move_to((5.0, 5.0))
p.line_to((15.0, 5.0))
p.line_to((10.0, 15.0))
p.close()
let frame = badbloodcad.polygons(p.polygons)?
```

## See also

- [`PolyPath.line_to`](PolyPath.line_to.md): Add a straight line to a path.
- [`PolyPath.curve_to`](PolyPath.curve_to.md): Add a Bezier curve to a path.
- [`PolyPath.close`](PolyPath.close.md): Join the last point of the open outline with its first point.
- [`polygons`](polygons.md): Make a flat shape from many outlines.

[All functions](README.md)
