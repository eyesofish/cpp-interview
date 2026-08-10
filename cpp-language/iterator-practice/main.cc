#include <iostream>
#include <vector>

int main()
{
    const std::vector<int> values = {1, 2, 3, 4, 5, 6, 7, 8, 9};
    for (auto iterator = values.rbegin(); iterator != values.rend(); ++iterator)
    {
        std::cout << *iterator << ' ';
    }
    std::cout << '\n';
    return 0;
}
