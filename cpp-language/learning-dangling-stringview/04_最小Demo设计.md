# 04 最小 Demo 设计

## 目标
用一个单文件 C++ demo 演示：
- 危险的 `const char*`
- 危险的 `std::string_view`
- 正确的 owner 写法

## 预期行为
- 每个 case 有清晰标记
- 危险 case 在拿到 `p` / `sv` 后调用 `disturbMemory()`
- 正确 case 使用 `std::string owner` 接住返回值

## 设计原则
1. 代码要足够短，便于手写和讲解
2. 要能体现“临时对象离开语句就死”
3. 要尽量让错误更容易暴露

## 最小结构
- `makeString()`
- `disturbMemory()`
- `badConstCharPtr()`
- `badStringView()`
- `goodOwner()`
- `main()`

## 证明点
如果输出乱码、旧值，或者 ASan 报错，就说明借用临时对象的写法不安全。

## 自检问题
为什么 `disturbMemory()` 只能“帮助暴露问题”，不能“修复问题”？

