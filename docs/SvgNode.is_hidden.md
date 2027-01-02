# SvgNode.is_hidden

Find if an SVG element is hidden.

```rust
pub fn SvgNode.is_hidden(e: SvgNode) -> bool
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `e` | [`SvgNode`](types.md#svgnode) | The element. |

## Result

True if the attribute `display` is `none`, or if the attribute `style` has `display:none`.

## Kernels

You can use this function without a kernel.

## Errors

This function has no errors.

## Example

```rust
let e = badbloodcad.SvgNode { name: "g", attributes: [("style", "fill:red; display: none")] }
let is_hidden = e.is_hidden()
```

## See also

- [`SvgNode.get`](SvgNode.get.md): Get an attribute of an SVG element.
- [`svg_polygons`](svg_polygons.md): Read the outlines of an SVG file as points.

[All functions](README.md)
