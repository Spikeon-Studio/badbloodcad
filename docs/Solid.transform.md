# Solid.transform

Apply a matrix to a solid.

```rust
pub fn Solid.transform(a: Solid, matrix: [f64; 12]) -> Solid needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `a` | [`Solid`](types.md#solid) | The solid. |
| `matrix` | `[f64; 12]` | Three rows of four numbers. The first three numbers of a row are the factors for x, y, and z. The last number is a distance (mm). |

## Result

The solid. A matrix with a slope, or with different factors for the axes, gives an exact solid with free-form surfaces. If OCCT can not make it, the result is a mesh.

## Errors

| Error | Cause |
| --- | --- |
| `transform: the matrix makes the solid flat` | The matrix removes the volume of the solid. |

## Example

```rust
// move x by half of z, so that the block leans
let lean = badbloodcad.cube(10.0, 10.0, 20.0)?.transform([
    1.0, 0.0, 0.5, 0.0,
    0.0, 1.0, 0.0, 0.0,
    0.0, 0.0, 1.0, 0.0,
])?
```

## See also

- [`Solid.scale`](Solid.scale.md): Change the size of a solid, with one factor for each axis.
- [`Solid.rotate`](Solid.rotate.md): Rotate a solid about the world axes.
- [`Solid.warp_poly`](Solid.warp_poly.md): Move each point of a solid with a polynomial function, and keep the solid exact.

[All functions](README.md)
