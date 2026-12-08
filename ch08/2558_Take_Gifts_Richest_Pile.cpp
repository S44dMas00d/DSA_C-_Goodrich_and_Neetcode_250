#include "../common/PriorityQueue_w_List.hpp"
#include <iostream>
#include <math.h>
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
    long long pickGifts(vector<int>& gifts, int k)
    {
        ListPriorityQueue<int, isMoreInt> gifts_PQ;
        int num_gifts = static_cast<int>(gifts.size());

        int i = 0;
        while (gifts_PQ.size() < num_gifts) {
            gifts_PQ.insert(gifts[i]);
            i++;
        }
        for (int i = 0; i < k; i++) {
            long long num = gifts_PQ.min();
            gifts_PQ.removeMin();
            gifts_PQ.insert(sqrt(num));
        }
        // now add:
        long long sum = 0;
        while (gifts_PQ.size()) {
            sum += gifts_PQ.min();
            gifts_PQ.removeMin();
        }
        return sum;
    }
};

int main()
{

    // vector<int> gifts { 25, 64, 9, 4, 100 };
    vector<int> gifts { 1, 1, 1, 1 };
    int k = 4;
    Solution Sol;
    long long res = Sol.pickGifts(gifts, k);
    cout << res << endl;

    return 0;
}