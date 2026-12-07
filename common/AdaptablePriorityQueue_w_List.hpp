#pragma once
#include <list>

template <typename E, typename C>
class AdaptPriorityQueue {
private:
    std::list<E> L;
    C isLess;

public:
    using Position = std::list<E>::iterator;

public:
    int size() const;
    bool empty() const;
    Position insert(const E& e);
    const E& min() const;
    void removeMin();
    void remove(const Position& p);
    Position replace(const Position& p, const E& e);
};

template <typename E, typename C>
int AdaptPriorityQueue<E, C>::size() const
{
    return L.size();
}

template <typename E, typename C>
bool AdaptPriorityQueue<E, C>::empty() const
{
    return L.empty();
}

template <typename E, typename C>
AdaptPriorityQueue<E, C>::Position
AdaptPriorityQueue<E, C>::insert(const E& e)
{
    Position p = L.begin();
    while (p != L.end() && !isLess(e, *p))
        ++p;
    L.insert(p, e);
    Position pos = --p;
    return pos;
}

template <typename E, typename C>
const E& AdaptPriorityQueue<E, C>::min() const
{
    return L.front();
}

template <typename E, typename C>
void AdaptPriorityQueue<E, C>::removeMin()
{
    L.pop_front();
}

template <typename E, typename C>
void AdaptPriorityQueue<E, C>::remove(const Position& p)
{
    L.erase(p);
}

template <typename E, typename C>
AdaptPriorityQueue<E, C>::Position
AdaptPriorityQueue<E, C>::replace(
    const Position& p,
    const E& e)
{
    L.erase(p);
    return insert(e);
}