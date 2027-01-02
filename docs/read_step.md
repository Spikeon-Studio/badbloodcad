# read_step

Make a solid from a STEP file.

```rust
pub fn read_step(bytes: Vec<u8>) -> Solid needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `bytes` | `Vec<u8>` | The bytes of the file. |

## Result

The solid, in mm. A file with many solids gives one solid with many bodies. Use [`Solid.decompose`](Solid.decompose.md) to divide it.

## Kernels

- **Exact:** The solid is exact.
- **Mesh:** The solid is a mesh.

## Errors

| Error | Cause |
| --- | --- |
| `read_step: the text is not a STEP file` | The bytes are not a STEP file. |
| `read_step: the STEP file has no solid` | The file has only surfaces or lines. |

## Example

```rust
let file = badbloodcad.cube(10.0, 10.0, 5.0)?.step()?
std.sys.Fs.write("bracket.step", file)?
let bracket = badbloodcad.read_step(std.sys.Fs.read("bracket.step")?)?
```

## See also

- [`Solid.step`](Solid.step.md): Get the STEP file of an exact solid.
- [`load_stl`](load_stl.md): Make a solid from a binary STL file.
- [`Solid.decompose`](Solid.decompose.md): Divide a solid into its bodies.

[All functions](README.md)
