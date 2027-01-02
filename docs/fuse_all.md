# fuse_all

Join exact solids one after the other, with a check of each step.

Use this if [`union`](union.md) gives a mesh for parts that touch on faces of the same surface. The parts of a sweep are an example.

```rust
pub fn fuse_all(solids: Vec<Solid>) -> Solid needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `solids` | [`Vec<Solid>`](types.md#solid) | The exact solids, in the sequence in which they touch. |

## Result

An exact solid.

## Kernels

This function is only for the exact kernel, `Kernel.Exact`.

## Errors

| Error | Cause |
| --- | --- |
| `fuse_all: there are no solids` | The list is empty. |
| `fuse_all: the solid is not exact` | A solid is a mesh. |
| `fuse_all: OCCT can not join part 2 of 3 to the parts before it` | A step gave no correct result. The numbers tell which part. |
| `fuse_all: the mesh of the solid has a hole` | The result did not pass the check of its mesh. |

## Example

```rust
let a = badbloodcad.cylinder(h: 5.0, d: 10.0)?
let b = badbloodcad.conic(h: 5.0, d1: 10.0, d2: 4.0)?.translate(z: 5.0)?
let part = badbloodcad.fuse_all([a, b])?
```

## See also

- [`union`](union.md): Join many solids.
- [`join_touching`](join_touching.md): Join solids that touch only on full faces.
- [`loft_faces`](loft_faces.md): Make an exact solid through the true curves of flat shapes.

[All functions](README.md)
