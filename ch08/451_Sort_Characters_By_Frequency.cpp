#include "../common/HeapPrioritQueue_w_VectorTree.hpp"
#include <iostream>
#include <math.h>
#include <memory>
#include <unordered_map>
#include <vector>

using namespace std;

class Solution {
public:
    struct char_count {
        char chr;
        int count;
    };

    class isMore {
    public:
        bool operator()(char_count*& a, char_count*& b)
        {
            if (a->count == b->count) {
                return a->chr > b->chr;
            }
            return a->count > b->count;
        }
    };

    string frequencySort(string s)
    {
        unordered_map<char, char_count*> char_to_obj_ptr_map;
        HeapPriorityQueue<char_count*, isMore> char_count_obj_ptr_heap;
        for (char chr : s) {
            unordered_map<char, char_count*>::iterator it
                = char_to_obj_ptr_map.find(chr);
            if (it != char_to_obj_ptr_map.end()) {
                it->second->count++;
                HeapPriorityQueue<char_count*, isMore>::Position pos
                    = char_count_obj_ptr_heap.find(it->second);
                char_count_obj_ptr_heap.reorder(pos);
                continue;
            }
            char_count* new_char_cnt_obj = new char_count { chr, 1 };
            char_to_obj_ptr_map[chr] = new_char_cnt_obj;
            char_count_obj_ptr_heap.insert(new_char_cnt_obj);
        }
        // now the heap is ready and ordering itself, we need to detach
        // the top element while there are still elements in there and
        // proceed to make a string.
        string res;
        res.reserve(s.size());
        while (char_count_obj_ptr_heap.size()) {
            char_count* max_char_count_obj = char_count_obj_ptr_heap.min();
            for (int i = 0; i < max_char_count_obj->count; i++) {
                res.push_back(max_char_count_obj->chr);
            }
            char_count_obj_ptr_heap.removeMin();
            char_to_obj_ptr_map.erase(max_char_count_obj->chr);
            delete max_char_count_obj;
        }
        return res;
    }
};

int main()
{
    Solution Sol;

    string res = Sol.frequencySort("tree");
    return 0;
}