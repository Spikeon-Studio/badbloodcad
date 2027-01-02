# Solid.curvature

Get the curvature at each point of the mesh of a solid.

```rust
pub fn Solid.curvature(a: Solid) -> Curvature needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `a` | [`Solid`](types.md#solid) | The solid. |

## Result

The mesh, and the Gaussian and the mean curvature for each of its points. The value with the number i is for the point with the number i of the mesh.

## Errors

The function has no errors of its own. An error can come only from the kernel. See [`Error`](types.md#error).

## Example

```rust
let ball = badbloodcad.sphere(r: 10.0, segments: 32)?
let bend = ball.curvature()?
// the mean curvature of a ball is about 1 / r for each direction
let first = bend.mean[0]
```

## See also

- [`Solid.mesh`](Solid.mesh.md): Get the triangles of a solid.
- [`Mesh.normals`](Mesh.normals.md): Get the direction to the outside for each triangle of a mesh.

[All functions](README.md)
