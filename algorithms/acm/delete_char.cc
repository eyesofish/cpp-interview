#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n = 0;
    string s;
    cin >> n >> s;

    vector<int> freq(26, 0);
    for (char ch : s)
    {
        ++freq[ch - 'a'];
    }

    vector<int> need(26, 0);
    need[25] = freq[25];
    for (int i = 24; i >= 0; --i)
    {
        need[i] = min(freq[i], need[i + 1]);
    }

    vector<int> remain = freq;
    vector<int> used(26, 0);
    string answer;
    answer.reserve(s.size());

    for (char ch : s)
    {
        int current = ch - 'a';
        --remain[current];

        if (used[current] == need[current])
        {
            continue;
        }

        while (!answer.empty())
        {
            int last = answer.back() - 'a';
            if (answer.back() <= ch)
            {
                break;
            }
            if (used[last] - 1 + remain[last] < need[last])
            {
                break;
            }
            --used[last];
            answer.pop_back();
        }

        answer.push_back(ch);
        ++used[current];
    }

    cout << answer << '\n';
    return 0;
}
