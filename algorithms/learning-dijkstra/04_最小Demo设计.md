# 最小 Demo 设计

## 核心问题

怎样设计一个最小 C++ Demo，既能跑出结果，又能体现 Dijkstra 的核心机制？

## 直觉解释

Demo 不需要做成完整工程。我们只需要一个 `main.cpp` 级别的程序，能体现：

- 图如何表示。
- `dist` 如何初始化。
- 优先队列如何取当前最小距离点。
- 松弛如何更新邻居。
- 如何恢复一条最短路径。

## 最小功能

程序要做四件事：

1. 手写一张带权有向图。
2. 从源点 `0` 跑 Dijkstra。
3. 输出 `0` 到每个点的最短距离。
4. 输出 `0` 到 `4` 的一条最短路径。

## 图设计

使用这张图：

```text
0 -> 1, cost = 2
0 -> 2, cost = 5
1 -> 2, cost = 1
1 -> 3, cost = 2
2 -> 3, cost = 1
3 -> 4, cost = 3
```

预期最短距离：

```text
dist[0] = 0
dist[1] = 2
dist[2] = 3
dist[3] = 4
dist[4] = 7
```

到 `4` 的一条最短路径：

```text
0 -> 1 -> 3 -> 4
```

也可能是：

```text
0 -> 1 -> 2 -> 3 -> 4
```

两条路径成本都是 `7`。我们的代码根据更新顺序可能保留其中一条。

## 数据结构选择

### 邻接表

```cpp
vector<vector<pair<int, int>>> graph;
```

含义：

```text
graph[u] 里保存从 u 出发的边
pair<int, int> = (邻居点, 边权)
```

### 距离数组

```cpp
vector<long long> dist(n, INF);
```

用 `long long` 是为了降低加法溢出的风险。

### 父节点数组

```cpp
vector<int> parent(n, -1);
```

当 `v` 被 `u` 更新时：

```cpp
parent[v] = u;
```

这样最后可以从终点反向找回路径。

### 优先队列

```cpp
priority_queue<
    pair<long long, int>,
    vector<pair<long long, int>>,
    greater<pair<long long, int>>
> pq;
```

表示小根堆，优先弹出距离最小的点。

## 文件布局

最小 Demo 可以只有一个文件：

```text
main.cpp
```

本学习包只写 Markdown，不额外创建 `main.cpp`。你可以直接把下一节里的完整代码粘到自己的 `main.cpp` 中运行。

## 自测问题

1. 为什么 `graph[u]` 里面存的是 `(v, w)`？
2. `parent` 数组的作用是什么？
3. 为什么 `dist` 使用 `long long` 比 `int` 更稳？

