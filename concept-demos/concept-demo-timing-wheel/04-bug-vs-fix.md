# 04 — Bug vs Fix 对比

## 错误版本：朴素全量扫描

```cpp
// ❌ 坏：每 tick 遍历所有定时器
struct NaiveScheduler {
    vector<NaiveTimer> timers;
    int64_t now = 0;

    void tick() {
        now++;
        for (auto& t : timers) {       // O(n) 扫描，n = 定时器总数
            if (t.deadline == now) {
                cout << "触发 " << t.name << endl;
            }
        }
    }
};
```

**运行结果**（10000 定时器 × 120 tick）：

```
朴素版: 扫描 1,200,000 次, 耗时 ~1500 μs
```

**为什么错**：99.99% 的扫描都是无用功——没到期的定时器根本不需要被访问。

## 正确版本：时间轮

```cpp
// ✅ 好：每 tick 只处理当前槽位的定时器
class TimingWheel {
    int  numSlots;
    int  currentSlot = 0;
    vector<list<WheelTimer>> slots;

    void tick() {
        auto& slot = slots[currentSlot];    // O(1) 定位到槽
        for (auto it = slot.begin(); it != slot.end(); ) {
            if (it->roundsLeft <= 0) {
                cout << "触发 " << it->name << endl;
                it = slot.erase(it);
            } else {
                it->roundsLeft--;
                ++it;
            }
        }
        currentSlot = (currentSlot + 1) % numSlots;
    }
};
```

**运行结果**（10000 定时器 × 120 tick）：

```
时间轮版: 处理 ~10000 次, 耗时 ~300 μs
```

## 最小 diff

```diff
- for (auto& t : timers) {          // 扫全部
-     if (t.deadline == now) {
-         fire(t);
-     }
- }

+ auto& slot = slots[currentSlot];  // 只取当前槽
+ for (auto it = slot.begin(); it != slot.end(); ) {
+     if (it->roundsLeft <= 0) {
+         fire(*it);
+         it = slot.erase(it);
+     } else {
+         it->roundsLeft--;
+         ++it;
+     }
+ }
+ currentSlot = (currentSlot + 1) % numSlots;
```

## 一句话总结

> **从"扫全表找谁到期"变成"去对应格子取谁到期"——本质是把遍历换成了哈希寻址。**
