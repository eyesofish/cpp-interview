#include <cstdint>
#include <cstdio>
#include <limits>
#include <optional>

std::int64_t magnitude(int value)
{
    const std::int64_t widened = value;
    return widened < 0 ? -widened : widened;
}

std::optional<int> checkedAdd(int left, int right)
{
    const std::int64_t result =
        static_cast<std::int64_t>(left) + static_cast<std::int64_t>(right);

    if (result < std::numeric_limits<int>::min() ||
        result > std::numeric_limits<int>::max())
    {
        return std::nullopt;
    }
    return static_cast<int>(result);
}

void showSafeBehavior()
{
    const int minimum = std::numeric_limits<int>::min();
    const int maximum = std::numeric_limits<int>::max();

    std::printf("int range: [%d, %d]\n", minimum, maximum);
    std::printf("magnitude(INT_MIN) in int64_t: %lld\n",
                static_cast<long long>(magnitude(minimum)));

    const auto overflow = checkedAdd(maximum, 1);
    std::printf("checkedAdd(INT_MAX, 1): %s\n",
                overflow ? "value" : "overflow rejected");

    std::uint32_t unsignedValue = std::numeric_limits<std::uint32_t>::max();
    ++unsignedValue;
    std::printf("uint32_t max + 1: %u (defined modulo arithmetic)\n",
                unsignedValue);

    const std::optional<int> unreachable;
    std::printf("DP state: %s\n",
                unreachable ? "reachable" : "unreachable; no arithmetic");
}

#ifdef RUN_UNDEFINED_BEHAVIOR
void triggerUndefinedBehavior()
{
    volatile int maximum = std::numeric_limits<int>::max();
    volatile int one = 1;
    const int result = maximum + one;
    std::printf("unreachable reliable result: %d\n", result);
}
#endif

int main()
{
    showSafeBehavior();

#ifdef RUN_UNDEFINED_BEHAVIOR
    std::puts("triggering signed overflow for UBSan...");
    triggerUndefinedBehavior();
#endif

    return 0;
}
