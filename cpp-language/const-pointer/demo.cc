#include <cassert>

int main()
{
    int value = 10;
    int* const pointer = &value;

    // pointer = &other;  // Error: the pointer itself is const.
    *pointer = 30;

    assert(value == 30);
    return 0;
}
