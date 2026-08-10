#include <iostream>

struct A
{
    virtual ~A() = default;
};

struct B1 : A
{
};

struct B2 : A
{
};

struct D : B1, B2
{
};

int main()
{
    D object;

    // A direct D* -> A* conversion is ambiguous because D contains two A
    // subobjects. Select the intended inheritance path explicitly.
    A* viaB1 = static_cast<B1*>(&object);
    A* viaB2 = static_cast<B2*>(&object);

    std::cout << "A via B1: " << viaB1 << '\n';
    std::cout << "A via B2: " << viaB2 << '\n';
    return 0;
}
