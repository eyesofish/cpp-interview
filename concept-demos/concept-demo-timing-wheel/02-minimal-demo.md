# 02 — 最小 Demo

## 朴素扫描

每次 tick 检查所有尚未触发的定时器：

```cpp
for (Timer& timer : timers)
{
    ++inspections;
    if (timer.deadline == now)
    {
        fire(timer);
    }
}
```

成本与活动定时器总数相关。

## 时间轮

```cpp
void add(int id, std::uint64_t delay)
{
    const std::size_t slot =
        (currentSlot + delay % slotCount) % slotCount;
    const std::uint64_t rounds = (delay - 1) / slotCount;
    slots[slot].push_back({id, rounds});
}
```

tick 只遍历当前槽，圈数归零时触发。

## 为什么测试边界

时间轮最常见 bug 是“刚好一圈”晚触发一次。必须覆盖：

- 1 tick。
- N - 1。
- N。
- N + 1。
- 多圈。
