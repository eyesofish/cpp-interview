# 03 — 运行和观察

## 快速运行

```bash
cd concept-demo-cpp-int-overflow-trap

# Linux/macOS (g++)
g++ -std=c++17 main.cpp -o main && ./main

# Windows (MSVC)
cl /EHsc /std:c++17 main.cpp && main.exe

# 用 UBSan 检测未定义行为（最推荐！）
g++ -std=c++17 -fsanitize=undefined main.cpp -o main_ubsan && ./main_ubsan
```

## 预期输出（无 UBSan）

```
=== C++ 有符号整数溢出 Demo ===

abs(INT_MIN) = -2147483648        ← 还是负数！！数学上应该是 +2147483648

INT_MAX = 2147483647
INT_MIN = -2147483648
INT_MAX + 1 = -2147483648         ← 正数溢出变最小负数
INT_MIN - 1 = 2147483647          ← 负数溢出变最大正数
INT_MIN + 1 = -2147483647  (看起来还行)
INT_MIN - 1 = 2147483647  (炸了！变成正数 INT_MAX)
-INT_MIN = -2147483648  (也是 UB)

--- 8 位有符号整数补码 ---
范围: [-128, 127]
(int8_t)127 + 1 = -128
(int8_t)-128 - 1 = 127
```

## 预期输出（UBSan 开启后）

```
main.cpp:11:31: runtime error: negation of -2147483648 cannot be represented
    in type 'int'; cast to an unsigned type to negate this value to itself

main.cpp:20:31: runtime error: signed integer overflow: 2147483647 + 1
    cannot be represented in type 'int'

main.cpp:21:31: runtime error: signed integer overflow: -2147483648 - 1
    cannot be represented in type 'int'

main.cpp:27:25: runtime error: signed integer overflow: -2147483648 - 1
    cannot be represented in type 'int'

main.cpp:31:15: runtime error: negation of -2147483648 cannot be represented
    in type 'int'; cast to an unsigned type to negate this value to itself
```

## 观察重点

1. **`abs(INT_MIN)` 返回值是你自己**：`-2147483648` 进去出来还是 `-2147483648`，因为补码里 ~INT_MIN + 1 = INT_MIN
2. **INT_MIN - 1 跑到 INT_MAX**：`-2147483648 - 1 = 2147483647`，负数减到正数——你的 dp 判断 `dp_val >= 0` 就会被骗
3. **UBSan 精确告诉你哪一行有符号溢出**：`signed integer overflow` 这几个字是 C++ 标准允许编译器做任何事的信号
4. **8 位补码范围是 [-128, 127]**：`int8_t` 版本让你更直观看到"最多的正数 + 1 = 最小的负数"

## 现象解释

| 你看到了什么 | 这说明什么 |
|-------------|-----------|
| `abs(INT_MIN)` 还是负数 | 取负的补码操作 `~x + 1` 对于 INT_MIN（全 0 前 1）算完了一圈回到自己 |
| `INT_MAX + 1` 变成 INT_MIN | 补码环：正数溢出下坠到负数 |
| `INT_MIN - 1` 变成 INT_MAX | 补码环反向：负数溢出上弹到正数 |
| UBSan 报 `signed integer overflow` | C++ 标准说这是未定义行为，UBSan 是编译器给你加的"体检" |
| `int8_t(127) + 1 == -128` | 8 位也是同样的补码环，面试里考官一定考你"8 位补码能表示多少个负数" |
