# is_off

Find if the size of an exact result does not agree with the size of the mesh result.

The kernel uses this check for each boolean. Use it only if you make your own booleans. The function also compares the change that the boolean made. Thus it finds a small part that is not there, also on a large solid.

```rust
pub fn is_off(size: f64, before: f64, want: Expected, small: f64) -> bool
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `size` | `f64` | The volume or the area of the exact result. |
| `before` | `f64` | The volume or the area of the exact first input. |
| `want` | [`Expected`](types.md#expected) | The volume or the area of the mesh result and of the mesh first input. |
| `small` | `f64` | A difference that is always permitted. |

## Result

True if the two results do not agree.

## Kernels

You can use this function without a kernel.

## Errors

This function has no errors.

## Example

```rust
// a hole with the volume 20 in a block with the volume 1000000
let want = badbloodcad.Expected { result: 999980.0, base: 1000000.0 }
let is_lost = badbloodcad.is_off(1000000.0, 1000000.0, want, 0.001)
```

## See also

- [`is_possible`](is_possible.md): Find if the size of the result of a boolean is possible.
- [`Solid.cut`](Solid.cut.md): Remove one solid from a different solid.

[All functions](README.md)
