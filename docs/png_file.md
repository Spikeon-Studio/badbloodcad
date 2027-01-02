# png_file

Get a PNG file from the colors of its pixels.

```rust
pub fn png_file(pixels: Vec<u8>, width: u64, height: u64) -> Vec<u8> fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `pixels` | `Vec<u8>` | Three values (red, green, and blue) for each pixel, from 0 to 255. The pixels go row after row from the top. |
| `width` | `u64` | The number of pixels in a row. |
| `height` | `u64` | The number of rows. |

## Result

The bytes of the file.

## Kernels

You can use this function without a kernel.

## Errors

| Error | Cause |
| --- | --- |
| `png: 3 values are not a picture with 2 x 1 pixels` | The number of values is not 3 × `width` × `height`, or the picture has no pixels. |

## Example

```rust
// one red pixel and one blue pixel
let file = badbloodcad.png_file([255, 0, 0, 0, 0, 255], 2, 1)?
```

## See also

- [`Solid.png`](Solid.png.md): Get a picture of a solid on a white background.

[All functions](README.md)
