# color_values

Get the red, green, and blue values of a color.

```rust
pub fn color_values(color: str) -> (f64, f64, f64) fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `color` | `str` | The color, as `#RRGGBB` or `#RRGGBBAA`. |

## Result

The three values, from 0 to 1.

## Kernels

You can use this function without a kernel.

## Errors

| Error | Cause |
| --- | --- |
| `color: 'red' is not #RRGGBB` | The text is not a color of this form. |

## Example

```rust
let (red, green, blue) = badbloodcad.color_values("#FF8000")?
```

## See also

- [`checked_color`](checked_color.md): Examine a color, and change it to capital letters.
- [`Solid.png`](Solid.png.md): Get a picture of a solid on a white background.

[All functions](README.md)
