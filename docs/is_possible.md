# is_possible

Find if the size of the result of a boolean is possible.

The kernel uses this check for each boolean. Use it only if you make your own booleans. For example, a union can not be smaller than one of its two parts.

```rust
pub fn is_possible(op: Op, a: f64, b: f64, size: f64) -> bool
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `op` | [`Op`](types.md#op) | The operation. |
| `a` | `f64` | The volume or the area of the first input. |
| `b` | `f64` | The volume or the area of the second input. |
| `size` | `f64` | The volume or the area of the result. |

## Result

True if the size is possible. An error of one millionth is permitted.

## Kernels

You can use this function without a kernel.

## Errors

This function has no errors.

## Example

```rust
let is_good = badbloodcad.is_possible(.Add, 100.0, 50.0, 130.0)
let is_bad = badbloodcad.is_possible(.Add, 100.0, 50.0, 90.0)
```

## See also

- [`is_off`](is_off.md): Find if the size of an exact result does not agree with the size of the mesh result.
- [`Solid.add`](Solid.add.md): Join two solids.

[All functions](README.md)
