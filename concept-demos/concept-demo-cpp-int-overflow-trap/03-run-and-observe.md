# 03 — 运行和观察

## 安全模式

```bash
clang++ -std=c++20 -Wall -Wextra -Wpedantic main.cpp -o main
./main
```

观察重点：

- `int` 的实际上下界由 `numeric_limits` 输出。
- `magnitude(INT_MIN)` 在 `int64_t` 中得到可表示结果。
- `checkedAdd(INT_MAX, 1)` 返回失败，不执行有符号溢出。
- `uint32_t` 最大值加一按标准回到 0。

## UBSan 模式

```bash
clang++ -std=c++20 -DRUN_UNDEFINED_BEHAVIOR \
  -fsanitize=undefined -fno-sanitize-recover=undefined \
  main.cpp -o main-ubsan
./main-ubsan
```

程序会故意执行 `INT_MAX + 1`。UBSan 应报告 signed integer overflow 并终止；文件名、行号和措辞取决于编译器版本。

## 不要做

不要在无 sanitizer 模式下记录“预期回绕输出”。一旦表达式是 UB，任何具体结果都不能作为测试 oracle。

## UBSan 的边界

- 只能报告运行时实际执行到的已插桩路径。
- 不能证明未覆盖路径没有问题。
- 不能替代输入边界分析、静态分析和代码审查。
