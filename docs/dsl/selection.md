# 有序选择与实例分割

[文档中心](../README.md) · [控制流](control-flow.md) · [Python 接入](../integration/python.md)

0.9.0 开发版新增了 `SELECT`、`BREAK`、`CONTINUE` 等[关键字](diagnostics.md#关键字)。迁移旧脚本时请重命名同名标识符。
`INST` 可以带一张只读二值掩码，原有 `self.area`、`_IOU` 等仍按检测框计算。

## 贪心 NMS

[检测框 NMS](../../examples/box_nms.pa) 和 [掩码 NMS](../../examples/mask_nms.pa) 都按类别独立执行。
例如三个候选按置信度降序为 A、B、C。若只有相邻两对超过阈值，B 被 A 抑制，C 仍应保留。

```postanvil
RULE SORT "person" {
    self.conf DESC
    self.id ASC
}
RULE SELECT "person" AS candidate {
    FOR prev IN @KEPT {
        IF _IOU(candidate, prev) > 0.5 { RETURN FALSE }
    }
    RETURN TRUE
}
```

- `SELECT` 支持单类别、逗号列表、`ALL_INST` 和 `@ALL_CLASS`。每个类别从空的已选集合开始。
- 候选按输入顺序访问，外层 `self` 与候选别名指向同一实例。`FOR` 中 `self` 指向循环项，外层别名仍可用。
- `@KEPT` 仅能在 `SELECT` 内作为 `FOR` 来源，按保留顺序遍历此前通过选择的成员。它不创建场景类别，也不写临时实例属性。
- 当前类别完成后一次性替换其成员。期间 `index`、`count` 及普通类别遍历仍基于进入该类别时的顺序。空类别不执行，其他类别及实例表保持不变。
- 每条执行路径都需显式 `RETURN` 一个 `BOOL`。已知类型错误在编译时报错，未返回或动态类型错误在运行时报错。阈值比较沿用普通数值比较容差。
- 省略 `BY` 时按固定顺序选择。需要每轮重排分数时，见 [Soft-NMS](algorithms.md)。

## Mask 数据约定

掩码采用原图坐标，左上角为原点，按行排列，每个输入字节只能是 0 或 1。
宿主在构造时将数据复制为紧凑位图，求值副本共享只读内容。替换或清除掩码只改变当前场景。
已有掩码时禁止改变图像尺寸。修改检测框不会缩放或裁剪掩码。

| 只读属性 | 含义 |
|---|---|
| `has_mask` | 是否有掩码，类型为 BOOL |
| `mask_area`、`mask_arean` | 前景像素数及其占图像面积的比例 |
| `mask_cx`、`mask_cy` | 前景像素中心的均值，像素中心为 (x + 0.5, y + 0.5) |
| `mask_fill` | 前景面积除以检测框面积，框面积非正时为 0，框缩小时可能超过 1 |

`_MASK_INTER_AREA(a,b)` 求交集像素数。`_MASK_IOU`、`_MASK_IOF`、`_MASK_IOS` 的分母分别为并集、a、b 的面积。
`_MASK_OVERLAPS(a,b)` 判断交集非空。`_MASK_CONTAINS(a,b)` 判断 a 的前景是否为 b 的子集，空集也成立。
`_MASK_AT(a,x,y)` 在图内向下取整读取像素，图外返回 FALSE。

缺失掩码时访问几何数据会报错，可先判断 `has_mask`。空掩码是真实存在的全零位图，面积、质心与零分母比值均为 0。
几何运算使用 CPU，每次两两求交会扫描整张压缩位图。

## 宿主接入

```cpp
postanvil::Scene scene(postanvil::Image{2, 2});
auto h = scene.inst_add(postanvil::Instance(0, 0, 2, 2, 0.9));
std::vector<std::uint8_t> pixels{1, 0, 1, 0};
scene.inst_set_mask(h, postanvil::Mask(2, 2, pixels));
auto area = scene.inst_from_handle(h).mask().area();
scene.inst_clear_mask(h);
```

Python 对应接口为 `scene.inst_set_mask(handle, width, height, data)`、`instance.has_mask`、
`instance.mask_bytes()` 和 `scene.inst_clear_mask(handle)`，其中 `data` 为 `bytes`。

```python
from pathlib import Path
from ultralytics import YOLO
import postanvil

model = YOLO("model-seg.pt")
program = postanvil.compile(Path("examples/mask_nms.pa").read_text(encoding="utf-8"))
for result in model("image.jpg", retina_masks=True):
    postanvil.apply_ultralytics(program, result, imports={"threshold": 0.5})
    result.save(filename="filtered.jpg")
```

适配器处理模型已返回的候选，无法恢复上游已抑制的实例。要求掩码为 `(N, H, W)`，与框数和原图尺寸一致。
写回时按同一实例顺序构建框、跟踪 ID 和掩码，保留原张量的设备及类型。首版需要将掩码传到 CPU，
不自动推断 letterbox 填充。Android Java 接口暂不提供掩码输入。
