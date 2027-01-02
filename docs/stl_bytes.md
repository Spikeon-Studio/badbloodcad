# stl_bytes

Get the binary STL file of a mesh.

```rust
pub fn stl_bytes(m: Mesh) -> Vec<u8>
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `m` | [`Mesh`](types.md#mesh) | The mesh. |

## Result

The bytes of the file: 84 bytes, and then 50 bytes for each triangle.

## Kernels

You can use this function without a kernel.

## Errors

This function has no errors.

## Example

```rust
let m = badbloodcad.cylinder(h: 5.0, d: 10.0)?.mesh()?
std.sys.Fs.write("disc.stl", badbloodcad.stl_bytes(m))?
```

## See also

- [`Solid.stl`](Solid.stl.md): Get the binary STL file of a solid.
- [`read_stl`](read_stl.md): Read the triangles of a binary STL file.

[All functions](README.md)
