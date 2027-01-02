# DxfEntity.get

Get the text of a group code of a DXF entity.

```rust
pub fn DxfEntity.get(e: DxfEntity, code: str) -> Option<str>
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `e` | [`DxfEntity`](types.md#dxfentity) | The entity. |
| `code` | `str` | The group code, for example `"8"` for the layer. |

## Result

The value of the first pair with this code, or `.None`.

## Kernels

You can use this function without a kernel.

## Errors

This function has no errors.

## Example

```rust
let e = badbloodcad.DxfEntity { kind: "POINT", codes: [("8", "holes"), ("10", "4.5"), ("20", "2.0")] }
let layer = e.get("8") ?? ""
```

## See also

- [`DxfEntity.number`](DxfEntity.number.md): Get the number of a group code of a DXF entity.
- [`DxfEntity.numbers`](DxfEntity.numbers.md): Get all the numbers of a group code of a DXF entity.
- [`dxf_with`](dxf_with.md): Make a flat shape from a DXF file, with your own function for the entities that `dxf` does not read.

[All functions](README.md)
