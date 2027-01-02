# DxfEntity.point

Get a point from two group codes of a DXF entity.

```rust
pub fn DxfEntity.point(e: DxfEntity, x: str, y: str) -> (f64, f64) fails { Error }
```

## Parameters

| Name | Type | Description |
| --- | --- | --- |
| `e` | [`DxfEntity`](types.md#dxfentity) | The entity. |
| `x` | `str` | The group code of the x value, for example `"10"`. |
| `y` | `str` | The group code of the y value, for example `"20"`. |

## Result

The point (x, y), in the unit of the file.

## Kernels

You can use this function without a kernel.

## Errors

| Error | Cause |
| --- | --- |
| `dxf: POINT has no group code 11` | The entity does not have one of the codes. The text tells the type of the entity and the code. |
| `dxf: 'abc' is not a number` | A value is not a number. |

## Example

```rust
let e = badbloodcad.DxfEntity { kind: "LINE", codes: [("10", "0"), ("20", "0"), ("11", "4"), ("21", "3")] }
let start = e.point("10", "20")?
let end = e.point("11", "21")?
```

## See also

- [`DxfEntity.number`](DxfEntity.number.md): Get the number of a group code of a DXF entity.
- [`dxf_with`](dxf_with.md): Make a flat shape from a DXF file, with your own function for the entities that `dxf` does not read.

[All functions](README.md)
