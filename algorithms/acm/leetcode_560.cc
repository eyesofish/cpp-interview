/*给你一个整数数组 nums 和一个整数 k ，请你统计并返回 该数组中和为 k 的子数组的个数 。

子数组是数组中元素的连续非空序列。



示例 1：

输入：nums = [1,1,1], k = 2
输出：2
示例 2：

输入：nums = [1,2,3], k = 3
输出：2


提示：

1 <= nums.length <= 2 * 104
-1000 <= nums[i] <= 1000
-107 <= k <= 107*/
#include <bits/stdc++.h>
using namespace std;

int subarraySum(vector<int> &nums, int k)
{
    int n = nums.size();
    int ans = 0;
    unordered_map<int, int> mp; // record the freq of curr_sum-k
    int curr_sum = 0;
    mp[0] = 1;
    for (int i = 0; i < n; i++)
    {

        curr_sum += nums[i];

        if (mp.contains(curr_sum - k))
        {
            ans += mp[curr_sum - k];
        }
        mp[curr_sum]++;
    }
    return ans;
}

int main()
{
    vector<int> nums = {1, 1, 1};
    int k = 2;
    cout << subarraySum(nums, k);
};