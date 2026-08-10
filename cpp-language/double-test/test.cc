#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>

bool almostEqual(double left, double right, double absoluteTolerance, double relativeTolerance)
{
    const double difference = std::abs(left - right);
    const double scale = std::max(std::abs(left), std::abs(right));
    return difference <= std::max(absoluteTolerance, relativeTolerance * scale);
}

int main()
{
    const double left = 0.1 + 0.2;
    const double right = 0.3;

    std::cout << std::boolalpha;
    std::cout << "exact equality: " << (left == right) << '\n';
    std::cout << "left:  " << std::setprecision(17) << left << '\n';
    std::cout << "right: " << std::setprecision(17) << right << '\n';
    std::cout << "tolerance equality: "
              << almostEqual(left, right, 1e-12, 1e-12) << '\n';
    return 0;
}
