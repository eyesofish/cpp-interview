#include <cstdio>
#include <cstdlib>
#include <climits>

int main() {
    int x = INT_MIN;
    int y = std::abs(x);

    printf("INT_MIN     = %d\n", INT_MIN);
    printf("INT_MAX     = %d\n", INT_MAX);
    printf("abs(INT_MIN) = %d\n", y);

    if (y == INT_MIN) {
        printf("→ 结果等于 INT_MIN 自己，溢出回原值！\n");
    }

    // 拆解补码过程
    // INT_MIN = 0x80000000
    // ~X + 1: ~0x80000000 = 0x7FFFFFFF = INT_MAX
    // INT_MAX + 1 = 0x80000000 = INT_MIN
    printf("\n补码拆解:\n");
    printf("  INT_MIN     = 0x%08X\n", (unsigned int)INT_MIN);
    printf("  ~INT_MIN    = 0x%08X (= INT_MAX)\n", (unsigned int)~INT_MIN);
    printf("  ~INT_MIN+1  = 0x%08X (= INT_MIN again!)\n",
           (unsigned int)(~INT_MIN + 1));

    return 0;
}
