#include <iostream>
#include <math.h>
#include <vector>

using namespace std;

class isLessInt {
public:
    bool operator()(const int& a, const int& b)
    {
        return a < b;
    }
};
class isMoreInt {
public:
    bool operator()(const int& a, const int& b)
    {
        return a > b;
    }
};

template <typename E>
class VectorTree {
private:
public:
    vector<E>& V;
    int n;

    using iter = vector<E>::iterator;

    iter itr(int i)
    {
        return V.begin() + i - 1;
    }
    int idx(const iter& it)
    {
        return it - V.begin() + 1;
    }

    // protected:
public:
    VectorTree(vector<int>& nums)
        : V(nums)
        , n(0)
    {
    }
    int size() const
    {
        // return V.size();
        return n;
    }
    iter root()
    {
        return itr(1);
    }
    iter left(const iter& it)
    {
        return itr(2 * idx(it));
    }
    iter right(const iter& it)
    {
        return itr(2 * idx(it) + 1);
    }
    iter parent(const iter& it)
    {
        return itr(idx(it) / 2);
    }
    bool hasLeft(const iter& it)
    {
        return 2 * idx(it) <= size();
    }
    bool hasRight(const iter& it)
    {
        return 2 * idx(it) + 1 <= size();
    }
    bool isRoot(const iter& it)
    {
        return idx(it) == 1;
    }
    void swap(const iter& p, const iter& q)
    {
        E e = *q;
        *q = *p;
        *p = e;
    }
    // skip on add and remove from the vector complete tree because
    // every thing in this array needs to happen in place.
};

class Solution {
    using iter = typename VectorTree<int>::iter;

public:
    vector<int> sortArray(vector<int>& nums)
    {
        VectorTree<int> vec_tree(nums);
        int len_nums = static_cast<int>(nums.size());
        // phase 1 - move boundary or size to the right and
        // use up heap bubbling to setup heap tree with max at top.
        while (vec_tree.size() < len_nums) {
            vec_tree.n++;
            iter v = vec_tree.itr(vec_tree.n);
            while (!vec_tree.isRoot(v)) {
                iter u = vec_tree.parent(v);
                if (*v < *u) {
                    break;
                }
                vec_tree.swap(v, u);
                v = u;
            }
        }
        // phase 2 - move boundary to the left after swapping the largest
        // element with the last one and then using down heap bubbling to reaquire
        // the heap order.
        while (vec_tree.size() > 0) {
            iter u = vec_tree.root();
            vec_tree.swap(u, vec_tree.itr(vec_tree.n));
            vec_tree.n--;
            while (vec_tree.hasLeft(u)) {
                iter v = vec_tree.left(u);
                if (vec_tree.hasRight(u) && (*vec_tree.right(u) > *v)) {
                    v = vec_tree.right(u);
                }
                if (*v > *u) {
                    vec_tree.swap(v, u);
                    u = v;
                } else {
                    break;
                }
            }
        }
        // move was needed. nums is a reference parameter, so a plain
        // return nums; can't be moved automatically and would copy the
        // whole array.
        return std::move(nums);
    }
};

int main()
{
    Solution Sol;
    vector<int> nums { 3, 7, 2, 1, 4 };
    vector<int> res = Sol.sortArray(nums);
    return 0;
}