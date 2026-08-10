# 04 — Bug vs Fix

## Bug 1：先溢出，再判断

```cpp
int next = value + delta;
if (next < value)
{
    // 太晚了：value + delta 已经可能是 UB
}
```

### Fix

在更宽类型中计算并检查：

```cpp
std::optional<int> checkedAdd(int value, int delta)
{
    const std::int64_t result =
        static_cast<std::int64_t>(value) + delta;

    if (result < std::numeric_limits<int>::min() ||
        result > std::numeric_limits<int>::max())
    {
        return std::nullopt;
    }
    return static_cast<int>(result);
}
```

## Bug 2：用 `INT_MIN` 表示不可达后继续运算

```cpp
int previous = INT_MIN;
int next = previous - 1;  // UB
```

### Fix

让状态与数值分离：

```cpp
std::optional<int> previous;
if (!previous)
{
    // 不可达，不做算术
}
```

如果必须使用哨兵，要先证明所有有效运算都不会接近边界；`INT_MIN / 2` 不是脱离约束的万能修复。

## Bug 3：直接对 `INT_MIN` 取绝对值

```cpp
int result = std::abs(value);
```

### Fix

根据接口需要选择：

- 返回更宽类型。
- 返回 `std::optional<int>` 并拒绝 `INT_MIN`。
- 使用无符号 magnitude 类型，并明确转换语义。

不要把无法表示的结果饱和成 `INT_MAX`，除非业务接口明确要求饱和算术。
