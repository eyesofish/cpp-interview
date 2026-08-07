# 02 — 最小 Demo 设计

## 这个 demo 要证明什么

1. **正确使用条件变量**：生产者-消费者模型，生产者放数据，消费者等数据
2. **虚假唤醒问题**：如果用 `if` 而不是 `while`，虚假唤醒会导致访问无效数据
3. **丢失唤醒问题**：如果 notify 时机不对，消费者永远等不到

## 文件结构

```
concept-demo-cpp-condition-variable/
  src/
    bad.cpp    ← 错误版本：if 代替 while，模拟虚假唤醒导致崩溃
    good.cpp   ← 正确版本：while + predicate，正确的生产者-消费者
```

## 关键代码 — 错误版本核心（bad.cpp）

```cpp
// 消费者（错误写法——用 if 判断条件）
void consumer() {
    std::unique_lock<std::mutex> lock(mtx);
    // BUG: 用 if 而不是 while
    // 虚假唤醒后不会重新检查条件，直接读数据 → 可能读到无效数据
    if (queue.empty()) {
        cv.wait(lock);  // 唤醒后继续往下走，不检查 queue 是否真的非空
    }
    int val = queue.front();  // 如果 queue 还是空的 → 段错误或读到脏数据
    queue.pop();
    lock.unlock();
}
```

## 关键代码 — 正确版本核心（good.cpp）

```cpp
// 消费者（正确写法）
void consumer() {
    std::unique_lock<std::mutex> lock(mtx);
    // 正确: 用 while 循环 + predicate
    // 1. while 循环防御虚假唤醒
    // 2. 即使被虚假唤醒，会再次检查条件 → 不满足就继续睡
    cv.wait(lock, []{ return !queue.empty(); });
    // 等价于: while (queue.empty()) { cv.wait(lock); }
    // 到这里 queue 一定非空
    int val = queue.front();
    queue.pop();
    lock.unlock();
}
```

## 关键代码解释

| 行 | 解释 |
|---|------|
| `std::unique_lock<std::mutex> lock(mtx)` | 拿锁。用 unique_lock 而不是 lock_guard，因为 wait 需要"解锁-加锁"能力 |
| `cv.wait(lock, []{...})` | 两参数版本：先检查条件，不满足才 sleep。唤醒后自动重新检查 |
| `notify_one()` | 叫醒一个等待线程。如果没人等，通知就丢了（不会积压） |
| `notify_all()` | 叫醒所有等待线程。用在一对多场景 |
| `lock.unlock()` | 手动释放锁，让其他线程有机会拿到锁 |

## notify_one 和 notify_all 的区别

```
notify_one: 从等待队列里随机叫醒一个   → 生产者-消费者用这个
notify_all: 把等待队列里全部叫醒       → 多个条件变化时用（如"所有任务都完成了"）

注意：叫醒 ≠ 马上执行。被叫醒的线程要重新抢锁，抢到锁才能继续。
```
