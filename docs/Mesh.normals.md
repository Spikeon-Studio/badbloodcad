# Mesh.normals

Get the direction to the outside for each triangle of a mesh.

```rust
pub fn Mesh.normals(m: Mesh) -> Vec<(f64, f64, f64)>
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `m` | [`Mesh`](types.md#mesh) | The mesh. |

## Result

One direction (x, y, z) with the length 1 for each triangle. A triangle with no area has the direction (0, 0, 0).

## Kernels

You can use this function without a kernel.

## Errors

This function has no errors.

## Example

```rust
let m = badbloodcad.cube(10.0, 10.0, 10.0)?.mesh()?
let up: u64 = 0
for n in m.normals() { if n.2 > 0.5 { up += 1 } }
```

## See also

- [`Mesh.smooth_normals`](Mesh.smooth_normals.md): Get a direction for each corner of each triangle, for a picture of a smooth surface.
- [`Mesh.corner`](Mesh.corner.md): Get the position of one corner of a triangle.

[All functions](README.md)
