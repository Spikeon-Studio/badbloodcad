# Solid.minkowski_difference

Make a solid smaller by the form of a different solid.

With a ball, each face moves to the inside by the radius. Use this to make the inside of a wall with a constant thickness.

```rust
pub fn Solid.minkowski_difference(a: Solid, b: Solid) -> Solid needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `a` | [`Solid`](types.md#solid) | The solid. |
| `b` | [`Solid`](types.md#solid) | The solid that moves. Usually this is a [`sphere`](sphere.md). |

## Result

The solid. It is exact if the first solid is exact and `b` is a [`sphere`](sphere.md) that did not move. If not, it is a mesh.

## Errors

The function has no errors of its own. An error can come only from the kernel. See [`Error`](types.md#error).

## Example

```rust
let box = badbloodcad.cube(20.0, 20.0, 20.0)?
let inside = box.minkowski_difference(badbloodcad.sphere(r: 2.0, segments: 16)?)?
let hollow = box.cut(inside)?
```

## See also

- [`Solid.minkowski_sum`](Solid.minkowski_sum.md): Make a solid larger by the form of a different solid.
- [`Solid.cut`](Solid.cut.md): Remove one solid from a different solid.

[All functions](README.md)
