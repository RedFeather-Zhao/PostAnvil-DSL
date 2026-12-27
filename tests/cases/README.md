# PostAnvil 语义用例

`tests/cases/**/*.pa` 中的每个文件都是一个独立的 DSL 语义用例。脚本本身同时也是
合法 PostAnvil 源文件；测试所需场景和断言写在 `# @...` 注释元数据中，由
`tests/ScriptTestRunner.cpp` 解析。`tests/CMakeLists.txt` 会递归发现这些文件，
并为每个文件注册一条独立的 CTest。

直接验证 C++ 宿主 API、无法用 DSL 场景表达的单测放在 `tests/unit/*.cpp`，同样
保持一个文件一个 `PA_TEST`。

## 运行

```powershell
ctest --preset vs2026-debug -L semantic --output-on-failure
ctest --preset vs2026-debug -R postanvil.case.filter.basic_confidence --output-on-failure
.\out\build\vs2026-x64\tests\Debug\postanvil_tests.exe --case filter/basic_confidence.pa
.\out\build\vs2026-x64\tests\Debug\postanvil_tests.exe --semantic
.\out\build\vs2026-x64\tests\Debug\postanvil_tests.exe --unit
```

不带参数运行 `postanvil_tests.exe` 时，会先跑 C++ 宿主 API 单元测试，再跑所有语义
用例。`--list-cases` 列出所有脚本。每个语义用例都可以通过 `--case` 单独复现。

## 元数据格式

元数据只识别行首（忽略前导空格后）以 `# @` 开头且指令名紧跟 `@` 的注释。其余
`#` 和 `//` 行都是普通 DSL 注释。带空格的字符串参数使用双引号；反斜杠转义支持
`\"`、`\\`、`\n`、`\r`、`\t`。

元数据可以写在文件任意位置，建议放在文件开头。注意元数据行仍属于 DSL 源码并计入
物理行号；需要断言 `compile_line` 的用例通常把元数据放在源码之后，保证被测脚本从
第 1 行开始。

| 指令 | 含义 |
|---|---|
| `# @description ...` | 可选的自由说明，不参与解析 |
| `# @image W H [path]` | 设置图像信息；未写时默认为 `200 x 200` |
| `# @instance CLASS X Y W H CONF` | 按顺序添加实例，并建立普通类别关系；`CLASS` 写 `-` 表示不加入普通类别的孤儿实例。实例 ID 从 1 递增 |
| `# @add_to CLASS ID` | 把已存在的实例 ID 追加到另一个类别；可用于构造跨类别共享身份 |
| `# @import TYPE NAME VALUE` | 在执行前注入宿主变量。`TYPE` 是宿主实际值类型，为 `NUM/STR/BOOL/INST`；可以故意与脚本的 `IMPORT` 声明不一致来测试类型不匹配。`INST` 的值写 `#实例ID`。名称不区分大小写 |
| `# @expect ...` | 执行后的断言；可以使用多条 |

### 输出断言

| 断言 | 检查内容 |
|---|---|
| `count CLASS N` | 类别的实例数量 |
| `inst_count N` | Scene 的真实实例总数，不含 dummy 和 0 ID |
| `class_exists CLASS true\|false` | 类别是否存在 |
| `ids CLASS [ID ...]` | 类别中有序、去重的实例 ID 列表；不写 ID 表示空列表 |
| `class_num CLASS PROP VALUE [TOL]` | 类别属性为数值，默认容差 `1e-9` |
| `class_bool CLASS PROP true\|false` | 类别属性为布尔值 |
| `class_str CLASS PROP VALUE` | 类别属性为字符串 |
| `inst_num CLASS INDEX PROP VALUE [TOL]` | 类别中第 `INDEX` 个实例（1 基）的动态属性为数值 |
| `inst_bool CLASS INDEX PROP true\|false` | 同上，布尔值 |
| `inst_str CLASS INDEX PROP VALUE` | 同上，字符串 |
| `by_id_num ID PROP VALUE [TOL]` | 按稳定 ID 读取实例动态属性为数值 |
| `by_id_bool ID PROP true\|false` | 同上，布尔值 |
| `by_id_str ID PROP VALUE` | 同上，字符串 |
| `export_num NAME VALUE [TOL]` | 导出的数值 |
| `export_bool NAME true\|false` | 导出的布尔值 |
| `export_str NAME VALUE` | 导出的字符串 |
| `export_inst NAME ID` | 导出的实例句柄 ID |
| `no_export NAME` | 导出项不存在 |
| `no_import NAME` | 执行后的宿主变量表中没有该名称 |
| `same_instance CLASS1 INDEX1 CLASS2 INDEX2` | 两个类别位置指向同一个 Scene 实例对象 |

属性名和 `export` 名称区分大小写：动态属性名在 metadata 中使用大写；`EXPORT ... AS`
的名字必须原样匹配。`CLASS` 的查找遵循 Scene API 的大小写不敏感规则。

### 失败路径断言

一个文件不能同时期待编译失败和运行失败。

| 断言 | 检查内容 |
|---|---|
| `compile_error syntax\|semantic\|internal [TEXT]` | `compile()` 必须抛出对应类别的 `PACompileError`；可选 `TEXT` 必须出现在完整诊断中 |
| `compile_line N` / `compile_column N` | 首条诊断的行号 / 列号 |
| `compile_source_line TEXT` | 诊断携带的源码行文本 |
| `compile_hint_contains TEXT` | 修复提示包含文本 |
| `compile_message_contains TEXT` | 结构化 `message()` 包含文本 |
| `compile_what_contains TEXT` | 完整 `what()` 包含文本 |
| `compile_what_not_contains TEXT` | 完整 `what()` 不包含文本 |
| `compile_raw_nonempty` | `raw_message()` 非空 |
| `compile_has_source_line true\|false` | 是否携带源码行 |
| `runtime_error [TEXT]` | `evaluate()` 必须抛出 `PARuntimeError`；可选 `TEXT` 必须出现在完整错误文本中 |
| `runtime_what_contains TEXT` | 额外检查运行时错误文本 |

## 编写约定

- 一个文件只测试一个清晰主题；成功路径和失败路径分开，避免一个断言失败掩盖后续问题。
- 测试 DSL 的公开行为，不依赖内部实现细节。边界值、错误类型、顺序和实例身份都显式断言。
- 检查流程中间状态时，优先在 DSL 中 `EXPORT` 该时点的值，而不是在 C++ 中复制一套逻辑。
- 失败路径尽量断言错误类别和关键片段，避免只断言“抛了异常”。
- 新增 `.pa` 文件后重新运行 CMake 或使用带 `CONFIGURE_DEPENDS` 的构建，CMake 会自动
  注册新的 CTest，无需手改列表。
