#include <cstdio>
#include <climits>

// 打印 32 位 int 的二进制表示
void print_bits(const char* label, int val) {
    printf("  %-14s  ", label);
    for (int i = 31; i >= 0; i--) {
        printf("%d", (val >> i) & 1);
        if (i % 4 == 0 && i != 0) printf(" ");
    }
    printf("  = %d\n", val);
}

int main() {
    int x = INT_MIN;
    int not_x   = ~x;           // 按位取反
    int neg_x   = -x;           // 补码取反 = ~x + 1
    int not_plus_1 = ~x + 1;    // 和 -x 等价

    // ===== 逐步骤看 =====
    printf("补码公式: -X = ~X + 1\n\n");

    print_bits("INT_MIN", x);
    printf("           |\n");
    printf("           | 按位取反 (~)\n");
    printf("           v\n");
    print_bits("~INT_MIN", not_x);        // 0111...111
    printf("           |                    = INT_MAX = 2147483647\n");
    printf("           | 再加 1  ← 这就是补码公式里的 +1\n");
    printf("           v\n");
    print_bits("~INT_MIN+1", not_plus_1); // 1000...000
    printf("           |\n");
    printf("           v\n");
    print_bits("-INT_MIN", neg_x);        // 1000...000 = INT_MIN again

    // ===== 为什么必须有 +1 — 用普通数演示 =====
    printf("\n--- 为什么补码取反要 +1？用普通数 -5 演示 ---\n\n");

    int five = 5;
    print_bits(" 5", five);               // 0000...0101
    print_bits("~5", ~five);              // 1111...1010 = -6！

    printf("  ~5 = -6，不是 -5！差 1。这就是必须补 +1 的原因：\n\n");

    print_bits("~5+1", ~five + 1);        // 1111...1011 = -5

    // ===== INT_MIN 为什么 +1 会炸 — 用竖式看 =====
    printf("\n--- INT_MIN 的 ~X+1 为什么绕回去 ---\n\n");
    printf("   0111 1111 1111 1111 1111 1111 1111 1111   = INT_MAX\n");
    printf("  +                                              1\n");
    printf("  ───────────────────────────────────────────\n");
    printf("   1000 0000 0000 0000 0000 0000 0000 0000   = INT_MIN\n");
    printf("   ^\n");
    printf("   └── 进位打到了符号位，符号位从 0 变成 1\n");
    printf("       本来应该是正数 2147483648\n");
    printf("       但 signed int 的最高位是符号位\n");
    printf("       → 被解释为负数 INT_MIN\n");

    // ===== 一句话 =====
    printf("\n所以不是\"结果+1\"，是\"补码公式里有一个+1\"。\n");
    printf("INT_MAX + 1 = INT_MIN，这才是溢出绕回的本质。\n");

    return 0;
}
