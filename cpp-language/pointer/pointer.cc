#include <cstdlib>
#include <iostream>
#include <memory>
#include <new>
using namespace std;
int main()
{
    void *buf = malloc(sizeof(int));
    if (!buf)
    {
        return 1;
    }
    int a = 11;
    auto deleter = [buf](int *p)
    {
        destroy_at(p);
        free(buf);
    };

    unique_ptr<int, decltype(deleter)> p(
        new (buf) int(a), deleter);
    cout << *p << '\n';
    return 0;
}