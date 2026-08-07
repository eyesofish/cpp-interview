#include <stdio.h>
int sub(int a, int b)
{
    return a - b;
}
int add(int a, int b)
{
    return a + b;
}
int calc(int a, int b, int (*op)(int, int))
{
    return op(a, b);
}

int main()
{
    int r1 = calc(10, 3, add);
    int r2 = calc(10, 3, sub);

    printf("r1 = %d\n", r1);
    printf("r2 = %d\n", r2);

    return 0;
}
