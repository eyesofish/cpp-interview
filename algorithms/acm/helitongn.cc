#include <bits/stdc++.h>
using namespace std;

using int64 = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int64 n;
        cin >> n;

        vector<int> bits;
        for (int i = 0; i < 63; ++i) {
            if ((n >> i) & 1LL) {
                bits.push_back(i);
            }
        }

        int64 x = 0;
        int ones = static_cast<int>(bits.size());

        if (ones == 1) {
            for (int i = 0; i < 63; ++i) {
                if (((n >> i) & 1LL) == 0) {
                    x = 1LL << i;
                    break;
                }
            }
        } else {
            int need = ones / 2;
            for (int i = 0; i < need; ++i) {
                x |= 1LL << bits[i];
            }
        }

        int64 y = x ^ n;
        cout << x << ' ' << y << '\n';
    }
    return 0;
}
