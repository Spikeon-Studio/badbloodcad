# Solid.simplify

Remove the points of a mesh that are not necessary for its form.

```rust
pub fn Solid.simplify(a: Solid, options: Simplify = Simplify {}) -> Solid needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `a` | [`Solid`](types.md#solid) | The solid. |

## Options

Give the options as named arguments, or give one `Simplify`.

| Name | Type | Default | Description |
| --- | --- | --- | --- |
| `tolerance` | `f64` | `0.0` | The largest distance that a surface can move (mm). 0 gives the tolerance of the solid. |

## Result

A mesh with fewer triangles. An exact solid does not change.

## Errors

The function has no errors of its own. An error can come only from the kernel. See [`Error`](types.md#error).

## Example

```rust
let fine = badbloodcad.cube(10.0, 10.0, 10.0)?.as_original()?.refine(4)?.as_original()?
let small = fine.simplify(tolerance: 0.01)?
```

## See also

- [`Solid.refine`](Solid.refine.md): Divide each edge of a mesh into equal parts.
- [`Solid.precision`](Solid.precision.md): Get the tolerance of the mesh of a solid.
- [`Shape.simplify`](Shape.simplify.md): Remove the points of a flat shape that are not necessary for its form.

[All functions](README.md)
