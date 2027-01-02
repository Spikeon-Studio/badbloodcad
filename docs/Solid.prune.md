# Solid.prune

Remove the small bodies of a solid.

A boolean can make a thin layer where two faces almost touch. This function removes such a layer.

```rust
pub fn Solid.prune(a: Solid, options: Prune = Prune {}) -> Solid needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `a` | [`Solid`](types.md#solid) | The solid. |

## Options

Give the options as named arguments, or give one `Prune`.

| Name | Type | Default | Description |
| --- | --- | --- | --- |
| `min_volume` | `f64` | `0.001` | The function removes each body with a smaller volume (mm³). |
| `largest_only` | `bool` | `false` | If this is true, the result has only the largest body. |

## Result

A mesh.

## Errors

The function has no errors of its own. An error can come only from the kernel. See [`Error`](types.md#error).

## Example

```rust
let part = badbloodcad.cube(10.0, 10.0, 10.0)?
let dust = badbloodcad.cube(0.05, 0.05, 0.05)?.translate(x: 20.0)?
let clean = part.add(dust)?.prune()?
```

## See also

- [`Solid.decompose`](Solid.decompose.md): Divide a solid into its bodies.
- [`Solid.simplify`](Solid.simplify.md): Remove the points of a mesh that are not necessary for its form.

[All functions](README.md)
