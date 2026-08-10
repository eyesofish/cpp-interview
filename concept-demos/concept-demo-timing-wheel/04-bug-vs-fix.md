# 04 — Bug vs Fix

## Bug：圈数 off-by-one

如果实现先移动指针再处理槽，却写：

```cpp
rounds = delay / slotCount;
```

当 `delay == slotCount` 时，第一次回到目标槽只会把 rounds 从 1 减到 0，任务会晚一整圈触发。

## Fix

```cpp
rounds = (delay - 1) / slotCount;
```

并用 `delay == slotCount` 与 `slotCount + 1` 做回归测试。

## Bug：声称 tick 恒定 O(1)

定位槽位是 O(1)，处理槽中 k 个定时器是 O(k)。热点槽、批量到期和级联都可能造成长尾。

## Bug：用玩具 benchmark 推导生产收益

扫描次数减少不等于延迟一定下降。链表分配、缓存局部性、取消操作和并发同步都要进入基准。
