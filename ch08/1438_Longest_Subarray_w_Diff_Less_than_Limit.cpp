#include "../common/AdaptablePriorityQueue_w_List.hpp"
#include <algorithm>
#include <iostream>
#include <math.h>
#include <memory>
#include <unordered_map>
#include <vector>

using namespace std;

class Solution {
public:
    using vec_posn = vector<int>::iterator;

    class isMore {
    public:
        bool operator()(vec_posn a, vec_posn b)
        {
            return *a >= *b;
        }
    };

    vec_posn pos(int i, vector<int>& V)
    {
        return V.begin() + i;
    }
    int idx(const vec_posn& p, vector<int>& V) const
    {
        return p - V.begin();
    }
    // min and max are in opposite context here;

public:
    int longestSubarray(vector<int>& nums, int limit)
    {
        AdaptPriorityQueue<vec_posn, isMore> vector_posn_priority_queue;
        unordered_map<int, AdaptPriorityQueue<vec_posn, isMore>::Position>
            idx_queue_list_posn_map;
        int count = 0;
        int len = static_cast<int>(nums.size());

        // lets figure out if we can get advantage going front to back or
        // back to front - this is a trick to figure out using percentages
        // or coefficients:
        int asc = 0;
        int desc = 0;
        for (size_t i = 1; i < nums.size(); ++i) {
            if (nums[i] >= nums[i - 1])
                ++asc;
            if (nums[i] <= nums[i - 1])
                ++desc;
        }
        double asc_ratio = static_cast<double>(asc) / (len - 1);
        double desc_ratio = static_cast<double>(desc) / (len - 1);

        if (asc_ratio > desc_ratio) {
            int L = 0;
            int R = 0;
            int i = 0;
            while (i < len) {
                idx_queue_list_posn_map[i] = vector_posn_priority_queue.insert(pos(i, nums));
                while (abs(*vector_posn_priority_queue.min() - *vector_posn_priority_queue.max()) > limit) {
                    vector_posn_priority_queue.remove(idx_queue_list_posn_map[L]);
                    idx_queue_list_posn_map.erase(L);
                    L++;
                }
                i++;
                R++;
                count = (R - L) > count ? (R - L) : count;
            }
        } else {
            int L = len - 1;
            int R = len - 1;
            int i = len - 1;
            while (i >= 0) {
                idx_queue_list_posn_map[i] = vector_posn_priority_queue.insert(pos(i, nums));
                while (abs(*vector_posn_priority_queue.min() - *vector_posn_priority_queue.max()) > limit) {
                    vector_posn_priority_queue.remove(idx_queue_list_posn_map[R]);
                    idx_queue_list_posn_map.erase(R);
                    R--;
                }
                i--;
                L--;
                count = (R - L) > count ? (R - L) : count;
            }
        }

        return count;
    }
};

int main()
{
    Solution Sol;
    // case 1
    // vector<int> nums { 8, 2, 4, 7 };
    // int limit = 4;

    // case 2
    // vector<int> nums { 10, 1, 2, 4, 7, 2 };
    // int limit = 5;

    // case 3
    // vector<int> nums { 4, 2, 2, 2, 4, 4, 2, 2 };
    // int limit = 0;

    // case 4
    vector<int> nums { 10, 9, 8, 7, 6, 5, 4, 3, 2, 1 };
    int limit = 3;
    int res = Sol.longestSubarray(nums, limit);
    cout << res << endl;
    return 0;
}