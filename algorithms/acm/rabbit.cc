#include <bits/stdc++.h>
using namespace std;

using int64 = long long;

constexpr int MOD = 1'000'000'007;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int q;
    if (!(cin >> q)) {
        return 0;
    }

    vector<pair<int, int>> queries(q);
    int max_r = 0;
    for (int i = 0; i < q; ++i) {
        int l, r;
        cin >> l >> r;
        queries[i] = {l, r};
        max_r = max(max_r, r);
    }

    vector<int64> f(max_r + 2, 0);
    vector<int64> prefix(max_r + 2, 0);

    for (int i = 1; i <= max_r; ++i) {
        if (i <= 2) {
            f[i] = 1;
        } else {
            f[i] = (f[i - 1] + f[i - 2]) % MOD;
        }

        prefix[i] = (prefix[i - 1] + 1LL * i * f[i]) % MOD;
    }

    for (const auto& [l, r] : queries) {
        int64 answer = (prefix[r] - prefix[l - 1] + MOD) % MOD;
        cout << answer << '\n';
    }

    return 0;
}
