# Shape.evolve

Move a profile around the outline of a flat shape, and make the solid that the profile closes.

Each point of the profile has an inset and a height. At that height, the outline is smaller by the inset. A negative inset makes the outline larger, and then its convex corners become round.

```rust
pub fn Shape.evolve(a: Shape, by: Evolve) -> Solid needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `a` | [`Shape`](types.md#shape) | The flat shape. |

## Options

Give the options as named arguments, or give one `Evolve`. Give one argument or more.

| Name | Type | Default | Description |
| --- | --- | --- | --- |
| `profile` | [`Vec<ProfilePart>`](types.md#profilepart) | `[]` | The parts of the profile. It starts at (0, 0). |
| `round` | `f64` | `0.0` | The radius of a round top edge (mm). Give this or a profile. |
| `limit` | `f64` | `60.0` | The longest time for each try of OCCT (s). |

## Result

An exact solid.

## Kernels

This function is only for the exact kernel, `Kernel.Exact`.

## Errors

| Error | Cause |
| --- | --- |
| `evolve: give a profile or a round edge` | The profile is empty and `round` is 0. |
| `evolve: the shape is not exact` | The shape is a mesh. |
| `evolve: OCCT gave no solid with the height of the profile` | The profile does not fit the shape. |
| `evolve: OCCT gave no result in 1 s` | OCCT needed more time than `limit`. The number is the limit in seconds. |

## Example

```rust
let plate = badbloodcad.square(30.0, 20.0)?
// a wall with the height 4, then a slope to the inset 1 at the height 5
let lid = plate.evolve(profile: [.To(0.0, 4.0), .To(1.0, 5.0)])?
```

## See also

- [`Shape.round_top`](Shape.round_top.md): Extrude a flat shape up from z = 0, and make its top edges round.
- [`Shape.inset_loft`](Shape.inset_loft.md): Make a solid whose section becomes smaller by a function of the height.
- [`Shape.extrude_edges`](Shape.extrude_edges.md): Extrude a flat shape, and make the edges at the top and at the bottom round or sloped.

[All functions](README.md)
