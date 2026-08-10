#include <cassert>
#include <iostream>
#include <vector>

// Precondition: nums is sorted, strictly increasing, and contains only
// non-negative integers.
int firstMissingInSortedDistinctNonNegative(const std::vector<int>& nums)
{
    int left = 0;
    int right = static_cast<int>(nums.size());

    while (left < right)
    {
        const int middle = left + (right - left) / 2;
        if (nums[middle] == middle)
        {
            left = middle + 1;
        }
        else
        {
            right = middle;
        }
    }

    return left;
}

int main()
{
    assert(firstMissingInSortedDistinctNonNegative({0, 1, 2, 3, 4}) == 5);
    assert(firstMissingInSortedDistinctNonNegative({0, 1, 3, 4, 6}) == 2);
    assert(firstMissingInSortedDistinctNonNegative({0}) == 1);
    assert(firstMissingInSortedDistinctNonNegative({1}) == 0);
    assert(firstMissingInSortedDistinctNonNegative({}) == 0);
    assert(firstMissingInSortedDistinctNonNegative({0, 1, 2, 6, 7, 8}) == 3);
    assert(firstMissingInSortedDistinctNonNegative({1, 2, 3, 4, 5}) == 0);
    assert(firstMissingInSortedDistinctNonNegative({0, 2, 3, 4, 5}) == 1);

    std::cout << "all tests passed\n";
    return 0;
}
