# save_3mf

Get a 3MF file with one object for each part.

```rust
pub fn save_3mf(parts: Vec<Part>) -> Vec<u8> needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `parts` | [`Vec<Part>`](types.md#part) | The parts. A part with an empty solid is not in the file. |

## Result

The bytes of the file. The file has no settings for a slicer.

## Errors

| Error | Cause |
| --- | --- |
| `color: 'red' is not #RRGGBB` | The color of a part is not correct. |

## Example

```rust
let base = badbloodcad.cube(30.0, 10.0, 2.0)?
let sign = badbloodcad.cube(20.0, 4.0, 0.6)?.translate(x: 5.0, y: 3.0, z: 2.0)?
let file = badbloodcad.save_3mf([
    badbloodcad.Part { name: "base", solid: base, color: "#202020" },
    badbloodcad.Part { name: "sign", solid: sign, color: "#FFFFFF" },
])?
std.sys.Fs.write("sign.3mf", file)?
```

## See also

- [`Solid.stl`](Solid.stl.md): Get the binary STL file of a solid.
- [`step_assembly`](step_assembly.md): Get the STEP file of an assembly with many parts.
- [`checked_color`](checked_color.md): Examine a color, and change it to capital letters.

[All functions](README.md)
