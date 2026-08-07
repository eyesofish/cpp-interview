# C++ 线程间 Lock-Free Queue 任务树：先做 SPSC

这份文档是实践用的，不是一次读完的。

范围先收窄：

```text
线程之间
单生产者 Single Producer
单消费者 Single Consumer
固定容量
ring buffer
try_push / try_pop
不做进程间
不做 MPMC
```

也就是先做：

```cpp
MySPSCQueue<int>
```

推荐提问模板：

```text
我现在只做 [LF?.?] 这一项。请你只解释这个点，先问我一个小问题，等我回答后再继续。不要提前讲后面的内容。
```

使用规则：

- [ ] 一次只读一个 checkbox。
- [ ] 不懂当前点，不进入下一个点。
- [ ] 如果被某个 atomic / memory_order 卡住，就在当前点 DFS。
- [ ] 先做 SPSC，不要跳到 MPMC。
- [ ] 先做线程间，不要跳到进程间。

---

## 0. 总地图

这篇的目标不是“会背无锁队列”，而是把普通环形队列升级成线程间 SPSC 队列。

任务树：

- [ ] [LF0] 明确范围：线程间，不是进程间
- [ ] [LF1] 明确范围：SPSC，不是 MPMC
- [ ] [LF2] 区分 lock-free / mutex / wait-free
- [ ] [LF3] 看普通 `MyQueue` 为什么多线程会数据竞争
- [ ] [LF4] 把 `head/tail` 换成 atomic
- [ ] [LF5] 不维护共享 `size_`，改用空一格
- [ ] [LF6] 写满判断：`nextTail == head`
- [ ] [LF7] 写空判断：`head == tail`
- [ ] [LF8] 理解 `memory_order_relaxed`
- [ ] [LF9] 理解 `memory_order_release`
- [ ] [LF10] 理解 `memory_order_acquire`
- [ ] [LF11] 写 `try_push`
- [ ] [LF12] 写 `try_pop`
- [ ] [LF13] 写两个线程测试
- [ ] [LF14] 看 false sharing 和 cache line padding
- [ ] [LF15] 最终组装 `MySPSCQueue<int>`
- [ ] [LF16] 再问：为什么这还不是 MPMC
- [ ] [LF17] 再问：为什么这还不是进程间队列

---

## [LF0] 明确范围：线程间，不是进程间

目标：

- [ ] 你知道线程共享同一个进程地址空间。
- [ ] 你知道进程间队列需要共享内存或 IPC。
- [ ] 你先不碰进程间。

线程间：

```text
同一个进程
两个线程
共享同一块 heap 内存
std::atomic 可以直接协调
```

进程间：

```text
不同进程
地址空间不同
需要 shared memory / mmap / shm
对象生命周期和崩溃恢复更麻烦
```

问 CodeX：

```text
我现在只做 [LF0]。请你只解释线程间队列和进程间队列的区别，不要讲 atomic。
```

自测：

- [ ] 两个线程能不能直接访问同一个 `queue` 对象？
- [ ] 两个进程能不能直接访问同一个普通指针？
- [ ] 这篇为什么先不做进程间？

DFS 小岔路：

- [ ] `std::thread` 创建的是线程还是进程？
- [ ] 进程间为什么普通指针没意义？

---

## [LF1] 明确范围：SPSC，不是 MPMC

目标：

- [ ] 你知道 SPSC 是一个生产者、一个消费者。
- [ ] 你知道 MPMC 是多个生产者、多个消费者。
- [ ] 你知道 SPSC 是无锁队列最适合入门的版本。

SPSC：

```text
一个线程只 push
一个线程只 pop
```

MPMC：

```text
多个线程可能同时 push
多个线程可能同时 pop
```

问 CodeX：

```text
我现在只做 [LF1]。请你只讲为什么 SPSC 比 MPMC 简单，并用 head/tail 的所有权解释。
```

自测：

- [ ] SPSC 里谁主要写 `tail`？
- [ ] SPSC 里谁主要写 `head`？
- [ ] 为什么两个 producer 同时写 `tail` 会更麻烦？

DFS 小岔路：

- [ ] SPSC 和 MPSC 差在哪里？
- [ ] MPMC 为什么需要 CAS 或更复杂的协议？

---

## [LF2] 区分 lock-free / mutex / wait-free

目标：

- [ ] 你知道 mutex 是加锁。
- [ ] 你知道 lock-free 不等于“完全不会等待”。
- [ ] 你知道 wait-free 比 lock-free 更强。

先记粗略版：

```text
mutex: 可能阻塞，线程拿不到锁就等
lock-free: 系统整体会继续前进，不靠互斥锁
wait-free: 每个线程都能在有限步内完成
```

这篇做的是：

```text
SPSC lock-free bounded queue
```

问 CodeX：

```text
我现在只做 [LF2]。请你只用排队买奶茶的类比解释 mutex / lock-free / wait-free。
```

自测：

- [ ] lock-free 是不是一定没有循环重试？
- [ ] lock-free 是不是一定比 mutex 快？
- [ ] wait-free 和 lock-free 哪个更强？

DFS 小岔路：

- [ ] `try_push` 失败算不算阻塞？
- [ ] bounded queue 满了返回 false 算不算 lock-free？

---

## [LF3] 普通 `MyQueue` 为什么多线程会数据竞争

目标：

- [ ] 你知道普通 `int head/tail/size_` 多线程读写会 data race。
- [ ] 你知道 data race 是未定义行为。
- [ ] 你知道不能靠“看起来能跑”判断正确。

普通版本：

```cpp
int head;
int tail;
int size_;
```

如果一个线程 `push`，另一个线程 `pop`，它们会同时读写共享状态。

问 CodeX：

```text
我现在只做 [LF3]。请你只用普通 MyQueue 的 push/pop 举例说明什么是 data race。
```

自测：

- [ ] `tail` 被谁读？
- [ ] `head` 被谁读？
- [ ] `size_` 为什么在两个线程之间特别麻烦？

DFS 小岔路：

- [ ] data race 和 race condition 是不是一回事？
- [ ] 为什么 `volatile` 不能解决这个问题？

---

## [LF4] 把 `head/tail` 换成 atomic

目标：

- [ ] 你知道 `head/tail` 要变成 `std::atomic<size_t>`。
- [ ] 你知道 atomic 解决的是并发读写的基本安全问题。
- [ ] 你知道 atomic 不会自动帮你设计队列协议。

状态变成：

```cpp
std::atomic<size_t> head;
std::atomic<size_t> tail;
```

底层数组先用简单版：

```cpp
std::vector<int> buffer;
```

问 CodeX：

```text
我现在只做 [LF4]。请你只讲为什么 head/tail 要用 atomic，不要讲 memory_order。
```

自测：

- [ ] `head` 是谁主要写？
- [ ] `tail` 是谁主要写？
- [ ] 为什么另一个线程仍然需要读对方写的下标？

DFS 小岔路：

- [ ] atomic 是不是等于加锁？
- [ ] atomic load/store 是什么意思？

---

## [LF5] 不维护共享 `size_`，改用空一格

目标：

- [ ] 你知道多线程下共享 `size_` 会变复杂。
- [ ] 你知道 SPSC 常用“浪费一个格子”区分空和满。
- [ ] 你知道真实可用容量是 `capacity - 1`。

不用：

```cpp
int size_;
```

改用：

```text
head == tail 表示空
nextTail == head 表示满
```

代价：

```text
数组开 N 格，最多存 N - 1 个元素
```

问 CodeX：

```text
我现在只做 [LF5]。请你只解释为什么无锁 SPSC 里我们先不用共享 size_，而是空一格。
```

自测：

- [ ] `head == tail` 表示什么？
- [ ] `nextTail == head` 表示什么？
- [ ] 容量为 5 的数组最多存几个元素？

DFS 小岔路：

- [ ] 为什么普通单线程版可以维护 `size_`？
- [ ] 如果一定要维护 size，需要什么额外同步？

---

## [LF6] 写满判断：`nextTail == head`

目标：

- [ ] 你知道 producer 写入前要算 `nextTail`。
- [ ] 你知道 `nextTail == head` 表示没有空位。
- [ ] 你知道满了 `try_push` 返回 `false`。

只看：

```cpp
size_t currentTail = tail.load(...);
size_t nextTail = (currentTail + 1) % capacity;

if (nextTail == head.load(...)) {
    return false;
}
```

问 CodeX：

```text
我现在只做 [LF6]。请你只用 5 格数组让我手推 nextTail == head 为什么表示满。
```

自测：

- [ ] `currentTail` 是现在要写的位置。
- [ ] `nextTail` 是写完后 tail 应该去的位置。
- [ ] 为什么不是 `tail == head` 表示满？

DFS 小岔路：

- [ ] 空一格策略浪费的是哪个格子？
- [ ] `capacity` 应该是数组长度还是可用容量？

---

## [LF7] 写空判断：`head == tail`

目标：

- [ ] 你知道 consumer 弹出前要看 `head` 和 `tail`。
- [ ] 你知道相等表示没有元素可读。
- [ ] 你知道空了 `try_pop` 返回 `false`。

只看：

```cpp
size_t currentHead = head.load(...);

if (currentHead == tail.load(...)) {
    return false;
}
```

问 CodeX：

```text
我现在只做 [LF7]。请你只讲为什么 head == tail 在空一格策略里表示空。
```

自测：

- [ ] `head` 是现在要读的位置。
- [ ] `tail` 是下一个要写的位置。
- [ ] 为什么 `head == tail` 不再表示满？

DFS 小岔路：

- [ ] 空队列和刚构造完成时的状态是什么？
- [ ] pop 到最后一个元素后，下标会变成什么？

---

## [LF8] 理解 `memory_order_relaxed`

目标：

- [ ] 你知道 relaxed 保证 atomic 本身不发生 data race。
- [ ] 你知道 relaxed 不保证跨线程的先后可见性。
- [ ] 你知道自己线程只读自己写的下标时常用 relaxed。

粗略版：

```text
relaxed = 这个 atomic 读写是安全的，但不帮你同步别的内存。
```

问 CodeX：

```text
我现在只做 [LF8]。请你只讲 relaxed，不要讲 release/acquire。用“只看自己的计数器”类比。
```

自测：

- [ ] relaxed 是否保证 atomic 操作本身安全？
- [ ] relaxed 是否保证另一个线程一定看到 buffer 写入？
- [ ] producer 读自己的 `tail` 可不可以 relaxed？

DFS 小岔路：

- [ ] relaxed 会不会重排？
- [ ] 为什么不是所有 load/store 都用 relaxed？

---

## [LF9] 理解 `memory_order_release`

目标：

- [ ] 你知道 producer 写完数据后，更新 `tail` 要 release。
- [ ] 你知道 release 的意思是“我之前写的数据要对别人可见”。
- [ ] 你知道 release 通常和 acquire 配对。

producer 的顺序：

```text
1. buffer[currentTail] = value
2. tail.store(nextTail, memory_order_release)
```

问 CodeX：

```text
我现在只做 [LF9]。请你只讲为什么 producer 更新 tail 时要 release，而不是先更新 tail 再写 buffer。
```

自测：

- [ ] release 放在写 `buffer` 前还是后？
- [ ] release 是给谁看的？
- [ ] 如果先更新 `tail`，consumer 可能看到什么？

DFS 小岔路：

- [ ] release 能不能单独发挥完整同步作用？
- [ ] release 和 mutex unlock 有什么类比关系？

---

## [LF10] 理解 `memory_order_acquire`

目标：

- [ ] 你知道 consumer 读取 producer 的 `tail` 要 acquire。
- [ ] 你知道 acquire 的意思是“看到 tail 后，也能看到 tail 之前发布的数据”。
- [ ] 你知道 acquire 通常和 release 配对。

consumer 的顺序：

```text
1. tail.load(memory_order_acquire)
2. 读取 buffer[currentHead]
```

问 CodeX：

```text
我现在只做 [LF10]。请你只讲为什么 consumer 读 tail 时要 acquire，和 producer 的 release 怎么配对。
```

自测：

- [ ] acquire 是读还是写？
- [ ] consumer acquire 读取哪个下标？
- [ ] acquire 之后为什么可以安全读 `buffer[currentHead]`？

DFS 小岔路：

- [ ] acquire 和 release 是不是锁？
- [ ] producer 读 `head` 时为什么也可能要 acquire？

---

## [LF11] 写 `try_push`

目标：

- [ ] 你能写 SPSC 的入队。
- [ ] 你知道写数据在 release-store `tail` 之前。
- [ ] 你知道满了返回 `false`。

只敲当前片段：

```cpp
bool try_push(int value) {
    size_t currentTail = tail.load(std::memory_order_relaxed);
    size_t nextTail = (currentTail + 1) % capacity;

    if (nextTail == head.load(std::memory_order_acquire)) {
        return false;
    }

    buffer[currentTail] = value;
    tail.store(nextTail, std::memory_order_release);
    return true;
}
```

问 CodeX：

```text
我现在只做 [LF11]。请你只检查 try_push 的顺序，先让我解释为什么写 buffer 必须在 tail.store release 之前。
```

自测：

- [ ] 为什么读自己的 `tail` 用 relaxed？
- [ ] 为什么读对方的 `head` 用 acquire？
- [ ] 为什么写完数据后才发布 `tail`？

DFS 小岔路：

- [ ] `try_push` 满了为什么不等待？
- [ ] `value` 如果不是 int，而是对象，会发生什么新问题？

---

## [LF12] 写 `try_pop`

目标：

- [ ] 你能写 SPSC 的出队。
- [ ] 你知道先 acquire 读取 `tail`，确认有数据。
- [ ] 你知道读完后 release-store `head`。

只敲当前片段：

```cpp
bool try_pop(int& out) {
    size_t currentHead = head.load(std::memory_order_relaxed);

    if (currentHead == tail.load(std::memory_order_acquire)) {
        return false;
    }

    out = buffer[currentHead];
    size_t nextHead = (currentHead + 1) % capacity;
    head.store(nextHead, std::memory_order_release);
    return true;
}
```

问 CodeX：

```text
我现在只做 [LF12]。请你只检查 try_pop 的顺序，先问我为什么 out = buffer[currentHead] 必须在 head.store release 之前。
```

自测：

- [ ] 为什么读自己的 `head` 用 relaxed？
- [ ] 为什么读对方的 `tail` 用 acquire？
- [ ] 为什么读完数据后才发布新的 `head`？

DFS 小岔路：

- [ ] 为什么 `pop` 用 `int& out` 而不是返回 `int`？
- [ ] 如果队列能存任意对象，pop 时要不要析构旧对象？

---

## [LF13] 写两个线程测试

目标：

- [ ] 你能用一个 producer 线程不断 push。
- [ ] 你能用一个 consumer 线程不断 pop。
- [ ] 你能验证顺序和数量正确。

测试思路：

```text
producer: push 1..N
consumer: pop N 个数，检查递增
```

不要先写复杂 benchmark。

问 CodeX：

```text
我现在只做 [LF13]。请你只带我写一个最小两线程测试：producer push 1..10000，consumer 检查递增。一次只给一小段。
```

自测：

- [ ] producer 只调用 `try_push`。
- [ ] consumer 只调用 `try_pop`。
- [ ] consumer 看到的顺序应该递增。
- [ ] 满或空时循环重试，不睡眠也可以先接受。

DFS 小岔路：

- [ ] 测试里 busy-wait 会不会浪费 CPU？
- [ ] 怎么用 `std::this_thread::yield()` 降低空转？

---

## [LF14] 看 false sharing 和 cache line padding

目标：

- [ ] 你知道 head 和 tail 在不同线程频繁读写。
- [ ] 你知道它们如果落在同一个 cache line 会互相拖慢。
- [ ] 你知道 padding 是性能优化，不是第一版正确性核心。

第一版可以先不写 padding。

后面可以考虑：

```cpp
alignas(64) std::atomic<size_t> head;
alignas(64) std::atomic<size_t> tail;
```

问 CodeX：

```text
我现在只做 [LF14]。请你只用两个同桌反复抢同一本草稿纸的类比解释 false sharing。
```

自测：

- [ ] false sharing 是正确性问题还是性能问题？
- [ ] `alignas(64)` 大概想对齐什么？
- [ ] 为什么第一版可以先不加？

DFS 小岔路：

- [ ] cache line 是什么？
- [ ] 为什么 rigtorp/Folly 会很在意 padding？

---

## [LF15] 最终组装 `MySPSCQueue<int>`

目标：

- [ ] 你已经理解 `[LF5]` 到 `[LF12]`。
- [ ] 你现在才看完整类。
- [ ] 你能指出每行对应哪个节点。

最小线程间 SPSC 版本：

```cpp
#include <atomic>
#include <cstddef>
#include <vector>

class MySPSCQueue {
private:
    std::vector<int> buffer;
    const size_t capacity;
    std::atomic<size_t> head;
    std::atomic<size_t> tail;

public:
    explicit MySPSCQueue(size_t usableCapacity)
        : buffer(usableCapacity + 1),
          capacity(usableCapacity + 1),
          head(0),
          tail(0) {
    }

    bool try_push(int value) {
        size_t currentTail = tail.load(std::memory_order_relaxed);
        size_t nextTail = (currentTail + 1) % capacity;

        if (nextTail == head.load(std::memory_order_acquire)) {
            return false;
        }

        buffer[currentTail] = value;
        tail.store(nextTail, std::memory_order_release);
        return true;
    }

    bool try_pop(int& out) {
        size_t currentHead = head.load(std::memory_order_relaxed);

        if (currentHead == tail.load(std::memory_order_acquire)) {
            return false;
        }

        out = buffer[currentHead];
        size_t nextHead = (currentHead + 1) % capacity;
        head.store(nextHead, std::memory_order_release);
        return true;
    }

    bool empty() const {
        return head.load(std::memory_order_acquire) ==
               tail.load(std::memory_order_acquire);
    }

    size_t max_size() const {
        return capacity - 1;
    }
};
```

问 CodeX：

```text
我现在只做 [LF15]。请你不要重写代码，只让我把 MySPSCQueue 的每一段对应回 LF4-LF12。
```

自测：

- [ ] `usableCapacity + 1` 是为了空一格。
- [ ] `head == tail` 是空。
- [ ] `nextTail == head` 是满。
- [ ] `try_push` 先写数据，再 release `tail`。
- [ ] `try_pop` 先读数据，再 release `head`。

DFS 小岔路：

- [ ] 这个类能不能多个 producer 同时用？
- [ ] 这个类能不能多个 consumer 同时用？
- [ ] 这个类能不能跨进程用？

---

## [LF16] 为什么这还不是 MPMC

目标：

- [ ] 你知道这个类只能 SPSC。
- [ ] 你知道多个 producer 会同时竞争 `tail`。
- [ ] 你知道多个 consumer 会同时竞争 `head`。

当前协议依赖：

```text
只有 producer 写 tail
只有 consumer 写 head
```

如果多个 producer 同时写 `tail`，就需要：

```text
CAS
ticket
per-slot sequence
更复杂的冲突处理
```

问 CodeX：

```text
我现在只做 [LF16]。请你只讲为什么两个 producer 同时 try_push 会破坏这个 SPSC 实现。
```

自测：

- [ ] 谁写 `tail`？
- [ ] 两个 producer 同时读到同一个 `tail` 会怎样？
- [ ] 为什么 MPMC 不是简单把 load/store 换成 CAS 就完事？

DFS 小岔路：

- [ ] Michael-Scott queue 是什么方向？
- [ ] Folly MPMCQueue 为什么复杂？

---

## [LF17] 为什么这还不是进程间队列

目标：

- [ ] 你知道线程共享普通 heap，进程不共享。
- [ ] 你知道进程间要用 shared memory。
- [ ] 你知道对象、指针、崩溃恢复都会变复杂。

这个类里：

```cpp
std::vector<int> buffer;
```

它是当前进程里的 heap 内存。另一个进程不能直接用这个地址。

进程间版本至少要考虑：

```text
shared memory
fixed layout
不能存普通进程内指针
跨进程 atomic 是否可用
初始化和销毁协议
一个进程崩溃时怎么办
```

问 CodeX：

```text
我现在只做 [LF17]。请你只解释为什么这个 MySPSCQueue 只能线程间用，不能直接跨进程用。
```

自测：

- [ ] 普通 `std::vector` 的内存在哪个进程里？
- [ ] 另一个进程能不能直接理解这个 vector 的内部指针？
- [ ] 进程间为什么需要 shared memory？

DFS 小岔路：

- [ ] shared memory 里能不能放 `std::vector`？
- [ ] 进程崩溃后队列状态怎么恢复？

---

## 结束条件

你不需要一次勾完。

真正完成这篇文档的标准是：

- [ ] 你能解释为什么先做 SPSC。
- [ ] 你能解释为什么线程间比进程间简单。
- [ ] 你能解释为什么不用共享 `size_`。
- [ ] 你能手推 `head == tail` 和 `nextTail == head`。
- [ ] 你能说清楚 release/acquire 配对。
- [ ] 你能独立写出 `try_push`。
- [ ] 你能独立写出 `try_pop`。
- [ ] 你能说明为什么它不是 MPMC。
- [ ] 你能说明为什么它不是进程间队列。

