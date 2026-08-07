#include <bits/stdc++.h>
using namespace std;
int main()
{
    int a = 10;
    int b = 20;

    int *const p = &a;
    // p = &b;   // 不可以，p自己不能改
    *p = 30; // 可以，能改a的值
}