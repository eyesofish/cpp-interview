#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

int main() {
    int n;
    cin >> n;

    vector<int> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }

    if (n == 1) {
        cout << 0 << '\n';
        return 0;
    }

    int answer = a[0] - a[n - 1];
    answer = max(answer, a[n - 1] - a[0]);

    for (int i = 1; i <= n - 2; ++i) {
        answer = max(answer, a[i] - a[n - 1]);
        answer = max(answer, a[0] - a[i]);
    }

    cout << answer << '\n';
    return 0;
}
