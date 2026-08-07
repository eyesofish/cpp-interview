#include <algorithm>
#include <iostream>
#include <string>

using namespace std;

/*
思路：
1. 字符 's' 不能参与消除，所以它会把整个串切成若干个互不影响的区间。
2. 在每个只包含 'f' 和 'w' 的区间里，最多能消掉多少个字符？
   答案是 2 * min(cnt_f, cnt_w)。

原因：
如果一个区间里同时存在 'f' 和 'w'，那么从左到右看，字符种类一定会在某个位置发生变化，
于是一定存在相邻的 "fw" 或 "wf"，可以消掉一对。消掉之后，剩下的部分仍然是同类问题。
因此最终能消掉的对数，只取决于两种字符谁更少，也就是 min(cnt_f, cnt_w)。

做法：
线性扫描字符串，统计当前区间内 'f' 和 'w' 的个数；
一旦遇到 's'，就结算当前区间的贡献，然后清零重新统计。
最后别忘了结算最后一个区间。

时间复杂度 O(n)，空间复杂度 O(1)。
*/
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;

    long long fire = 0;
    long long water = 0;
    long long ans = 0;

    for (char ch : s) {
        if (ch == 's') {
            // 's' 会切断当前区间，先结算这一段能消掉的数量。
            ans += 2LL * min(fire, water);
            fire = 0;
            water = 0;
        } else if (ch == 'f') {
            ++fire;
        } else if (ch == 'w') {
            ++water;
        }
    }

    // 结算最后一个区间。
    ans += 2LL * min(fire, water);

    cout << ans << '\n';
    return 0;
}
