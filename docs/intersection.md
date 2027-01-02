# intersection

Get the part that many solids have in common.

```rust
pub fn intersection(items: Vec<Solid>) -> Solid needs { Kernel } fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `items` | [`Vec<Solid>`](types.md#solid) | The solids. |

## Result

The common part. An empty list gives an empty solid.

## Errors

The function has no errors of its own. An error can come only from the kernel. See [`Error`](types.md#error).

## Example

```rust
let bar = badbloodcad.cylinder(h: 20.0, d: 10.0, center: true)?
let core = badbloodcad.intersection([bar, bar.rotate(x: 90.0)?, bar.rotate(y: 90.0)?])?
```

## See also

- [`Solid.common`](Solid.common.md): Get the part that two solids have in common.
- [`union`](union.md): Join many solids.

[All functions](README.md)
