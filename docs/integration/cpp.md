# C++ 接入

[文档中心](../README.md) · [原生项目构建](../development/building.md)

## 本页目录

- [链接 PostAnvil](#链接-postanvil)
- [创建并执行规则](#创建并执行规则)
- [实例身份和类别成员](#实例身份和类别成员)
- [错误处理](#错误处理)

## 链接 PostAnvil

源码树内直接链接：

```cmake
add_subdirectory(path/to/PostAnvil)
target_link_libraries(my_app PRIVATE PostAnvil::static)
```

使用发布预设编译并安装：

```bash
cmake --preset ninja-release
cmake --build --preset ninja-release-install
```

其中 `ninja-release-install` 会自动安装到 `out/install/release`。图形界面中选择
`Ninja Release - 编译并安装`，然后执行“生成 → 全部生成”具有相同效果。

```cmake
find_package(PostAnvil CONFIG REQUIRED)
target_link_libraries(my_app PRIVATE PostAnvil::static) # 或 PostAnvil::shared
```

最小 C++ 代码：

```cpp
#include <PostAnvil.h>

postanvil::Compiler compiler;
auto program = compiler.compile(source);
postanvil::Scene result = program.evaluate(input_scene);
```


## 创建并执行规则

公开 C++ API 使用 `PostAnvil.h` 作为统一包含头。ANTLR、Listener 和内部算子管道均不属于
公共接口，使用者无需包含 ANTLR 头文件或直接链接独立的 ANTLR Runtime。

```cpp
#include <PostAnvil.h>

using namespace postanvil;

std::string source = R"(
    IMPORT NUM min_conf
    RULE FILTER "person" {
        self.conf > min_conf
    }
    EXPORT "person".count AS kept
)";

Compiler compiler;
Program program = compiler.compile(source);

Scene scene(Image{640, 480});
const auto first = scene.inst_add(Instance(10, 20, 80, 120, 0.90));
const auto second = scene.inst_add(Instance(30, 40, 60, 100, 0.40));
// inst_add 会自动将两个稳定 ID 加入内置 ALL_INST 类别。
scene.cls_add_inst("person", first.id);
scene.cls_add_inst("person", second.id);
scene.io_import("MIN_CONF", Val(0.60));

Scene result = program.evaluate(scene);
double kept = result.io_export("kept").as_num();
```

## 实例身份和类别成员

C++ 可向 Scene 添加实例，再导入、导出轻量 `INST` 句柄：

```cpp
InstanceHandle anchor = scene.inst_add(Instance(10, 20, 80, 120, 0.75));
scene.cls_add_inst("anchor", anchor.id);
scene.io_import("ANCHOR", Val(anchor));

Val selected = result.io_export("selected_anchor");
InstId id = selected.as_inst().id;
double confidence = result.inst_at(id).conf();
```

同一 ID 可以同时存在于多个类别中，但始终指向 Scene 中的同一个 `Instance`。类别操作只
改变成员关系，不会隐式复制检测框。

`InstanceHandle` 相等要求 Scene 谱系、创建标识和 `id` 均相同；`cls_name` 只是访问上下文，
不参与相等。独立构造的 Scene 即使有相同 id，句柄也不可互换，跨谱系读写或加入类别会抛出
`PARuntimeError`。Scene 深拷贝和 `Program::evaluate` 的输入/结果副本共享同一谱系。
宿主直接聚合构造且未带归属令牌的句柄按当前 Scene 解释，属于兼容性的低级用法。

`Scene::ALL_INST_CLASS` 是公开的内置类别名常量。`inst_add()` 会自动追加新 ID；
`cls_insts(Scene::ALL_INST_CLASS)` 可读取该类别当前视图。`cls_names()` 只枚举普通类别，
不包含 `ALL_INST`，因此宿主将类别写回模型结果时不会误把内置类别当成业务标签。

Scene 的公开方法按职责统一使用 `img_*`、`cls_*` 和 `inst_*` 前缀。图像信息通过
`img_info()` / `img_set()` 访问；类别关系通过 `cls_add_inst()`、`cls_set_insts()`、
`cls_insts()` 维护；实例实体通过 `inst_add()`、`inst_at()`、`inst_handle()` 维护。

## 错误处理

- `compile()` 在词法、语法或静态检查失败时抛出 `PACompileError`；通过
  `error.kind()` 可区分 `Syntax`、`Semantic` 和 `Internal`。
- `evaluate()` 在缺少导入值、类型不匹配、类别/属性不存在等情况下抛出
  `PARuntimeError`。
- 类别名以及实例、类别、图像属性名在 C++ 核心 API 中不区分大小写，并统一规范化为大写；`io_import` / `io_export` 的宿主名称仍按原拼写匹配，注入变量时建议直接使用大写键。
- `Program` 只支持移动，不支持复制；应在需要重复处理多个场景时复用同一已编译程序。

## 逐帧执行

0.9 更改了句柄与程序内部布局，升级时请使用配套的头文件和库重新编译。
每路视频只创建一次 `auto camera = program.session("front");`，逐帧调用
`auto result = camera.step(input, frame_id, timestamp_us);`。会话持有编译结果，允许原程序先销毁。
调用 `camera.reset();` 可以开始一段新视频。时间和重试规则见[跨帧确认](../dsl/algorithms.md)。

---

[文档中心](../README.md) · 下一篇：[Python 接入](python.md)
