# difference

Remove many solids from one solid.

```rust
pub fn difference(base: Solid, cutters: Vec<Solid>) -> Solid needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `base` | [`Solid`](types.md#solid) | The solid to cut. |
| `cutters` | [`Vec<Solid>`](types.md#solid) | The solids to remove. |

## Result

The part of `base` that is outside all the cutters. An empty list gives `base`.

## Errors

The function has no errors of its own. An error can come only from the kernel. See [`Error`](types.md#error).

## Example

```rust
let holes: Vec<badbloodcad.Solid> = []
for x in [5.0f64, 15.0, 25.0] { holes.push(badbloodcad.cylinder(h: 9.0, d: 3.0, center: true)?.translate(x: x, y: 5.0)?) }
let strip = badbloodcad.difference(badbloodcad.cube(30.0, 10.0, 3.0)?, holes)?
```

## See also

- [`Solid.cut`](Solid.cut.md): Remove one solid from a different solid.
- [`union`](union.md): Join many solids.

[All functions](README.md)
