# Mesh.smooth_normals

Get a direction for each corner of each triangle, for a picture of a smooth surface.

The direction is the mean of the directions of the triangles at the same point. The function uses only the triangles with an angle of not more than `angle` to the triangle.

```rust
pub fn Mesh.smooth_normals(m: Mesh, options: SmoothNormals = SmoothNormals {}) -> Vec<(f64, f64, f64)>
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `m` | [`Mesh`](types.md#mesh) | The mesh. |

## Options

Give the options as named arguments, or give one `SmoothNormals`.

| Name | Type | Default | Description |
| --- | --- | --- | --- |
| `angle` | `f64` | `30.0` | The largest angle between two triangles of a smooth surface (degrees). An edge with a larger angle stays sharp. |

## Result

One direction (x, y, z) for each number in the list `triangles`.

## Kernels

You can use this function without a kernel.

## Errors

This function has no errors.

## Example

```rust
let m = badbloodcad.cylinder(h: 10.0, d: 10.0)?.mesh()?
let directions = m.smooth_normals(angle: 40.0)
```

## See also

- [`Mesh.normals`](Mesh.normals.md): Get the direction to the outside for each triangle of a mesh.
- [`Solid.png`](Solid.png.md): Get a picture of a solid on a white background.
- [`Solid.smooth`](Solid.smooth.md): Make the surface of a mesh smooth.

[All functions](README.md)
