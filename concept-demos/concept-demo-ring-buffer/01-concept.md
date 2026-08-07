# 01｜概念：三个数字管理一圈数组

## 一句话理解

环形缓冲区其实就是“数组没有弯，指针在末尾假装拐弯”。

## 脑内模型

容量为 3 的数组：

```text
下标                 0       1       2
写入 10,20,30 后    [10]    [20]    [30]
                     ^               ^
                   head        tail 已绕回 0
```

- `head`：下一次从哪里读。
- `tail`：下一次往哪里写。
- `size`：当前有多少个有效元素。
- `capacity`：数组总共有多少个槽位。

每次前进一步都使用：

```text
next = (current + 1) % capacity
```

真正要一直成立的条件叫“不变量”，也就是每次操作后都不能破坏的事实：

```text
0 <= head < capacity
0 <= tail < capacity
0 <= size <= capacity
size == 0        表示空
size == capacity 表示满
```

## 调用链路

```text
调用 offer(value)
  → 检查 size 是否等于 capacity
  → 写入 slots[tail]
  → tail 回绕前进，size + 1
  → 返回成功或失败

调用 poll()
  → 检查 size 是否为 0
  → 读取并清理 slots[head]
  → head 回绕前进，size - 1
  → 返回元素或空
```

入口是 `offer/poll`，核心机制是“数组槽位 + 指针回绕 + size 不变量”。最容易出 bug 的地方是满/空判断和更新顺序。最适合打印日志的是操作前后的 `head/tail/size`。

## 不要这样理解

1. “环形缓冲区是一种链表。”不是；这个版本底层是连续数组，没有节点分配。
2. “`head == tail` 就表示空。”不完整；写满一圈时也可能相等，必须增加 `size`、保留一个空槽，或维护额外标志。
3. “用了环形数组就线程安全。”不是；两个线程同时修改状态仍会数据竞争。
4. “Redis backlog 里一格就是一条命令。”不准确；Redis 的 backlog 更接近带复制 offset 的字节流，一条命令可能跨多个字节位置。

## 它和 Redis 主从复制到底是什么关系

- 全量同步通常借助 RDB 快照把某一时刻的全量数据交给 replica。
- 增量同步持续传输复制命令流；replication backlog 在 master 内存里保留最近一段复制流。
- backlog 使用环形缓冲区，是因为容量固定，并且新数据可以覆盖最老的数据。
- replica 断线重连时带上复制 offset。对应数据还在 backlog 覆盖范围内，就能 partial resync；已经被覆盖，只能 full resync。

所以更严谨的说法是：全量复制复用了 RDB 快照能力；增量复制采用类似 AOF 的命令重放思想，但 replication backlog 不是 AOF 文件。

这个 Demo 采用“满时拒绝写入”，便于证明通用队列语义。Redis backlog 采用“新数据覆盖最老数据”的策略，这是上层写满策略不同，底层回绕机制相同。

## 触发问题的条件

以下情况最容易暴露错误：

1. 容量刚好被写满。
2. `head` 或 `tail` 位于数组最后一个下标。
3. 先读出一部分，再继续写入，迫使下标回绕。
4. 容量为 0 或 1。
5. 并发读写却没有同步措施。
