# Solid.genus

Get the number of holes that go through a solid.

```rust
pub fn Solid.genus(a: Solid) -> i64 needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `a` | [`Solid`](types.md#solid) | The solid. |

## Result

The number: 0 for a block, and 1 for a ring. Each body after the first decreases the number by 1.

## Errors

The function has no errors of its own. An error can come only from the kernel. See [`Error`](types.md#error).

## Example

```rust
let plate = badbloodcad.cube(20.0, 10.0, 2.0)?
let hole = badbloodcad.cylinder(h: 9.0, d: 3.0, center: true)?
let part = plate.cut(hole.translate(x: 5.0, y: 5.0)?)?.cut(hole.translate(x: 15.0, y: 5.0)?)?
let holes = part.genus()?
```

## See also

- [`Solid.decompose`](Solid.decompose.md): Divide a solid into its bodies.
- [`Solid.num_tri`](Solid.num_tri.md): Get the number of triangles in the mesh of a solid.

[All functions](README.md)
