#include <cassert>
#include <vector>

int orangesRotting(std::vector<std::vector<int>>& grid);

int main()
{
    std::vector<std::vector<int>> normal = {
        {2, 1, 1},
        {1, 1, 0},
        {0, 1, 1},
    };
    assert(orangesRotting(normal) == 4);

    std::vector<std::vector<int>> unreachable = {
        {2, 1, 1},
        {0, 1, 1},
        {1, 0, 1},
    };
    assert(orangesRotting(unreachable) == -1);

    std::vector<std::vector<int>> noFresh = {{0, 2}};
    assert(orangesRotting(noFresh) == 0);

    std::vector<std::vector<int>> noRotten = {{1}};
    assert(orangesRotting(noRotten) == -1);

    std::vector<std::vector<int>> empty;
    assert(orangesRotting(empty) == 0);
    return 0;
}
