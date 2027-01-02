# read_stl

Read the triangles of a binary STL file.

Use this to examine or to repair a mesh that has a hole. If the mesh is closed, use [`load_stl`](load_stl.md).

```rust
pub fn read_stl(b: Vec<u8>) -> Mesh fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `b` | `Vec<u8>` | The bytes of the file. |

## Result

The mesh. Each triangle has its own three points. [`Mesh.tidy`](Mesh.tidy.md) joins them.

## Kernels

You can use this function without a kernel.

## Errors

| Error | Cause |
| --- | --- |
| `read_stl: the file is too short for an STL file` | The file has fewer than 84 bytes. |
| `read_stl: the file has fewer triangles than its header tells. It can be an STL text file, which badbloodcad does not read` | The file is not complete, or it is not a binary STL file. |

## Example

```rust
let bytes = badbloodcad.cube(10.0, 10.0, 10.0)?.stl()?
let m = badbloodcad.read_stl(bytes)?.tidy()
```

## See also

- [`load_stl`](load_stl.md): Make a solid from a binary STL file.
- [`Mesh.tidy`](Mesh.tidy.md): Join the points of a mesh that are at the same position, and remove the triangles with no area or no volume.
- [`Mesh.is_closed`](Mesh.is_closed.md): Find if a mesh has no hole.
- [`stl_bytes`](stl_bytes.md): Get the binary STL file of a mesh.

[All functions](README.md)
