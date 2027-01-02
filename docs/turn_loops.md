# turn_loops

Turn the outline of a face counterclockwise, and its holes clockwise.

```rust
pub fn turn_loops(move loops: Vec<Vec<(f64, f64)>>) -> Vec<Vec<(f64, f64)>>
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `loops` | `Vec<Vec<(f64, f64)>>` | The outline and the holes of one face. The largest loop is the outline. |

## Result

The same loops with the correct directions.

## Kernels

You can use this function without a kernel.

## Errors

This function has no errors.

## Example

```rust
let outline: Vec<(f64, f64)> = [(0.0, 0.0), (0.0, 9.0), (9.0, 9.0), (9.0, 0.0)]
let hole: Vec<(f64, f64)> = [(2.0, 2.0), (4.0, 2.0), (4.0, 4.0), (2.0, 4.0)]
let face = badbloodcad.turn_loops([outline, hole])
```

## See also

- [`signed_area`](signed_area.md): Get the area of an outline, with a sign for its direction.
- [`faces_of`](faces_of.md): Find which outlines are the holes of other outlines.
- [`polygons`](polygons.md): Make a flat shape from many outlines.

[All functions](README.md)
