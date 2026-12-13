#pragma once
#include <unordered_map>
#include <vector>

template <typename E>
class VectorCompleteTree {
public:
    using Position = std::vector<E>::iterator;

private:
    std::vector<E> V;
    std::unordered_map<E, Position> element_pos_map;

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
    VectorCompleteTree(int capacity = 50)
        : V(1)
        , element_pos_map()
    {
        V.reserve(capacity);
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
    Position find(const E& e)
    {
        return element_pos_map[e];
    }
    Position last()
    {
        return pos(size());
    }
    void addLast(const E& e)
    {
        V.push_back(e);
        // element_pos_map[e] = std::prev(V.end());
        element_pos_map[e] = pos(static_cast<int>(V.size()) - 1);
    }
    void removeLast()
    {
        element_pos_map.erase(V.back());
        V.pop_back();
    }
    void swap(const Position& p, const Position& q)
    {
        // swap elements at these positions
        E e = *q;
        *q = *p;
        *p = e;
        // swap the positions against these elements
        element_pos_map[*q] = q;
        element_pos_map[*p] = p;
    }
};