#include <cstdlib>
#include <iostream>
#include <memory>
#include <new>

class Foo {
public:
    int cnt = 0;
    Foo(int cnt) {
        this->cnt = cnt;
        std::cout << "Foo constructor invoked" << std::endl;
    }

    ~Foo() {
        std::cout << "Foo destructor invoked" << std::endl;
    }
};

int main() {
    std::unique_ptr<void, decltype(&std::free)> storage(
        std::malloc(sizeof(Foo)),
        &std::free);
    if (!storage) {
        throw std::bad_alloc();
    }

    Foo* obj = new (storage.get()) Foo(42);

    obj->~Foo();
}
