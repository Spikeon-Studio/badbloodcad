# Solid.precision

Get the tolerance of the mesh of a solid.

```rust
pub fn Solid.precision(a: Solid) -> f64 needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `a` | [`Solid`](types.md#solid) | The solid. |

## Result

The tolerance (mm).

## Errors

The function has no errors of its own. An error can come only from the kernel. See [`Error`](types.md#error).

## Example

```rust
let tolerance = badbloodcad.cube(100.0, 100.0, 10.0)?.precision()?
```

## See also

- [`Solid.simplify`](Solid.simplify.md): Remove the points of a mesh that are not necessary for its form.
- [`set_tolerance`](set_tolerance.md): Change the tolerances of the kernel.

[All functions](README.md)
