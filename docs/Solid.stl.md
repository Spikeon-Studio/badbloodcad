# Solid.stl

Get the binary STL file of a solid.

```rust
pub fn Solid.stl(a: Solid) -> Vec<u8> needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `a` | [`Solid`](types.md#solid) | The solid. |

## Result

The bytes of the file.

## Errors

The function has no errors of its own. An error can come only from the kernel. See [`Error`](types.md#error).

## Notes

The program writes the file, because the kernel can not use the disk.

## Example

```rust
let part = badbloodcad.cube(20.0, 20.0, 5.0)?
std.sys.Fs.write("part.stl", part.stl()?)?
```

## See also

- [`stl_bytes`](stl_bytes.md): Get the binary STL file of a mesh.
- [`load_stl`](load_stl.md): Make a solid from a binary STL file.
- [`Solid.step`](Solid.step.md): Get the STEP file of an exact solid.
- [`save_3mf`](save_3mf.md): Get a 3MF file with one object for each part.

[All functions](README.md)
