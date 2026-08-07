/*
题目：护送任务

地图上有 n 名玩家。第 i 名玩家的出生点是 p_i，任务终点是 q_i。
所有坐标都在一条直线上（游戏地图视为数轴），所有玩家移动速度均为 1，
因此移动距离等于消耗时间。

当前持有妖伞的玩家称为持伞人，游戏按以下规则进行：
1) 初始时，第 1 名玩家是持伞人，妖伞坐标为 p_1。
2) 当第 i 名玩家成为持伞人时，他会直接走向自己的任务终点 q_i，妖伞随之移动。
3) 在移动过程中，如果经过其他玩家的出生点 p_j，则该玩家加入“护送小队”（入队尾），
   并从入队开始持续跟随妖伞移动。
4) 若某玩家已在小队内、但不是持伞人，并且在跟随过程中妖伞到达了他的任务终点 q_j，
   则该玩家被标记为“任务完成”（但仍留在小队中继续跟随）。
5) 当妖伞到达当前持伞人的终点 q_i 时，第 i 名玩家被标记为“任务完成”并移出小队，
   随后系统选择下一任持伞人：
   - 若小队非空：检查队首玩家，若已完成则移出并继续检查下一位，
     直到找到第一个未完成任务的玩家，由他接任持伞人。
   - 若小队为空：从还未进过小队的玩家中，选择出生点 p 最小的那位来接力
     （保证 p_1 < p_2 < ... < p_n，即编号最小的未参与玩家）。
     该玩家需要从自己的 p 跑到当前妖伞位置拾取妖伞；此段时间妖伞静止，
     拾取后该玩家加入小队尾并立刻成为新持伞人。
6) 当所有玩家都被标记为“任务完成”并离开小队后，活动结束。

注意：
- 若多个事件在同一位置发生，先处理玩家入队，再处理任务完成。
- 若多名玩家同时满足入队条件，按编号（即出生点坐标）从小到大依次入队尾。

你需要计算每位玩家作为持伞人时，妖伞一共移动了多久。
只统计“妖伞跟随持伞人移动”的时间；
小队为空时有人跑来拾伞的那段空档时间不计入贡献。
*/

#include <iostream>
#include <bits/stdc++.h>
using namespace std;

int main()
{
    int n = 0;
    cin >> n;
    vector<vector<int>> input(n, vector<int>(2, 0));
    vector<int> ans(n, 0);
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < 2; j++)
        {
            int x;
            cin >> x;
            input[i][j] = x;
        }
    }
    queue<int> q;
    vector<bool> players(n, false);
    unordered_map<int, vector<int>> pos_to_start;
    unordered_map<int, vector<int>> pos_to_end;

    for (int i = 0; i < n; i++)
    {
        int start = input[i][0];
        int end = input[i][1];
        pos_to_start[start].push_back(i);
        pos_to_start[end].push_back(i);
    }

    q.push(0);
    int curr_pos = input[0][0];
    while (!q.empty())
    {
        int player = q.front();
        if (players[player])
        {
            q.pop();
            continue;
        }
        q.pop();

        int start = input[player][0];
        int end = input[player][1];
        ans[player] = end - curr_pos;
        for (int i = curr_pos; i <= end; i++)
        {
            if (pos_to_start.find(i) != pos_to_start.end())
            {
                for (auto &x : pos_to_start[i])
                {
                    q.push(x);
                }
            }
            if (pos_to_end.find(i) != pos_to_end.end())
            {
                for (auto &x : pos_to_end[i])
                {
                    players[x] = true;
                }
            }
        }
        curr_pos = end;
    }

    for (auto it : ans)
    {
        cout << it;
    }
}
