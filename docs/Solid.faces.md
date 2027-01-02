# Solid.faces

Get the faces of an exact solid.

```rust
pub fn Solid.faces(a: Solid) -> Vec<Face> needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `a` | [`Solid`](types.md#solid) | The solid. |

## Result

The faces. To select faces, use [`Face.form`](Face.form.md). Then give them to [`Solid.draft`](Solid.draft.md).

## Kernels

This function is only for the exact kernel, `Kernel.Exact`. A mesh has no faces.

## Errors

| Error | Cause |
| --- | --- |
| `faces: the solid is not exact` | The solid is a mesh. |

## Example

```rust
let block = badbloodcad.cube(10.0, 10.0, 10.0)?
let count = block.faces()?.len() // 6
```

## See also

- [`Face.form`](Face.form.md): Get the form of a face: flat, a cylinder, or a different form.
- [`Solid.draft`](Solid.draft.md): Lean faces of an exact solid by an angle.
- [`Solid.faces_at`](Solid.faces_at.md): Get the two faces that meet at an edge.
- [`Shape.faces`](Shape.faces.md): Get the faces of a flat shape at a place in space.

[All functions](README.md)
