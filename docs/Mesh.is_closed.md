# Mesh.is_closed

Find if a mesh has no hole.

```rust
pub fn Mesh.is_closed(m: Mesh) -> bool
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `m` | [`Mesh`](types.md#mesh) | The mesh. |

## Result

True if each edge is in two triangles, or in four triangles where two parts touch along a line. A mesh with no triangles gives false.

## Kernels

You can use this function without a kernel.

## Errors

This function has no errors.

## Example

```rust
let m = badbloodcad.cube(10.0, 10.0, 10.0)?.mesh()?
let open = badbloodcad.Mesh { points: m.points.clone(), triangles: m.triangles.slice(0, 33) }
let is_good = m.is_closed() && !open.is_closed()
```

## See also

- [`from_mesh`](from_mesh.md): Make a solid from triangles.
- [`Mesh.tidy`](Mesh.tidy.md): Join the points of a mesh that are at the same position, and remove the triangles with no area or no volume.
- [`Mesh.volume`](Mesh.volume.md): Get the volume that the triangles of a mesh close.

[All functions](README.md)
