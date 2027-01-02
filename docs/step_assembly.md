# step_assembly

Get the STEP file of an assembly with many parts.

Each part keeps its name and its color.

```rust
pub fn step_assembly(name: str, parts: Vec<Part>) -> Vec<u8> needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `name` | `str` | The name of the assembly. |
| `parts` | [`Vec<Part>`](types.md#part) | The parts. All the solids must be exact. |

## Result

The bytes of the file.

## Kernels

This function is only for the exact kernel, `Kernel.Exact`.

## Errors

| Error | Cause |
| --- | --- |
| `step: the part 'lid' is not exact (a mesh made it), so it can not be a STEP file` | The solid of the part is a mesh. The text tells which part. |
| `color: 'red' is not #RRGGBB` | The color of a part is not correct. |

## Example

```rust
let box = badbloodcad.cube(20.0, 20.0, 10.0)?
let lid = badbloodcad.cube(20.0, 20.0, 2.0)?.translate(z: 10.0)?
let file = badbloodcad.step_assembly("case", [
    badbloodcad.Part { name: "box", solid: box, color: "#6AA0C8" },
    badbloodcad.Part { name: "lid", solid: lid },
])?
std.sys.Fs.write("case.step", file)?
```

## See also

- [`Solid.step`](Solid.step.md): Get the STEP file of an exact solid.
- [`save_3mf`](save_3mf.md): Get a 3MF file with one object for each part.
- [`read_step`](read_step.md): Make a solid from a STEP file.

[All functions](README.md)
