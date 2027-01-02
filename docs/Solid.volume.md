# Solid.volume

Get the volume of a solid.

```rust
pub fn Solid.volume(a: Solid) -> f64 needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `a` | [`Solid`](types.md#solid) | The solid. |

## Result

The volume (mm³). An empty solid has the volume 0.

## Errors

The function has no errors of its own. An error can come only from the kernel. See [`Error`](types.md#error).

## Example

```rust
let block = badbloodcad.cube(10.0, 20.0, 3.0)?
// the mass in grams of a part from a plastic with 1.24 g for each cm³
let mass = block.volume()? / 1000.0 * 1.24
```

## See also

- [`Solid.surface_area`](Solid.surface_area.md): Get the area of the surface of a solid.
- [`Solid.bounds`](Solid.bounds.md): Get the box that holds a solid.
- [`Mesh.volume`](Mesh.volume.md): Get the volume that the triangles of a mesh close.

[All functions](README.md)
