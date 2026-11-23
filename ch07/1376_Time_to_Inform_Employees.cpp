#include <iostream>
#include <set>
#include <unordered_map>
#include <utility>
#include <vector>

using namespace std;

class Solution {
public:
    void numOfMinutesHelper(int n, int headID, int idx, int elapsed, int& total_time,
        vector<int>& manager, vector<int>& informTime)
    {
        vector<int> children;
        for (size_t i = 0; i < n; ++i) {
            if (manager[i] == idx) {
                children.push_back(i);
            }
        }
        // when idx's subordinates get the news
        elapsed += informTime[idx];
        // answer = latest time anyone is reached
        total_time = max(total_time, elapsed);

        for (size_t i = 0; i < children.size(); ++i) {
            numOfMinutesHelper(n, headID, children[i], elapsed, total_time, manager, informTime);
        }
    }

    int numOfMinutes(int n, int headID, vector<int>& manager, vector<int>& informTime)
    {
        int total_time = 0;
        numOfMinutesHelper(n, headID, headID, 0, total_time, manager, informTime);
        return total_time;
    }
};

int main()
{

    Solution Sol;
    // vector<int> manager = { 12, 7, 18, 11, 13, 21, 12, -1, 6, 5, 14, 13, 14, 9, 20, 13, 11, 1, 1, 2, 3, 19 };
    // vector<int> informTime = { 0, 540, 347, 586, 0, 748, 824, 486, 0, 777, 0, 202, 653, 713, 454, 0, 0, 0, 574, 735, 721, 772 };
    // int res = Sol.numOfMinutes(22, 7, manager, informTime);
    // vector<int> manager = { 2, 2, -1, 2, 2, 2 };
    // vector<int> informTime = { 0, 0, 1, 0, 0, 0 };
    // int res = Sol.numOfMinutes(6, 2, manager, informTime);
    vector<int> manager = { -1, 0, 0, 1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6 };
    vector<int> informTime = { 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0 };
    int res = Sol.numOfMinutes(15, 0, manager, informTime);

    cout << res << endl;
    // cout << (0 == NULL) << endl;  true, not gonna work

    return 0;
}