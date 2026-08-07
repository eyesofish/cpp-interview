#include <bits/stdc++.h>
using namespace std;
template <typename T>
class Box
{
public:
    T value;
    Box(T v) : value(v) {}

    void printType()
    {
        cout << typeid(T).name() << endl;
    }
};
int main()
{
    Box<int> a(10);
    Box<double> b(10.5);
    cout << a.value << endl;
    cout << b.value << endl;
    a.printType();
    b.printType();
    return 0;
}