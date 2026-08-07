#include <iostream>
#include <vector>

using namespace std;

void bubbleSort(vector<int>& nums) {
    int n = static_cast<int>(nums.size());
    for (int i = 0; i < n - 1; ++i) {
        bool swapped = false;
        for (int j = 0; j < n - 1 - i; ++j) {
            if (nums[j] > nums[j + 1]) {
                swap(nums[j], nums[j + 1]);
                swapped = true;
            }
        }

        if (!swapped) {
            break;
        }
    }
}

void printVec(const vector<int>& nums) {
    for (int x : nums) {
        cout << x << ' ';
    }
    cout << '\n';
}

int main() {
    vector<int> nums = {5, 1, 4, 2, 8};

    cout << "before sort: ";
    printVec(nums);

    bubbleSort(nums);

    cout << "after sort: ";
    printVec(nums);
    return 0;
}
