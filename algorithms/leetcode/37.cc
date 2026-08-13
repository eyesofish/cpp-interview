#include <array>
#include <bit>
#include <utility>
#include <vector>

namespace
{

constexpr int ALL_DIGITS = (1 << 9) - 1;

int boxIndex(int row, int col)
{
    return (row / 3) * 3 + col / 3;
}

class Solver
{
public:
    void solve(std::vector<std::vector<char>>& board)
    {
        rowMask.fill(0);
        colMask.fill(0);
        boxMask.fill(0);
        emptyCells.clear();

        for (int row = 0; row < 9; ++row)
        {
            for (int col = 0; col < 9; ++col)
            {
                if (board[row][col] == '.')
                {
                    emptyCells.emplace_back(row, col);
                    continue;
                }

                const int bit = 1 << (board[row][col] - '1');
                rowMask[row] |= bit;
                colMask[col] |= bit;
                boxMask[boxIndex(row, col)] |= bit;
            }
        }

        dfs(board, 0);
    }

private:
    std::array<int, 9> rowMask{};
    std::array<int, 9> colMask{};
    std::array<int, 9> boxMask{};
    std::vector<std::pair<int, int>> emptyCells;

    int candidatesFor(int row, int col) const
    {
        const int used =
            rowMask[row] | colMask[col] | boxMask[boxIndex(row, col)];
        return ALL_DIGITS & ~used;
    }

    bool dfs(std::vector<std::vector<char>>& board, int index)
    {
        if (index == static_cast<int>(emptyCells.size()))
        {
            return true;
        }

        // Choose the unfilled cell with the fewest candidates. This greatly
        // reduces unnecessary search compared with filling cells in fixed order.
        int bestIndex = index;
        int fewestCandidates = 10;
        for (int i = index; i < static_cast<int>(emptyCells.size()); ++i)
        {
            const auto [row, col] = emptyCells[i];
            const int candidateCount = std::popcount(
                static_cast<unsigned>(candidatesFor(row, col)));
            if (candidateCount < fewestCandidates)
            {
                fewestCandidates = candidateCount;
                bestIndex = i;
            }
            if (candidateCount <= 1)
            {
                break;
            }
        }

        std::swap(emptyCells[index], emptyCells[bestIndex]);
        const auto [row, col] = emptyCells[index];
        const int box = boxIndex(row, col);
        int candidates = candidatesFor(row, col);

        while (candidates != 0)
        {
            const int bit = candidates & -candidates;
            const int digit = std::countr_zero(static_cast<unsigned>(bit));

            board[row][col] = static_cast<char>('1' + digit);
            rowMask[row] |= bit;
            colMask[col] |= bit;
            boxMask[box] |= bit;

            if (dfs(board, index + 1))
            {
                return true;
            }

            rowMask[row] &= ~bit;
            colMask[col] &= ~bit;
            boxMask[box] &= ~bit;
            board[row][col] = '.';
            candidates &= candidates - 1;
        }

        std::swap(emptyCells[index], emptyCells[bestIndex]);
        return false;
    }
};

} // namespace

void solveSudoku(std::vector<std::vector<char>>& board)
{
    Solver solver;
    solver.solve(board);
}
