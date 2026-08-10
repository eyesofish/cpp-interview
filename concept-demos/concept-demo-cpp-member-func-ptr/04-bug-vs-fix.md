# 04 — Bug vs Fix

## Bug 1：缺对象

```cpp
void (RaftNode::*member)() = &RaftNode::run;
member();
```

### Fix

```cpp
(node.*member)();
std::invoke(member, node);
```

## Bug 2：函数签名不匹配

```cpp
std::function<void()> task = member;
```

`member` 仍需要一个 `RaftNode` 对象，而 `void()` 接口不接收参数。

### Fix A：保留对象参数

```cpp
std::function<void(RaftNode&)> task = member;
task(node);
```

### Fix B：提前绑定对象

```cpp
std::function<void()> task = [&node, member] {
    std::invoke(member, node);
};
```

## Bug 3：异步悬空

```cpp
std::thread worker(&RaftNode::run, this);
worker.detach();
```

对象可能先析构。

### Fix

优先结构化并发：持有线程并 `join`，或使用拥有明确取消与生命周期协议的任务系统。共享所有权时也要避免循环引用。
