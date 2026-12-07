#include "../common/PriorityQueue_w_List.hpp"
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

    ListPriorityQueue<int, isLessInt> ListPriorityQueueInstance;
    ListPriorityQueueInstance.insert(7);
    ListPriorityQueueInstance.insert(4);
    ListPriorityQueueInstance.insert(8);
    ListPriorityQueueInstance.insert(2);
    ListPriorityQueueInstance.insert(5);
    ListPriorityQueueInstance.insert(3);
    ListPriorityQueueInstance.insert(9);
    cout << ListPriorityQueueInstance.min() << endl;
    cout << ListPriorityQueueInstance.size() << endl;
    ListPriorityQueueInstance.removeMin();
    cout << ListPriorityQueueInstance.size() << endl;

    return 0;
}
