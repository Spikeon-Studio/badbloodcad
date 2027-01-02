# Solid.as_original

Make a new original mesh from a solid.

Use this to make a mesh from an exact solid, or to give a solid a new number.

```rust
pub fn Solid.as_original(a: Solid) -> Solid needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `a` | [`Solid`](types.md#solid) | The solid. |

## Result

A mesh with a new number. See [`Solid.original_id`](Solid.original_id.md).

## Errors

The function has no errors of its own. An error can come only from the kernel. See [`Error`](types.md#error).

## Example

```rust
let mesh = badbloodcad.sphere(d: 10.0)?.as_original()?
```

## See also

- [`Solid.original_id`](Solid.original_id.md): Get the number that the kernel gave to an original solid.
- [`Solid.refine`](Solid.refine.md): Divide each edge of a mesh into equal parts.
- [`Solid.is_exact`](Solid.is_exact.md): Find if a solid has exact surfaces.

[All functions](README.md)
