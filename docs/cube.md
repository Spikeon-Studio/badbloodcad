# cube

Make a block.

```rust
pub fn cube(x: f64, y: f64, z: f64, options: BlockOptions = BlockOptions {}) -> Solid needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `x` | `f64` | The size along the x axis (mm). |
| `y` | `f64` | The size along the y axis (mm). |
| `z` | `f64` | The size along the z axis (mm). |

## Options

Give the options as named arguments, or give one `BlockOptions`.

| Name | Type | Default | Description |
| --- | --- | --- | --- |
| `center` | `bool` | `false` | If this is true, the middle of the block is at (0, 0, 0). If not, the block starts at (0, 0, 0). |

## Result

The solid.

## Kernels

- **Exact:** The solid is exact.
- **Mesh:** The solid is a mesh with 12 triangles.

## Errors

| Error | Cause |
| --- | --- |
| `cube: Standard_DomainError` | A size is 0, in the exact kernel. |
| `cube: a size is not possible` | A size is less than 0, in the mesh kernel. |

## Example

```rust
let plate = badbloodcad.cube(40.0, 30.0, 5.0)?
let middle = badbloodcad.cube(10.0, 10.0, 10.0, center: true)?
```

## See also

- [`cylinder`](cylinder.md): Make a cylinder around the z axis.
- [`square`](square.md): Make a rectangle in the xy plane.
- [`Solid.align`](Solid.align.md): Move a solid, so that a side or the middle of its box is at a given position.

[All functions](README.md)
