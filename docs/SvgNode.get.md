# SvgNode.get

Get an attribute of an SVG element.

```rust
pub fn SvgNode.get(e: SvgNode, name: str) -> str
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `e` | [`SvgNode`](types.md#svgnode) | The element. |
| `name` | `str` | The name of the attribute, without a prefix: `href` for `xlink:href`. |

## Result

The value. It is empty if the element does not have the attribute.

## Kernels

You can use this function without a kernel.

## Errors

This function has no errors.

## Example

```rust
let e = badbloodcad.SvgNode { name: "path", attributes: [("id", "hole"), ("d", "M 0 0 L 5 0 L 5 5 Z")] }
let id = e.get("id")
```

## See also

- [`SvgNode.with_id`](SvgNode.with_id.md): Find an SVG element by its `id`.
- [`SvgNode.is_hidden`](SvgNode.is_hidden.md): Find if an SVG element is hidden.

[All functions](README.md)
