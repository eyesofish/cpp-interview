#include <cassert>
#include <vector>

void solveSudoku(std::vector<std::vector<char>>& board);

namespace
{

bool isSolved(const std::vector<std::vector<char>>& board)
{
    for (int row = 0; row < 9; ++row)
    {
        for (int col = 0; col < 9; ++col)
        {
            const char value = board[row][col];
            if (value < '1' || value > '9')
            {
                return false;
            }
            for (int k = 0; k < 9; ++k)
            {
                if (k != col && board[row][k] == value)
                {
                    return false;
                }
                if (k != row && board[k][col] == value)
                {
                    return false;
                }
            }
            const int boxRow = (row / 3) * 3;
            const int boxCol = (col / 3) * 3;
            for (int dr = 0; dr < 3; ++dr)
            {
                for (int dc = 0; dc < 3; ++dc)
                {
                    const int r = boxRow + dr;
                    const int c = boxCol + dc;
                    if ((r != row || c != col) && board[r][c] == value)
                    {
                        return false;
                    }
                }
            }
        }
    }
    return true;
}

} // namespace

int main()
{
    // LeetCode 示例输入
    std::vector<std::vector<char>> sample = {
        {'5', '3', '.', '.', '7', '.', '.', '.', '.'},
        {'6', '.', '.', '1', '9', '5', '.', '.', '.'},
        {'.', '9', '8', '.', '.', '.', '.', '6', '.'},
        {'8', '.', '.', '.', '6', '.', '.', '.', '3'},
        {'4', '.', '.', '8', '.', '3', '.', '.', '1'},
        {'7', '.', '.', '.', '2', '.', '.', '.', '6'},
        {'.', '6', '.', '.', '.', '.', '2', '8', '.'},
        {'.', '.', '.', '4', '1', '9', '.', '.', '5'},
        {'.', '.', '.', '.', '8', '.', '.', '7', '9'},
    };
    solveSudoku(sample);
    assert(isSolved(sample));

    // 最小输入：只剩一个空格
    std::vector<std::vector<char>> oneEmpty = {
        {'5', '3', '4', '6', '7', '8', '9', '1', '2'},
        {'6', '7', '2', '1', '9', '5', '3', '4', '8'},
        {'1', '9', '8', '3', '4', '2', '5', '6', '7'},
        {'8', '5', '9', '7', '6', '1', '4', '2', '3'},
        {'4', '2', '6', '8', '5', '3', '7', '9', '1'},
        {'7', '1', '3', '9', '2', '4', '8', '5', '6'},
        {'9', '6', '1', '5', '3', '7', '2', '8', '4'},
        {'2', '8', '7', '4', '1', '9', '6', '3', '5'},
        {'3', '4', '5', '2', '8', '6', '1', '7', '9'},
    };
    oneEmpty[0][2] = '.';
    solveSudoku(oneEmpty);
    assert(isSolved(oneEmpty));

    return 0;
}
