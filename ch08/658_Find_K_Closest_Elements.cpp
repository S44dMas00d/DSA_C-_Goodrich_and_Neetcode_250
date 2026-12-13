#include <algorithm>
#include <iostream>
#include <math.h>
#include <memory>
#include <unordered_map>
#include <vector>

using namespace std;

class Solution {
public:
    vector<int> findClosestElements(vector<int>& arr, int k, int x)
    {
        vector<int> res(arr.begin(), arr.begin() + k);
        // integer tracking external loop and main arr
        int i = k;
        // integer tracking the res array and is to cycle from start
        int j = 0;
        int n = static_cast<int>(arr.size());
        while (i < n) {
            int a = arr[i];
            int b = res[j];
            if ((abs(a - x) < abs(b - x))
                || ((abs(a - x) < abs(b - x)) && a < b)) {
                res[j] = arr[i];
                j = (j + 1) % k;
            }
            i++;
        }
        sort(res.begin(), res.end());
        return res;
    }
};

int main()
{
    Solution Sol;
    // case 1
    // vector<int> nums { 1, 2, 3, 4, 5 };
    // int k = 4;
    // int x = 3;

    // case 2
    // vector<int> nums { 1, 1, 2, 3, 4, 5 };
    // int k = 4;
    // int x = -1;

    // case 3
    vector<int> nums { 1, 1, 1, 10, 10, 10 };
    int k = 1;
    int x = 9;
    vector<int> res = Sol.findClosestElements(nums, k, x);
    return 0;
}