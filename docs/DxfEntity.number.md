# DxfEntity.number

Get the number of a group code of a DXF entity.

```rust
pub fn DxfEntity.number(e: DxfEntity, code: str) -> f64 fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `e` | [`DxfEntity`](types.md#dxfentity) | The entity. |
| `code` | `str` | The group code, for example `"40"` for the radius of a circle. |

## Result

The number of the first pair with this code.

## Kernels

You can use this function without a kernel.

## Errors

| Error | Cause |
| --- | --- |
| `dxf: POINT has no group code 40` | The entity does not have this code. The text tells the type of the entity and the code. |
| `dxf: 'abc' is not a number` | The value is not a number. |

## Example

```rust
let e = badbloodcad.DxfEntity { kind: "CIRCLE", codes: [("10", "4.5"), ("20", "2.0"), ("40", "1.5")] }
let radius = e.number("40")?
```

## See also

- [`DxfEntity.numbers`](DxfEntity.numbers.md): Get all the numbers of a group code of a DXF entity.
- [`DxfEntity.point`](DxfEntity.point.md): Get a point from two group codes of a DXF entity.
- [`DxfEntity.get`](DxfEntity.get.md): Get the text of a group code of a DXF entity.

[All functions](README.md)
