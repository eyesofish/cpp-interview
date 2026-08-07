#include <algorithm>
#include <iostream>
#include <queue>
#include <vector>

using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n = 0;
    int m = 0;
    long long k = 0;
    cin >> n >> m >> k;

    vector<long long> a(n + 1);
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
    }

    vector<vector<int>> graph(n + 1);
    vector<int> indegree(n + 1, 0);
    for (int i = 0; i < m; ++i)
    {
        int u = 0;
        int v = 0;
        cin >> u >> v;
        graph[u].push_back(v);
        ++indegree[v];
    }

    queue<int> q;
    for (int i = 1; i <= n; ++i)
    {
        if (indegree[i] == 0)
        {
            q.push(i);
        }
    }

    vector<int> topo;
    topo.reserve(n);
    while (!q.empty())
    {
        int u = q.front();
        q.pop();
        topo.push_back(u);
        for (int v : graph[u])
        {
            --indegree[v];
            if (indegree[v] == 0)
            {
                q.push(v);
            }
        }
    }

    vector<long long> best_max(n + 1, 0);
    vector<long long> best_min(n + 1, 0);
    for (int i = n - 1; i >= 0; --i)
    {
        int u = topo[i];
        best_max[u] = a[u];
        best_min[u] = a[u];
        for (int v : graph[u])
        {
            best_max[u] = max(best_max[u], best_max[v] - k);
            best_min[u] = min(best_min[u], best_min[v] - k);
        }
    }

    for (int i = 1; i <= n; ++i)
    {
        long long min_observed = max(0LL, best_min[i]);
        long long answer = best_max[i] - min_observed;
        if (i > 1)
        {
            cout << ' ';
        }
        cout << answer;
    }
    cout << '\n';

    return 0;
}
