#include "../common/PriorityQueue_w_List.hpp"
#include <iostream>
#include <math.h>
#include <vector>

using namespace std;
using iter = vector<int>::iterator;

class isLessInt {
public:
    bool operator()(const iter& a, const iter& b) const
    {
        if (*a != *b) {
            return *a < *b;
        }
        return a < b; // same vector, so iterator order is index order
    }
};

class Solution {
public:
    vector<int> getFinalState(vector<int>& nums,
        int k, int multiplier)
    {
        ListPriorityQueue<iter, isLessInt> numsPQ;
        int len_nums = static_cast<int>(nums.size());
        int i = 0;
        // first load in the heap.
        while (numsPQ.size() < len_nums) {
            numsPQ.insert(nums.begin() + i);
            i++;
        }
        i = 0;
        while (i < k) {
            const iter curr_min = numsPQ.min();
            numsPQ.removeMin();
            *curr_min = (*curr_min) * multiplier;
            numsPQ.insert(curr_min);
            i++;
        }
        vector<int> new_nums(nums.size(), 0);
        i = 0;
        while (i < len_nums) {
            new_nums[i] = nums[i];
            i++;
        }
        return new_nums;
    }
};

int main()
{

    // vector<int> gifts { 25, 64, 9, 4, 100 };
    vector<int> nums { 1, 3, 5 };
    int k = 5;
    int mult = 3;
    Solution Sol;
    vector<int> res = Sol.getFinalState(nums, k, mult);
    return 0;
}