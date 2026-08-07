# 04 — Bug vs Fix 对比

## 场景：DP 里用 INT_MIN 表示"不可达"

这是最经典的 DP 模式：`dp[i][j]` 表示从起点到状态 `(i, j)` 的最少步数，初始化为 INT_MIN 表"不可达"。转移时：

```cpp
// 错误写法
int prev = dp[i-1][j-x];
int cur = prev + 1;   // 如果 prev 是 INT_MIN，这里 +1 不炸
int cur2 = prev - 1;  // 但这里就炸！

// 或者取负：
if (prev < 0) cur = -prev;  // prev == INT_MIN 时取负溢出
```

### 错误版本

```cpp
#include <cstdio>
#include <climits>

// 错误版 DP 转移：直接对 INT_MIN 做运算
int bad_dp_transfer(int prev_state) {
    // 假设 prev_state 可能是 INT_MIN（不可达标记）
    // 我们想计算"从上一个状态走一步过来"
    int cur = prev_state + 1;
    return cur;
}

// 更隐蔽的错误：检查后用
int bad_dp_abs(int prev_state) {
    // 不可达的跳过
    if (prev_state == INT_MIN) return INT_MIN;
    // 但我想要绝对值...
    return std::abs(prev_state);  // 如果 prev_state 碰巧是 INT_MIN，绕过了上面的检查？
                                   // 不对，我们检查了 INT_MIN，所以这里 prev_state != INT_MIN
                                   // ...但万一调用的地方没检查呢？
}
```

**问题**：`prev_state + 1` 当 `prev_state == INT_MIN` 没炸（-2147483648 + 1 = -2147483647，值合法）。但**下次减 1 就炸了**。这不一致性让 bug 很难发现——有时候溢出有时候不溢出，取决于操作。

### 运行结果（错误版本）

```
INT_MIN + 1 = -2147483647   ← 没炸，你甚至觉得正常
INT_MIN - 1 = 2147483647    ← 炸了！变成 INT_MAX
dp 判断 if (val > 0) → 被骗！因为溢出后是正数
```

### 正确版本

```cpp
#include <cstdio>
#include <climits>
#include <algorithm>

// 方案 A：用更大的范围做运算（用 long long 装 int 的运算结果）
long long safe_add(int a, int b) {
    return static_cast<long long>(a) + b;
}

// 方案 B：用 INT_MAX/2 做哨兵，留一半空间防溢出
const int SENTINEL = INT_MIN / 2;  // 或 INF = INT_MAX / 2

int safe_dp_transfer(int prev_state) {
    if (prev_state <= SENTINEL + 1) {
        // 不可达或马上溢出，直接返回不可达
        return SENTINEL;
    }
    return prev_state + 1;  // 安全，因为 prev_state > SENTINEL + 1
}

// 方案 C：用更大的类型存 DP 值
long long dp[100][100];  // 用 long long，范围是正负 9e18

// 方案 D：用单独的 bool 数组标记不可达
bool reachable[100][100];
int dp[100][100];  // 只存有效值
```

### 最小 diff

```diff
- int prev = dp[i-1][j-x];
- int cur = prev + 1;          // 溢出炸弹
+ long long prev = dp[i-1][j-x];
+ long long cur = prev + 1;    // 安全，范围 9e18

# 或者更简洁：
- const int INF = INT_MIN;      // 用 INT_MIN 做不可达标记
+ const int INF = INT_MIN / 2;  // 哨兵缩小一半，留空间做加减
```

### 一句话总结

> INT_MIN 存的是"不可达"，但你永远不能对"不可达"做任何运算——因为 INT_MIN 没有"下一个值"。要么换 long long，要么把哨兵砍一半。
