#include <iostream>
using namespace std;

struct A
{
    virtual ~A() { cout << "A deconstructor\n"; }
};

struct D : public A
{
    ~D() { cout << "D deconstructor\n"; }
};

int main()
{
    A *p = new D;
    delete p;
}
