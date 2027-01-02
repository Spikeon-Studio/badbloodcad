# Mesh.corner

Get the position of one corner of a triangle.

```rust
pub fn Mesh.corner(m: Mesh, i: u64) -> (f64, f64, f64)
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `m` | [`Mesh`](types.md#mesh) | The mesh. |
| `i` | `u64` | The position in the list `triangles`. The triangle with the number t has the corners 3 × t, 3 × t + 1, and 3 × t + 2. |

## Result

The point (x, y, z) in mm.

## Kernels

You can use this function without a kernel.

## Errors

This function has no errors.

## Example

```rust
let m = badbloodcad.cube(10.0, 10.0, 10.0)?.mesh()?
let a = m.corner(0)
let b = m.corner(1)
let c = m.corner(2)
```

## See also

- [`Mesh.triangle_count`](Mesh.triangle_count.md): Get the number of triangles in a mesh.
- [`Mesh.normals`](Mesh.normals.md): Get the direction to the outside for each triangle of a mesh.

[All functions](README.md)
