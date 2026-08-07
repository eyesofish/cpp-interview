# C++ 有符号整数溢出 — INT_MIN 陷阱

## 一句话理解
有符号整数溢出不是"算出错数"这么简单——在 C++ 里它是**未定义行为**，编译器有权把你的程序变成任何东西。

## 这个 demo 要解决的问题
1. INT_MIN 取绝对值为什么炸（`abs(INT_MIN)` 还是负数甚至崩）
2. 补码表示里负数比正数多一个：8 位是 [-128, 127]，32 位是 [-2147483648, 2147483647]
3. `dp[i-1][j-x]` 是 INT_MIN 时再 `+ 1` / `- 1` 为什么是炸弹
4. 米哈游面试里问的"8 位补码范围"怎么在脑子里算出来

## 文件说明
- `01-concept.md`：补码直觉、INT_MIN 为什么特殊
- `02-minimal-demo.md`：Demo 代码设计和关键行解释
- `03-run-and-observe.md`：运行步骤和每种编译模式下的输出
- `04-bug-vs-fix.md`：错误逻辑 vs 正确逻辑对比
- `05-real-project-checklist.md`：真实项目里怎么识别和防止

## 最快运行方式
```bash
cd concept-demo-cpp-int-overflow-trap

# 常规模式（看溢出现象）
g++ main.cpp -o main && ./main

# UBSan 模式（看未定义行为被检测出来）
g++ -fsanitize=undefined main.cpp -o main_ubsan && ./main_ubsan

# Windows MSVC
cl /EHsc main.cpp && main.exe
```

## 你应该重点看哪里
最关键的是：
* `main.cpp` 的 `demo_abs_int_min()` 函数 — INT_MIN 取绝对值
* `main.cpp` 的 `demo_dp_trap()` 函数 — DP 里 INT_MIN 再运算
* `04-bug-vs-fix.md` — 错误 vs 正确的最小对比
* **UBSan 输出** — 编译器怎么告诉你"这里溢出"
