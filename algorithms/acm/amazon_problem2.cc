/*
Code Question 2

你是汽车制造公司的物流经理，需要把交付件存入安全仓库。

给定长度为 n 的数组 deliveryLogs，其中 deliveryLogs[i] 表示第 i 条日志中的零件数量；再给定一个偶数 k，表示可用安全仓库数量。

存储规则：

每个仓库只能存放来自同一条日志的货物；不同日志不能混放在同一仓库。
同一条日志可以拆分到多个仓库。
存储完成后，恰好 k/2 个“货物最多”的仓库会被攻破。
剩余 k/2 个仓库是安全的，只统计这些仓库中的货物。
目标：求可获得的最大安全货物数。
*/

#include <bits/stdc++.h>
using namespace std;

int secureMaximumDeliveries(vector<int> logs, int k) {
    if (logs.empty() || k <= 0) {
        return 0;
    }

    const int safeCount = k / 2;
    const int maxLog = *max_element(logs.begin(), logs.end());
    if (safeCount == 0 || maxLog <= 0) {
        return 0;
    }

    /*
      令 t 为“阈值”。
      对每个仓库只记 min(load, t) 的贡献。
      在固定 t 下，最优总贡献可由贪心得到：
      - 每条日志可提供 floor(ai / t) 个满贡献 t；
      - 以及一个余数贡献 ai % t。
      取其中前 k 大贡献后，安全值为：
        best(t) = (top-k capped contribution) - (k/2) * t
      枚举 t，取最大值。
    */
    vector<int> remainders(logs.size());
    long long answer = 0;

    for (int t = 1; t <= maxLog; ++t) {
        long long fullBlocks = 0;
        int remSize = 0;

        for (int x : logs) {
            fullBlocks += x / t;
            int r = x % t;
            if (r > 0) {
                remainders[remSize++] = r;
            }
        }

        long long candidate = 0;
        if (fullBlocks >= k) {
            candidate = 1LL * safeCount * t;
        } else {
            int need = k - static_cast<int>(fullBlocks);
            int take = min(need, remSize);
            long long extra = 0;

            if (take > 0) {
                nth_element(
                    remainders.begin(),
                    remainders.begin() + take,
                    remainders.begin() + remSize,
                    greater<int>());
                for (int i = 0; i < take; ++i) {
                    extra += remainders[i];
                }
            }

            long long cappedTotal = fullBlocks * t + extra;
            candidate = cappedTotal - 1LL * safeCount * t;
            if (candidate < 0) {
                candidate = 0;
            }
        }

        answer = max(answer, candidate);
    }

    if (answer > INT_MAX) {
        return INT_MAX;
    }
    return static_cast<int>(answer);
}
