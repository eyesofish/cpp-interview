# 04 — Bug vs Fix 对比

## 错误版本

```cpp
// ===== BAD: 消费者 =====
void consumer(int id) {
    std::unique_lock<std::mutex> lock(mtx);
    if (queue.empty()) {          // ← BUG! 用 if 而不是 while
        std::cout << "[消费者" << id << "] 队列空, 睡觉...\n";
        cv.wait(lock);            // 被唤醒后继续往下走，不再检查条件
    }
    // 如果被虚假唤醒，queue 还是空的，这里就崩了
    int val = queue.front();
    queue.pop();
    std::cout << "[消费者" << id << "] 拿到: " << val << "\n";
}
```

### 运行结果（有可能崩溃）
```
[消费者0] 队列空, 睡觉...
[消费者1] 队列空, 睡觉...
[生产者] 生产: 1, notify
[消费者0] 醒来, queue.size() = 1  ← 侥幸成功
[消费者0] 拿到: 1
[消费者1] 醒来, queue.size() = 0  ← 虚假唤醒或条件被抢，queue 是空的！
Segmentation fault (core dumped)  ← 访问空 queue 的 front()
```

**为什么错**：`if` 只检查一次条件。虚假唤醒 + 条件被其他线程抢先 = queue 可能还是空的 = 崩溃。

## 正确版本

```cpp
// ===== GOOD: 消费者 =====
void consumer(int id) {
    std::unique_lock<std::mutex> lock(mtx);
    // 正确: while 循环，或者两参数 wait
    cv.wait(lock, []{ return !queue.empty(); });
    // 等价于:
    // while (queue.empty()) {
    //     cv.wait(lock);
    // }
    // ← 每次被唤醒都重新检查条件，不满足就继续睡
    int val = queue.front();
    queue.pop();
    std::cout << "[消费者" << id << "] 拿到: " << val << "\n";
}
```

### 运行结果（永远正确）
```
[生产者] 生产: 1, notify
[消费者0] 拿到: 1
[生产者] 生产: 2, notify
[消费者1] 拿到: 2
[生产者] 生产: 3, notify
[消费者0] 拿到: 3
...
```

**为什么对**：`while` 循环或者两参数 wait 在每次被唤醒后**重新检查**条件。条件不满足就继续 wait，保证 `front()` 时 queue 一定非空。

## 最小 diff

```diff
- if (queue.empty()) {
-     cv.wait(lock);
- }
+ cv.wait(lock, []{ return !queue.empty(); });

// 或者更直白：
- if (queue.empty()) {
+ while (queue.empty()) {
      cv.wait(lock);
  }
```

就改一个字：`if` → `while`（或一行换成两参数 wait）。

## 一句话总结
> **永远用 `cv.wait(lock, predicate)` 两参数版本，或者 `while(!condition) cv.wait(lock)`。永远不要用 `if`。**
