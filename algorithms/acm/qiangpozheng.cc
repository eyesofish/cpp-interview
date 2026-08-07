#include <bits/stdc++.h>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T = 0;
    cin >> T;
    while (T--) {
        int n = 0;
        string s;
        cin >> n >> s;

        const int pair_count = n / 2;
        if (pair_count == 0) {
            cout << 0 << '\n';
            continue;
        }

        vector<int> diff(pair_count);
        for (int i = 0; i < pair_count; ++i) {
            diff[i] = (s[i] - '0') ^ (s[n - 1 - i] - '0');
        }

        const int INF = 1e9;
        array<int, 2> prev{0, 1};

        for (int i = 1; i < pair_count; ++i) {
            array<int, 2> cur{INF, INF};
            for (int last_left = 0; last_left <= 1; ++last_left) {
                const int last_right = last_left ^ diff[i - 1];
                for (int left = 0; left <= 1; ++left) {
                    const int right = left ^ diff[i];
                    int add = 0;
                    if (last_left == 0 && left == 1) {
                        ++add;
                    }
                    if (right == 0 && last_right == 1) {
                        ++add;
                    }
                    cur[left] = min(cur[left], prev[last_left] + add);
                }
            }
            prev = cur;
        }

        int answer = INF;
        for (int last_left = 0; last_left <= 1; ++last_left) {
            const int last_right = last_left ^ diff.back();
            int extra = 0;
            if (last_left == 0 && last_right == 1) {
                ++extra;
            }
            answer = min(answer, prev[last_left] + extra);
        }

        cout << answer << '\n';
    }

    return 0;
}
