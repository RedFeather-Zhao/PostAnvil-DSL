# DSL 控制流、表达式与类型

[文档中心](../README.md) · [DSL 快速开始](README.md)

## 本页目录

- [函数控制流](#函数控制流)
- [IF、ELIF 与 ELSE](#ifelif-与-else)
- [FOR 循环](#for-循环)
- [表达式与类型](#表达式与类型)
- [动态属性](#动态属性)
- [运算符优先级](#运算符优先级)

## 函数控制流

规则、函数、条件分支和循环统一使用花括号定界。`ELIF` 与 `ELSE` 既可以紧跟前一分支的
`}`，也可以另起一行；缩进只用于排版，不参与语法分析。

### IF、ELIF 与 ELSE

```postanvil
IF condition {
    statements
} ELIF other_condition {
    statements
} ELSE {
    statements
}
```

支持零个或多个 `ELIF` 和可选的 `ELSE`，也可以嵌套。分支内声明的局部变量只在该分支作用域内有效。

```postanvil
RULE FUNC level(conf: NUM) -> NUM {
    IF conf > 0.8 {
        RETURN 3
    } ELIF conf > 0.5 {
        RETURN 2
    } ELSE {
        RETURN 1
    }
}
```

### FOR 循环

```postanvil
FOR obj IN <类别表达式> {
    statements
}
```

`FOR` 的来源支持返回字符串的表达式，如 `FOR obj IN candidate.cls`。进入循环时只求值一次。
`BREAK` 退出最内层循环，`CONTINUE` 跳到下一项。在循环外使用会产生编译错误。
在 [SELECT](selection.md) 内还可以遍历 `@KEPT`。

普通类别循环中，循环变量的类型为 `INST`，可读取 `obj.conf`、`obj.area` 等属性，也可赋给其他 `INST` 变量或传入函数：

```postanvil
RULE FUNC avg_conf(cls: STR) -> NUM {
    NUM total = 0
    FOR obj IN cls {
        total = total + obj.conf
    }
    IF cls.count == 0 {
        RETURN 0
    } ELSE {
        RETURN total / cls.count
    }
}
```

`FOR cls IN @ALL_CLASS` 遍历类别名，因此可以嵌套遍历全部类别成员：

```postanvil
RULE FUNC total_area() -> NUM {
    NUM total = 0
    FOR cls IN @ALL_CLASS {
        FOR obj IN cls {
            total = total + obj.area
        }
    }
    RETURN total
}
```

`FOR obj IN ALL_INST` 与遍历普通类别完全相同；循环变量是带 `ALL_INST`
类别上下文的 `INST`，可读取 `obj.cls` 和 `obj.index`。`FOR` 当前不接受逗号临时组：
遍历多个类别时请使用 `FOR cls IN @ALL_CLASS` 或分别编写类别循环，避免混淆“遍历类别名”和
“遍历类别成员”。

循环体拥有独立作用域；`RETURN` 会立即结束循环和函数。空类别和不存在的类别均视为空集合，循环执行零次。

## 表达式与类型

### 字面量与访问形式

| 形式 | 示例 |
|---|---|
| 数值 | `100`、`0.5`、`.8` |
| 字符串 | `"person"`、`"hello\\\"world"` |
| 布尔 | `TRUE`、`FALSE` |
| 当前实例值 | `self`（类型为 `INST`） |
| 变量 | `threshold` |
| 当前实例属性 | `self.conf`、`self.id`、`self.index`、`self.cls` |
| 类别属性 | `"car".count`、`cls.count` |
| 图像属性 | `img.w` |
| 循环实例属性 | `obj.area` |
| 实例变量属性 | `selected.conf` |
| 动态属性 | `obj.(prop_name)` |
| 函数调用 | `avg_conf("car")`、`_SQRT(9)`、`_IOU(a, b)` |

字符串按字节序比较，支持 `==`、`!=`、`<`、`<=`、`>`、`>=`。
字符串字面量只移除外层双引号。反斜杠可以让紧随的引号不结束字符串，但两个字符都会保留。
例如 `"a\n"` 的值包含三个字符，依次为 `a`、反斜杠和 `n`。

数值字面量超出解析范围会触发 `PACompileError`。数值比较使用绝对容差，差的绝对值
小于 `1e-6` 时视为相等，`<`、`>` 均为假。`SORT` 使用精确顺序。
宿主可以传入非有限值。NaN 参与数值比较或作为排序键时会触发 `PARuntimeError`。

表达式系统没有三元运算符、`LET`、对象构造或幂运算符；幂运算使用 `_POW(base, exponent)`。

### 内置属性的静态类型

源码中固定写出的内置属性在编译期即可确定类型：

- 实例属性：`cls` 为 `STR`；`conf`、`id`、`index`、`x1`、`y1`、`w`、`h`、
  `x2`、`y2`、`cx`、`cy`、`area`、`aspect`、`wn`、`hn`、`x1n`、`x2n`、
  `y1n`、`y2n`、`cxn`、`cyn`、`arean` 为 `NUM`。
- 类别属性：`<类别>.count` 为 `NUM`；其他自定义类别属性为 `ANY`。
- 图像属性：`img.w`、`img.h`、`img.area`、`img.aspect` 为 `NUM`，`img.path` 为
  `STR`。源码中固定写出未知图像属性（例如 `img.depth`）会在编译期报错。
- 通过对象变量访问属性时，已声明为 `INST` 的变量按实例属性表推导，已声明为 `STR`
  的变量按类别属性表推导；静态类型为 `ANY` 的对象访问仍为 `ANY`。
- 不在上述目录中的实例属性或类别自定义属性为 `ANY`，其实际类型在运行时检查。

因此 `_ABS(self.cls)`、`NUM score = item.cls` 以及把 `self.conf` 直接用作条件等类型
不匹配会在编译期被拒绝。静态类型只说明属性成功读取后的值类型；属性是否存在、实例
是否有类别上下文等仍由运行时检查。

### 动态属性

静态属性写法中的点号右侧是固定属性名：

```postanvil
obj.conf
cls.count
img.w
```

需要由字符串表达式在运行时决定属性名时，在点号后使用括号：

```postanvil
obj.(prop_name)
self.(prop_name)
cls.(prop_name)
"person".(prop_name)
img.(prop_name)
```

括号内表达式必须返回 `STR`（或运行时值为 `STR` 的 `ANY`）。属性名大小写不敏感，运行时会统一转换为大写。静态写法和动态写法互不影响：即使存在名为 `conf` 的变量，`obj.conf` 仍固定读取 `CONF` 属性，只有 `obj.(conf)` 才会读取变量 `conf` 指定的属性。

以下函数可以按属性名计算类别实例的数值平均值：

```postanvil
RULE FUNC fn_avg(_cls: STR, _prop: STR) -> NUM {
    NUM _sum = 0
    FOR _inst IN _cls {
        _sum = _sum + _inst.(_prop)
    }
    RETURN _sum / _cls.count
}
NUM avg_conf = fn_avg("person", "conf")
NUM avg_area = fn_avg("person", "area")
```

如果动态属性不存在，或属性值不能参与所在表达式要求的运算，将产生运行时错误。类别为空时当前数值除零规则会返回 `0`。

动态属性名（如 `self.("conf")`）在运行时才能确定，因此其静态类型为 `ANY`；进入具体
类型位置时继续由运行期契约检查实际类型。

### ANY 与运行时类型契约

`ANY` 是编译期的动态类型标记：它表示编译器暂时不能确定值的类型，而不是一种运行期
值类型。任何表达式实际求值得到的值仍然是 `NUM`、`STR`、`BOOL` 或 `INST` 之一。

当值从静态类型为 `ANY` 的表达式流入一个声明为具体类型的位置时，运行时会检查其实际
类型。适用于：

- 全局变量和函数局部变量的具体类型声明及后续赋值；
- 函数参数的具体类型声明；
- 函数的具体返回类型声明；
- 声明为具体类型的 `IMPORT`。

实际类型与声明匹配时正常继续，例如运行期类型为 `NUM` 的动态属性可以传给 `NUM`
参数、赋给 `NUM` 变量或作为 `-> NUM` 函数的结果。实际类型不匹配时抛出
`PARuntimeError`，错误信息会指出对应的变量、函数参数或返回值以及期望类型和实际类型。

`ANY` 自身是明确的动态通道：`IMPORT ANY` 接受宿主可提供的任意实际类型；
`ANY` 参数接受任意实参；`-> ANY` 函数可以返回任意实际类型。动态属性访问和静态类型为
`ANY` 的对象属性访问继续保持 `ANY`。

`ANY` 变量声明会从带静态类型的初始化表达式推导类型。例如在 `self.conf` 已推导为
`NUM` 后，`ANY value = self.conf` 中的 `value` 也是 `NUM`；要保留任意类型，应让初始化
表达式本身就是动态类型，或使用 `ANY` 参数、`ANY` 返回值或 `IMPORT ANY`。

布尔上下文要求实际值为 `BOOL`。数值不会因为来自 `ANY` 就自动按非零转换为布尔值：
需要把数值转换为条件时，应显式书写比较表达式，例如 `self.conf > 0`。

### 运算符优先级

从低到高：

| 优先级 | 运算符 |
|---|---|
| 1 | `OR` |
| 2 | `AND` |
| 3 | `NOT` |
| 4 | `>`、`<`、`>=`、`<=`、`==`、`!=` |
| 5 | `+`、`-` |
| 6 | `*`、`/` |
| 7 | 一元 `-` |

比较表达式一次只能包含一个比较运算符；需要组合多个比较时使用 `AND` 或 `OR`。数值除以零的结果为 `0`。

---

上一篇：[声明与规则](language.md) · 下一篇：[属性、内置函数与排序](reference.md)
