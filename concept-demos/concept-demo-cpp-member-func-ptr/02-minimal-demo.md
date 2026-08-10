# 02 — 最小 Demo

## 默认成功

`bad.cpp` 默认只展示类型，不执行非法表达式，因此进入仓库验证。

## 显式失败

分别定义 `SHOW_DIRECT_CALL_ERROR` 或 `SHOW_SIGNATURE_ERROR`，一次只启用一种错误：

```cpp
member();  // 缺少对象

std::function<void()> task = member;
// void() 签名没有位置接收 RaftNode 对象
```

## 正确形式

```cpp
void (RaftNode::*member)() = &RaftNode::run;

(node.*member)();
std::invoke(member, node);

std::function<void(RaftNode&)> open = member;
open(node);

std::function<void()> closed = [&node, member] {
    std::invoke(member, node);
};
closed();
```

不要把“`std::function<void()>` 不匹配”误写成“`std::function` 不支持成员函数指针”。
