#include <cassert>
#include <vector>

bool canFinish(
    int courseCount,
    const std::vector<std::vector<int>>& prerequisites);

int main()
{
    assert(canFinish(2, {{1, 0}}));
    assert(!canFinish(2, {{1, 0}, {0, 1}}));
    assert(canFinish(4, {}));
    assert(canFinish(4, {{1, 0}, {2, 0}, {3, 1}, {3, 2}}));
    return 0;
}
