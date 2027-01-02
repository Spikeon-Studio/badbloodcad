# Solid.decompose

Divide a solid into its bodies.

```rust
pub fn Solid.decompose(a: Solid) -> Vec<Solid> needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `a` | [`Solid`](types.md#solid) | The solid. |

## Result

One solid for each body that does not touch a different body. An empty solid gives an empty list.

## Errors

The function has no errors of its own. An error can come only from the kernel. See [`Error`](types.md#error).

## Example

```rust
let pins = badbloodcad.cylinder(h: 5.0, d: 3.0)?.add(badbloodcad.cylinder(h: 9.0, d: 3.0)?.translate(x: 10.0)?)?
let bodies = pins.decompose()?
```

## See also

- [`compose`](compose.md): Put many solids into one solid, with no boolean.
- [`Solid.prune`](Solid.prune.md): Remove the small bodies of a solid.
- [`Shape.decompose`](Shape.decompose.md): Divide a flat shape into its parts.

[All functions](README.md)
