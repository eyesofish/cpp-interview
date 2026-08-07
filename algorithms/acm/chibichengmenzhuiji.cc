#include <iostream>

using namespace std;

using int64 = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        int64 v1, v2, v3, x, y;
        cin >> v1 >> v2 >> v3 >> x >> y;

        int64 need = y * max<int64>(0, v1 - v3);
        cout << (v2 * x >= need ? "Yes" : "No") << '\n';
    }

    return 0;
}
