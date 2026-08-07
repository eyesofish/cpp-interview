# learning_dangling_borrow 带读笔记

## 1. 字符串传递：三种老办法 → string_view
1. 理解 const std::string& 的隐式构造开销
    - [x] **前置 1.P1** 临时对象什么时候构造、什么时候析构
    - [x] **主问 1.Q1** `f("hello")` 里到底创建了几个对象？
2. 理解 const char* 丢长度
    - [x] **前置 1.P2** strlen 为什么是 O(n)
    - [x] **主问 1.Q2** 拿 `const char*` 传参，函数内部想取长度怎么办
3. 理解 const char* + size_t
    - [x] **前置 1.P3** 为什么 string 内部存的是指针+长度
    - [x] **主问 1.Q3** 三层 if 判字符串相等，用哪种传参最省？
4. 理解 string_view 怎么省掉了上面三种的毛病
    - [x] **主问 1.Q4** string_view 构造时到底做了什么

## 2. 临时对象与生命周期
5. 临时对象活到哪一行
    - [x] **前置 2.P1** 完整表达式是什么
    - [x] **主问 2.Q1** `const char* p = makeString().c_str();` 分号后 p 指什么
6. string_view 悬空
    - [x] **主问 2.Q2** `string_view sv = makeString();` 为什么 sv 立刻悬空

## 3. owner 接住 vs 借用
7. 左值 owner 为什么安全
    - [x] **主问 3.Q1** `string owner = makeString(); string_view sv = owner;` sv 为什么会安全
8. owner 修改导致失效
    - [x] **主问 3.Q2** owner.append 后原 string_view 还能用吗

## 4. 高压追问
9. 编译器能不能直接报错
    - [x] **主问 4.Q1** 为什么编译器不帮你检测 dangling string_view
10. 真实项目哪里会有这种 bug
    - [x] **主问 4.Q2** 举三个真实场景

> 带读笔记（已讨论）
>
> - **关于 string_view 本质的理解**: `string_view` = `const char*` + `size_t` 焊成一个对象，不拥有数据，没有析构函数。它统一了三种老派传参方式（`const string&` 隐式分配、`const char*` 丢长度、`const char* + len` 人肉一致性），零开销。
> - **关于悬空的本质**: view/指针的寿命 > 所借用对象的寿命 → 悬空。具体原因（析构/rehash/reallocation）是细节，核心不变。
> - **可复用模式**: 函数参数用 `string_view` 是安全的（短期借用，函数返回即销毁）。存储成员/长期持有用 `std::string`（owner 自保）。临时变量必须用 owner 变量接住再借。
> - **Trade-off**: C++ 的零开销原则 = 编译器不替你检查生命周期，你自己管。Rust 在编译期拦住，代价是 borrow checker 整个系统。这是语言哲学的差异，不是谁比谁蠢。
> - **关键纠正**: `c_str()` 和 `string_view` 接不住临时对象——只接住了地址数字，不是对象本身。只有 `std::string` 能接住 `std::string`。
