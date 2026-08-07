#include <iostream>
using namespace std;

struct A
{
    virtual ~A() { cout << "A deconstructor\n"; }
};

struct B1 : public A
{
    ~B1() { cout << "B1 deconstructor\n"; }
};

struct B2 : public A
{
    ~B2() { cout << "B2 deconstructor\n"; }
};

struct D : public B1, public B2
{
    ~D() { cout << "D deconstructor\n"; }
};

int main()
{
    A *p = new D; // 这一句很多编译器直接不让过，歧义

    // B1 *p = new D;
    delete p;
}
