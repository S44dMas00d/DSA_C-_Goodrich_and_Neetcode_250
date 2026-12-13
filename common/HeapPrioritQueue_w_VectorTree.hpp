#pragma once
#include "VectorCompleteTree.hpp"
#include <algorithm>
#include <vector>

template <typename E, typename C>
class HeapPriorityQueue {
private:
    VectorCompleteTree<E> T;
    C isLess;

public:
    using Position = typename VectorCompleteTree<E>::Position;
    HeapPriorityQueue(int capacity = 50);
    int size() const;
    bool empty() const;
    void insert(const E& e);
    Position insertWpos(const E& e);
    const E& min();
    void removeMin();
    void reorder(Position u);
    Position reorderWNewPos(Position u);
    Position find(const E& e);
};

template <typename E, typename C>
HeapPriorityQueue<E, C>::HeapPriorityQueue(int capacity)
    : T(capacity)
{
}

template <typename E, typename C>
int HeapPriorityQueue<E, C>::size() const
{
    return T.size();
}

template <typename E, typename C>
bool HeapPriorityQueue<E, C>::empty() const
{
    return size() == 0;
}

template <typename E, typename C>
const E& HeapPriorityQueue<E, C>::min()
{
    return *(T.root());
}

template <typename E, typename C>
void HeapPriorityQueue<E, C>::insert(const E& e)
{
    T.addLast(e);
    Position v = T.last();
    while (!T.isRoot(v)) {
        Position u = T.parent(v);
        if (!isLess(*v, *u)) {
            break;
        }
        T.swap(v, u);
        v = u;
    }
}

template <typename E, typename C>
HeapPriorityQueue<E, C>::Position
HeapPriorityQueue<E, C>::insertWpos(const E& e)
{
    T.addLast(e);
    Position v = T.last();
    while (!T.isRoot(v)) {
        Position u = T.parent(v);
        if (!isLess(*v, *u)) {
            break;
        }
        T.swap(v, u);
        v = u;
    }
    return v;
}

template <typename E, typename C>
HeapPriorityQueue<E, C>::Position
HeapPriorityQueue<E, C>::find(const E& e)
{
    Position pos = T.find(e);
    return pos;
}

template <typename E, typename C>
void HeapPriorityQueue<E, C>::removeMin()
{
    if (size() == 1) {
        T.removeLast();
    } else {
        Position u = T.root();
        T.swap(u, T.last());
        T.removeLast();
        // the following checks for only left and not right because
        // the elements are loaded using T.addLast() and so a hole on
        // left is not possible with an element in the right.
        while (T.hasLeft(u)) {
            Position v = T.left(u);
            if (T.hasRight(u) && isLess(*(T.right(u)), *v)) {
                v = T.right(u);
            }
            if (isLess(*v, *u)) {
                T.swap(u, v);
                u = v;
            } else {
                break;
            }
        }
    }
}

template <typename E, typename C>
void HeapPriorityQueue<E, C>::reorder(Position u)
{
    // BUBBLE UP:
    while (!T.isRoot(u)) {
        Position v = T.parent(u);
        if (!isLess(*u, *v)) {
            break;
        }
        T.swap(u, v);
        u = v;
    }

    // BUBBLE DOWN:
    while (T.hasLeft(u)) {
        Position v = T.left(u);
        if (T.hasRight(u) && isLess(*(T.right(u)), *v)) {
            v = T.right(u);
        }
        if (isLess(*v, *u)) {
            T.swap(u, v);
            u = v;
        } else {
            break;
        }
    }
}

template <typename E, typename C>
HeapPriorityQueue<E, C>::Position
HeapPriorityQueue<E, C>::reorderWNewPos(Position u)
{
    // BUBBLE UP:
    while (!T.isRoot(u)) {
        Position v = T.parent(u);
        if (!isLess(*u, *v)) {
            break;
        }
        T.swap(u, v);
        u = v;
    }

    // BUBBLE DOWN:
    while (T.hasLeft(u)) {
        Position v = T.left(u);
        if (T.hasRight(u) && isLess(*(T.right(u)), *v)) {
            v = T.right(u);
        }
        if (isLess(*v, *u)) {
            T.swap(u, v);
            u = v;
        } else {
            break;
        }
    }
    return u;
}
