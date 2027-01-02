# DxfEntity.is_closed

Find if a DXF entity is a closed curve.

```rust
pub fn DxfEntity.is_closed(e: DxfEntity) -> bool
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `e` | [`DxfEntity`](types.md#dxfentity) | The entity. |

## Result

True if bit 0 of the group code 70 is 1.

## Kernels

You can use this function without a kernel.

## Errors

This function has no errors.

## Example

```rust
let e = badbloodcad.DxfEntity { kind: "LWPOLYLINE", codes: [("70", "1")] }
let is_closed = e.is_closed()
```

## See also

- [`DxfEntity.get`](DxfEntity.get.md): Get the text of a group code of a DXF entity.
- [`DxfEntity.spline`](DxfEntity.spline.md): Get the curve of a SPLINE entity.

[All functions](README.md)
