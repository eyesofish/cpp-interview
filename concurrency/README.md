# Concurrency

## 学习阶梯

1. [`thread-starter/thread_member_tutorial.md`](thread-starter/thread_member_tutorial.md)
   线程启动、对象生命周期、成员函数绑定和 `join`。
2. [`multi-thread/`](multi-thread/)
   回调、基础多线程和线程池。
3. [`circular-array/ring_buffer_queue_cpp_step_by_step.md`](circular-array/ring_buffer_queue_cpp_step_by_step.md)
   先掌握单线程环形队列的不变量。
4. [`circular-array/lock_free_queue_thread_step_by_step.md`](circular-array/lock_free_queue_thread_step_by_step.md)
   再讨论原子变量、可见性和 SPSC 约束。
5. [`circular-array/third-party-examples/`](circular-array/third-party-examples/)
   最后阅读成熟实现；该目录是只读第三方快照。

## 必须能回答

- 数据竞争、竞态条件和死锁分别是什么。
- mutex + condition_variable 为什么必须配谓词。
- 线程池如何提交、等待、停止和回收。
- `shared_ptr` 控制块的线程安全不等于所指对象线程安全。
- 原子操作解决了什么，memory order 又约束了什么。
- lock-free、wait-free 和“没有显式 mutex”不是同义词。
- 环形队列的满/空判定、索引回绕和单/多生产者约束。

## 工程验证

- 先做确定性单线程测试，再加并发测试。
- 使用 ThreadSanitizer 检查竞态，但不要把“没报错”当作完整证明。
- 明确对象所有权和关闭协议，避免线程访问已析构对象。
- 性能结论必须配基准、负载模型和硬件环境。
