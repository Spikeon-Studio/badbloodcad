# DxfEntity.numbers

Get all the numbers of a group code of a DXF entity.

```rust
pub fn DxfEntity.numbers(e: DxfEntity, code: str) -> Vec<f64> fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `e` | [`DxfEntity`](types.md#dxfentity) | The entity. |
| `code` | `str` | The group code, for example `"10"` for the x values of an LWPOLYLINE. |

## Result

The numbers, in the sequence of the file. The list is empty if the entity does not have this code.

## Kernels

You can use this function without a kernel.

## Errors

| Error | Cause |
| --- | --- |
| `dxf: 'abc' is not a number` | A value is not a number. |

## Example

```rust
let e = badbloodcad.DxfEntity { kind: "LWPOLYLINE", codes: [("10", "0"), ("20", "0"), ("10", "5"), ("20", "0")] }
let xs = e.numbers("10")?
```

## See also

- [`DxfEntity.number`](DxfEntity.number.md): Get the number of a group code of a DXF entity.
- [`DxfEntity.point`](DxfEntity.point.md): Get a point from two group codes of a DXF entity.

[All functions](README.md)
