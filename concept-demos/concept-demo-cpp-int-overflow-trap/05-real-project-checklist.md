# 05 — 真实项目 Checklist

## 真实项目里什么时候会遇到它

看到这些场景要警觉：

1. **DP 题或最短路径里用 INT_MIN / INT_MAX 做哨兵**：写 `dp[i] = INT_MIN` 然后后面 `dp[i] + weight`——这是最常见的坑。LeetCode 上至少几十道 DP 题有潜在的 INT_MIN 溢出问题。

2. **`std::abs()` 调用**：任何地方写 `abs(x)` 而 x 可能是 INT_MIN 的，全都有 UB。`abs(INT_MIN)` 在 C++ 标准里是未定义行为。

3. **数值反转逻辑**：`-x`、`~x + 1` 这类对 INT_MIN 操作。面试里考你"怎么反转一个 int"的时候，正确答案的第一步必须是"检查是不是 INT_MIN"。

4. **二分查找取中值**：`(l + r) / 2` 当 l 和 r 都在 INT_MAX 附近时会溢出。正确写法：`l + (r - l) / 2`。

5. **所有涉及绝对值、乘法、取负的循环内操作**：对 INT_MIN 做这三件事中的任一件就可能溢出。

## 怎么快速定位

按顺序查：

1. **全局搜 `INT_MIN`**：找到所有使用 INT_MIN 的地方，追踪每个使用点附近的 `+`、`-`、`*`、`abs`、取负操作
2. **搜 `std::abs`**：检查参数是否可能为 INT_MIN
3. **搜 `-x` 或 `-dp`**：检查变量是否可能为 INT_MIN
4. **加 UBSan 跑一遍全量测试**：`-fsanitize=undefined` 会把所有溢出点打印出来

## 怎么避免

写代码时检查：

- [ ] DP 哨兵用 `INT_MIN / 2` 而不是 `INT_MIN`（留一半范围给加减法）
- [ ] 或者用 `long long` 存 DP 值（9e18 的范围几乎用不完）
- [ ] 或者用 `std::optional<int>` / bool 数组单独标记不可达
- [ ] `abs(x)` 前加 `assert(x != INT_MIN)` 或 `if (x == INT_MIN) return INT_MAX`
- [ ] 二分中值用 `left + (right - left) / 2`
- [ ] 任何对 INT_MIN 取负的操作先检查：`if (x == INT_MIN) { /* 特殊处理 */ }`
- [ ] 开启 `-Wconversion -Wsign-conversion` 编译器警告

## 打日志看哪里

最适合观察的位置：

1. **DP 转移计算前**：打印 `prev` 值和即将做的运算
   ```cpp
   if (prev <= INT_MIN + 10) {
       fprintf(stderr, "WARN: prev=%d is near INT_MIN, about to +1 at dp[%d][%d]\n", prev, i, j);
   }
   ```

2. **abs 调用前**：
   ```cpp
   if (x == INT_MIN) {
       fprintf(stderr, "BUG: abs(INT_MIN) at %s:%d\n", __FILE__, __LINE__);
   }
   ```

3. **加上 UBSan 后，每次跑测试都能捕获所有溢出**，不需要自己打 log。

## 面试里会怎么追问你（米哈游风格）

1. "8 位补码的范围是多少？为什么负数比正数多一个？" → [-128, 127]，因为 0 占了正数区一个位置
2. "INT_MIN 取绝对值是多少？" → 未定义行为，补码算出来还是 INT_MIN 自己
3. "怎么用补码表示 -1？" → 8 位：`1111 1111`（正 1 取反加一：`0000 0001` → `1111 1110` → `1111 1111`）
4. "加法器怎么实现减法的？" → `A - B = A + (~B + 1)`，一套加法电路搞定加减

## 一句话记忆

> INT_MIN 就是有符号世界的"无底洞"——对它做任何运算前，先问自己：这个运算需要比 INT_MIN 更小的数吗？是的话你就掉下去了。
