/*题目

给定两个整数 x 与 y，你可以进行若干次操作，使得 x 与 y 相等。

每次操作你可以选择任意非负整数 k，选择 x 或 y 中的一个数，并将其加上 2^k。

请计算使 x、y 相等所需的最少操作次数。

输入描述

每个测试文件均包含多组测试数据。

第一行输入一个整数 T（1 ≤ T ≤ 10^4），代表数据组数。

对于每组测试数据，输入一行，包含两个整数 x, y（-10^18 ≤ x, y ≤ 10^18）。

输出描述

对于每组测试数据，输出一行一个整数，表示使 x 与 y 相等的最少操作次数。

样例 1

输入

5
0 0
7 0
5 14
-3 5
-10 10

输出

0
2
2
1
2

*/
#include <bits/stdc++.h>
using namespace std;

using int64 = long long;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--)
    {
        int64 x, y;
        cin >> x >> y;

        int64 d = llabs(x - y);

        int ans = 0;
        while (d > 0)
        {
            if ((d & 1) == 0)
            {
                // 偶数，最低位是 0，直接右移
                d >>= 1;
            }
            else
            {
                // 奇数，当前位必须放 +1 或 -1
                if (d == 1)
                {
                    ans++;
                    break;
                }

                int64 u = 2 - (d & 3);
                // d % 4 == 1 -> u = 1
                // d % 4 == 3 -> u = -1

                d = (d - u) >> 1;
                ans++;
            }
        }

        cout << ans << '\n';
    }

    return 0;
}