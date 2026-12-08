#include "../common/PriorityQueue_w_List.hpp"
#include <iostream>
#include <vector>

using namespace std;

class isMoreInt {
public:
    bool operator()(const int& a, const int& b)
    {
        return a > b;
    }
};

class Solution {
public:
    int lastStoneWeight(vector<int>& stones)
    {
        ListPriorityQueue<int, isMoreInt> stones_PQ;
        int num_stones = static_cast<int>(stones.size());
        int i = 0;
        while (stones_PQ.size() < num_stones) {
            stones_PQ.insert(stones[i]);
            i++;
        }
        while (stones_PQ.size() > 1) {
            int _fir_largest = stones_PQ.min();
            stones_PQ.removeMin();
            int _sec_largest = stones_PQ.min();
            stones_PQ.removeMin();
            if (_fir_largest != _sec_largest) {
                stones_PQ.insert(abs(_fir_largest - _sec_largest));
            } else {
                stones_PQ.insert(0);
            }
        }
        if (!stones_PQ.size()) {
            return 0;
        }

        // will deallocate the last element anyways
        return stones_PQ.min();
    }
};

int main()
{

    vector<int> stones { 2, 7, 4, 1, 8, 1 };
    Solution Sol;
    int res = Sol.lastStoneWeight(stones);
    cout << res << endl;

    return 0;
}