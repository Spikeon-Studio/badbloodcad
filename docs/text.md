# text

Make a flat shape from a text in one line.

The left side of the text is at x = 0.2 × `size`. Its top is at y = -0.2 × `size`. There is no kerning.

```rust
pub fn text(letters: str, font: Vec<u8>, options: Text = Text {}) -> Shape needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `letters` | `str` | The text. |
| `font` | `Vec<u8>` | The bytes of a font file (TTF or OTF). |

## Options

Give the options as named arguments, or give one `Text`.

| Name | Type | Default | Description |
| --- | --- | --- | --- |
| `size` | `f64` | `10.0` | The size of the font (mm). |
| `segments` | `u32` | `8` | The number of lines for each curve. |

## Result

The shape. A text with only spaces gives an empty shape.

## Errors

| Error | Cause |
| --- | --- |
| `text: the size must be more than 0` | `size` is 0 or less. |
| `text: the font has no character U+4E2D` | The font does not have a character of the text. The code tells which character. |
| `text: the bytes are not a font (FreeType error 85)` | `font` is not a font file. The number is the error of FreeType. |
| `text: the font has no outlines` | The font has only pictures of its characters. |

## Example

```rust
let font = std.sys.Fs.read("DejaVuSans.ttf")?
let label = badbloodcad.text("M3 x 12", font, size: 6.0)?.extrude(0.6)?
```

## See also

- [`polygons`](polygons.md): Make a flat shape from many outlines.
- [`Shape.extrude`](Shape.extrude.md): Extrude a flat shape up from z = 0 to the height `h`.
- [`Shape.align`](Shape.align.md): Move a flat shape, so that a side or the middle of its box is at a given position.

[All functions](README.md)
