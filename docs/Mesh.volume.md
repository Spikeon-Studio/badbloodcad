# Mesh.volume

Get the volume that the triangles of a mesh close.

```rust
pub fn Mesh.volume(m: Mesh) -> f64
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `m` | [`Mesh`](types.md#mesh) | The mesh. |

## Result

The volume (mm³). It is less than 0 if the triangles look to the inside.

## Kernels

You can use this function without a kernel.

## Errors

This function has no errors.

## Example

```rust
let m = badbloodcad.cube(10.0, 10.0, 10.0)?.mesh()?
let volume = m.volume()
```

## See also

- [`Solid.volume`](Solid.volume.md): Get the volume of a solid.
- [`Mesh.is_closed`](Mesh.is_closed.md): Find if a mesh has no hole.

[All functions](README.md)
