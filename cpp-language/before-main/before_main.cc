#include <stdio.h>

#if !defined(__GNUC__) && !defined(__clang__)
#error "This demo requires the GNU/Clang constructor attribute"
#endif

__attribute__((constructor)) void before()
{
    printf("[+] before_main\n");
}
int main()
{
    printf("[+] main\n");
    return 0;
}