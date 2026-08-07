#include <cstdio>
#include <cstdlib>
#include <climits>

// 这就是 std::abs 对 int 的实际实现（libstdc++/libc++ 都是这样）
int my_abs(int x) {
    return x < 0 ? -x : x;
}

int main() {
    // ===== 正常情况 =====
    int normal = -100;
    printf("my_abs(-100) = %d    ← -(-100) 正常\n", my_abs(normal));

    // ===== INT_MIN 的情况 =====
    int x = INT_MIN;
    int neg_x = -x;               // 这一行就是灾难
    int abs_result = my_abs(x);   // = x < 0 ? -x : x → -INT_MIN

    printf("\n--- INT_MIN 的取反 ---\n");
    printf("INT_MIN   = %d  = 0x%08X\n", INT_MIN, (unsigned)INT_MIN);
    printf("-INT_MIN  = %d  = 0x%08X\n", neg_x, (unsigned)neg_x);
    printf("  数学上应该是 2147483648\n");
    printf("  但 INT_MAX = 2147483647，多出来的 1 溢出\n");

    // ===== 逐位走一遍 =====
    printf("\n--- 补码取反步骤 (-X = ~X + 1) ---\n");
    printf("  1. INT_MIN    = 0x80000000  (二进制 1000 0000 ... 0000)\n");
    printf("  2. ~INT_MIN   = 0x7FFFFFFF  (二进制 0111 1111 ... 1111)\n");
    printf("     → 这是 INT_MAX = %d\n", INT_MAX);
    printf("  3. ~INT_MIN+1 = 0x80000000  (二进制 1000 0000 ... 0000)\n");
    printf("     → 最高位溢出，绕回 INT_MIN = %d\n", INT_MIN);

    // ===== 三种方式对比 =====
    printf("\n--- 三种 abs 方式对比 ---\n");
    printf("  std::abs(INT_MIN) = %d\n", std::abs(INT_MIN));
    printf("  my_abs(INT_MIN)   = %d\n", my_abs(INT_MIN));
    printf("  -INT_MIN          = %d  (直接取反也一样)\n", -INT_MIN);

    // ===== 无符号看真相 =====
    printf("\n--- 用 unsigned 看真实数值 ---\n");
    unsigned u = (unsigned)INT_MIN;       // 0x80000000 = 2147483648
    printf("  (unsigned)INT_MIN = %u  ← 这才是 INT_MIN 的绝对值\n", u);
    printf("  但 signed int 装不下 %u，最大值只有 %d\n", u, INT_MAX);

    printf("\n结论: std::abs 底层就是 return x < 0 ? -x : x;\n");
    printf("      -INT_MIN 在补码下等于 INT_MIN 自己，所以 abs(INT_MIN)=INT_MIN\n");

    return 0;
}
