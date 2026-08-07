# 02 — 最小 Demo 设计

## 这个 demo 要证明什么

1. 朴素版每 tick 扫描**全部**定时器，时间轮每 tick 只处理**一个槽**
2. 定时器数量越大，时间轮优势越明显
3. 你可以直观看到扫描次数的巨大差异

## 文件结构

```
concept-demo-timing-wheel/
  main.cpp   ← 唯一代码文件，两个版本都在里面
```

## 关键代码解释

### 朴素版（坏）

```cpp
struct NaiveTimer {
    int     id;
    int64_t deadline;   // 绝对到期 tick
    string  name;
};

struct NaiveScheduler {
    vector<NaiveTimer> timers;
    int64_t now = 0;

    void tick() {
        now++;
        for (auto& t : timers) {       // ← 每 tick 扫全部！
            if (t.deadline == now) {    // 只触发到期的那几个
                fire(t);
            }
        }
    }
};
```

关键问题：即使 10000 个定时器里只有 1 个到期，每 tick 照样访问 10000 次。

### 时间轮版（好）

```cpp
class TimingWheel {
    int  numSlots;                     // 槽位数（比如 60）
    int  currentSlot = 0;              // 指针指向"现在"
    vector<list<WheelTimer>> slots;    // 每个槽挂一个任务链表

    void add(int id, int64_t delay) {
        int slot = (currentSlot + delay) % numSlots;  // 哈希到槽
        slots[slot].push_back({id, delay / numSlots}); // 记录剩几圈
    }

    void tick() {
        // 只处理当前槽！
        auto& slot = slots[currentSlot];
        for (auto it = slot.begin(); it != slot.end(); ) {
            if (it->roundsLeft <= 0) {
                fire(*it);               // 到期，触发
                it = slot.erase(it);     // 移除
            } else {
                it->roundsLeft--;        // 还没到，减一圈
                ++it;
            }
        }
        currentSlot = (currentSlot + 1) % numSlots;  // 指针前进
    }
};
```

关键差异：`tick()` 只访问 `slots[currentSlot]` 这一个槽，不碰其他 59 个槽。

### 层级降级（级联）

```cpp
// 秒轮转一圈（60 tick），分轮走一格
if (currentSlot == 0) {
    // 把分轮当前槽的任务倒进秒轮重新分配
    cascadeMinuteToSecond();
}
```

真实项目（如 Linux 内核、Kafka）会用多层：时轮 → 分轮 → 秒轮，每层覆盖不同的时间范围。
