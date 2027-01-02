# Face.form

Get the form of a face: flat, a cylinder, or a different form.

```rust
pub fn Face.form(f: Face) -> FaceForm needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `f` | [`Face`](types.md#face) | The face. |

## Result

The [`FaceForm`](types.md#faceform). A flat face has a point and a direction, and a cylinder has an axis and a radius.

## Kernels

This function is only for the exact kernel, `Kernel.Exact`.

## Errors

The function has no errors of its own. An error can come only from the kernel. See [`Error`](types.md#error).

## Notes

The wall of a hole is also a `.Cylinder`. To find if a round face is a hole, use [`Face.normal`](Face.normal.md). The direction of a hole points to its axis.

## Example

```rust
let part = badbloodcad.cube(20.0, 20.0, 5.0)?.cut(badbloodcad.cylinder(h: 5.0, d: 6.0)?.translate(x: 10.0, y: 10.0)?)?
let radii: Vec<f64> = []
for f in part.faces()? {
    if f.form()? is .Cylinder { radius, .. } { radii.push(radius) }
}
```

## See also

- [`Solid.faces`](Solid.faces.md): Get the faces of an exact solid.
- [`Face.normal`](Face.normal.md): Get the direction that is square to a face at a point.
- [`Solid.draft`](Solid.draft.md): Lean faces of an exact solid by an angle.

[All functions](README.md)
