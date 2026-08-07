#include <iostream>
#include <memory>

int main() {
    auto sp = std::make_shared<int>(42);
    std::weak_ptr<int> wp = sp;  // observe, but do not own

    std::cout << "use_count = " << sp.use_count() << '\n';

    if (auto p = wp.lock()) {
        std::cout << "value = " << *p << '\n';
    }

    sp.reset();

    std::cout << "expired = " << std::boolalpha << wp.expired() << '\n';

    if (auto p = wp.lock()) {
        std::cout << "value = " << *p << '\n';
    } else {
        std::cout << "object already destroyed\n";
    }
}
