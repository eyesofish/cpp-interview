// LeetCode 37 解数独：面试讲解参考版（bool 数组 + MRV 剪枝）
// 仓库标准实现见 37.cc（位掩码版），本文件与之算法等价，
// 保留分步中文注释，用于面试时的思路讲解。

#include <vector>

class Solution
{
    // rows[i][d] : 第 i 行是否已用数字 d（d = 0..8 对应 '1'..'9'）
    // cols[j][d] : 第 j 列是否已用数字 d
    // boxes[b][d]: 第 b 个 3x3 宫是否已用数字 d
    bool rows[9][9]{};
    bool cols[9][9]{};
    bool boxes[9][9]{};

    // 格子 (i, j) 属于第几个宫
    int boxOf(int i, int j)
    {
        return (i / 3) * 3 + j / 3;
    }

public:
    void solveSudoku(std::vector<std::vector<char>>& board)
    {
        // 1. 初始化：把棋盘上已有的数字登记到三个标记数组
        for (int i = 0; i < 9; ++i)
        {
            for (int j = 0; j < 9; ++j)
            {
                if (board[i][j] != '.')
                {
                    const int d = board[i][j] - '1';
                    rows[i][d] = cols[j][d] = boxes[boxOf(i, j)][d] = true;
                }
            }
        }
        dfs(board);
    }

private:
    // 找到合法解返回 true，全部尝试失败返回 false
    bool dfs(std::vector<std::vector<char>>& board)
    {
        // 2. 找一个空格：选候选最少的（MRV 策略）
        int bestI = -1;
        int bestJ = -1;
        int bestCount = 10;
        for (int i = 0; i < 9; ++i)
        {
            for (int j = 0; j < 9; ++j)
            {
                if (board[i][j] != '.')
                {
                    continue;
                }
                int cnt = 0;
                for (int d = 0; d < 9; ++d)
                {
                    if (!rows[i][d] && !cols[j][d] && !boxes[boxOf(i, j)][d])
                    {
                        ++cnt;
                    }
                }
                if (cnt == 0)
                {
                    return false;   // 有空格没候选 -> 前面填错，剪枝
                }
                if (cnt < bestCount)
                {
                    bestCount = cnt;
                    bestI = i;
                    bestJ = j;
                }
            }
        }

        // 3. 没有空格 -> 81 格全满，数独已解出
        if (bestI == -1)
        {
            return true;
        }

        // 4. 枚举候选数字并回溯
        const int i = bestI;
        const int j = bestJ;
        for (int d = 0; d < 9; ++d)
        {
            if (rows[i][d] || cols[j][d] || boxes[boxOf(i, j)][d])
            {
                continue;
            }

            board[i][j] = static_cast<char>('1' + d);                 // 填
            rows[i][d] = cols[j][d] = boxes[boxOf(i, j)][d] = true;
            if (dfs(board))
            {
                return true;                                          // 递归
            }
            rows[i][d] = cols[j][d] = boxes[boxOf(i, j)][d] = false;  // 撤销
            board[i][j] = '.';
        }
        return false;
    }
};
