# SvgNode.with_id

Find an SVG element by its `id`.

```rust
pub fn SvgNode.with_id(e: SvgNode, id: str) -> Option<SvgNode>
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `e` | [`SvgNode`](types.md#svgnode) | The element. |
| `id` | `str` | The `id` to find. |

## Result

The first element with this `id`, in the element or below it. If there is no such element, the result is `.None`.

## Kernels

You can use this function without a kernel.

## Errors

This function has no errors.

## Example

```rust
let leaf = badbloodcad.SvgNode { name: "path", attributes: [("id", "leaf")] }
let root = badbloodcad.SvgNode { name: "svg", children: [badbloodcad.SvgNode { name: "g", children: [leaf] }] }
if root.with_id("leaf") is .Some(found) {
    let name = found.name.clone()
}
```

## See also

- [`SvgNode.get`](SvgNode.get.md): Get an attribute of an SVG element.
- [`svg_polygons`](svg_polygons.md): Read the outlines of an SVG file as points.

[All functions](README.md)
