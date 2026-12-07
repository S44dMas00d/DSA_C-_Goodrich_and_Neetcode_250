#pragma once
#include <list>

template <typename E, typename C>
class ListPriorityQueue {
private:
    std::list<E> L;
    C isLess;

public:
    int size() const;
    bool empty() const;
    void insert(const E& e);
    const E& min() const;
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
