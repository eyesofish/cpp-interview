#include <iostream>
#include <functional>

int main()
{
    int x = 10;

    auto lam = [x]()
    {
        std::cout << x << "\n";
    };

    std::function<void()> f = lam;

    f();
}
