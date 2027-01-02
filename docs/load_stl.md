# load_stl

Make a solid from a binary STL file.

```rust
pub fn load_stl(bytes: Vec<u8>) -> Solid needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `bytes` | `Vec<u8>` | The bytes of the file. |

## Result

A mesh.

## Errors

| Error | Cause |
| --- | --- |
| `read_stl: the file is too short for an STL file` | The file has fewer than 84 bytes. |
| `read_stl: the file has fewer triangles than its header tells. It can be an STL text file, which badbloodcad does not read` | The file is not complete, or it is not a binary STL file. |
| `mesh: the mesh is not a closed manifold` | The mesh has a hole. |

## Example

```rust
std.sys.Fs.write("knob.stl", badbloodcad.cylinder(h: 5.0, d: 20.0)?.stl()?)?
let knob = badbloodcad.load_stl(std.sys.Fs.read("knob.stl")?)?
```

## See also

- [`read_stl`](read_stl.md): Read the triangles of a binary STL file.
- [`from_mesh`](from_mesh.md): Make a solid from triangles.
- [`Solid.stl`](Solid.stl.md): Get the binary STL file of a solid.
- [`read_step`](read_step.md): Make a solid from a STEP file.

[All functions](README.md)
