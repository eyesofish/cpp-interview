#include <cstdio>
#include <climits>
#include <cstdlib>
#include <cstdint>
#include <algorithm>

// =================================================================
// Demo 1: INT_MIN 取绝对值的陷阱
// =================================================================
void demo_abs_int_min() {
    printf("=== Demo 1: abs(INT_MIN) ===\n");
    int x = INT_MIN;
    int y = std::abs(x);

    printf("  x    = %d  (INT_MIN)\n", x);
    printf("  |x|  = %d  (数学期望: %lld)\n", y, 2147483648LL);

    // 补码视角：-x = ~x + 1
    // INT_MIN = 10000000 00000000 00000000 00000000
    // ~INT_MIN= 01111111 11111111 11111111 11111111 = INT_MAX
    // INT_MAX + 1 = 10000000 00000000 00000000 00000000 = INT_MIN (溢出!!)
    printf("\n  补码推演:\n");
    printf("    INT_MIN   = 10000000 00000000 00000000 00000000\n");
    printf("    ~INT_MIN  = 01111111 11111111 11111111 11111111 = %d (INT_MAX)\n", INT_MAX);
    printf("    (~INT_MIN) + 1 溢出回 INT_MIN = %d\n\n", INT_MIN);
}

// =================================================================
// Demo 2: 边界溢出 — 环模型的直接演示
// =================================================================
void demo_boundary_overflow() {
    printf("=== Demo 2: 边界溢出 ===\n");

    printf("  INT_MAX     = %d\n", INT_MAX);
    printf("  INT_MIN     = %d\n", INT_MIN);
    printf("\n");

    // 溢出到 INT_MIN
    printf("  INT_MAX + 1 = %d  ", INT_MAX + 1);
    printf("(期望: %lld, 溢出到 INT_MIN)\n", 2147483648LL);

    // 溢出到 INT_MAX
    printf("  INT_MIN - 1 = %d  ", INT_MIN - 1);
    printf("(期望: %lld, 溢出到 INT_MAX)\n", -2147483649LL);

    // 乘法溢出
    printf("  100000 * 100000 = %d  ", 100000 * 100000);
    printf("(期望: 10000000000, 溢出乱数)\n\n");
}

// =================================================================
// Demo 3: DP 场景 — INT_MIN 再运算
// =================================================================
void demo_dp_trap() {
    printf("=== Demo 3: DP 里 INT_MIN 做运算 ===\n");

    int dp_val = INT_MIN;

    int next1 = dp_val + 1;
    printf("  INT_MIN + 1 = %d  (没炸，值合法)\n", next1);

    int next2 = dp_val - 1;
    printf("  INT_MIN - 1 = %d  (溢出了! 变成正数 INT_MAX)\n", next2);

    int next3 = -dp_val;
    printf("  -INT_MIN    = %d  (取负溢出，还是自己)\n", next3);

    // 这就是你说的情况
    printf("\n  场景重现:\n");
    printf("  dp[i-1][j-x] = INT_MIN (-2147483648), 表示「不可达」\n");
    printf("  然后写 dp[i-1][j-x] + 1 → -2147483647 (凑巧没炸)\n");
    printf("  但写 dp[i-1][j-x] - 1 →  2147483647 (溢出! 变成 INT_MAX)\n");
    printf("  DP 里 if (val >= 0) 就被骗过去了!\n\n");
}

// =================================================================
// Demo 4: 8 位补码 — 面试精确考点
// =================================================================
void demo_8bit_model() {
    printf("=== Demo 4: 8 位补码 ===\n");

    printf("  int8_t 范围: [%d, %d]\n", INT8_MIN, INT8_MAX);
    printf("  负数个数: 128 个 (从 -1 到 -128)\n");
    printf("  正数个数: 127 个 (从 1 到 127) + 零 (1 个)\n");
    printf("  总共: 128 + 127 + 1 = 256 = 2^8\n\n");

    printf("  为什么负数多一个?\n");
    printf("    0 是 00000000 → 占了正数区的一个编码\n");
    printf("    所以正数只有 127 个, 负数 128 个\n\n");

    // 直观演示
    int8_t a = 127;
    printf("  (int8_t)127    = %4d  (01111111)\n", a);

    int8_t b = a + 1;
    printf("  (int8_t)127 + 1 = %4d  (10000000 = -128) ← 溢出!\n", b);

    int8_t c = -128;
    printf("  (int8_t)-128   = %4d  (10000000)\n", c);

    int8_t d = c - 1;
    printf("  (int8_t)-128-1 = %4d  (01111111 = 127)  ← 溢出反向!\n\n", d);

    // 补码视觉
    printf("  补码视觉表 (4位, 范围 [-8, 7]):\n");
    printf("    0111 =  7  ← 最大正数\n");
    printf("    0110 =  6\n");
    printf("    ...\n");
    printf("    0001 =  1\n");
    printf("    0000 =  0  ← 零在正数区\n");
    printf("    1111 = -1\n");
    printf("    ...\n");
    printf("    1000 = -8  ← 最小负数, 绝对值没有对应正数\n");
    printf("    ^\n");
    printf("    注意: |-8| = 8, 但正数最大只是 7, 装不下!\n");
    printf("    这就是 abs(INT_MIN) 溢出的根因\n\n");
}

// =================================================================
// Demo 5: 加法器原理 — 面试追问
// =================================================================
void demo_adder_logic() {
    printf("=== Demo 5: 加法器怎么算减法 ===\n");
    printf("  CPU 只有加法器, 没有减法器.\n");
    printf("  算减法时: A - B = A + (~B + 1)\n\n");

    // 演示 7 - 3
    int8_t a = 7, b = 3;
    int8_t result = a + (~b + 1);
    printf("  7 - 3 用加法器:\n");
    printf("    7    = %d (输入 A)\n", a);
    printf("    ~3   = %d (3取反, 输入加法器)\n", (int8_t)(~b));
    printf("    +1   = 进位输入 Cin=1\n");
    printf("    = %d  (加法器输出)\n", result);
    printf("    验证: 7 - 3 = %d ✓\n\n", 7 - 3);

    printf("  补码的精妙:\n");
    printf("    正数 + 正数 → 加法器 → 正数结果\n");
    printf("    正数 + 负数 → 加法器 → 自动出正确结果\n");
    printf("    负数 + 负数 → 加法器 → 自动出正确结果\n");
    printf("    一套电路, 不区分符号, 全靠补码编码!\n");
}

// =================================================================
// Demo 6: 正确的 DP 写法对比
// =================================================================
void demo_safe_dp() {
    printf("=== Demo 6: 安全的 DP 写法 ===\n");

    // 错误写法
    printf("  错误: int INF = INT_MIN;\n");
    printf("        dp[i] = INF + weight;   ← 可能溢出\n\n");

    // 正确写法 A: 把哨兵缩小
    const int SAFE_INF = INT_MIN / 2;
    printf("  正确A: int INF = INT_MIN / 2;  (= %d)\n", SAFE_INF);
    printf("         dp[i] = INF + weight;    ← 安全! 因为 weight ≤ INT_MAX/2\n\n");

    // 正确写法 B: 用 long long
    printf("  正确B: long long dp[100][100];\n");
    printf("         const long long INF = LLONG_MIN / 2;\n");
    printf("         范围变成 ~9e18, 几乎不可能溢出\n\n");

    // 正确写法 C: 分开标记
    printf("  正确C: bool ok[100][100];  // 单独标记「不可达」\n");
    printf("         int dp[100][100];    // 只存有效值\n");
    printf("         if (!ok[i][j]) continue;\n");
}

// =================================================================
int main() {
    printf("========================================\n");
    printf("  C++ 有符号整数溢出 — INT_MIN 陷阱\n");
    printf("  面试常考点 & 日常编程坑\n");
    printf("========================================\n\n");

    demo_abs_int_min();
    demo_boundary_overflow();
    demo_dp_trap();
    demo_8bit_model();
    demo_adder_logic();
    demo_safe_dp();

    printf("========================================\n");
    printf("  运行结束.\n");
    printf("  建议加 -fsanitize=undefined 再跑一次!\n");
    printf("  g++ -fsanitize=undefined main.cpp -o main && ./main\n");
    printf("========================================\n");

    return 0;
}
