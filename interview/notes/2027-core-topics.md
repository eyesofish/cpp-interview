# 2027 C++ 后端核心清单

## A 级：必须掌握

### Modern C++

- 对象生命周期、存储期、初始化和析构顺序。
- RAII、Rule of Zero / Five、异常安全。
- 左值/右值、移动语义、完美转发和 copy elision。
- `unique_ptr`、`shared_ptr`、`weak_ptr` 的所有权与并发边界。
- `vector`、`deque`、`list`、`map`、`unordered_map` 的复杂度、缓存局部性和迭代器失效。
- lambda、函数对象、函数指针、`std::function`、`std::invoke`。
- 模板基础、类型推导、concepts 的用途。
- `string_view` / `span` 的非拥有语义和悬挂风险。

### 并发与内存模型

- 线程创建、`join` / `detach`、停止和对象生命周期。
- mutex、RAII 锁、condition_variable 谓词。
- 数据竞争、竞态条件、死锁和饥饿。
- 原子操作、happens-before、acquire/release 的基本使用。
- 线程池、任务队列、关闭协议和背压。
- false sharing、锁竞争和并发性能测量。

### Linux / OS

- 进程、线程、虚拟地址空间和页。
- 栈、堆、mmap、缺页和 copy-on-write。
- 文件描述符、inode、硬链接、软链接。
- 阻塞/非阻塞 I/O、select/poll/epoll。
- Reactor 的事件分发与线程模型。
- core dump、ASan、UBSan、TSan、perf/profiler 的用途。

### 网络 / RPC

- TCP 建连、断开、可靠传输、流量/拥塞控制。
- 粘包不是 TCP 错误，而是字节流上的消息边界设计问题。
- HTTP/1.1、HTTP/2、TLS 握手和证书验证。
- 超时、重试、幂等、连接池、限流和背压。
- RPC 的服务发现、序列化、版本兼容和错误模型。

### MySQL / Redis

- B+Tree、聚簇/二级索引、覆盖索引和回表。
- 事务 ACID、隔离级别、MVCC、锁和死锁。
- `EXPLAIN`、慢查询和索引设计。
- Redis 常用结构、持久化、淘汰和过期。
- 缓存穿透、击穿、雪崩、热点和一致性。
- 线上禁止用 `KEYS` 扫全库处理常规业务；使用渐进扫描和可控索引方案。

### 算法与设计

- 见 [`../../algorithms/README.md`](../../algorithms/README.md)。
- 系统设计见 [`../guides/system-design.md`](../guides/system-design.md)。

## B 级：方向相关，建议掌握

- lock-free 数据结构、ABA、hazard pointer / epoch reclamation。
- coroutines、异步 runtime 和取消传播。
- io_uring、零拷贝、sendfile。
- 自定义 allocator、`std::pmr` 和对象池。
- protobuf / gRPC / Thrift。
- ABI、动态链接、符号可见性和依赖治理。
- NUMA、CPU cache、SIMD 和性能工程。
- 分布式一致性、共识、分片和复制。

这些内容要与目标岗位或项目绑定，不要只背术语。

## C 级：识别即可

- `register` 的历史语义。
- `auto_ptr`。
- `delete this`。
- 精确背某个编译器的 vtable 布局。
- 参数“固定从右向左压栈”之类 ABI 传说。
- `vector` 固定扩容倍数。
- 大量 `sizeof`、宏和隐式转换谜题。
- main 前执行的编译器扩展。

## 每个主题的最低回答深度

1. 一句正确结论。
2. 标准边界或版本边界。
3. 一个最小例子。
4. 一个常见错误。
5. 一个工程场景。
6. 一个验证方法。

如果只能给定义，仍未达到面试可用状态。
