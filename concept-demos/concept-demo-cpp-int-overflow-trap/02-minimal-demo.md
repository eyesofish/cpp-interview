# 02 — 最小 Demo 设计

## 这个 demo 要证明什么

1. `abs(INT_MIN)` 的返回值是负数甚至直接 UB
2. 从 INT_MIN 再 `-1` 会发生上溢，从 INT_MAX 再 `+1` 会下溢到 INT_MIN
3. DP 里常见的 `dp[i-1][j-x] + 1` 模式，当 dp 值是 INT_MIN 时一加就炸
4. UBSan 能精确抓到溢出位置

## 文件结构

```
main.cpp    ← 一个文件讲完所有 demo 场景
```

## 关键代码

```cpp
#include <cstdio>
#include <climits>
#include <cstdlib>
#include <algorithm>

// ===== Demo 1: INT_MIN 取绝对值的陷阱 =====
void demo_abs_int_min() {
    int x = INT_MIN;          // -2147483648
    int y = std::abs(x);      // 数学上应该是 +2147483648，但 INT_MAX 只有 2147483647
    printf("abs(INT_MIN) = %d\n", y);   // 可能输出 -2147483648（自己！）

    // 面试官追问：为什么 abs(INT_MIN) 还是负数？
    // 因为补码里 -X = ~X + 1
    // INT_MIN = 1000...000 (32个0，最前面一个1)
    // ~INT_MIN = 0111...111 = INT_MAX
    // INT_MAX + 1 = 1000...000 = INT_MIN（溢出回自己！）
}

// ===== Demo 2: 边界溢出演示 =====
void demo_boundary_overflow() {
    printf("INT_MAX = %d\n", INT_MAX);
    printf("INT_MIN = %d\n", INT_MIN);
    printf("INT_MAX + 1 = %d\n", INT_MAX + 1);   // 溢出到 INT_MIN
    printf("INT_MIN - 1 = %d\n", INT_MIN - 1);   // 溢出到 INT_MAX
}

// ===== Demo 3: DP 场景 — INT_MIN 再运算的陷阱 =====
int dp_trap() {
    // 模拟 DP 里用 INT_MIN 表示"不可达"
    int dp_val = INT_MIN;

    // 看起来无害：不可达状态 + 1，想变成"从上一个状态转移消耗1步"
    int next = dp_val + 1;  // INT_MIN + 1，还在 INT_MIN 附近，没炸
    printf("INT_MIN + 1 = %d  (看起来还行)\n", next);

    // 但是！如果某个操作是 -1：
    int boom = dp_val - 1;  // INT_MIN - 1，溢出到 INT_MAX！
    printf("INT_MIN - 1 = %d  (炸了！变成正数 INT_MAX)\n", boom);

    // 更隐蔽的：取负
    int neg = -dp_val;      // -INT_MIN 溢出
    printf("-INT_MIN = %d  (也是 UB)\n", neg);

    return boom;
}

// ===== Demo 4: 8 位补码模型 =====
void demo_8bit_model() {
    printf("\n--- 8 位有符号整数补码 ---\n");
    printf("范围: [%d, %d]\n", INT8_MIN, INT8_MAX);  // -128, 127

    int8_t a = 127;
    int8_t b = a + 1;   // 溢出：127 + 1 = -128
    printf("(int8_t)127 + 1 = %d\n", b);

    int8_t c = -128;
    int8_t d = c - 1;   // 溢出：-128 - 1 = 127
    printf("(int8_t)-128 - 1 = %d\n", d);
}

int main() {
    printf("=== C++ 有符号整数溢出 Demo ===\n\n");

    demo_abs_int_min();
    printf("\n");

    demo_boundary_overflow();
    printf("\n");

    dp_trap();
    demo_8bit_model();

    return 0;
}
```

## 关键代码解释

| 行 | 干了什么 | 为什么重要 |
|----|---------|-----------|
| `int y = std::abs(x)` | 对 INT_MIN 取绝对值 | 返回值溢出，`abs(INT_MIN)` 是 UB |
| `INT_MAX + 1` | 最大正数加 1 | 溢出跑到 INT_MIN，补码环 |
| `INT_MIN - 1` | 最小负数减 1 | 溢出跑到 INT_MAX，也是补码环 |
| `dp_val + 1` vs `dp_val - 1` | INT_MIN 做加减 | `+1` 没事但 `-1` 炸 —— 不是每次溢出都立刻炸 |
| `-dp_val` | INT_MIN 取负 | `~INT_MIN + 1 = INT_MIN`，原地踏步 |
| `int8_t` 的操作 | 8 位类型同样规律 | 面试里常考的"8 位补码范围是 [-128, 127]" |
