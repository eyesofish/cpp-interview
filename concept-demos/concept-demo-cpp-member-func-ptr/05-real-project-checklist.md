# 真实项目 Checklist

## 真实项目里什么时候会遇到它

### 1. 回调注册表
```cpp
// 你写了一个回调表，想存不同 RaftNode 的成员函数
std::map<std::string, std::function<void()>> callbacks;

// 这样写：
callbacks["election"] = &RaftNode::RunElectionLoop;  // ❌ 编译错误

// 需要改成：
callbacks["election"] = [this]() { RunElectionLoop(); };  // ✅
```

**警觉信号**：看到 `std::function<void()>` 或 `std::function<void(SomeType&)>` 作为回调容器类型，而你想往里塞成员函数指针。

### 2. 事件分发循环
```cpp
// 定时器队列、消息分发器经常用 std::function 做回调
struct Timer {
    std::function<void()> callback;  // 到时间就调
};

// 如果你的 handler 是成员函数：
// timer.callback = &MyClass::onTimeout;  // ❌
timer.callback = [this]() { onTimeout(); };  // ✅
```

**警觉信号**：框架的 `on("event", callback)` 或 `setHandler(fn)` 接口，传成员函数时 IDE 报红。

### 3. 把方法指针当参数传
```cpp
// 你想写一个通用的"重复执行"函数
void repeat(int times, std::function<void()> fn) {
    for (int i = 0; i < times; i++) fn();
}

// repeat(5, &RaftNode::HeartbeatTick);  // ❌
repeat(5, [this]() { HeartbeatTick(); });  // ✅
```

**警觉信号**：你写了一个接受 `std::function` 的工具函数，调用方传的是 `&ClassName::methodName`。

## 怎么快速定位

按顺序查：

1. **看编译错误关键词**：
   - `"must use '.*' or '->*' to call pointer-to-member function"` → 你忘了绑对象
   - `"no matching function for call to 'std::function<...>::function(void (ClassName::*)(...))'"` → 你把成员函数指针直接赋给了 std::function

2. **搜索代码里的 `&ClassName::` 模式** — 如果赋值目标是 `std::function<...>`，就是问题点

3. **看赋值语句左边类型** — 如果是 `std::function<void()>`，右边不能是 `&ClassName::method`

## 怎么避免

写代码时检查：

- [ ] 如果左边是 `std::function<void()>`，右边是不是 `&X::method`？→ 加 lambda 或 bind
- [ ] 如果左边是 `void (X::*)()`，右边是不是普通函数？→ 检查类型匹配
- [ ] 如果 `std::thread` 能编译、`std::function` 不能 → 回忆 INVOKE 协议差异

## 打日志看哪里

这个知识点主要发生在**编译期**，所以"打日志"意义不大。最适合观察的位置：

1. **类型声明处**：
   ```cpp
   void (RaftNode::*ptr)();  // 在这行设断点，看 ptr 的实际值（偏移量）
   ```

2. **调用前**：打印 `&RaftNode::RunElectionLoop` 的值（需要 reinterpret_cast 到 `uintptr_t`），看它是不是一个小偏移量，而不是完整的函数地址

3. **调用时**：`(this->*ptr)()` — 在这里设断点，看 `this` 和 `ptr` 的组合过程

## 一句话记忆
> 成员函数指针是"钥匙"（知道开哪个锁），不是"门禁卡"（已经绑定了你的身份）——`std::function` 要的是门禁卡。
