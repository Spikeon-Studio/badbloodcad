# Solid.is_exact

Find if a solid has exact surfaces.

Only an exact solid can become a STEP file, and only an exact solid has edges for a fillet.

```rust
pub fn Solid.is_exact(a: Solid) -> bool needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `a` | [`Solid`](types.md#solid) | The solid. |

## Result

True if the solid is exact, and false if it is a mesh.

## Kernels

- **Exact:** The first shapes are exact. A solid becomes a mesh if a function makes only a mesh, or if OCCT gives no correct result.
- **Mesh:** The first shapes are meshes, so the result is false.

## Errors

The function has no errors of its own. An error can come only from the kernel. See [`Error`](types.md#error).

## Example

```rust
let block = badbloodcad.cube(10.0, 10.0, 10.0)?
// `as_original` always makes a mesh
let mesh = block.as_original()?
let can_be_step = mesh.is_exact()?
```

## See also

- [`Solid.step`](Solid.step.md): Get the STEP file of an exact solid.
- [`Solid.edges`](Solid.edges.md): Find the edges of an exact solid.
- [`Shape.is_exact`](Shape.is_exact.md): Find if a flat shape has exact curves.

[All functions](README.md)
