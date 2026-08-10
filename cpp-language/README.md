# C++ Language

## 主线

- 对象生命周期、RAII 和异常安全。
- `const` / `constexpr`、引用、值类别和移动语义。
- 智能指针与所有权。
- STL 容器、迭代器失效和复杂度。
- 模板基础、类型擦除和回调。
- C++17/20 常用能力：`string_view`、`span`、结构化绑定、concepts、coroutines 的适用边界。

推荐先读：

1. [`learning-dangling-stringview/00_README.md`](learning-dangling-stringview/00_README.md)
2. [`scope/RAII作用域锁傻瓜教程.md`](scope/RAII作用域锁傻瓜教程.md)
3. `smart-ptr/` 和其他最小实验

## 降级为识别项

- `register`、`auto_ptr` 和 C++98 所有权转移语义。
- 依赖特定 ABI 的 `this`、vptr、寄存器和参数传递细节。
- `delete this`、main 前扩展钩子等危险或非可移植技巧。
- 只为语法谜题存在、无法映射到工程问题的冷门写法。

## 实验要求

- 说明所需语言标准和平台限制。
- UB 示例必须明确标记，并优先用 sanitizer 展示。
- 头文件应自包含。
- 新示例优先使用标准头和 RAII，不用 `bits/stdc++.h` 或裸 `new/delete` 充当现代工程范式。
