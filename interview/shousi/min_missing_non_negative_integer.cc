#include <bits/stdc++.h>
using namespace std;

int firstMissingNonNegative(vector<int> &nums)
{
    int n = nums.size();
    int l = 0;
    int r = n;
    while (l < r)
    {
        int mid = l + (r - l) / 2;
        if (nums[mid] <= mid)
        {
            l = mid + 1;
        }
        else
        {
            r = mid;
        }
    }
    return l;
}

int main()
{
    // 测试用例1: 连续序列从0开始
    vector<int> nums1 = {0, 1, 2, 3, 4};
    cout << "Test case 1: {0, 1, 2, 3, 4} -> Expected: 5, Got: " << firstMissingNonNegative(nums1) << endl;

    // 测试用例2: 缺少中间某个数字
    vector<int> nums2 = {0, 1, 3, 4, 6};
    cout << "Test case 2: {0, 1, 3, 4, 6} -> Expected: 2, Got: " << firstMissingNonNegative(nums2) << endl;

    // 测试用例3: 只有一个元素0
    vector<int> nums3 = {0};
    cout << "Test case 3: {0} -> Expected: 1, Got: " << firstMissingNonNegative(nums3) << endl;

    // 测试用例4: 只有一个元素且不是0
    vector<int> nums4 = {1};
    cout << "Test case 4: {1} -> Expected: 0, Got: " << firstMissingNonNegative(nums4) << endl;

    // 测试用例5: 空数组
    vector<int> nums5 = {};
    cout << "Test case 5: {} -> Expected: 0, Got: " << firstMissingNonNegative(nums5) << endl;

    // 测试用例6: 跳过多个数字
    vector<int> nums6 = {0, 1, 2, 6, 7, 8};
    cout << "Test case 6: {0, 1, 2, 6, 7, 8} -> Expected: 3, Got: " << firstMissingNonNegative(nums6) << endl;

    // 测试用例7: 所有数字都大于其索引
    vector<int> nums7 = {1, 2, 3, 4, 5};
    cout << "Test case 7: {1, 2, 3, 4, 5} -> Expected: 0, Got: " << firstMissingNonNegative(nums7) << endl;

    // 测试用例8: 混合情况
    vector<int> nums8 = {0, 2, 3, 4, 5};
    cout << "Test case 8: {0, 2, 3, 4, 5} -> Expected: 1, Got: " << firstMissingNonNegative(nums8) << endl;

    // 测试用例9: 部分连续序列
    vector<int> nums9 = {0, 1, 2, 4, 5, 6};
    cout << "Test case 9: {0, 1, 2, 4, 5, 6} -> Expected: 3, Got: " << firstMissingNonNegative(nums9) << endl;

    // 测试用例10: 大数值但连续
    vector<int> nums10 = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 11, 12};
    cout << "Test case 10: {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 11, 12} -> Expected: 10, Got: " << firstMissingNonNegative(nums10) << endl;

    return 0;
}