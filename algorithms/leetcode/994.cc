#include <array>
#include <queue>
#include <utility>
#include <vector>

int orangesRotting(std::vector<std::vector<int>>& grid)
{
    if (grid.empty() || grid.front().empty())
    {
        return 0;
    }

    const int rows = static_cast<int>(grid.size());
    const int columns = static_cast<int>(grid.front().size());
    const std::array<std::pair<int, int>, 4> directions = {
        std::pair{0, 1},
        std::pair{1, 0},
        std::pair{0, -1},
        std::pair{-1, 0},
    };

    std::queue<std::pair<int, int>> rotten;
    int fresh = 0;

    for (int row = 0; row < rows; ++row)
    {
        for (int column = 0; column < columns; ++column)
        {
            if (grid[row][column] == 2)
            {
                rotten.emplace(row, column);
            }
            else if (grid[row][column] == 1)
            {
                ++fresh;
            }
        }
    }

    int minutes = 0;
    while (!rotten.empty() && fresh > 0)
    {
        const int layerSize = static_cast<int>(rotten.size());
        for (int index = 0; index < layerSize; ++index)
        {
            const auto [row, column] = rotten.front();
            rotten.pop();

            for (const auto& [rowOffset, columnOffset] : directions)
            {
                const int nextRow = row + rowOffset;
                const int nextColumn = column + columnOffset;
                if (nextRow < 0 || nextRow >= rows ||
                    nextColumn < 0 || nextColumn >= columns ||
                    grid[nextRow][nextColumn] != 1)
                {
                    continue;
                }

                grid[nextRow][nextColumn] = 2;
                --fresh;
                rotten.emplace(nextRow, nextColumn);
            }
        }
        ++minutes;
    }

    return fresh == 0 ? minutes : -1;
}
