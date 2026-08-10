# C++ 并发与内存模型核心

## 数据竞争

两个线程并发访问同一内存位置，至少一个是写，且没有建立必要同步，就可能形成 data race。对普通对象的数据竞争会导致未定义行为。

数据竞争不等于所有竞态条件：

- data race 是语言内存模型概念。
- race condition 是更广的时序依赖，使用原子变量也可能有业务竞态。

## happens-before

happens-before 用来说明一个线程中的写入何时必须对另一个线程可见。

常见建立方式：

- 同一线程内的 sequenced-before。
- mutex 的 unlock 与之后成功 lock 的同步关系。
- release 写与读取到该值的 acquire 读。
- 线程创建和 `join` 的标准同步关系。

只说“CPU 刷缓存”不够准确；面试应从语言内存模型讲可见性和顺序。

## Mutex 与 RAII

```cpp
std::lock_guard<std::mutex> lock(mutex);
```

锁保护的是不变量，不只是某一行代码。设计时明确：

- 哪些状态由同一把锁保护。
- 是否在持锁时调用外部代码。
- 锁顺序是否可能形成环。
- 临界区是否包含阻塞 I/O。

多把锁优先使用 `std::scoped_lock` 或统一锁顺序。

## Condition Variable

```cpp
std::unique_lock<std::mutex> lock(mutex);
condition.wait(lock, [&] { return stopped || !queue.empty(); });
```

必须使用谓词，因为：

- 可能虚假唤醒。
- 通知发生时，条件可能已被其他线程消费。
- 条件变量不保存“事件次数”，真正状态在受锁保护的数据中。

通知前后何时解锁是性能与调度取舍；正确性来自状态、锁和谓词。

## Atomic

原子类型保证对该原子对象的指定操作不可撕裂，并参与内存模型。它不自动让多个字段组成的业务状态原子化。

### memory_order_relaxed

- 保证该原子对象的原子性和修改顺序。
- 不为其他普通内存建立跨线程同步。
- 适合独立计数等不承载发布语义的场景。

### release / acquire

线程 A：

```cpp
data = value;
ready.store(true, std::memory_order_release);
```

线程 B：

```cpp
if (ready.load(std::memory_order_acquire)) {
    use(data);
}
```

当 acquire 读到对应 release 写入的值时，release 之前的写对 acquire 之后可见。

### sequential consistency

默认 `seq_cst` 提供更强、较易推理的全局顺序模型。除非有测量和证明，不要为了“性能”随意改成弱内存序。

## `shared_ptr` 的并发边界

- 不同 `shared_ptr` 实例共享同一控制块时，引用计数管理可安全并发。
- 多线程无同步地修改同一个 `shared_ptr` 对象本身需要原子 shared_ptr 接口或锁。
- 被指向对象是否线程安全，与引用计数无关。

## Thread Pool

最小生命周期：

1. 构造 worker。
2. 提交任务到受保护队列。
3. worker 用条件变量等待。
4. 关闭时禁止新任务或定义清晰策略。
5. 唤醒全部 worker。
6. drain 或 cancel 剩余任务。
7. `join` 后再销毁共享状态。

必须回答：

- 队列满了怎么办。
- 任务抛异常怎样传播。
- shutdown 是 drain 还是 cancel。
- 任务是否可能反向等待同一线程池造成死锁。
- CPU-bound 与 I/O-bound 如何决定线程数。

## Lock-free

- lock-free：系统整体保证持续进展。
- wait-free：每个操作在有限步骤内完成。
- 无 mutex 不等于 lock-free。

还要处理：

- ABA。
- 内存回收。
- 多生产者/消费者约束。
- cache line 竞争。

没有证明和 benchmark 时，优先正确、可维护的锁实现。

## False Sharing

不同线程修改不同变量，但变量落在同一 cache line，仍可能造成缓存行反复失效。

验证方式：

- profiler / hardware counters。
- 对齐或分离热点写变量后对比。
- 固定线程数、绑核和负载，避免把调度噪声当结论。

## 排查工具

- ThreadSanitizer：发现实际执行路径中的数据竞争。
- AddressSanitizer：越界、use-after-free。
- UBSan：部分未定义行为。
- profiler / perf：锁等待、上下文切换和 cache miss。

工具无报告不等于并发正确，仍需要不变量和 happens-before 推理。
