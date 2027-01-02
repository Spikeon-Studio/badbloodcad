# set_tolerance

Change the tolerances of the kernel.

The tolerances control the triangles of an exact solid and the lines of an exact curve. They have an effect on the shapes that you make after the call. A solid that has a mesh keeps it.

```rust
pub fn set_tolerance(to: Tolerance) needs { Kernel } fails { Error }
```

## Options

Give the options as named arguments, or give one `Tolerance`. Give one argument or more.

| Name | Type | Default | Description |
| --- | --- | --- | --- |
| `linear` | `f64` | `0.0` | The largest distance between a mesh and the true surface (mm). The kernel starts with 0.01. |
| `angular` | `f64` | `0.0` | The largest angle between a mesh and the true surface (radians). The kernel starts with 0.1. |
| `curve` | `f64` | `0.0` | The largest distance between a line of a polygon and its curve (mm). The kernel starts with 0.005. |

## Kernels

- **Exact:** A value of 0 does not change that tolerance.
- **Mesh:** The function has no effect. Use `segments` of each round shape.

## Errors

The function has no errors of its own. An error can come only from the kernel. See [`Error`](types.md#error).

## Notes

A small tolerance gives a smooth STL file, but the file is large and the function is slower.

## Example

```rust
let rough = badbloodcad.sphere(d: 20.0)?.num_tri()?
badbloodcad.set_tolerance(linear: 0.002, angular: 0.05)?
let fine = badbloodcad.sphere(d: 20.0)?.num_tri()?
```

## See also

- [`Solid.mesh`](Solid.mesh.md): Get the triangles of a solid.
- [`Solid.stl`](Solid.stl.md): Get the binary STL file of a solid.
- [`Shape.to_polygons`](Shape.to_polygons.md): Get the outlines and the holes of a flat shape as polygons.
- [`Solid.precision`](Solid.precision.md): Get the tolerance of the mesh of a solid.

[All functions](README.md)
