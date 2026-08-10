# 02 — 最小 Demo 设计

`main.cpp` 默认只运行有定义的代码。

## 1. 在宽类型中取绝对值

```cpp
std::int64_t magnitude(int value)
{
    const std::int64_t widened = value;
    return widened < 0 ? -widened : widened;
}
```

先转换到能容纳结果的类型，再取负。

## 2. Checked add

```cpp
std::optional<int> checkedAdd(int left, int right)
{
    const std::int64_t result =
        static_cast<std::int64_t>(left) + right;

    if (result < std::numeric_limits<int>::min() ||
        result > std::numeric_limits<int>::max())
    {
        return std::nullopt;
    }
    return static_cast<int>(result);
}
```

不要先在 `int` 中溢出，再检查结果。

## 3. 分离状态和值

```cpp
std::optional<int> previous;  // nullopt 表示不可达

if (previous)
{
    auto next = checkedAdd(*previous, 1);
}
```

这比要求所有调用者记住“某个极值不能参与运算”更可靠。

## 4. 显式 UB 模式

只有编译时定义 `RUN_UNDEFINED_BEHAVIOR`，程序才执行故意溢出的表达式。该模式只用于 UBSan 教学，不进入默认验证。
