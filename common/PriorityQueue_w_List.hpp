#pragma once
#include <list>

template <typename E, typename C>
class ListPriorityQueue {
private:
    std::list<E> L;
    C isLess;

public:
    using Position = std::list<E>::iterator;
    int size() const;
    bool empty() const;
    void insert(const E& e);
    Position insertWPos(const E& e);
    const E& min() const;
    void remove(Position pos);
    void remove(int idx);
    void removeMin();
};

template <typename E, typename C>
int ListPriorityQueue<E, C>::size() const
{
    return L.size();
}

template <typename E, typename C>
bool ListPriorityQueue<E, C>::empty() const
{
    return L.empty();
}

template <typename E, typename C>
void ListPriorityQueue<E, C>::remove(Position pos)
{
    L.erase(pos);
}

template <typename E, typename C>
void ListPriorityQueue<E, C>::remove(int idx)
{
    L.erase(next(L.begin(), idx));
}

template <typename E, typename C>
ListPriorityQueue<E, C>::Position
ListPriorityQueue<E, C>::insertWPos(const E& e)
{
    using iter = std::list<E>::iterator;
    iter p = L.begin();
    while (p != L.end() && !isLess(e, *p)) {
        ++p;
    }
    return L.insert(p, e);
}

template <typename E, typename C>
void ListPriorityQueue<E, C>::insert(const E& e)
{
    using iter = std::list<E>::iterator;
    iter p = L.begin();
    while (p != L.end() && !isLess(e, *p)) {
        ++p;
    }
    L.insert(p, e);
}

template <typename E, typename C>
const E& ListPriorityQueue<E, C>::min() const
{
    return L.front();
}

template <typename E, typename C>
void ListPriorityQueue<E, C>::removeMin()
{
    L.pop_front();
}
