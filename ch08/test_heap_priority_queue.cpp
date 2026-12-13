#include "../common/HeapPrioritQueue_w_VectorTree.hpp"
#include <iostream>
#include <vector>

using namespace std;

class isLessInt {
public:
    bool operator()(const int& a, const int& b)
    {
        return a < b;
    }
};

int main()
{
    HeapPriorityQueue<int, isLessInt> HeapPriorityQueueObj;
    HeapPriorityQueueObj.insert(4);
    HeapPriorityQueueObj.insert(5);
    HeapPriorityQueueObj.insert(6);
    HeapPriorityQueueObj.insert(15);
    HeapPriorityQueueObj.insert(9);
    HeapPriorityQueueObj.insert(7);
    HeapPriorityQueueObj.insert(20);
    HeapPriorityQueueObj.insert(16);
    HeapPriorityQueueObj.insert(25);
    HeapPriorityQueueObj.insert(14);
    HeapPriorityQueueObj.insert(12);
    HeapPriorityQueueObj.insert(11);
    HeapPriorityQueueObj.insert(8);

    // HEAP NOW DOES A GOOD REORDER;

    HeapPriorityQueue<int, isLessInt>::Position pos
        = HeapPriorityQueueObj.find(25);
    *pos = 2;
    HeapPriorityQueue<int, isLessInt>::Position posNew
        = HeapPriorityQueueObj.reorderWNewPos(pos);
    HeapPriorityQueue<int, isLessInt>::Position pos2
        = HeapPriorityQueueObj.find(233);
    // cout << pos2 << endl;
    cout << *pos2 << endl;
    cout << &pos2 << endl;
    return 0;
}
