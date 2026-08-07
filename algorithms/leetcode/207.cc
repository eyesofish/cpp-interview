
#include <bits/stdc++.h>
using namespace std;

bool canFinish(int n, vector<vector<int>> &prerequisites)
{

    vector<vector<int>> g(n);
    vector<int> indeg(n, 0);
    for (auto &p : prerequisites)
    {
        int i = p[1], j = p[0];
        g[i].push_back(j);
        indeg[j]++; // 记录入度，也就是前置课程的数量
    }
    vector<int> vis(n, 0); // 0未访问，1访问过
    auto dfs = [&](this auto &&dfs, int x) -> void
    {
        vis[x] = 1; // 访问了这个点
        indeg[x]--; // 访问了这个点，入度减1
        for (int y : g[x])
        {
            if (indeg[y] == 0 && vis[y] == 0) // 如果入度为0且未访问
            {
                dfs(y);
            }
        }
    };
    for (int i = 0; i < n; i++)
    {
        if (ingre[i] == 0 && vis[i] == 0) // 入度为0且未访问
        {
            dfs(i); // dfs这个点
        }
    }
    for (int i = 0; i < n; i++)
    {
        if (vis[i] == 0) // 有未访问的点，说明不可能完成
            return false;
    }
    return true;
}