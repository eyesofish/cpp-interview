# 环形缓冲区：面试最小可运行 Demo

## 一句话理解

环形缓冲区就是一段固定长度的数组：尾指针走到数组末尾后绕回开头，旧空间被反复利用。

## 这个 Demo 要解决的问题

1. Android/C++ 面试中，手写到什么程度算合格。
2. 为什么必须处理满、空和下标回绕。
3. 怎样用一个最小测试证明实现真的正确，而不是“看起来像对的”。

## 面试认可线

普通手写题的合格版本应在 15～20 分钟内完成：

- 固定容量，构造时拒绝容量为 0。
- `offer`、`poll` 都是 O(1)。
- 明确维护 `head`、`tail`、`size`。
- 满时拒绝写入，空时明确返回失败。
- 下标用 `(index + 1) % capacity` 回绕。
- 能现场跑通“写满 → 拒绝 → 读一个 → 再写一个 → 按 FIFO 读完”。
- 主动说明当前版本不是线程安全的。

不要求第一版就写多线程、无锁 CAS、内存屏障或 Redis 的字节偏移协议。这些是追问，不是基础正确性的替代品。

## 文件说明

- `01-concept.md`：建立脑内模型，并说明它与 Redis replication backlog 的关系。
- `02-minimal-demo.md`：拆解 C++ 和 Java 正确版本。
- `03-run-and-observe.md`：编译、运行和观察输出。
- `04-bug-vs-fix.md`：演示 `head == tail` 的经典歧义。
- `05-real-project-checklist.md`：面试和真实项目检查清单。
- `cpp/`：C++17 的错误版与正确版。
- `java/`：Java 的错误版与正确版。

## 最快运行方式

```powershell
cd concept-demo-ring-buffer
g++ -std=c++17 -Wall -Wextra -pedantic cpp/RingBufferDemo.cpp -o cpp/ring_buffer_demo.exe
./cpp/ring_buffer_demo.exe

javac -d java/out java/RingBufferDemo.java
java -cp java/out RingBufferDemo
```

## 你应该重点看哪里

- 正确版中的三个状态：`head`、`tail`、`size`。
- 写入和读取后更新状态的顺序。
- 输出中 `40` 被拒绝一次，又在读取 `10` 后成功写入，证明槽位确实被循环复用。

建议先自己限时手写，再对照代码，不要背整份实现。
