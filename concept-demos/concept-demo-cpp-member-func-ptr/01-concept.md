# 01 — 概念

## 成员函数指针

```cpp
void (RaftNode::*member)() = &RaftNode::run;
```

它不是普通函数指针。调用时必须提供兼容对象：

```cpp
(node.*member)();
(pointer->*member)();
std::invoke(member, node);
```

其大小和编码由 ABI 决定，尤其在多继承、虚继承和虚函数场景中可能不止一个机器字。

## `std::function`

`std::function` 的签名决定调用方需要提供什么：

```cpp
std::function<void(RaftNode&)> open = member;
open(node);
```

这里没有提前绑定对象。`std::function` 可以调用成员函数指针，因为调用签名保留了对象参数。

如果接口要求 `std::function<void()>`，则必须先把对象放进闭包：

```cpp
std::function<void()> closed = [&node, member] {
    std::invoke(member, node);
};
```

## `std::thread`

`std::thread` 接受可调用对象及参数，因此可以分别传成员函数指针和对象：

```cpp
std::thread worker(member, &node);
```

关键不是“thread 比 function 更聪明”，而是二者接口签名不同：thread 构造函数同时收到了调用目标和参数。

## 生命周期

捕获裸 `this` 或对象引用不会延长对象生命周期。异步任务执行前对象若已析构，会产生悬空访问。真实项目中必须设计 join、取消、所有权或 `weak_ptr` 协议。
