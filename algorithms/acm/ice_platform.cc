/*
题意理解（这题本质是“最少操作次数”的最短路）

1) 地图与移动
- 地图是 N * M 冰面，起点 S，终点 E。
- 蛋仔一旦开始滑行就不会主动停下。
- 一次“按按钮”只做一件事：选一个方向（上/下/左/右）开始滑行。
- 这次滑行会一直持续，直到撞到障碍后停在障碍前一格。
  障碍包括：
  - 黑色积木 '#'
  - 地图边界外（空气墙）

2) 两种转向板
- '/' 反射规则：
  从左进 -> 向上；从右进 -> 向下；从上进 -> 向左；从下进 -> 向右
- '\' 反射规则：
  从左进 -> 向下；从右进 -> 向上；从上进 -> 向右；从下进 -> 向左
- 经过转向板改变方向不消耗额外“按按钮次数”。
  也就是：一次按键内可以经历多次反射。

3) 最坑规则（物理引擎的诅咒）
- 当你要利用某块转向板反射时，先看“反射后下一格”（出口格）。
- 如果出口格是障碍（积木、空气墙、或另一块转向板），
  该转向板本次会失效并视为“硬墙”。
- 结果：蛋仔不会站上这块板，而是直接停在进入该板前一格。
  （这条规则会让很多看似可走的路线失效。）

4) 目标是什么
- 最小化的是“按按钮次数”，不是走过的格子数/距离。
- 只要滑行轨迹经过终点 E（包括中途掠过），就算到达，不要求停在 E。

5) 常见建模思路
- 把“可停下的位置”当作状态点，用 BFS 按层扩展（每条边代价 = 1 次按键）。
- 从某状态点朝 4 个方向分别做一次“滑行模拟”：
  - 模拟沿途移动、反射、碰撞；
  - 若途中经过 E，可直接返回当前按键次数 + 1；
  - 最终得到新的停靠点，作为 BFS 下一层状态。
- 需要防止单次模拟陷入无限循环（例如反射板构成回路），
  可在模拟中记录 (r, c, dir) 访问状态。
*/

// 输入示例 答案是1
//  3 5 3
//  2 1 2 3
//  1 4 #
//  1 5 \\ (输入时为单个反斜杠字符)
//  2 5 /

#include <bits/stdc++.h>
using namespace std;

struct Pos {
    int r;
    int c;
};

struct StopState {
    int r;
    int c;
    int dir;

    bool operator==(const StopState &other) const
    {
        return r == other.r && c == other.c && dir == other.dir;
    }
};

struct StopStateHash {
    size_t operator()(const StopState &s) const
    {
        size_t h1 = hash<int>()(s.r);
        size_t h2 = hash<int>()(s.c);
        size_t h3 = hash<int>()(s.dir);
        return (h1 * 1315423911u) ^ (h2 * 2654435761u) ^ (h3 + 0x9e3779b9u);
    }
};

struct SimResult {
    // 0: 停下并返回坐标, 1: 途中经过终点, 2: 无限循环且未经过终点
    int type = 2;
    int r = -1;
    int c = -1;
};

static const int DR[4] = {-1, 0, 1, 0}; // 上右下左
static const int DC[4] = {0, 1, 0, -1};

int n, m, k;
int sr, sc, er, ec;
unordered_map<unsigned long long, char> cellType;
unordered_map<int, vector<int>> rowToCols;
unordered_map<int, vector<int>> colToRows;
unordered_map<StopState, SimResult, StopStateHash> transMemo;

unsigned long long packPos(int r, int c)
{
    return (static_cast<unsigned long long>(static_cast<unsigned int>(r)) << 32) |
           static_cast<unsigned int>(c);
}

bool inBoard(int r, int c)
{
    return r >= 1 && r <= n && c >= 1 && c <= m;
}

bool hasComponent(int r, int c)
{
    return cellType.find(packPos(r, c)) != cellType.end();
}

int reflectDir(int dir, char tile)
{
    if (tile == '/')
    {
        if (dir == 0)
            return 1; // 上进 -> 右
        if (dir == 1)
            return 0; // 左进(向右) -> 上
        if (dir == 2)
            return 3; // 下进 -> 左
        return 2;     // 右进(向左) -> 下
    }

    // tile == '\'
    if (dir == 0)
        return 3; // 上进 -> 左
    if (dir == 1)
        return 2; // 左进(向右) -> 下
    if (dir == 2)
        return 1; // 下进 -> 右
    return 0;     // 右进(向左) -> 上
}

bool endOnSegment(int r, int c, int dir, int endR, int endC)
{
    if (dir == 0)
        return ec == c && er <= r - 1 && er >= endR;
    if (dir == 1)
        return er == r && ec >= c + 1 && ec <= endC;
    if (dir == 2)
        return ec == c && er >= r + 1 && er <= endR;
    return er == r && ec <= c - 1 && ec >= endC;
}

// 查询从 (r,c) 朝 dir 方向遇到的第一个“组件格”或边界（虚拟障碍）
// 返回值: obsR, obsC, obsType, isBoundary
tuple<int, int, char, bool> nextObstacle(int r, int c, int dir)
{
    if (dir == 0)
    {
        auto itCol = colToRows.find(c);
        if (itCol == colToRows.end())
            return {0, c, '#', true};

        const vector<int> &rows = itCol->second;
        auto it = lower_bound(rows.begin(), rows.end(), r);
        if (it == rows.begin())
            return {0, c, '#', true};
        --it;
        int rr = *it;
        return {rr, c, cellType[packPos(rr, c)], false};
    }

    if (dir == 2)
    {
        auto itCol = colToRows.find(c);
        if (itCol == colToRows.end())
            return {n + 1, c, '#', true};

        const vector<int> &rows = itCol->second;
        auto it = upper_bound(rows.begin(), rows.end(), r);
        if (it == rows.end())
            return {n + 1, c, '#', true};
        int rr = *it;
        return {rr, c, cellType[packPos(rr, c)], false};
    }

    if (dir == 3)
    {
        auto itRow = rowToCols.find(r);
        if (itRow == rowToCols.end())
            return {r, 0, '#', true};

        const vector<int> &cols = itRow->second;
        auto it = lower_bound(cols.begin(), cols.end(), c);
        if (it == cols.begin())
            return {r, 0, '#', true};
        --it;
        int cc = *it;
        return {r, cc, cellType[packPos(r, cc)], false};
    }

    // dir == 1
    auto itRow = rowToCols.find(r);
    if (itRow == rowToCols.end())
        return {r, m + 1, '#', true};

    const vector<int> &cols = itRow->second;
    auto it = upper_bound(cols.begin(), cols.end(), c);
    if (it == cols.end())
        return {r, m + 1, '#', true};
    int cc = *it;
    return {r, cc, cellType[packPos(r, cc)], false};
}

SimResult simulateOnePress(int startR, int startC, int dir)
{
    StopState memoKey{startR, startC, dir};
    auto memoIt = transMemo.find(memoKey);
    if (memoIt != transMemo.end())
        return memoIt->second;

    unordered_set<StopState, StopStateHash> seen;
    int curR = startR;
    int curC = startC;
    int curDir = dir;

    while (true)
    {
        StopState now{curR, curC, curDir};
        if (seen.find(now) != seen.end())
        {
            SimResult loopRes;
            loopRes.type = 2;
            transMemo[memoKey] = loopRes;
            return loopRes;
        }
        seen.insert(now);

        auto [obsR, obsC, obsType, isBoundary] = nextObstacle(curR, curC, curDir);

        // 碰到边界或积木: 停在前一格
        if (isBoundary || obsType == '#')
        {
            int stopR = obsR - DR[curDir];
            int stopC = obsC - DC[curDir];
            if (endOnSegment(curR, curC, curDir, stopR, stopC))
            {
                SimResult reachRes;
                reachRes.type = 1;
                transMemo[memoKey] = reachRes;
                return reachRes;
            }

            SimResult stopRes;
            stopRes.type = 0;
            stopRes.r = stopR;
            stopRes.c = stopC;
            transMemo[memoKey] = stopRes;
            return stopRes;
        }

        // obsType 为转向板，先看是否经过终点（包含转向板格子）
        if (endOnSegment(curR, curC, curDir, obsR, obsC))
        {
            SimResult reachRes;
            reachRes.type = 1;
            transMemo[memoKey] = reachRes;
            return reachRes;
        }

        int ndir = reflectDir(curDir, obsType);
        int exitR = obsR + DR[ndir];
        int exitC = obsC + DC[ndir];

        // 诅咒规则: 出口若是障碍（边界 / 任意组件）则该板子失效，等价硬墙
        bool blocked = !inBoard(exitR, exitC) || hasComponent(exitR, exitC);
        if (blocked)
        {
            int stopR = obsR - DR[curDir];
            int stopC = obsC - DC[curDir];
            SimResult stopRes;
            stopRes.type = 0;
            stopRes.r = stopR;
            stopRes.c = stopC;
            transMemo[memoKey] = stopRes;
            return stopRes;
        }

        // 正常反射继续
        curR = obsR;
        curC = obsC;
        curDir = ndir;
    }
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<int> answers;
    while (cin >> n >> m >> k)
    {
        cin >> sr >> sc >> er >> ec;

        cellType.clear();
        rowToCols.clear();
        colToRows.clear();
        transMemo.clear();

        for (int i = 0; i < k; ++i)
        {
            int r, c;
            char t;
            cin >> r >> c >> t;
            cellType[packPos(r, c)] = t;
            rowToCols[r].push_back(c);
            colToRows[c].push_back(r);
        }

        for (auto &entry : rowToCols)
        {
            auto &vec = entry.second;
            sort(vec.begin(), vec.end());
            vec.erase(unique(vec.begin(), vec.end()), vec.end());
        }
        for (auto &entry : colToRows)
        {
            auto &vec = entry.second;
            sort(vec.begin(), vec.end());
            vec.erase(unique(vec.begin(), vec.end()), vec.end());
        }

        if (sr == er && sc == ec)
        {
            answers.push_back(0);
            continue;
        }

        queue<Pos> q;
        unordered_map<unsigned long long, int> dist;
        unsigned long long startKey = packPos(sr, sc);
        dist[startKey] = 0;
        q.push({sr, sc});

        int ans = -1;
        while (!q.empty() && ans == -1)
        {
            Pos cur = q.front();
            q.pop();

            int curDist = dist[packPos(cur.r, cur.c)];
            for (int dir = 0; dir < 4; ++dir)
            {
                SimResult res = simulateOnePress(cur.r, cur.c, dir);
                if (res.type == 1)
                {
                    ans = curDist + 1;
                    break;
                }

                if (res.type == 0)
                {
                    unsigned long long key = packPos(res.r, res.c);
                    if (dist.find(key) == dist.end())
                    {
                        dist[key] = curDist + 1;
                        q.push({res.r, res.c});
                    }
                }
            }
        }

        answers.push_back(ans);
    }

    for (size_t i = 0; i < answers.size(); ++i)
    {
        if (i)
            cout << '\n';
        cout << answers[i];
    }

    return 0;
}
// 64 位输出请用 printf("%lld")
