# PolyPath.close

Join the last point of the open outline with its first point.

The function moves the outline from `open` to [`polygons`](polygons.md). If the path has no open outline, it has no effect.

```rust
pub fn PolyPath.close(mut p: PolyPath)
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `p` | [`PolyPath`](types.md#polypath) | The path. The function changes it. |

## Kernels

You can use this function without a kernel.

## Errors

This function has no errors.

## Example

```rust
let p = badbloodcad.PolyPath {}
p.move_to((1.0, 1.0))
p.line_to((5.0, 1.0))
p.line_to((5.0, 5.0))
p.close()
```

## See also

- [`PolyPath.move_to`](PolyPath.move_to.md): Start the next outline of a path at a point.
- [`PolyPath.line_to`](PolyPath.line_to.md): Add a straight line to a path.
- [`polygons`](polygons.md): Make a flat shape from many outlines.

[All functions](README.md)
