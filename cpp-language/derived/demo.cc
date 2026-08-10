#include <iostream>

using std::cout;
using std::endl;

class Base
{
public:
    int a = 1;

protected:
    int b = 2;

private:
    [[maybe_unused]] int c = 3;
};

class D1 : public Base
{
public:
    void test()
    {
        cout << a << endl; // 可以
        cout << b << endl; // 可以
        // cout << c << endl; // 不行
    }
};

class D2 : protected Base
{
public:
    void test()
    {
        cout << a << endl; // 可以，但在D2里它已经是protected语义
        cout << b << endl; // 可以
    }
};

class D3 : private Base
{
public:
    void test()
    {
        cout << a << endl; // 可以，但在D3里它已经是private语义
        cout << b << endl; // 可以
    }
};

int main()
{
    D1 d1;
    d1.test();

    D2 d2;
    d2.test();
    D3 d3;
    d3.test();
    return 0;
}