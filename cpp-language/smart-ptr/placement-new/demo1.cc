#include <cstdlib>
#include <iostream>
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
    void* ptr = std::malloc(sizeof(Foo));
    Foo* obj = new (ptr) Foo(42);

    obj->~Foo();
    std::free(ptr);
}
