# C++ 有符号整数溢出

## 一句话理解

无符号整数按模运算回绕；有符号整数结果超出类型范围时是未定义行为，不能把某次机器上的“绕回值”当作 C++ 规则。

## 这个 demo 解决什么

1. `INT_MIN` 为什么不能在 `int` 中取正的绝对值。
2. 怎样在运算前检查范围，而不是观察溢出后的值。
3. DP 哨兵为什么应与有效数值分离。
4. 怎样用 UBSan 捕获实际执行到的未定义行为。

## 文件

- `01-concept.md`：标准语义与补码直觉。
- `02-minimal-demo.md`：默认安全程序和显式 UB 模式。
- `03-run-and-observe.md`：编译、运行和 sanitizer。
- `04-bug-vs-fix.md`：错误写法与可验证修复。
- `05-real-project-checklist.md`：工程检查表。
- `main.cpp`：默认不执行 UB；只有定义宏时才进入故意失败路径。

## 运行

```bash
cd concept-demos/concept-demo-cpp-int-overflow-trap

# 安全模式
clang++ -std=c++20 -Wall -Wextra -Wpedantic main.cpp -o main
./main

# 故意触发 UB，只在 sanitizer 下运行
clang++ -std=c++20 -DRUN_UNDEFINED_BEHAVIOR \
  -fsanitize=undefined -fno-sanitize-recover=undefined \
  main.cpp -o main-ubsan
./main-ubsan
```

UB 模式没有“正确输出”；唯一可依赖的结论是程序行为未定义，sanitizer 的具体报错文本也可能随工具链变化。
