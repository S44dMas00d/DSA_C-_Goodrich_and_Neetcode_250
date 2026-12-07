#include "../common/AdaptablePriorityQueue_w_List.hpp"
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

    AdaptPriorityQueue<int, isLessInt> AdaptPriorityQueueInstance;
    AdaptPriorityQueueInstance.insert(7);
    AdaptPriorityQueueInstance.insert(4);
    auto pos8 = AdaptPriorityQueueInstance.insert(8);
    AdaptPriorityQueueInstance.insert(2);
    auto pos5 = AdaptPriorityQueueInstance.insert(5);
    AdaptPriorityQueueInstance.insert(3);
    AdaptPriorityQueueInstance.insert(9);
    cout << AdaptPriorityQueueInstance.size() << endl;
    cout << AdaptPriorityQueueInstance.min() << endl;
    AdaptPriorityQueueInstance.removeMin();
    cout << AdaptPriorityQueueInstance.min() << endl;
    auto pos10 = AdaptPriorityQueueInstance.replace(pos5, 10);
    cout << *pos10 << endl;

    return 0;
}
