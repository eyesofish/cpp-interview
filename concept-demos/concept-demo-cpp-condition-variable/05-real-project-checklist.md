# 05 — 真实项目 Checklist

## 真实项目里什么时候会遇到它

### 看到这些场景要警觉

1. **线程池 / 任务队列**：生产者往队列塞任务，线程池的 worker 线程等任务。这是条件变量最经典的场景。
2. **异步回调 / 同步屏障**：主线程等所有子线程完成某个阶段，用条件变量做同步点（`Barrier`）。
3. **消息队列 / 事件循环**：网络编程里收消息的线程等消息到达。
4. **超时等待**：`cv.wait_for()` 或 `cv.wait_until()` —— 等条件满足或者超时。

### 代码里看到这些信号就检查

- `#include <condition_variable>` → 检查所有 `wait` 是否用了 predicate
- `cv.wait(lock)` → **红灯**。单参数 wait 必须包在 `while` 循环里
- `if (condition) cv.wait(lock)` → **红灯**。这是最常见的 bug
- `cv.notify_one()` 在 `unlock()` 之后 → **黄灯**。可能导致"hurry up and wait"问题

## 怎么快速定位

按顺序查：

1. **grep `cv.wait`**，看是不是每个 wait 都有 predicate（两参数）或包在 while 里
2. **grep `if.*wait`**，看看有没有用 if 判断条件后就 wait 的
3. **grep `notify`**，检查 notify 时是否持有锁（不是必须，但影响性能）
4. **检查是否用 `std::unique_lock`**（不能用 `std::lock_guard`，因为 wait 需要 unlock/lock 能力）

## 怎么避免

写代码时检查：

- [ ] 所有 `wait` 使用两参数版本：`cv.wait(lock, []{ return condition; })`
- [ ] 或用 `while(!condition) cv.wait(lock)` —— 等价，但建议用上面那种
- [ ] 条件 predicate 检查的变量是 `volatile` 或被 mutex 保护（不用 volatile 也行，只要在锁内修改和检查）
- [ ] `notify_one` / `notify_all` 在改条件之后调用
- [ ] 共享数据在 mutex 锁保护下修改
- [ ] 如果用了 `wait_for`/`wait_until`，检查返回值——超时时条件可能没满足

## 打日志看哪里

最适合观察的位置：

1. **wait 前后**：打印条件变量的状态变化
   ```cpp
   fprintf(stderr, "[tid=%d] wait 前: queue.size()=%zu\n", gettid(), queue.size());
   cv.wait(lock, []{ return !queue.empty(); });
   fprintf(stderr, "[tid=%d] wait 后: queue.size()=%zu\n", gettid(), queue.size());
   ```

2. **notify 前后**：打印谁被通知了
   ```cpp
   fprintf(stderr, "[tid=%d] 生产完, notify_one\n", gettid());
   ```

3. **锁的持有时间**：如果怀疑性能问题，在 lock/unlock 前后打时间戳

## 常见反模式速查

| 反模式 | 为什么危险 | 正确做法 |
|-------|-----------|---------|
| `if (cond) cv.wait(lk)` | 虚假唤醒 | `while (cond) cv.wait(lk)` |
| `cv.wait(lk)` 无条件检查 | 丢失唤醒 + 虚假唤醒 | 必须带 predicate 或 while |
| notify 并发时条件已经变了 | 被唤醒者读到过期条件 | predicate 重新检查 |
| 用 `std::lock_guard` 传进 wait | 编译报错 | 用 `std::unique_lock` |
| 改条件后不 notify | 消费者永久睡眠 | 改条件 → notify |

## 一句话记忆
> **条件变量 = mutex + 等待队列 + 通知。wait 用两参数版本，notify 在改条件后调用。**
