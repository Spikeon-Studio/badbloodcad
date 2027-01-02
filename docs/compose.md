# compose

Put many solids into one solid, with no boolean.

This is faster than [`union`](union.md). The bodies must not overlap. The function does not check this.

```rust
pub fn compose(items: Vec<Solid>) -> Solid needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `items` | [`Vec<Solid>`](types.md#solid) | The solids. |

## Result

One solid with many bodies. It is exact if all the solids are exact. The faces keep the names from [`Solid.tag`](Solid.tag.md).

## Errors

The function has no errors of its own. An error can come only from the kernel. See [`Error`](types.md#error).

## Example

```rust
let box = badbloodcad.cube(5.0, 5.0, 5.0)?
let pair = badbloodcad.compose([box, box.translate(x: 10.0)?])?
```

## See also

- [`union`](union.md): Join many solids.
- [`Solid.decompose`](Solid.decompose.md): Divide a solid into its bodies.

[All functions](README.md)
