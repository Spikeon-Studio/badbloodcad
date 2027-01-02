# threads

Make a post with a thread, for example for a bolt or for the thread in a nut.

```rust
pub fn threads(size: Threads = Threads {}) -> Solid needs { Kernel } fails { Error }
```

## Options

Give the options as named arguments, or give one `Threads`.

| Name | Type | Default | Description |
| --- | --- | --- | --- |
| `d` | `f64` | `8.0` | The outside diameter of the thread (mm). |
| `h` | `f64` | `8.0` | The height (mm). |
| `pitch` | `f64` | `1.0` | The distance between two turns of the thread (mm). |
| `depth_ratio` | `f64` | `0.6` | The depth of the thread, as a part of the pitch. |
| `trap_scale` | `f64` | `1.0` | A value of more than 1 gives the thread a flat top and a flat bottom, as on a trapezoid. |
| `starts` | `u32` | `1` | The number of threads that go around the post. |
| `segments` | `u32` | `0` | The number of flat sides for each turn. 0 gives 64 sides. |
| `pitch_segments` | `u32` | `8` | The number of layers for each turn of the thread. |
| `lefty` | `bool` | `false` | If this is true, the thread turns to the left. |

## Result

A mesh. It starts at z = 0.

## Errors

| Error | Cause |
| --- | --- |
| `threads: the sizes must be more than 0` | `d`, `h`, `pitch`, `starts`, or `pitch_segments` is not more than 0. |
| `threads: the thread is deeper than the post` | The depth of the thread is not less than the radius of the post. |

## Notes

For a nut, cut a thread with a larger diameter from a solid. The difference of the two diameters is the play of the thread.

## Example

```rust
let bolt = badbloodcad.threads(d: 8.0, h: 20.0, pitch: 1.25)?
let inside = badbloodcad.threads(d: 8.4, h: 8.0, pitch: 1.25)?
let nut = badbloodcad.cylinder(h: 8.0, d: 15.0, segments: 6)?.cut(inside)?
```

## See also

- [`cylinder`](cylinder.md): Make a cylinder around the z axis.
- [`Shape.extrude`](Shape.extrude.md): Extrude a flat shape up from z = 0 to the height `h`.
- [`sweep`](sweep.md): Move a flat shape along a path, and make the solid that it fills.

[All functions](README.md)
