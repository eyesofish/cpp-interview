#include <bits/stdc++.h>
using namespace std;
int main()
{
    // vector<int> v = {1, 2, 3, 4, 5, 6, 7, 8, 9};
    // vector<int>::iterator it = v.begin();
    // while (it != v.end())
    // {
    //     cout << *it << " ";
    //     it++;
    // }
    vector<int> v = {1, 2, 3, 4, 5, 6, 7, 8, 9};
    auto it = v.rbegin();
    while (it != v.rend())
    {
        cout << *it << " ";
        it++;
    }
    // list<int> l = {10, 20, 30, 40, 50};
    // auto it = l.begin();
    // ++it;
    // ++it;
    // cout << *it << " " << endl;
    // --it;
    // cout << *it << " " << endl;

    // set<int> s = {1, 2, 3, 4, 5, 6, 7, 8, 9};
    // set<int>::iterator it = s.begin();
    // while (it != s.end())
    // {
    //     cout << *it << " ";
    //     it++;
    // }
    return 0;
}