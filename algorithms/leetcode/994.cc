#include <bits/stdc++.h>

using namespace std;

int dirs[4][2] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};
int orangesRotting(vector<vector<int>> &grid)
{
    int m = grid.size(), n = grid[0].size();
    queue<pair<int, int>> q;
    int ans = -1;
    int fresh = 0;
    for (int i = 0; i < m; i++)
    {
        for (int j = 0; j < n; j++)
        {
            if (grid[i][j] == 2)
            {
                q.push({i, j});
            }
            if (grid[i][j] == 1)
            {
                fresh++; // 记录新鲜橘子的数量
            }
        }
    } // 如果是腐烂的橘子就入队
    if (q.empty())
        return 0; // 如果没有腐烂的橘子，直接返回0
    while (!q.empty())
    {
        int size = q.size();
        ans++; // 每次遍历一层，时间加1
        while (size--)
        {
            auto [i, j] = q.front();
            q.pop();
            for (int k = 0; k < 4; k++)
            {
                int x = i + dirs[k][0];
                int y = j + dirs[k][1];
                if (x < 0 || x >= m || y < 0 || y >= n || grid[x][y] != 1)
                    continue;
                queue.push({x, y});
                fresh--;        // 新鲜橘子数量减1
                grid[x][y] = 2; // 标记为腐烂
            }
        }
    }
    return fresh == 0 ? ans : -1; // 如果还有新鲜橘子，返回-1，否则返回时间
}
int main()
{

    return 0;
}