# 最小 Demo 设计

## 这个 demo 要证明什么
1. 成员函数指针声明后，不能直接 `()` 调用，必须用 `.*` 或 `->*` + 对象
2. `std::function<void()>` 不能直接接成员函数指针
3. `std::thread` 可以直接接成员函数指针（INVOKE 协议）

## 文件结构
```
src/
  bad.cpp        — 错误写法合集（直接体现编译错误）
  good.cpp       — 正确写法合集（lambda / bind / .* 三种方式）
  invoke_demo.cpp — std::thread vs std::function 的行为对比
```

## 关键代码

### bad.cpp — 三处编译错误

```cpp
#include <functional>
#include <thread>

struct RaftNode {
    void RunElectionLoop() {}
    void HeartbeatTick()   {}

    void demo() {
        // ---- 错误 1：成员函数指针不能直接 () 调用 ----
        void (RaftNode::*ptr)() = &RaftNode::RunElectionLoop;
        // ptr();  // ❌ error: must use .* or ->* to call

        // ---- 错误 2：成员函数指针不能直接给 std::function ----
        // std::function<void()> f = &RaftNode::RunElectionLoop;
        // ❌ error: no matching conversion

        // ---- 正确写法留在 good.cpp ----
    }
};
```

### good.cpp — 三种正确绑定方式

```cpp
#include <functional>
#include <iostream>

struct RaftNode {
    int id = 42;
    void RunElectionLoop() {
        std::cout << "[id=" << id << "] RunElectionLoop called\n";
    }
    void HeartbeatTick() {
        std::cout << "[id=" << id << "] HeartbeatTick called\n";
    }

    void demo() {
        // 方式 1：.* 操作符 — 直接调
        void (RaftNode::*mptr)() = &RaftNode::RunElectionLoop;
        (this->*mptr)();

        // 方式 2：lambda 绑定 — 变成 std::function
        std::function<void()> f1 = [this]() { RunElectionLoop(); };
        f1();

        // 方式 3：std::bind 绑定 — 变成 std::function
        std::function<void()> f2 = std::bind(&RaftNode::RunElectionLoop, this);
        f2();
    }
};
```

### invoke_demo.cpp — std::thread 的 INVOKE 协议

```cpp
#include <functional>
#include <thread>
#include <iostream>

struct RaftNode {
    int id;
    void RunElectionLoop() {
        std::cout << "[id=" << id << "] RunElectionLoop in thread\n";
    }
};

int main() {
    RaftNode node{99};

    // std::thread 支持成员函数指针（INVOKE 协议自动绑定 this）
    std::thread t(&RaftNode::RunElectionLoop, &node);
    t.join();

    // std::function<void()> 不支持——必须手动绑定
    // std::function<void()> f = &RaftNode::RunElectionLoop;  // ❌
    std::function<void()> f = [&node]() { node.RunElectionLoop(); };  // ✅
    f();
}
```

## 关键代码解释

**`void (RaftNode::*ptr)()` 怎么读（从里往外）：**
1. `*ptr` — ptr 是指针
2. `RaftNode::*ptr` — ptr 指向 RaftNode 的成员
3. `void (RaftNode::*ptr)()` — ptr 具体指向"返回 void、无参"的那个成员函数

**`(this->*mptr)()` 怎么读：**
- `this` 是对象
- `->*` 是"通过指针访问成员，而这个成员本身也是指针（成员函数指针）"
- `mptr` 是成员函数指针
- 合起来：在 this 对象上，调用 mptr 指向的那个成员函数

**INVOKE 协议是什么：**
标准库有一类函数（`std::thread`、`std::invoke`、`std::async` 等）遵循 INVOKE 协议——它们内部判断第一个参数：
- 如果是普通函数指针 → `func(args...)`
- 如果是成员函数指针 → `(arg1.*func)(args...)` 或 `(arg1->*func)(args...)`
- 如果是函数对象 → `func(args...)`
