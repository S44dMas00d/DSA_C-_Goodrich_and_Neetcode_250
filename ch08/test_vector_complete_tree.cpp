#include "../common/VectorCompleteTree.hpp"
#include <iostream>
#include <vector>

using namespace std;

int main()
{

    VectorCompleteTree<int> VectorCompleteTreeInstance;
    VectorCompleteTreeInstance.addLast(7);
    VectorCompleteTreeInstance.addLast(4);
    VectorCompleteTreeInstance.addLast(8);
    VectorCompleteTreeInstance.addLast(2);
    VectorCompleteTreeInstance.addLast(5);
    VectorCompleteTreeInstance.addLast(3);
    VectorCompleteTreeInstance.addLast(9);
    cout << VectorCompleteTreeInstance.size() << endl;
    VectorCompleteTreeInstance.removeLast();
    cout << *VectorCompleteTreeInstance.last() << endl;
    VectorCompleteTreeInstance.swap(VectorCompleteTreeInstance.last(),
        VectorCompleteTreeInstance.root());

    return 0;
}
