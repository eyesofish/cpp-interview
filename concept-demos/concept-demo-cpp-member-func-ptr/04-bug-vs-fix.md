# Bug vs Fix 对比

## 错误版本

```cpp
#include <functional>
#include <iostream>

struct RaftNode {
    int id = 42;
    void RunElectionLoop() {
        std::cout << "[id=" << id << "] RunElectionLoop\n";
    }

    void broken_demo() {
        // 错误 1：成员函数指针直接 () 调用
        void (RaftNode::*ptr)() = &RaftNode::RunElectionLoop;
        // ptr();  // ❌ error: must use '.*' or '->*' to call pointer-to-member function

        // 错误 2：成员函数指针赋给 std::function
        // std::function<void()> f = &RaftNode::RunElectionLoop;
        // ❌ error: no matching function for call to 'std::function<void()>::function(void (RaftNode::*)())'
    }
};

int main() { return 0; }
```

### 运行结果
```
两处编译错误，无法生成可执行文件。
```

### 为什么错
- 错误 1：成员函数指针 = 偏移量，缺 `this` 不能调。编译器明确提示 "must use .* or ->*"
- 错误 2：`std::function<void()>` 的类型擦除机制只接受 "一个能 `()` 调用的东西"，不接受"需要 `.*` 或 `->*` + 对象才能调的东西"

---

## 正确版本

```cpp
#include <functional>
#include <iostream>

struct RaftNode {
    int id = 42;
    void RunElectionLoop() {
        std::cout << "[id=" << id << "] RunElectionLoop\n";
    }

    void fixed_demo() {
        // 方式 1：直接用 .* 调用（不需要 std::function）
        void (RaftNode::*mptr)() = &RaftNode::RunElectionLoop;
        (this->*mptr)();  // ✅

        // 方式 2：lambda 绑定 this，变成 std::function
        std::function<void()> f1 = [this]() { this->RunElectionLoop(); };
        f1();  // ✅

        // 方式 3：std::bind 绑定 this，变成 std::function
        std::function<void()> f2 = std::bind(&RaftNode::RunElectionLoop, this);
        f2();  // ✅
    }
};

int main() {
    RaftNode node;
    node.fixed_demo();
    return 0;
}
```

### 运行结果
```
[id=42] RunElectionLoop
[id=42] RunElectionLoop
[id=42] RunElectionLoop
```

### 为什么对
- 方式 1：`->*` 提供了对象，编译器能合成调用
- 方式 2：lambda 捕获了 `this`，闭包内 `this->RunElectionLoop()` 是完整的调用
- 方式 3：`std::bind` 把 `this` 和成员函数指针提前绑定，返回一个可以直接 `()` 调用的对象

## 最小 diff

```diff
- void (RaftNode::*ptr)() = &RaftNode::RunElectionLoop;
- ptr();                              // ❌ 没有 this 不能调
+ void (RaftNode::*mptr)() = &RaftNode::RunElectionLoop;
+ (this->*mptr)();                    // ✅ 通过 ->* 提供 this

- std::function<void()> f = &RaftNode::RunElectionLoop;   // ❌ 类型不对
+ std::function<void()> f = [this]() { RunElectionLoop(); };  // ✅ lambda 绑了 this
```

## 一句话总结
> 成员函数指针只存"要调哪个方法"，不存"在哪个对象上调"——必须用 `.*` / `->*` / lambda / bind 补上缺失的 `this`。
