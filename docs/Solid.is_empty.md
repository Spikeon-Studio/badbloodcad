# Solid.is_empty

Find if a solid has no volume.

```rust
pub fn Solid.is_empty(a: Solid) -> bool needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `a` | [`Solid`](types.md#solid) | The solid. |

## Result

True if the solid is empty.

## Errors

The function has no errors of its own. An error can come only from the kernel. See [`Error`](types.md#error).

## Example

```rust
let a = badbloodcad.cube(10.0, 10.0, 10.0)?
let b = a.translate(x: 20.0)?
// two parts that do not overlap have no common part
let is_free = a.common(b)?.is_empty()?
```

## See also

- [`empty`](empty.md): Make a solid with no volume.
- [`Solid.min_gap`](Solid.min_gap.md): Get the smallest distance between two solids.
- [`Solid.volume`](Solid.volume.md): Get the volume of a solid.

[All functions](README.md)
