#include <stdio.h>
__attribute__((constructor)) void before()
{
    printf("[+] before_main\n");
}
int main()
{
    printf("[+] main\n");
    return 0;
}