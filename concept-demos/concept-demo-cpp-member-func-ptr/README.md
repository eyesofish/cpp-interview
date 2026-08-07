# C++ 成员函数指针 vs std::function

## 一句话理解
成员函数指针只存"代码入口偏移量"（缺对象不能调），`std::function` 存"完整的可调用物"（对象+方法绑好了，随时能调）。

## 这个 demo 要解决的问题
1. `void (RaftNode::*)()` 这个类型声明怎么读
2. 为什么 `std::function<void()>` 不能直接接成员函数指针
3. `std::thread` 为什么可以直接接——INVOKE 协议是什么
4. 怎么把成员函数指针变成 `std::function`（lambda / std::bind）

## 文件说明
- `01-concept.md`：人话解释概念
- `02-minimal-demo.md`：展示最小 demo 代码
- `03-run-and-observe.md`：运行步骤和预期输出
- `04-bug-vs-fix.md`：错误版本 vs 正确版本对比
- `05-real-project-checklist.md`：真实项目里的识别和避坑清单

## 最快运行方式
```bash
cd concept-demo-cpp-member-func-ptr/src

# 编译所有 demo
g++ -std=c++17 -pthread bad.cpp -o bad
g++ -std=c++17 -pthread good.cpp -o good
g++ -std=c++17 -pthread invoke_demo.cpp -o invoke_demo

# 依次运行
./bad       # 看编译报错（成员函数指针不能直接给 std::function）
./good      # 看三种正确绑定方式
./invoke_demo  # 看 INVOKE 协议的差异
```

## 你应该重点看哪里
最关键的是：
* `src/bad.cpp` 第 18 行 — 编译错误行，理解为什么不兼容
* `src/good.cpp` 三种绑定方式 — lambda / std::bind / 显式 .* 和 ->*
* `src/invoke_demo.cpp` — std::thread vs std::function 的行为差异
