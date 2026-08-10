#include <iostream>
#include <memory>
#include <typeinfo>

using std::cout;
using std::endl;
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
    auto owner = std::make_unique<Dog>();
    Animal* p = owner.get();
    cout << typeid(*p).name() << endl;
    auto it = dynamic_cast<Dog *>(p);
    if (it)
        cout << "It's a Dog" << endl;
    else
        cout << "It's not a Dog" << endl;
}
