# 开源环形数组 / Queue 对照阅读

这个目录放的是从 GitHub 拉下来的开源实现，目的是：

```text
先学我们自己的手搓版 MyQueue
再回头看三方库到底多做了什么
```

不要一上来读这些库。顺序应该是：

1. 先读 `../ring_buffer_queue_cpp_step_by_step.md`
2. 再读 `../no_vector_queue_pointer_step_by_step.md`
3. 自己把 `MyQueue` 敲出来
4. 最后回来看这个目录

---

## 1. 目录里有什么

### rigtorp/SPSCQueue

本地路径：

```text
third_party_examples/rigtorp_SPSCQueue
```

重点文件：

```text
third_party_examples/rigtorp_SPSCQueue/include/rigtorp/SPSCQueue.h
```

来源：

```text
https://github.com/rigtorp/SPSCQueue
```

当前拉取 commit：

```text
1053918
```

这是一个单生产者、单消费者的高性能队列。它底层还是 ring buffer，但它不是给初学者写的，而是给并发和性能场景写的。

---

### boostorg/circular_buffer

本地路径：

```text
third_party_examples/boost_circular_buffer
```

重点文件：

```text
third_party_examples/boost_circular_buffer/include/boost/circular_buffer.hpp
third_party_examples/boost_circular_buffer/include/boost/circular_buffer/base.hpp
```

来源：

```text
https://github.com/boostorg/circular_buffer
```

当前拉取 commit：

```text
5d8bebb
```

这是一个 STL 风格的通用 circular buffer 容器。它不只是 queue，而是一个完整容器。

---

### facebook/folly

本地路径：

```text
third_party_examples/folly_sparse
```

重点文件：

```text
third_party_examples/folly_sparse/folly/ProducerConsumerQueue.h
third_party_examples/folly_sparse/folly/MPMCQueue.h
```

来源：

```text
https://github.com/facebook/folly
```

当前拉取 commit：

```text
063c8b3
```

这里只 sparse checkout 了队列相关头文件，没有完整拉整个 Folly。

---

## 2. 先拿我们的 `MyQueue` 当参照物

我们的手搓版核心状态是：

```cpp
int* data;
int cap;
int head;
int tail;
int size_;
```

核心逻辑是：

```cpp
data[tail] = value;
tail = (tail + 1) % cap;
```

和：

```cpp
head = (head + 1) % cap;
```

这已经是所有 ring buffer 的骨架。

开源库多出来的东西，不是因为环形数组本身变复杂了，而是因为它们要处理真实工程里的问题：

```text
泛型
对象生命周期
异常安全
迭代器
内存分配器
并发
原子操作
缓存行对齐
性能测试
边界语义
```

---

## 3. 看 Boost：从手搓数组到 STL 容器

先打开：

```text
third_party_examples/boost_circular_buffer/include/boost/circular_buffer/base.hpp
```

先看这些位置：

```text
class circular_buffer: 大约 72 行
m_buff / m_first / m_last / m_size: 大约 185-197 行
front(): 大约 462 行
array_one() / array_two(): 大约 566-587 行
size(): 大约 777 行
capacity(): 大约 852 行
构造函数: 大约 1037 行
initialize_buffer(): 大约 2493 行
```

把它和我们的变量对应起来：

| 我们的 MyQueue | Boost circular_buffer | 含义 |
|---|---|---|
| `data` | `m_buff` | 底层数组起点 |
| `cap` | `m_end - m_buff` | 容量 |
| `head` | `m_first` | 逻辑起点 |
| `tail` | `m_last` | 逻辑终点后一位 |
| `size_` | `m_size` | 当前元素数量 |

Boost 比我们多了什么：

```text
1. 它是模板，能存任意类型 T，不只是 int
2. 它支持 allocator，不是简单 new int[k]
3. 它像 STL 容器一样有 iterator
4. 它支持 front/back/operator[]
5. 它支持 array_one/array_two，把环形内容拆成两段连续数组
6. 它支持 linearize，把环形内容整理成一段连续内存
7. 它有异常安全处理，构造失败时会回滚和释放
8. 它有满了之后覆盖旧元素的语义
```

你现在先别读完整文件。先只盯住：

```text
m_buff
m_first
m_last
m_size
```

看到这几个，你就应该能反应过来：

```text
这其实就是我们的 data/head/tail/size_。
```

---

## 4. 看 Folly ProducerConsumerQueue：从单线程到 SPSC 并发

先打开：

```text
third_party_examples/folly_sparse/folly/ProducerConsumerQueue.h
```

重点看这些位置：

```text
构造函数: 大约 47 行
write(): 大约 77 行
read(): 大约 94 行
frontPtr(): 大约 113 行
popFront(): 大约 123 行
isEmpty(): 大约 135 行
isFull(): 大约 140 行
readIndex_ / writeIndex_: 大约 176-177 行
```

它和我们的对应关系：

| 我们的 MyQueue | Folly ProducerConsumerQueue | 含义 |
|---|---|---|
| `data` | `records_` | 底层存储 |
| `head` | `readIndex_` | 读位置 |
| `tail` | `writeIndex_` | 写位置 |
| `push` | `write` | 入队 |
| `pop/front` | `read` / `frontPtr` / `popFront` | 出队和查看 |

Folly 这个类和我们的主要区别：

```text
1. 它面向单生产者、单消费者并发场景
2. readIndex_ 和 writeIndex_ 是 atomic
3. 它不用 size_ 区分空满，而是浪费一个格子
4. 满的判断是 nextWrite == readIndex_
5. 它用 memory_order_acquire/release 保证线程间可见性
6. 它用 placement new 构造对象
7. 它在 read/pop 时显式调用析构函数
8. 它加了 cache line padding，减少伪共享
```

这里最值得你对照的是：

```cpp
nextRecord = currentWrite + 1;
if (nextRecord == size_) {
    nextRecord = 0;
}
```

它没有直接写 `% size_`，但意思一样：

```text
走到末尾后绕回 0。
```

为什么它不维护 `size_`？

因为并发场景下，`size_` 本身也会变成共享状态。它选择“浪费一个格子”来区分空和满。

---

## 5. 看 rigtorp/SPSCQueue：从能用到高性能

先打开：

```text
third_party_examples/rigtorp_SPSCQueue/include/rigtorp/SPSCQueue.h
```

重点看这些位置：

```text
class SPSCQueue: 大约 44 行
析构函数: 大约 92 行
try_push(): 大约 155 行
front(): 大约 168 行
pop(): 大约 179 行
writeIdx_ / readIdx_: 大约 232-235 行
```

它和我们的对应关系：

| 我们的 MyQueue | rigtorp SPSCQueue | 含义 |
|---|---|---|
| `data` | `slots_` | 底层存储 |
| `head` | `readIdx_` | 读位置 |
| `tail` | `writeIdx_` | 写位置 |
| `push` | `push` / `try_push` / `emplace` | 入队 |
| `front` | `front` | 查看队头 |
| `pop` | `pop` | 出队 |

它比我们的手搓版多：

```text
1. 支持任意类型 T
2. 支持 allocator
3. 支持 copy push / move push / emplace
4. 支持阻塞 push 和非阻塞 try_push
5. 析构时会把队列里还活着的对象逐个析构
6. 使用 atomic 处理单生产者单消费者并发
7. 使用 cache line 对齐和 padding
8. 本地缓存 read/write 下标，减少缓存一致性开销
9. 自带测试、benchmark、示例
```

它的 README 明确说底层实现基于 ring buffer，并且专门优化了 false sharing 和 cache coherency traffic。

这一版不是你面试手搓要背的版本。你读它是为了知道：

```text
工程级队列要考虑 CPU 缓存、线程、对象生命周期和测试。
```

---

## 6. Folly MPMCQueue 先别急着读

文件：

```text
third_party_examples/folly_sparse/folly/MPMCQueue.h
```

这个是 multiple producers / multiple consumers，也就是：

```text
多个线程能同时写
多个线程能同时读
```

它比 SPSC 难很多。

可以先只看文件顶部注释和类声明：

```text
MPMCQueue<T>: 大约 49-103 行
构造和内存初始化: 大约 124-170 行
```

先知道它比我们的 `MyQueue` 多了什么：

```text
1. 多生产者多消费者
2. 线性化语义
3. optional blocking
4. 每个 slot 自己管理状态
5. 更复杂的 atomic 协议
6. 动态扩展版本
```

你现在如果硬读这个文件，大概率会被 atomic 和并发协议淹没。先把 Folly 的 `ProducerConsumerQueue.h` 和 rigtorp 的 `SPSCQueue.h` 看懂一部分，再回来看它。

---

## 7. 三方库到底比我们的手搓版多哪些东西

### 第一层：从 `int` 到泛型

我们的：

```cpp
int* data;
```

开源库：

```cpp
template <typename T>
```

难点马上变成：

```text
T 怎么构造？
T 怎么析构？
T 能不能拷贝？
T 能不能移动？
构造 T 的时候抛异常怎么办？
```

---

### 第二层：从 `new[]` 到 allocator

我们的：

```cpp
data = new int[k];
delete[] data;
```

开源库会考虑：

```text
用户能不能自定义内存分配？
分配失败怎么办？
对象构造失败怎么办？
释放时要不要逐个析构？
```

Boost 和 rigtorp 都支持 allocator。

---

### 第三层：从单线程到并发

我们的 `head` / `tail`：

```cpp
int head;
int tail;
```

并发队列：

```cpp
std::atomic<size_t> readIdx_;
std::atomic<size_t> writeIdx_;
```

一旦多线程读写，问题变成：

```text
另一个线程什么时候能看到我写入的数据？
先写数据还是先更新 tail？
memory_order 用 relaxed 还是 acquire/release？
两个线程会不会抢同一个 cache line？
```

这就是 Folly 和 rigtorp 复杂的原因。

---

### 第四层：从 `size_` 到不同空满策略

我们的版本：

```text
size_ == 0 表示空
size_ == cap 表示满
```

Folly / rigtorp 常见版本：

```text
readIndex == writeIndex 表示空
nextWrite == readIndex 表示满
```

代价是：

```text
浪费一个格子
```

好处是：

```text
不用维护共享 size_
并发下更容易做成 lock-free
```

---

### 第五层：从功能题到工程库

我们的 `MyQueue` 只需要：

```text
push
pop
front
empty
full
```

工程库还要：

```text
iterator
const_iterator
copy/move 构造
assign
swap
emplace
allocator
异常安全
测试
benchmark
文档
许可证
跨平台兼容
```

所以你看到开源库很长，不要慌。

先问自己：

```text
它的 data/head/tail/size 对应物在哪里？
它怎么绕回开头？
它怎么判断空和满？
它是不是并发队列？
它怎么管理 T 的生命周期？
```

这五个问题能回答，就算真正读进去了。

---

## 8. 建议阅读路线

### 第一轮：只找核心变量

不要看函数体。

只找：

```text
底层数组是谁？
读下标是谁？
写下标是谁？
容量是谁？
元素数量是谁？
```

### 第二轮：只看 push/write

问：

```text
写到哪里？
怎么判断满？
写完后 tail 怎么走？
```

### 第三轮：只看 pop/read

问：

```text
从哪里读？
怎么判断空？
读完后 head 怎么走？
对象要不要析构？
```

### 第四轮：看它比我们多了什么

按这个顺序看：

```text
模板 T
构造/析构
allocator
异常安全
atomic
cache line padding
测试和 benchmark
```

---

## 9. 最重要的结论

开源库不是把环形数组变成了另一种东西。

它们仍然绕不开这三个问题：

```text
写位置在哪里？
读位置在哪里？
走到末尾怎么回到 0？
```

三方库真正多出来的是工程能力：

```text
让它能存任意类型
让它能安全释放资源
让它能在多线程下工作
让它在 CPU 缓存层面更快
让它有稳定接口、测试和文档
```

你现在要先把 `MyQueue` 写熟，再回来看这些库。否则你看到的只是一堆模板和 atomic。

