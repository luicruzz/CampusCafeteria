#ifndef QUEUE_H
#define QUEUE_H

#include "LinkedList.h"

template <class T>
class Queue {
private:
    LinkedList<T> values;

public:
    void enqueue(const T& value) { values.pushBack(value); }
    bool dequeue(T& value) { return values.popFront(value); }
    bool isEmpty() const { return values.isEmpty(); }
    int size() const { return values.size(); }
};

#endif
