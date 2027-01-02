# Solid.original_id

Get the number that the kernel gave to an original solid.

```rust
pub fn Solid.original_id(a: Solid) -> i64 needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `a` | [`Solid`](types.md#solid) | The solid. |

## Result

The number from [`Solid.as_original`](Solid.as_original.md), or -1 for a solid that is not an original.

## Errors

The function has no errors of its own. An error can come only from the kernel. See [`Error`](types.md#error).

## Example

```rust
let first = badbloodcad.cube(5.0, 5.0, 5.0)?.as_original()?
let second = first.as_original()?
let are_different = first.original_id()? != second.original_id()?
```

## See also

- [`Solid.as_original`](Solid.as_original.md): Make a new original mesh from a solid.

[All functions](README.md)
