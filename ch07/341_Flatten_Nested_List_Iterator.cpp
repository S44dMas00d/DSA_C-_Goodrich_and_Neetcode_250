#include <iostream>
#include <limits>
#include <optional>
#include <stack>
#include <vector>

// CODE RUNS ON LEETCODE SITE ONLY THIS STRUCT IS JUST FOR CONCEPT

using namespace std;

class NestedInteger {
    bool is_integer;
    int value;
    vector<NestedInteger> list;

public:
    bool isInteger() const
    {
        return is_integer;
    }

    int getInteger() const
    {
        return value;
    }

    const vector<NestedInteger>& getList() const
    {
        return list;
    }
};

class NestedIterator {
    stack<const vector<NestedInteger>*> upperVecPtrs;
    stack<int> upperVecCurrIndexes;

    const vector<NestedInteger>* list;
    int curr_list_idx;
    bool ready;

    // Moves the iterator to the next available integer.
    void advance()
    {
        ready = false;

        while (true) {

            // There are more elements in the current list.
            if (curr_list_idx + 1 < list->size()) {
                curr_list_idx++;

                // Found an integer.
                if ((*list)[curr_list_idx].isInteger()) {
                    ready = true;
                    return;
                }

                // Found a nested list: save parent state.
                upperVecPtrs.push(list);
                upperVecCurrIndexes.push(curr_list_idx);

                list = &(*list)[curr_list_idx].getList();
                curr_list_idx = -1;
            }

            // Current list exhausted: return to parent.
            else {
                if (upperVecPtrs.empty())
                    return;

                list = upperVecPtrs.top();
                upperVecPtrs.pop();

                curr_list_idx = upperVecCurrIndexes.top();
                upperVecCurrIndexes.pop();
            }
        }
    }

public:
    NestedIterator(vector<NestedInteger>& nestedList)
    {
        list = &nestedList;
        curr_list_idx = -1;
        ready = false;

        advance();
    }

    int next()
    {
        int result = (*list)[curr_list_idx].getInteger();
        advance();
        return result;
    }

    bool hasNext()
    {
        return ready;
    }
};

int main()
{
    return 0;
}