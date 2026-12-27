# 怎么去重、合并检测框和确认视频目标

[文档中心](../README.md) · [按框或轮廓去重](selection.md) · [运行演示](../../examples/demo.py)

假设画面里有三个宽高均为 10 的框。它们的左边界分别是 0、2、4，顶部对齐，分数依次为
0.90、0.85、0.80。相邻框重叠很多，最左和最右的框重叠较少。

| 要回答的问题 | 使用的规则 | 这组数据的输出 |
|---|---|---|
| 哪几个框值得留下？ | [Soft-NMS](../../examples/soft_nms.pa) | 保留第 1、3 个框 |
| 如果它们都属于同一目标，位置取哪里？ | [按分数加权融合](../../examples/fuse_boxes.pa) | 新框左边界约为 1.92，分数为 0.85 |

这两种规则分别从原始输入开始。先去重再合并会丢掉中间那个连接两侧的框。

## 先降分，再选下一个

普通 [NMS](../../examples/box_nms.pa) 会直接淘汰和已选框过于相似的候选。下面是线性 Soft-NMS，
每选中一个框，就降低与它重叠较多的候选的分数。分数低于 0.1 才淘汰。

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

第一个框入选后，中间框从 0.85 降到约 0.283。第三个框以 0.80 先入选，中间框再次降到约
0.094，最后被淘汰。分割结果可以将 `_IOU` 换成 `_MASK_IOU`，按两个目标占据的像素来比较。

- `BY` 为每个成员计算一次初始分数。`DESC` 每轮选最高分，`ASC` 选最低分，同分按输入顺序。
- `@KEPT` 包含已保留成员，`@PENDING` 包含尚未处理的成员。两者都不含本轮候选。
  循环内 `self` 随循环项变化，可以用 `best` 指向本轮候选。
- `_SCORE` 读取本轮开始时的分数。`RESCORE` 只能改当前待选项，每轮每项最多一次。
  只有 `RETURN TRUE` 才应用本轮调整。所有分数必须是有限数。
- 省略 `WRITE conf` 时，分数只用于选择。写回仅允许指定一个类别，且只写保留项。
  写入 `conf` 必须在 0 到 1 之间，也可以写入自定义属性。共享同一实例的类别都能看到写入。

## 把多个框合成一个

[完整示例](../../examples/fuse_boxes.pa)先用 `CONNECT` 判断哪两个框属于同一组，再在
`REDUCE` 里遍历 `@MEMBERS`，分别计算左边界、顶部、宽、高的加权平均值。这里用一个更简单的例子，
用能包住整组目标的外框作为新框，取最高置信度，另外保留原始检测结果。示例假设框在图像范围内。

```postanvil
RULE FUSE "person" APPEND "merged" {
    CONNECT (a, b) { RETURN _IOU(a, b) > 0.6 }
    REDUCE {
        NUM left = img.w
        NUM top = img.h
        NUM right = 0
        NUM bottom = 0
        NUM score = 0
        FOR obj IN @MEMBERS {
            left = _MIN(left, obj.x1)
            top = _MIN(top, obj.y1)
            right = _MAX(right, obj.x2)
            bottom = _MAX(bottom, obj.y2)
            score = _MAX(score, obj.conf)
        }
        EMIT BOX(left, top, right - left, bottom - top, score)
    }
}
```

- 每对成员按输入先后比较一次。A 连 B，B 连 C，三者就归为一组，即使 A 和 C 没有直接相连。
  人群密集时要留意这种传递关系，必要时给连接条件加上跟踪编号或距离限制。
- 只有两个或更多成员的组才执行 `REDUCE`。`KEEP` 保留原样。`EMIT BOX(x, y, w, h, conf)`
  生成一个新实例并结束该组。宽高非负，置信度在 0 到 1 之间。成员的自定义属性不会自动求平均。
- `APPEND "merged"` 只把新框加到指定类别。改为 `REPLACE` 则在源类别里用新框替换组员，
  放在首个组员的位置。其他类别对原实例的引用仍有效。新实例照常加入 `ALL_INST`。
  Python 的 `instance.parents` 和 C++ 的 `instance.parents()` 给出来源实例 ID。
- 若成员带掩码，须在 `EMIT BOX(...)` 后写 `MASK UNION` 合并前景像素，或写 `MASK NONE` 舍弃掩码。
  求并集要求所有成员都有掩码。合并后的框由脚本决定。写回 YOLO-seg 时每个输出都要有掩码。
  若存在跟踪编号则继承，多个不同的 `YOLO_TRACK_ID` 会使融合失败。

动态选择和融合期间不能修改全局变量。示例中的两两比较随候选数呈平方增长，建议先按类别和最低分过滤。

## 同一个人出现两次才显示

[跨帧示例](../../examples/stable_tracks.pa)假设跟踪器已经给出了 `YOLO_TRACK_ID`。每路视频创建一个
`Session`，每帧调用一次 `step`。程序先记下输入，再过滤输出，让第一次出现的目标也能留下记录。

| 帧 | 本帧收到的编号 | 前两帧里有 42 吗 | 本帧显示 |
|---|---|---|---|
| 1 | 42 | 否 | 无 |
| 2 | 无 | 有 | 无 |
| 3 | 42 | 有 | 42 |

`REMEMBER people FROM "person" KEEP 2 FIELDS (YOLO_TRACK_ID: NUM, cx)` 在这行规则执行时拍下
指定字段的快照。`FOR old IN HISTORY(people, 1)` 读上一次成功处理的帧，偏移 2 读上上帧。
可在循环内读取 `old.cx` 和 `_AGE_MS(old)`，后者是与当前帧相隔的毫秒数。历史不足时循环零次。
历史只保存声明的数字、字符串和布尔值。自定义字段须写类型，缺少字段会报错。

只需要计数时，可以直接写下面三行。当前帧始终读到旧值，`NEXT` 指定下一帧看到的值。

```postanvil
STATE NUM frames = 0
NEXT frames = frames + 1
EXPORT frames + 1 AS frame_count
```

每个状态用标量字面量初始化，每帧最多写一次。包含状态或历史的脚本需要 `Session`。
帧号须递增，时间戳以微秒计且不能倒退。空帧占一个位置，跳过的帧号不会自动补帧。
规则执行失败时历史和状态保持不变，可以修正输入后用原帧号重试。切换视频或分辨率时调用
`reset()` 清空记录。每路视频独立创建会话，同名会话也不共享数据。

示例只确认当前帧实际检测到的目标。生成跟踪编号、补出遮挡期间的位置和跨摄像头匹配均由宿主处理。
