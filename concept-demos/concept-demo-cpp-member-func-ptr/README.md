# C++ 成员函数指针与可调用对象

## 一句话理解

成员函数指针描述“调用哪个类成员”，调用时还需要对象。`std::function` 是否需要提前绑定对象，取决于它的函数签名。

## 核心例子

```cpp
void (RaftNode::*member)() = &RaftNode::run;

std::function<void(RaftNode&)> open = member;
open(node);  // 对象在调用时传入

std::function<void()> closed = [&node, member] {
    std::invoke(member, node);
};
closed();    // 对象已捕获
```

## 运行

```bash
cd concept-demos/concept-demo-cpp-member-func-ptr/src

clang++ -std=c++20 -Wall -Wextra -Wpedantic bad.cpp -o bad
clang++ -std=c++20 -Wall -Wextra -Wpedantic good.cpp -o good
clang++ -std=c++20 -Wall -Wextra -Wpedantic -pthread invoke_demo.cpp -o invoke-demo

./bad
./good
./invoke-demo

# 分别打开两种故意失败的代码
clang++ -std=c++20 -DSHOW_DIRECT_CALL_ERROR bad.cpp -o bad
clang++ -std=c++20 -DSHOW_SIGNATURE_ERROR bad.cpp -o bad
```

成员函数指针的机器表示由 ABI 决定，不能统一描述成“函数地址”或“虚表偏移量”。
