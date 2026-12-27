# Python 接入

[文档中心](../README.md) · [Python 包构建与发布](../development/python-package.md)

## 本页目录

- [基本用法](#基本用法)
- [实例句柄与类别成员](#实例句柄与类别成员)
- [结构化编译错误](#结构化编译错误)
- [Ultralytics YOLO 集成](#ultralytics-yolo-集成)

## 基本用法

安装与当前 Python 版本和平台匹配的 wheel 后，可以直接导入 `postanvil`。Python 绑定提供
`Compiler`、`Program`、`Image`、`Instance`、`InstanceHandle`、`Scene` 以及对应的异常类型。

```python
import postanvil

source = '''
IMPORT NUM min_conf
RULE FILTER "person" {
    self.conf > min_conf
}
EXPORT "person".count AS kept
'''

program = postanvil.Compiler().compile(source)
scene = postanvil.Scene(postanvil.Image(640, 480))
first = scene.inst_add(postanvil.Instance(10, 20, 80, 120, 0.90))
second = scene.inst_add(postanvil.Instance(30, 40, 60, 100, 0.40))
scene.cls_add_inst("person", first)
scene.cls_add_inst("person", second)
scene.io_import("MIN_CONF", 0.60)

result = program.evaluate(scene)
assert result.cls_inst_count("PERSON") == 1
assert result.io_export("kept") == 1.0
```

也可以使用模块级便捷函数：

```python
program = postanvil.compile(source)
```

`postanvil.__version__` 返回原生模块版本。发布包的元数据版本与原生模块版本应保持一致。

## 实例句柄与类别成员

`Scene.inst_add()` 创建 Scene 内实例并返回不带类别上下文的 `InstanceHandle`；
`Scene.cls_add_inst()` 单独建立类别成员关系。句柄的 `id` 在该 Scene 内稳定；
`cls_name` 是访问时的类别上下文，不是 `Instance` 的字段。

```python
scene = postanvil.Scene(postanvil.Image(640, 480))
person = scene.inst_add(postanvil.Instance(10, 20, 80, 120, 0.90))
scene.cls_add_inst("person", person)
scene.cls_add_inst("foreground", person)

assert person.id == 1
assert person.cls_name is None
assert scene.cls_insts("PERSON") == [1]
assert scene.cls_insts("FOREGROUND") == [1]
assert scene.inst_count == 1
assert postanvil.ALL_INST == "ALL_INST"
assert scene.all_inst_count == 1
assert scene.all_inst_ids() == [1]
assert scene.all_inst_handles()[0].cls_name == "ALL_INST"
assert "ALL_INST" not in scene.cls_names()
```

`cls_add_inst(cls_name, handle)` 是幂等操作；`cls_set_insts(cls_name, ids)` 用给定 ID
列表整体替换类别成员。`cls_insts()` 返回 ID 列表；`cls_instances()` 返回实例引用；
`cls_handles()` 返回带类别上下文的句柄。`inst_handle()` 的句柄无类别上下文，
`cls_inst_at()` 的 `index` 从 1 开始。

用 `scene.cls_set_prop("person", "quality", 0.8)` 写入类别属性，再用
`scene.cls_prop("PERSON", "QUALITY")` 读取。写入时自动创建不存在的类别。
`count` 由运行时维护，写入会抛出 `PARuntimeError`。

`Scene.inst_add()` 还会自动维护内置 `ALL_INST` 类别。Python 可通过
`postanvil.ALL_INST`、`all_inst_count`、`all_inst_ids()`、`all_instances()` 和
`all_inst_handles()` 显式访问该类别。`cls_names()` 故意不返回 `ALL_INST`，
避免将内置类别误当为模型的普通标签。

Python 的 `io_import()` 接受 `bool`、数字、字符串和 `InstanceHandle`；DSL 导出
`INST` 时，`io_export()` 也返回 `InstanceHandle`。句柄只能在其所属 Scene 谱系中使用；
独立 Scene 中同 id 的句柄并不相等，跨 Scene 读写属性或加入类别会抛出 `PARuntimeError`。
句柄的 `==` 比较 Scene 归属、创建标识和 id，忽略 `cls_name`；句柄可哈希，与 `None`、数字等其它
Python 类型比较时为 `False`。同一 Scene 的深拷贝或求值副本共享归属。

## 结构化编译错误

`PACompileError` 的 `str(error)` 是面向人的完整诊断。如需构建 CLI、编辑器插件或
自定义界面，可以直接读取结构化属性：

```python
try:
    postanvil.compile(source)
except postanvil.PACompileError as error:
    assert error.kind in (
        postanvil.CompileErrorKind.SYNTAX,
        postanvil.CompileErrorKind.SEMANTIC,
        postanvil.CompileErrorKind.INTERNAL,
    )
    print(error.message)
    print(error.line, error.column)       # 未知时为 -1
    print(error.source_line or "")
    print(error.hint or "")
    print(error.raw_message)              # 仅建议用于诊断工具
```

## Ultralytics YOLO 集成

Ultralytics 是可选依赖；不使用 YOLO 集成时无需安装。需要集成时执行：

```bash
python -m pip install "postanvil[ultralytics]"
```

`from_ultralytics()` 将单个轴对齐目标检测 `Results` 转成 `Scene`；
`update_ultralytics()` 将处理后的 `Scene` 写回原结果；`apply_ultralytics()` 组合这两个
步骤。规则应在推理循环外编译一次：

```python
from ultralytics import YOLO
import postanvil

model = YOLO("model.pt")
program = postanvil.compile('''
IMPORT NUM min_conf
RULE FILTER @ALL_CLASS {
    self.conf >= min_conf
}
''')

for detection in model("image.jpg"):
    postanvil.apply_ultralytics(
        program,
        detection,
        imports={"MIN_CONF": 0.5},
    )
    detection.save(filename="filtered.jpg")
```

坐标转换读取 Ultralytics 的 `[x1, y1, x2, y2]`，并转换成 PostAnvil 的左上角坐标、
宽和高。跟踪结果的 track ID 保存在 `YOLO_TRACK_ID` 动态属性中。PostAnvil 自身的
稳定 `id` 与 YOLO track ID 含义不同，不应混用。

Ultralytics 类别名不得为保留名 `ALL_INST`；适配器会明确拒绝这种输入，
防止模型标签与内置类别冲突。写回 YOLO 时仅枚举普通类别，不会输出 `ALL_INST`。

适配器支持轴对齐检测框和[实例分割](../dsl/selection.md)。分割推理请显式传入 `retina_masks=True`。
姿态、OBB、分类、语义掩码和
深度结果包含与框逐项关联的额外数据，单独更新框会造成不同步，因此会被明确拒绝。
动态属性、类别属性和导出值只保留在 `Scene`。新类别默认不写入 YOLO 名称表；确需新增
类别时传入 `allow_new_classes=True`。一个 PostAnvil 实例可以属于多个类别，但 YOLO 单个
检测框只有一个类别字段。写回时优先使用实例仍然所属的原始标签类别；若该成员关系已被
移除，则实例必须只剩一个候选类别，否则适配器会报告歧义而不会静默复制检测框。

## 在视频里确认同一目标

用已有跟踪器的结果逐帧执行[跨帧确认](../dsl/algorithms.md)。在仓库根目录运行时，
`tracked_frames` 应按时间顺序给出微秒时间戳和含跟踪编号的 Ultralytics Results 对象。

```python
from pathlib import Path
import postanvil

source = Path("examples/stable_tracks.pa").read_text(encoding="utf-8")
camera = postanvil.compile(source).session("front")
for i, (timestamp_us, result) in enumerate(tracked_frames):
    scene = postanvil.from_ultralytics(result)
    output = camera.step(scene, i, timestamp_us)
    postanvil.update_ultralytics(result, output, classes=["person"])
```

`update_ultralytics` 和 `apply_ultralytics` 的 `classes` 可指定写回的普通类别。
例如只写回 `person` 会排除用于复核的中间类别，也会移除其他未列出的类别。
省略时考虑所有普通类别。每路视频使用独立的会话，切换视频时可调用 `camera.reset()`。

---

上一篇：[C++ 接入](cpp.md) · 下一篇：[Android 接入](android.md)
