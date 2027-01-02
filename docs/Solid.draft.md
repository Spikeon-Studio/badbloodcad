# Solid.draft

Lean faces of an exact solid by an angle.

A draft lets a part come out of a mold. It can also let a wall print with no support.

```rust
pub fn Solid.draft(a: Solid, degrees: f64, faces: Vec<Face>, by: Draft = Draft {}) -> Solid needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `a` | [`Solid`](types.md#solid) | The solid. |
| `degrees` | `f64` | The angle of the lean. With an angle of more than 0, the part becomes thinner in the direction of the pull. |
| `faces` | [`Vec<Face>`](types.md#face) | The faces, from [`Solid.faces`](Solid.faces.md) of this solid. An empty list gives the solid with no change. |

## Options

Give the options as named arguments, or give one `Draft`.

| Name | Type | Default | Description |
| --- | --- | --- | --- |
| `pull` | `(f64, f64, f64)` | `(0.0, 0.0, 1.0)` | The direction of the pull. |
| `plane` | `Plane` | `Plane { z: 1.0 }` | The faces keep their place where they go through this plane. It has the fields of [`Solid.split_by_plane`](Solid.split_by_plane.md). |

## Result

An exact solid. The faces keep their names from [`Solid.tag`](Solid.tag.md).

## Kernels

This function is only for the exact kernel, `Kernel.Exact`.

## Errors

| Error | Cause |
| --- | --- |
| `draft: the solid is not exact` | The solid is a mesh. |
| `draft: OCCT can not lean the faces: the angle can be too large, or a face can have no edge to follow` | OCCT can not make a correct solid, for example from a face that is square to the pull. |

## Example

```rust
let block = badbloodcad.cube(20.0, 20.0, 10.0)?
let sides: Vec<badbloodcad.Face> = []
for f in block.faces()? {
    if f.form()? is .Flat { direction, .. } { if std.f64.abs(direction.2) < 0.5 { sides.push(f) } }
}
// the bottom keeps its size, and the top becomes smaller
let plug = block.draft(3.0, sides)?
// the top keeps its size
let wedge = block.draft(3.0, sides, plane: badbloodcad.Plane { z: 1.0, offset: 10.0 })?
```

## See also

- [`Solid.faces`](Solid.faces.md): Get the faces of an exact solid.
- [`Face.form`](Face.form.md): Get the form of a face: flat, a cylinder, or a different form.
- [`Solid.fillet`](Solid.fillet.md): Make edges of an exact solid round.

[All functions](README.md)
