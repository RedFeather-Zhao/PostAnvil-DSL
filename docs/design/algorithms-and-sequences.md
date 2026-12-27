# 0.9 设计提案 · 动态选择、实例融合与跨帧计算

> 这是语法冻结前的原始设计记录。开发分支已实现动态选择、连通分组融合、每路视频的历史和标量状态。部分候选语法和性能优化仍在评估。可运行示例与实际限制见[算法手册](../dsl/algorithms.md)和[有序选择与实例分割](../dsl/selection.md)。

## 用同一组输入检验三个设计决定

假定三个框同类，y 均为 0，宽高均为 10。按置信度降序输入，阈值取 0.6。

| 框 | 左上角 x | 置信度 | 与 A 的 IoU | 与 B 的 IoU |
|---|---:|---:|---:|---:|
| A | 0 | 0.90 | 1 | 2/3 |
| B | 2 | 0.85 | 2/3 | 1 |
| C | 4 | 0.80 | 3/7 | 2/3 |

1. 线性 Soft-NMS 先取 A。B 降至 0.2833，C 保持 0.80。第二次必须取 C，B 再降至 0.0944。若最低分为 0.1，最后输出 A、C。一次排序无法决定第二名。
2. 按连通分量聚类，A 与 C 通过 B 连通，三个框合成一个。若每次与更新后的融合框匹配，A、B 的代表框 x 约为 0.9714，与 C 的 IoU 约为 0.535，C 会单独成簇。**如何分簇和如何合成实例是两个决定。**
3. 假设这是第 20 帧。第 21 帧中第一个框即使仍叫 A 且 id 仍为 1，也不能据此判断它是同一个目标。跨帧关联需要独立证据。

建议保留顶层规则管道。动态选择改变当前类别的处理顺序，融合改变实例和成员关系，序列处理改变信息可见的时间范围。三者复用有序快照、局部计算、经过校验的写入三步。脚本无需自行维护可失效的指针或无限循环。

## 1. 先解决两个会导致静默错误的问题

### 实例编号与身份分开

[Scene](../../include/postanvil/scene.hpp) 以实例表长度分配本地 ID，副本共享谱系令牌。[句柄](../../include/postanvil/type.hpp)比较谱系及 ID。当前开发版上，同一输入分别求值两次，两个输出各添加一个不同实例，得到的句柄相等。用第一个句柄读取第二个输出，读到了第二个新增实例的属性。融合会使这个问题频繁出现。

| 标识 | 有效范围 | 用途 |
|---|---|---|
| `InstId` | 一张 Scene 的表内 | 保留稠密下标、`self.id`、`_INST_ID` 和既有脚本 |
| 实例创建令牌 | 一次创建及其所有副本 | 区分同谱系不同分支新增的同号实例 |
| `FrameKey` | 会话的流、重置代次和帧序号 | 选择正确的历史快照，同一 Scene 重复提交仍算不同帧 |
| `TrackKey` | 流、跟踪器代次、目标 ID | 表达时间关联。缺失时不能退回到 `InstId` |

建议每次创建实例时生成新的不透明令牌，Scene 复制时共享既有令牌。可在谱系内用单调计数器分配 64 位序号，耗尽时报错，避免每个实例多一次独立堆分配。宿主复制一个 Instance 再调用 `inst_add` 也必须分配新令牌。令牌不作为 DSL 浮点数暴露。

- 新版绑定句柄比较和哈希均使用谱系、ID、创建序号，继续忽略类别上下文。解引用时还须比对目标槽位的创建序号。内部循环、属性、几何内置函数、IO、Python 哈希均走同一入口。
- 只有完全未绑定的手工句柄沿用按当前 Scene 解释的兼容逻辑。带谱系但缺少创建序号的句柄应拒绝。所有 C++ 宿主和绑定需重新编译，公开结构布局会变。
- 使用者仍可用原始输入句柄访问输出中的同一实例。分支 A 产生的新句柄在 B 中即使 ID 有效也报错。对外显示和排序仍用本地 ID，避免并发分配影响输出顺序。

### 变量按定义位置解析

[编译器](../../include/postanvil/compiler.hpp)能找到声明，运行时 [get_var 和 set_var](../../include/postanvil/operators.hpp)却会按名称搜索调用者的局部栈。以下是现有语法的回归用例。在当前开发版用一个 person 实例验证，结果为空。按照词法作用域应保留该实例。

```postanvil
NUM n = 7
RULE FUNC global_n() -> NUM { RETURN n }
RULE SELECT "person" AS c {
    NUM n = 42
    RETURN global_n() == 7
}
```

先用调用帧边界隔开局部变量，最终将变量访问编译成 `Global(slot)`、`Local(slot)`、`State(slot)`。普通函数只看定义位置可见的全局量和自己的参数、局部量。`self` 继续遵循现有当前实例语义。新规则的排序键、聚类判断和归约块禁止写全局变量，间接调用有写入效果的函数也应在编译期拒绝。现有函数定义先于调用且禁止递归，可以在编译函数时计算并传播读写效果。

### 将集合限制在可验证的作用域内

建议内部增加可遍历的数据视图，类型检查时区分下表的访问能力。普通 `FOR` 仍先接受 STR 类别名，另外支持这些特定来源。不要让每种视图都变成可以跨语言传递的 Val。

| 来源 | 循环项 | 允许的操作 | 生命周期 |
|---|---|---|---|
| 普通类别 | INST | 现有实例属性、几何计算 | 当前 Scene |
| `@KEPT` | INST | 读取已接受项，动态选择中可读最终分数 | 当前类别 |
| `@PENDING` | INST | 读取、对本项发出 RESCORE | 本轮 |
| `@MEMBERS` | INST | 读取簇成员，计算归约结果 | 当前簇 |
| `HISTORY(name, k)` | 按字段声明的只读记录 | 读取投影字段，复制标量 | 本次遍历 |

当前普通循环会将 `self` 切换到循环项。前三种特殊实例集合沿用该行为。遍历历史记录时保持外层当前实例，历史值只能用命名循环变量读取。编译期禁止将局部视图、历史记录、草稿或写入权限装入 `ANY` 逃逸。普通 INST 传给函数不附带 RESCORE 权限。这样同一个几何函数仍能同时用于筛选、动态选择和融合。

## 2. 动态选择：扩展 SELECT

保留当前固定顺序 `SELECT`。带 `BY` 的形式新增一张局部分数表和一个待选队列。下面是[线性 Soft-NMS](https://arxiv.org/abs/1704.04503)的提案写法。

```postanvil
RULE SELECT "person" AS best BY self.conf DESC WRITE conf {
    IF _SCORE(best) < 0.1 { RETURN FALSE }
    FOR other IN @PENDING {
        NUM overlap = _IOU(best, other)
        IF overlap > 0.6 {
            RESCORE other = _SCORE(other) * (1 - overlap)
        }
    }
    RETURN TRUE
}
```

把 `_IOU` 换成 `_MASK_IOU` 可按掩码计算重叠。高斯衰减可将循环体改为以下两行，要求 `sigma > 0`。

```postanvil
NUM overlap = _IOU(best, other)
RESCORE other = _SCORE(other) * _EXP(-(overlap * overlap) / sigma)
```

**建议冻结的执行顺序**

1. 对每个类别单独快照成员、属性和输入次序。用输入实例作为 `self` 求一次初始分数。只允许有限 NUM。`BY` 是初始化表达式，不在每轮重复执行。
2. 每轮按当前分数取最高或最低项并从待选中移除。排序使用精确数值，同分按输入顺序，沿用 SORT。脚本中的普通比较仍按语言容差。
3. `@PENDING` 按原输入顺序遍历剩余项，不含本轮候选。`@KEPT` 按已选顺序遍历。`_SCORE` 读取本轮开始时的分数，`other.conf` 始终读取输入置信度。只允许给当前待选循环项重新评分，重复写同一项时报错。
4. `RETURN TRUE` 接受候选并批量应用本轮评分。`RETURN FALSE` 丢弃候选及本轮评分，继续选取。被拒绝的实例不能再抑制其他实例。每轮至少消耗一项，最多执行 N 轮。无需 `WHILE`。
5. 最终仅保留被接受的成员，顺序为实际取出顺序。默认不改实例属性。`WRITE conf` 将接受时分数写回原实例，`WRITE soft_score` 则写到自定义数值属性。拒绝项不改分。写回 conf 要额外校验范围 [0, 1]。

**共享实例的取舍。** `conf` 属于实例，写入后其他类别也会看到变化。第一版只允许单一类别指定 `WRITE`，明确禁止 `@ALL_CLASS WRITE` 或多类别写回。多类别只筛选时各自独立。若业务确实需要同一实例在不同类别有不同分数，后续增加类别成员属性并定义导出优先级。不要依赖类别执行顺序覆盖同一置信度。

**实现。** 使用按槽位存放的 ID、分数、输入序号、状态和本轮修改记录。先线性选极值，最多 O(n²) 次访问和 O(n) 额外空间。密集衰减时每轮维护堆也需要大量更新。避免每轮全排序、复制整个 Scene 或调用线性查找的 `cls_inst_index`。Mask 交集另计位图扫描成本。

## 3. 将聚类和融合分成两步，在一条规则里完成

先支持单源类别。编译器内部将 `FUSE` 拆成分簇计划和归约计划。中间结果只保存有序成员 ID，临时簇不进入类别表。

```postanvil
RULE FUSE "person" REPLACE {
    CONNECT (a, b) {
        RETURN _IOU(a, b) > 0.6
    }
    REDUCE {
        NUM sx = 0
        NUM sy = 0
        NUM sw = 0
        NUM sh = 0
        NUM weight = 0
        NUM count = 0
        FOR m IN @MEMBERS {
            sx = sx + m.x1 * m.conf
            sy = sy + m.y1 * m.conf
            sw = sw + m.w * m.conf
            sh = sh + m.h * m.conf
            weight = weight + m.conf
            count = count + 1
        }
        IF weight <= 0 { KEEP }
        EMIT BOX(sx / weight, sy / weight, sw / weight, sh / weight, weight / count)
    }
}
```

`BOX` 的五个参数与 C++ 的 Instance 构造顺序一致。示例对框按置信度加权，输出置信度为算术平均，假设分数非负。对文首输入应得到一个新实例，x 约为 1.921569，置信度 0.85。它演示的是连通分量加权融合。

### 分簇契约

- `CONNECT` 遍历输入中所有 i < j 的无序对，每对只调用一次，a 是较早项。TRUE 表示无向边，使用并查集计算连通分量。建议只用对称条件，方向敏感的条件要显式写双向判断。簇与簇内成员都按初始位置稳定排序。没有边的实例是单例簇。
- 此策略会出现链式连接。希望接近 [Weighted Boxes Fusion](https://arxiv.org/pdf/1910.13302) 时，应使用独立的在线分簇策略。按分数降序，计算候选与**当前每个代表框**的相似度，选择超过门槛的最高者，同分取最早建簇者，无匹配则新建。每次加入后立即更新代表框。模型权重、缺失模型和归一化也影响最终分数。
- 在线策略候选语法为 `MATCH (candidate, representative) ABOVE 0.6 { RETURN _IOU(candidate, representative) }`，与 `CONNECT` 二选一。代表框是未分配 ID 的只读几何值，不能用 `.id`、`.cls` 或 `.index`。需要另行定义原型的更新方式，建议首版只提供运行时增量维护的加权框。不要重跑有外部写入的用户代码，也不要把连通分量示例命名为完整 WBF。
- 有独立聚类需求时可以把同一分簇计划交给仅写 `cluster_id` 和 `cluster_size` 的算子。簇号只在本规则本次执行内有效，绝不能用作 track ID。待出现需要多次复用分区的脚本后，再决定是否公开具名分区类型。

### 如何写回

例如 `person = [A, B, C]`，`review = [B]`，其中 A、B 合成 D，C 为单例。

| 模式 | person | review | merged | 说明 |
|---|---|---|---|---|
| `RULE FUSE "person" REPLACE` | D, C | B | 不变 | D 占原簇首项位置，其他簇成员退出 person |
| `RULE FUSE "person" APPEND "merged"` | A, B, C | B | 追加 D | 保留原检测，另建或扩充目标类 |
| `RULE FUSE "person" APPEND "person"` | A, B, C, D | B | 不变 | 本轮新增 D 不再次参与分簇 |

- 单例默认旁路。`KEEP` 终止当前簇归约，在 REPLACE 下保留原成员，APPEND 下不追加。多成员簇的每条执行路径必须以 KEEP 或一次 EMIT 结束。`@MEMBERS` 只读，外层无隐式代表实例。未发射、重复发射、负尺寸、非有限数或非法置信度均报错。
- **替换只作用于指定类别的成员关系。** 始终给融合实例新 ID，不覆盖 A 或 B 的实体。已有句柄可继续读取原实例。新 ID 按簇首位置分配，追加到 `ALL_INST` 当前视图，不重新加入曾被过滤的旧 ID。`inst_count` 随创建增加。全局删除、重定向旧句柄需要另立契约。
- 记录可查询的来源信息，如 `parents(D) = [A,B]`。来源保存同帧不可变实体标识，不保留整个 Scene 的强引用。支持原始行溯源，连续融合形成有向无环图。默认不继承动态属性，尤其不能随意沿用第一个成员的类别号或跟踪 ID。
- 带掩码的簇应显式选择策略。示例 `EMIT BOX(...) MASK UNION` 在原图上取并集，另可评估 `MASK BEST` 与 `MASK NONE`。首版建议仅支持 UNION 和 NONE。混合缺失值时 UNION 报错。并集不随框裁剪，若需要严格包围，另提供由并集外接矩形构框的选项。跟踪场景中不同有效 TrackKey 默认禁止融合，先做融合再做跟踪最简单。

### 宿主输出也需要语义

[现有 Python 适配器](../../bindings/python/postanvil/ultralytics.py)会扫描所有普通类别并优先保留原始标签。上例中即使 person 已替换，B 仍可能从 review 导出。因此建议增加显式输出投影，如 `update_ultralytics(result, out, classes=["person"])`，先选择允许输出的类别，再处理多标签冲突。未指定时保留原行为。Scene 中保留审查类别不等于必须导出它。

分割输出缺少 Mask、跟踪输出缺少 ID、目标类别无法映射时，应在写回前整批拒绝。先构建新的 Results 或待提交张量，不能先改 boxes 再尝试修复 masks。JNI 需要区分实例总表与输出成员，不能把总表长度当成融合后的检测数。

## 4. 跨帧：Program 编译一次，每路视频拥有一个 Session

[当前 evaluate](../../include/postanvil/program.hpp)每次创建新的 EvaluationContext。上下文里预留的 `frame_cache` 无法跨调用保存数据。把队列移到 Program 上又会让多路视频共用历史。建议沿用无状态调用并增加独立的有状态入口。

```python
program = postanvil.compile(source)
left = program.session(stream_id="left")
right = program.session(stream_id="right")

out = left.step(scene, frame_id=120, timestamp_us=4_000_000)
left.reset()  # 视频切换、回放跳转或跟踪器重启
```

C++ Program 和 Session 共享只读的编译结果，Session 独占状态、序号和历史。Python 的 session 可独立于 program 变量存活。Android JNI 为每一路提供单独的可关闭句柄。同一个 Session 不允许并发 step，不同 Session 可以并行。普通脚本继续支持 `evaluate(scene)`，包含历史或持久状态声明的程序直接调用 evaluate 时明确提示使用 session。

### 为什么在管道中显式设置采样点

对“最近三帧内出现至少两次”的规则，若只记忆过滤后的结果，首次出现的目标会被丢弃，下一帧依旧没有证据，再也无法通过。应在筛选之前记忆观测。

```postanvil
REMEMBER observations FROM "person" KEEP 2 FIELDS (track_key: STR, conf)

RULE FUNC seen_before(c: INST) -> BOOL {
    FOR old IN HISTORY(observations, 1) {
        IF old.track_key == c.track_key { RETURN TRUE }
    }
    FOR old IN HISTORY(observations, 2) {
        IF old.track_key == c.track_key { RETURN TRUE }
    }
    RETURN FALSE
}

RULE FILTER "person" {
    seen_before(self)
}

STATE NUM processed_frames = 0
NEXT processed_frames = processed_frames + 1
EXPORT processed_frames AS previous_frames
```

这里的 `track_key` 是例子要求宿主提供的稳定字符串属性。检测模式只有本帧 ID 时，需另行关联。现有适配器只在有跟踪数据时提供 `YOLO_TRACK_ID` 数值，不会自动生成该字符串。

- `REMEMBER` 在执行到该位置时捕获有序的值快照，等整帧成功才写入环形缓冲区。`KEEP 2` 保留前两个成功提交的步骤，不含当前步骤。`HISTORY(name, 1)` 是最近一次提交，空帧占一个位置。冷启动时未填满的槽位按空序列处理。样例要求本帧出现，之前两步至少一步命中，同一帧重复目标不会重复计票。
- `FIELDS` 是显式投影，首版只允许 NUM、STR、BOOL，禁止存入 INST、ANY 容器、外部张量或可变 Scene 引用。自定义字段必须声明投影类型，采样时缺失或不匹配则整帧失败。历史循环项是限定作用域的只读记录，属性来自采样时刻。不能当作当前实例读写，不能导出记录本身。跨帧几何比较另设显式坐标一致的只读接口，禁止放松跨 Scene 句柄校验。
- `STATE` 首版只提供每流标量，初值必须为常量。`NEXT` 写入下一步。同帧仍读旧值，一个变量最多一个写入点，无写入则延续。上例计数所有成功帧，包括空帧。若只需窗口观测，删除最后三行。每目标长期状态待确定 TrackKey 的复用和过期策略后另行设计。
- 帧号严格递增，时间戳单调，跳帧不自动补空帧。使用时间间隔时应读取真实时间戳，不能把最近两步误解为最近两毫秒。首版不做乱序回放和未来帧预读。发生分辨率变化且依赖像素几何时要求 reset 或显式变换。
- `REMEMBER` 只在本帧暂存。先完成规则、输出校验和资源检查，再一次性提交历史、状态及帧游标。异常时三者均不推进，允许同一帧号重试。`step` 的事务止于 Scene 输出。若需要 YOLO 导出也参与事务，提供 `prepare → 转换为新 Results → commit`，失败时丢弃准备结果。不要承诺能回滚宿主任意外部副作用。

### 不规则帧率下的运动判断

需要位移等跨帧信息时，让历史直接提供标量坐标。示例只检查紧邻的上次成功观测，假设同一坐标系、每帧的跟踪键唯一。`_AGE_MS(old)` 以当前帧与该记录采集时间之差计算毫秒，避免脚本以帧号推算时间。

```postanvil
REMEMBER positions FROM "person" KEEP 1 FIELDS (track_key: STR, cx, cy)

RULE FUNC moving(c: INST) -> BOOL {
    FOR old IN HISTORY(positions, 1) {
        IF old.track_key != c.track_key { CONTINUE }
        NUM dt = _AGE_MS(old)
        IF dt <= 0 OR dt > 500 { RETURN FALSE }
        NUM dx = c.cx - old.cx
        NUM dy = c.cy - old.cy
        RETURN _SQRT(dx * dx + dy * dy) * 1000 / dt > 50
    }
    RETURN FALSE
}

RULE GROUP "moving" FROM "person" {
    moving(self)
}
```

这里判断图像平面上是否超过每秒 50 像素，不代表现实世界速度。若同时需要连续出现和位移，在筛选前合并投影字段即可。运行时可为按 `track_key` 相等查询的历史建立每帧索引，避免反复全表扫描。顺序遍历仍按快照顺序。

### 没有跟踪器怎么办

先支持已有 track ID 的视频流。纯检测流可另加一对一匹配阶段，以时间差、类别和运动门限筛选历史候选。明确选择按置信度贪心或全局最小代价分配，并要求每个历史目标每帧最多被匹配一次。只取每个当前框的最高 IoU 会让两个框继承同一条轨迹。遮挡后的再识别、TTL 和相机间身份不属于基础窗口读取。

多模型同一时刻的输入是另一种情况。宿主应将已对齐的不同来源投影到同一图像坐标，保留来源模型与原始行号，再交给 FUSE。不能把同一时刻的多个模型包装成多个连续帧。不同相机没有标定时不直接比较像素坐标。

## 5. 运行时改造顺序与验收

```text
Program（只读编译计划）
  ├─ evaluate(input) ────────────────────────────────┐
  └─ Session.step(input, frame_id, timestamp)         │
       ├─ 读取已提交状态和历史                         │
       └─ 本次执行上下文 ←────────────────────────────┘
            ├─ 有序成员快照 + 原位置索引
            ├─ 每个算子的局部分数、分区或待创建实例
            ├─ 校验后应用到工作 Scene，下一条规则立即可见
            └─ 全部成功后返回结果，Session 同时提交帧状态
```

保留当前每帧一个工作 Scene 的隔离方式。普通规则无需复制整张 Scene 作为输入快照。按需冻结成员列表、读字段和历史投影。SELECT 的待选状态、FUSE 的簇成员、历史游标用有生命周期的执行块管理，离开作用域立即释放。Mask 继续不可变共享。只在基准证明必要时引入通用写时复制或字节码。

| 顺序 | 交付物 | 过关条件 |
|---|---|---|
| 0 | 实体令牌、词法作用域、只读执行块 | 分支新增实例互斥，原始句柄可跨副本，同名局部不捕获，全局写入有诊断 |
| 1 | SELECT 动态评分 | 文首输出 A、C，B 最终 0.0944。拒绝、同分、负分、非有限、共享类别冲突都有测试 |
| 2 | CONNECT、REDUCE、EMIT 与输出投影 | 链式聚类、单例、全零权重、REPLACE、追加到自身、旧句柄和 Mask/Track 冲突 |
| 3 | 每流 Session、REMEMBER 和标量 STATE | 冷启动、空帧、乱序、重试、重置、两路交错、宿主修改返回值后历史仍不变 |
| 4 | 在线分簇、自动跟踪、历史掩码 | 分别评估真实数据需求、吞吐、延迟、内存预算及跨平台接口后决定 |

对 100、500、2000 个候选分别测稀疏和密集重叠。记录比较次数、P95 帧耗时、峰值内存和单步历史增长。一个 1920×1080 单通道位图约 0.247 MiB，100 个实例连续保留 30 帧即约 742 MiB，尚未包含其他元数据。默认投影排除 Mask。每路设可配置的历史字节上限、最大新实例数和比较次数预算，超限给出规则位置，整步失败而非静默截断。

**冻结策略。** 0.9.0 正式发布前，优先将第 0 至 3 项在开发分支跑通。示例需覆盖解析、编译诊断、执行语义和 Python 适配。新的语法词尽量只在相应位置识别，降低与 `score`、`state`、`mask` 等业务变量重名的概率。新增语法必须随 0.9.0 一起冻结，尚未定型的功能顺延至 0.10.0，不在 0.9 补丁版本临时追加保留字。已有固定 SELECT、FILTER、SORT 的兼容用例继续保留。

## 6. 建议评审时先拍板的取舍

1. 是否接受 `REPLACE` 只改变源类别，其他类别不联动，原实例留在实例表中？这决定 ID、审计和外部句柄契约。
2. 是否接受分数默认只属于选择过程，显式单类 WRITE 才改共享实例？若必须按类别保存不同分数，应先扩展成员关系。
3. “跨帧”首先需要读取同一跟踪对象的历史，还是需要引擎从无 ID 的检测框推断身份？后者需要单独的关联算法、寿命和丢失策略。
