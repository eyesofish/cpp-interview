#include <bits/stdc++.h>
using namespace std;

// /*a ,b, c ,.. aa ,ab, ac ,ad,... az, ba,bb, bc, bd...,zy,zz,aaa*/
// a- z 26
// aa --az 26  aa -> 27  ab ->28
// ba --bz 26
// ...
// za-zz 26   //26*26
// aaa -aaz 26
// aba -abz 26
// ...
// zza - zzz 26//26*26*26

// n%26  hash a- z  1-26 / 0-25

int main()
{

    int n = 18279;
    if (n <= 0)
        return 0;
    string ans;
    while (n)
    {
        int cnt = n % 26;
        if (cnt == 0)
        {
            ans += 'z'; // cycle
            n = n / 26 - 1;
            continue;
        }
        // n /= 26;
        n = (n - 1) / 26;
        ans += 'a' + cnt - 1;
    }
    reverse(ans.begin(), ans.end());
    cout << ans << '\n';
}