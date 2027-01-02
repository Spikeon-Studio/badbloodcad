# Solid.smooth

Make the surface of a mesh smooth.

The function divides the edges, and moves the new points to a smooth surface through the points that were there before.

```rust
pub fn Solid.smooth(a: Solid, options: Smooth = Smooth {}) -> Solid needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `a` | [`Solid`](types.md#solid) | The solid. |

## Options

Give the options as named arguments, or give one `Smooth`.

| Name | Type | Default | Description |
| --- | --- | --- | --- |
| `parts` | `u32` | `4` | The number of parts of each edge. |
| `min_sharp_angle` | `f64` | `52.5` | An edge with a larger angle between its two faces stays sharp (degrees). |
| `min_smoothness` | `f64` | `0.0` | A value from 0 to 1 that makes the sharp edges round. 0 keeps them sharp. |

## Result

A mesh.

## Errors

The function has no errors of its own. An error can come only from the kernel. See [`Error`](types.md#error).

## Example

```rust
// a ball with 12 sides becomes a ball with a smooth surface
let rough = badbloodcad.sphere(r: 10.0, segments: 12)?
let ball = rough.smooth(parts: 4, min_sharp_angle: 180.0)?
```

## See also

- [`Solid.refine`](Solid.refine.md): Divide each edge of a mesh into equal parts.
- [`Mesh.smooth_normals`](Mesh.smooth_normals.md): Get a direction for each corner of each triangle, for a picture of a smooth surface.
- [`Solid.warp`](Solid.warp.md): Move each point of the mesh of a solid with a function.

[All functions](README.md)
