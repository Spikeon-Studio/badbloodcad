# Edge.points

Get points along an edge, from its start to its end.

```rust
pub fn Edge.points(e: Edge, size: Step = Step {}) -> Vec<(f64, f64, f64)> needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `e` | [`Edge`](types.md#edge) | The edge. |

## Options

Give the options as named arguments, or give one `Step`.

| Name | Type | Default | Description |
| --- | --- | --- | --- |
| `step` | `f64` | `0.5` | The largest distance between two points (mm). |

## Result

The points (x, y, z) in mm. A straight edge gives only its two ends.

## Kernels

This function is only for the exact kernel, `Kernel.Exact`.

## Errors

| Error | Cause |
| --- | --- |
| `points: the step must be more than 0` | `step` is 0 or less. |

## Notes

You can use the points as the path of a [`sweep`](sweep.md).

## Example

```rust
let rim = badbloodcad.cylinder(h: 5.0, d: 10.0)?.edges()?[0]
let path = rim.points(step: 1.0)?
```

## See also

- [`Edge.length`](Edge.length.md): Get the length of an edge.
- [`sweep`](sweep.md): Move a flat shape along a path, and make the solid that it fills.
- [`Solid.edges`](Solid.edges.md): Find the edges of an exact solid.

[All functions](README.md)
