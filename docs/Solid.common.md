# Solid.common

Get the part that two solids have in common.

```rust
pub fn Solid.common(a: Solid, b: Solid) -> Solid needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `a` | [`Solid`](types.md#solid) | The solid. |
| `b` | [`Solid`](types.md#solid) | The other solid. |

## Result

The common part. It is empty if the solids do not overlap. It is exact if the two solids are exact and OCCT gives a correct result. If not, it is a mesh.

## Errors

The function has no errors of its own. An error can come only from the kernel. See [`Error`](types.md#error).

## Example

```rust
let ball = badbloodcad.sphere(d: 12.0)?
let die = badbloodcad.cube(10.0, 10.0, 10.0, center: true)?.common(ball)?
```

## See also

- [`intersection`](intersection.md): Get the part that many solids have in common.
- [`Solid.cut`](Solid.cut.md): Remove one solid from a different solid.

[All functions](README.md)
