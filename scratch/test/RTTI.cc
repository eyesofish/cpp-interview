#include <bits/stdc++.h>
using namespace std;
class Animal
{
public:
    virtual ~Animal() {}
};

class Dog : public Animal
{
};
class Cat : public Animal
{
};

int main()
{
    Animal *p = new Dog;
    cout << typeid(*p).name() << endl;
    auto it = dynamic_cast<Dog *>(p);
    if (it)
        cout << "It's a Dog" << endl;
    else
        cout << "It's not a Dog" << endl;
}
