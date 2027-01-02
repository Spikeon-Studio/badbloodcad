# join_touching

Join solids that touch only on full faces.

Use this to join the parts of a solid that a plane divided. The function removes the faces that touch, and it uses no boolean.

```rust
pub fn join_touching(solids: Vec<Solid>) -> Solid needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `solids` | [`Vec<Solid>`](types.md#solid) | The solids. They must not overlap. |

## Result

One solid. If a solid is a mesh, or if the function can not join them, the result is the [`union`](union.md).

## Errors

The function has no errors of its own. An error can come only from the kernel. See [`Error`](types.md#error).

## Example

```rust
let halves = badbloodcad.cube(20.0, 10.0, 5.0)?.split_by_plane(x: 1.0, offset: 8.0)?
let whole = badbloodcad.join_touching([halves.0, halves.1])?
```

## See also

- [`union`](union.md): Join many solids.
- [`fuse_all`](fuse_all.md): Join exact solids one after the other, with a check of each step.
- [`Solid.split_by_plane`](Solid.split_by_plane.md): Divide a solid with a plane.

[All functions](README.md)
