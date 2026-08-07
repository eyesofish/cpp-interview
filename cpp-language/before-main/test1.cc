#include <iostream>
using namespace std;
int test1()
{
    cout << "before main" << endl;
    return 1;
}

struct test2
{
    int operator()() const
    {
        cout << "test2 before main" << endl;
        return 10;
    }
};

static int count = test1();
static int count2 = test2()();

int main()
{
    cout << "main function" << endl;
    return 0;
}