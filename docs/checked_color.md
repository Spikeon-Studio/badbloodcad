# checked_color

Examine a color, and change it to capital letters.

```rust
pub fn checked_color(color: str) -> str fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `color` | `str` | The color, as `#RRGGBB` or `#RRGGBBAA`. |

## Result

The color in capital letters.

## Kernels

You can use this function without a kernel.

## Errors

| Error | Cause |
| --- | --- |
| `color: 'red' is not #RRGGBB` | The text is not a color of this form. |

## Example

```rust
let color = badbloodcad.checked_color("#6aa0c8")?
```

## See also

- [`color_values`](color_values.md): Get the red, green, and blue values of a color.
- [`save_3mf`](save_3mf.md): Get a 3MF file with one object for each part.

[All functions](README.md)
