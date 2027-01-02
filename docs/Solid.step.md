# Solid.step

Get the STEP file of an exact solid.

```rust
pub fn Solid.step(a: Solid) -> Vec<u8> needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `a` | [`Solid`](types.md#solid) | The solid. |

## Result

The bytes of the file. The unit is the mm.

## Kernels

This function is only for the exact kernel, `Kernel.Exact`.

## Errors

| Error | Cause |
| --- | --- |
| `step: the solid is not exact (a mesh made it), so it can not be a STEP file` | The solid is a mesh. |

## Example

```rust
let part = badbloodcad.cylinder(h: 5.0, d: 10.0)?
std.sys.Fs.write("part.step", part.step()?)?
```

## See also

- [`step_assembly`](step_assembly.md): Get the STEP file of an assembly with many parts.
- [`read_step`](read_step.md): Make a solid from a STEP file.
- [`Solid.is_exact`](Solid.is_exact.md): Find if a solid has exact surfaces.
- [`Solid.stl`](Solid.stl.md): Get the binary STL file of a solid.

[All functions](README.md)
