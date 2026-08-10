#include <cstdint>
#include <cstdio>
#include <limits>

std::int64_t magnitude(int value)
{
    const std::int64_t widened = value;
    return widened < 0 ? -widened : widened;
}

int main()
{
    const int minimum = std::numeric_limits<int>::min();
    std::printf("INT_MIN: %d\n", minimum);
    std::printf("safe magnitude: %lld\n",
                static_cast<long long>(magnitude(minimum)));
    return 0;
}
