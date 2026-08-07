# 手搓 Demo 步骤

## 核心问题

如果从空文件开始，怎样一步步写出 Dijkstra？

## 第 1 步：准备头文件和命名空间

```cpp
#include <algorithm>
#include <iostream>
#include <queue>
#include <vector>

using namespace std;
```

需要这些库：

- `iostream`：输出结果。
- `vector`：邻接表、距离数组。
- `queue`：`priority_queue`。
- `algorithm`：反转路径。

## 第 2 步：写 Dijkstra 函数签名

```cpp
vector<long long> dijkstra(
    const vector<vector<pair<int, int>>>& graph,
    int source,
    vector<int>& parent
) {
}
```

为什么这样设计：

- `graph` 是图。
- `source` 是起点。
- 返回 `dist` 数组。
- `parent` 用来恢复路径。

## 第 3 步：初始化 `dist` 和优先队列

```cpp
int n = graph.size();
const long long INF = 4e18;

vector<long long> dist(n, INF);
parent.assign(n, -1);

priority_queue<
    pair<long long, int>,
    vector<pair<long long, int>>,
    greater<pair<long long, int>>
> pq;

dist[source] = 0;
pq.push({0, source});
```

核心含义：

- 起点到自己的距离是 `0`。
- 其他点先认为不可达。
- 队列从起点开始扩张。

## 第 4 步：循环弹出当前最小点

```cpp
while (!pq.empty()) {
    auto [d, u] = pq.top();
    pq.pop();

    if (d != dist[u]) {
        continue;
    }
}
```

`d != dist[u]` 说明这是旧记录。比如点 `2` 之前是 `5`，后来被更新成 `3`，那么 `(5, 2)` 弹出来时就应该跳过。

## 第 5 步：遍历邻居并松弛

```cpp
for (auto [v, w] : graph[u]) {
    if (dist[u] + w < dist[v]) {
        dist[v] = dist[u] + w;
        parent[v] = u;
        pq.push({dist[v], v});
    }
}
```

这就是 Dijkstra 的核心代码。

一句话解释：

> 如果通过 `u` 到 `v` 更便宜，就更新 `v`，并把新候选放进优先队列。

## 第 6 步：写路径恢复函数

```cpp
vector<int> build_path(int target, const vector<int>& parent) {
    vector<int> path;

    for (int cur = target; cur != -1; cur = parent[cur]) {
        path.push_back(cur);
    }

    reverse(path.begin(), path.end());
    return path;
}
```

如果 `parent[4] = 3`，`parent[3] = 1`，`parent[1] = 0`，那么反向恢复是：

```text
4 -> 3 -> 1 -> 0
```

反转后得到：

```text
0 -> 1 -> 3 -> 4
```

## 完整最小代码

```cpp
#include <algorithm>
#include <iostream>
#include <queue>
#include <vector>

using namespace std;

vector<long long> dijkstra(
    const vector<vector<pair<int, int>>>& graph,
    int source,
    vector<int>& parent
) {
    int n = graph.size();
    const long long INF = 4e18;

    vector<long long> dist(n, INF);
    parent.assign(n, -1);

    priority_queue<
        pair<long long, int>,
        vector<pair<long long, int>>,
        greater<pair<long long, int>>
    > pq;

    dist[source] = 0;
    pq.push({0, source});

    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();

        if (d != dist[u]) {
            continue;
        }

        for (auto [v, w] : graph[u]) {
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                parent[v] = u;
                pq.push({dist[v], v});
            }
        }
    }

    return dist;
}

vector<int> build_path(int target, const vector<int>& parent) {
    vector<int> path;

    for (int cur = target; cur != -1; cur = parent[cur]) {
        path.push_back(cur);
    }

    reverse(path.begin(), path.end());
    return path;
}

int main() {
    int n = 5;
    vector<vector<pair<int, int>>> graph(n);

    graph[0].push_back({1, 2});
    graph[0].push_back({2, 5});
    graph[1].push_back({2, 1});
    graph[1].push_back({3, 2});
    graph[2].push_back({3, 1});
    graph[3].push_back({4, 3});

    vector<int> parent;
    vector<long long> dist = dijkstra(graph, 0, parent);

    cout << "Shortest distances from node 0:\n";
    for (int i = 0; i < n; ++i) {
        cout << "0 -> " << i << " = " << dist[i] << "\n";
    }

    int target = 4;
    vector<int> path = build_path(target, parent);

    cout << "Path to " << target << ": ";
    for (int i = 0; i < (int)path.size(); ++i) {
        if (i > 0) {
            cout << " -> ";
        }
        cout << path[i];
    }
    cout << "\n";

    return 0;
}
```

## 如何运行

保存为 `main.cpp` 后：

```bash
g++ -std=c++17 main.cpp -o dijkstra_demo
./dijkstra_demo
```

Windows PowerShell 下通常是：

```powershell
g++ -std=c++17 main.cpp -o dijkstra_demo.exe
.\dijkstra_demo.exe
```

## 预期输出

```text
Shortest distances from node 0:
0 -> 0 = 0
0 -> 1 = 2
0 -> 2 = 3
0 -> 3 = 4
0 -> 4 = 7
Path to 4: 0 -> 1 -> 3 -> 4
```

如果路径输出是：

```text
0 -> 1 -> 2 -> 3 -> 4
```

也可以接受，因为它的成本同样是 `7`。

## 自测问题

1. 如果把 `1 -> 2` 的权重从 `1` 改成 `10`，`dist[2]` 会是多少？
2. 如果删除 `3 -> 4`，点 `4` 的距离应该是什么？
3. 如果你要改成无向图，每条边应该怎样加入邻接表？

