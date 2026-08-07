
/*完整题目如下，我按图片内容给你整理成可复制文字版：

---

给定一个长度为 (n) 的数组 ((a_1, a_2, \cdots, a_n))，初始时，对于所有 (1 \le i \le n) 均有
[
a_i = i
]

定义一对二元组（有序对）((i, j)) 满足 (1 \le i, j \le n,\ i \ne j)；若
[
a_i \le m,\ a_j > m
]
则称 ((i, j)) 是一个**好的二元组**。

你可以进行如下操作任意次（包括 0 次）：

* 选择一个下标 (i)，将 (a_i) 修改为 (n - a_i + 1)。

请问在最优操作后，数组中最多能有多少个不同的好的二元组。

---

### 输入描述

每个测试文件均包含多组测试数据。第一行输入一个整数 (T) ((1 \le T \le 10^4)) 表示数据组数，每组测试数据描述如下：

* 一行输入两个整数 (n, m) ((1 \le n, m \le 10^9))，表示数组长度与阈值。

---

### 输出描述

对于每一组测试数据，新起一行，输出一个整数，表示在最优操作后，最多存在的不同好的二元组数量。

---

### 样例 1

**输入**

```text
4
5 2
4 1
1 1
3 10
```

**输出**

```text
6
4
0
0
```

---

你要是嫌还不够，我下一条可以继续给你把这题的**样例解释也完整补出来**。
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
        int64 n, m;
        cin >> n >> m;

        if (m >= n)
        {
            cout << 0 << '\n';
            continue;
        }

        int64 L = max<int64>(0, 2 * m - n);
        int64 U = min<int64>(n, 2 * m);

        int64 half1 = n / 2;
        int64 half2 = (n + 1) / 2;

        int64 ans = 0;

        auto calc = [&](int64 x) -> int64
        {
            if (x < L || x > U)
                return -1;
            return x * (n - x);
        };

        ans = max(ans, calc(min(max(half1, L), U)));
        ans = max(ans, calc(min(max(half2, L), U)));
        ans = max(ans, calc(L));
        ans = max(ans, calc(U));

        cout << ans << '\n';
    }

    return 0;
}