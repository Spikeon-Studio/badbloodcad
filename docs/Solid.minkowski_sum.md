# Solid.minkowski_sum

Make a solid larger by the form of a different solid.

The result is the space that `b` fills when its point (0, 0, 0) is at each point of the first solid. With a ball, the solid becomes larger, and its edges become round.

```rust
pub fn Solid.minkowski_sum(a: Solid, b: Solid) -> Solid needs { Kernel } fails { Error }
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

## Notes

If you moved `b` before the call, the result moves by the same distance.

## Example

```rust
let soft = badbloodcad.cube(10.0, 10.0, 10.0)?.minkowski_sum(badbloodcad.sphere(r: 1.0, segments: 16)?)?
```

## See also

- [`Solid.minkowski_difference`](Solid.minkowski_difference.md): Make a solid smaller by the form of a different solid.
- [`Solid.fillet`](Solid.fillet.md): Make edges of an exact solid round.
- [`Shape.offset`](Shape.offset.md): Make a flat shape larger or smaller by a constant distance.

[All functions](README.md)
