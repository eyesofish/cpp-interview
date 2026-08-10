#include <cstdlib>
#include <limits>
#include <optional>

std::optional<int> checkedAbs(int value)
{
    if (value == std::numeric_limits<int>::min())
    {
        return std::nullopt;
    }
    return std::abs(value);
}

int main()
{
    return checkedAbs(std::numeric_limits<int>::min()).has_value() ? 1 : 0;
}
