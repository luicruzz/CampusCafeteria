#ifndef STACK_H
#define STACK_H

#include "LinkedList.h"

template <class T>
class Stack {
private:
    LinkedList<T> values;

public:
    void push(const T& value) { values.pushFront(value); }
    bool pop(T& value) { return values.popFront(value); }
    bool isEmpty() const { return values.isEmpty(); }
    int size() const { return values.size(); }
};

#endif
