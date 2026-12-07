#pragma once
#include <vector>

template <typename E>
class VectorCompleteTree {
private:
    std::vector<E> V;

public:
    using Position = std::vector<E>::iterator;

protected:
    Position pos(int i)
    {
        return V.begin() + i;
    }
    int idx(const Position& p) const
    {
        return p - V.begin();
    }

public:
    VectorCompleteTree()
        : V(1)
    {
    }

    int size() const
    {
        return V.size() - 1;
    }
    Position left(const Position& p)
    {
        return pos(2 * idx(p));
    }
    Position right(const Position& p)
    {
        return pos(2 * idx(p) + 1);
    }
    Position parent(const Position& p)
    {
        return pos(idx(p) / 2);
    }
    bool hasLeft(const Position& p)
    {
        return 2 * idx(p) <= size();
    }
    bool hasRight(const Position& p)
    {
        return 2 * idx(p) + 1 <= size();
    }
    bool isRoot(const Position& p)
    {
        return idx(p) == 1;
    }
    Position root()
    {
        return pos(1);
    }
    Position last()
    {
        return pos(size());
    }
    void addLast(const E& e)
    {
        V.push_back(e);
    }
    void removeLast()
    {
        V.pop_back();
    }
    void swap(const Position& p, const Position& q)
    {
        E e = *q;
        *q = *p;
        *p = e;
    }
};