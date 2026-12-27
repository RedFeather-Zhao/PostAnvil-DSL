# PostAnvil

**让模型找目标，用几行规则决定最后显示什么。** PostAnvil 可以处理目标检测框和实例分割轮廓。
把规则写进 `.pa` 文件，调整去重、合并和视频筛选方式时，无需重新训练模型。

## 0.9 开发版能帮你做什么

| 遇到的情况 | 可以怎么做 | 可运行的规则 |
|---|---|---|
| 两个人的框重叠，轮廓却分得很开 | 用 YOLO-seg 的实际像素判断重叠，减少误删 | [按轮廓去重](examples/mask_nms.pa) |
| 同一目标附近挤着几个候选框 | 先降低重复框的分数，再选下一个最可信的框 | [Soft-NMS](examples/soft_nms.pa) |
| 想把多次检测合成一个更有代表性的框 | 让高分框对位置的影响更大，原框可以保留或替换 | [合并检测框](examples/fuse_boxes.pa) |
| 视频中偶尔闪过误检 | 同一跟踪编号在最近三帧里出现两次才显示 | [跨帧确认](examples/stable_tracks.pa) |

安装[从本分支构建的 Python 包](docs/development/python-package.md)后，在仓库根目录运行
`python examples/demo.py`。无需下载模型，即可看到同一组框如何从三个变成两个或一个，
以及目标漏检一帧后的显示结果。详见[示例讲解](docs/dsl/algorithms.md)。

![PostAnvil 技术流程](docs/assets/postanvil-technical-flow.png)

## 项目特点

- **模型与规则分离**：调整业务判断不需要重新训练模型或修改宿主程序。
- **统一实例身份**：每个目标只有一个稳定 ID，同一实例可以属于多个类别而不会被复制。
- **规则先编译再执行**：规则错误会在处理数据前报告，编译结果可以重复用于多个场景。
- **一套核心多端复用**：C++20 核心同时服务 C++、Python 和 Android。
- **面向视觉后处理**：直接提供类别、检测框、置信度、空间关系和排序等常用能力。

## 快速导航

| 我想做什么 | 从这里开始 |
|---|---|
| 了解项目和文档结构 | [文档中心](docs/README.md) |
| 第一次编写 PostAnvil 规则 | [DSL 快速开始](docs/dsl/README.md) |
| 查找规则、类型和内置函数 | [DSL 参考手册](docs/dsl/reference.md) |
| 在 C++ 项目中使用 | [C++ 接入](docs/integration/cpp.md) |
| 在 Python 中使用 | [Python 接入](docs/integration/python.md) |
| 接入 Ultralytics YOLO | [Python 接入：Ultralytics YOLO](docs/integration/python.md#ultralytics-yolo-集成) |
| 在 Android 中使用 | [Android 接入](docs/integration/android.md) |
| 编译项目或生成原生包 | [原生项目构建](docs/development/building.md) |
| 构建和发布 Python wheel | [Python 包构建与发布](docs/development/python-package.md) |
| 了解实例 ID 与类别设计 | [实例身份与类别成员设计](docs/design/instance-identity.md) |
| 查看后续优化计划 | [开发路线图](docs/development/roadmap.md) |

## 最小示例

下面的规则只保留 `person` 类别中置信度不低于 `0.5` 的实例：

```postanvil
RULE FILTER "person" {
	self.conf >= 0.5
}
```

Python 中可以这样执行：

```python
import postanvil

program = postanvil.compile('''
RULE FILTER "person" {
    self.conf >= 0.5
}
''')

scene = postanvil.Scene(postanvil.Image(640, 480))
first = scene.inst_add(postanvil.Instance(10, 20, 80, 120, 0.90))
second = scene.inst_add(postanvil.Instance(30, 40, 60, 100, 0.40))
scene.cls_add_inst("person", first)
scene.cls_add_inst("person", second)

result = program.evaluate(scene)
assert result.cls_inst_count("PERSON") == 1
```

完整语法和执行顺序请继续阅读 [DSL 快速开始](docs/dsl/README.md)。

## 使用方式

PostAnvil 提供三种公开接入方式：

- **C++**：通过 `PostAnvil::static` 或 `PostAnvil::shared` 链接核心库；
- **Python**：安装 wheel 后使用 `postanvil`，Ultralytics 为可选依赖；
- **Android**：可以直接使用 `.a/.so + include`，也可以通过 JNI 从 Java/Kotlin 调用。

构建方式、依赖和平台差异不在本页，请进入对应分册：

- [原生项目构建](docs/development/building.md)
- [Python 包构建与发布](docs/development/python-package.md)
- [Android 接入与双 ABI 构建](docs/integration/android.md)

## 当前状态

当前分支为 **0.9.0 开发版**。参阅 [有序选择和实例分割](docs/dsl/selection.md)。
0.9.0 正式发布后，同一 0.9.x 系列保持语法兼容。公开行为以
发布版本的文档、公开头文件、Python 绑定和测试结果为准。

## 完整文档

所有文档均由 [文档中心](docs/README.md) 统一组织。每个分册顶部和底部都提供返回入口
及相邻文档链接，适合按顺序阅读，也可以按具体任务直接跳转。

## 作者注

起因是我在实际YOLO项目中在 python 环境下实现了一套后处理流程，但后来面临后处理逻辑迁移和频繁更改的问题，
于是逐步构思将其抽象为一个独立的规则引擎，希望对业务逻辑的实现和维护有所帮助。

当前项目为个人初学者开发，部分设计和实现可能不够严谨且缺乏经验，欢迎提出意见和建议。

