# faces_of

Find which outlines are the holes of other outlines.

The function uses the even-odd rule: an outline inside one other outline is a hole, and an outline inside that hole is a new face.

```rust
pub fn faces_of(loops: Vec<Vec<(f64, f64)>>) -> Vec<Vec<Vec<(f64, f64)>>>
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `loops` | `Vec<Vec<(f64, f64)>>` | The outlines. Their sequence has no effect. |

## Result

One list for each face. The first loop of a face is its outline, and it is counterclockwise. The other loops are its holes.

## Kernels

You can use this function without a kernel.

## Errors

This function has no errors.

## Example

```rust
let faces = badbloodcad.faces_of([
    [(0.0, 0.0), (9.0, 0.0), (9.0, 9.0), (0.0, 9.0)],
    [(2.0, 2.0), (4.0, 2.0), (4.0, 4.0), (2.0, 4.0)],
    [(20.0, 0.0), (25.0, 0.0), (25.0, 5.0), (20.0, 5.0)],
])
```

## See also

- [`polygons`](polygons.md): Make a flat shape from many outlines.
- [`turn_loops`](turn_loops.md): Turn the outline of a face counterclockwise, and its holes clockwise.
- [`Shape.decompose`](Shape.decompose.md): Divide a flat shape into its parts.

[All functions](README.md)
