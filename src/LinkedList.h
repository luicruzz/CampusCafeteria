#ifndef LINKED_LIST_H
#define LINKED_LIST_H

template <class T>
struct ListNode {
    T data;
    ListNode<T>* next;

    ListNode(const T& value) : data(value), next(nullptr) {}
};

// La lista guarda nodos. Si T es un pointer, no borra el objeto apuntado.
template <class T>
class LinkedList {
private:
    ListNode<T>* head;
    ListNode<T>* tail;
    int count;

    LinkedList(const LinkedList&) = delete;
    LinkedList& operator=(const LinkedList&) = delete;

public:
    LinkedList() : head(nullptr), tail(nullptr), count(0) {}
    ~LinkedList() { clear(); }

    bool isEmpty() const { return count == 0; }
    int size() const { return count; }
    const ListNode<T>* getHead() const { return head; }

    void pushBack(const T& value) {
        ListNode<T>* node = new ListNode<T>(value);
        if (tail == nullptr) {
            head = node;
        } else {
            tail->next = node;
        }
        tail = node;
        count++;
    }

    void pushFront(const T& value) {
        ListNode<T>* node = new ListNode<T>(value);
        node->next = head;
        head = node;
        if (tail == nullptr) {
            tail = node;
        }
        count++;
    }

    bool popFront(T& value) {
        bool removed = false;
        if (head != nullptr) {
            ListNode<T>* old = head;
            value = old->data;
            head = head->next;
            delete old;
            count--;
            if (head == nullptr) {
                tail = nullptr;
            }
            removed = true;
        }
        return removed;
    }

    bool removeAt(int index) {
        bool removed = false;
        if (index >= 0 && index < count) {
            ListNode<T>* previous = nullptr;
            ListNode<T>* current = head;
            for (int i = 0; i < index; i++) {
                previous = current;
                current = current->next;
            }
            if (previous == nullptr) {
                head = current->next;
            } else {
                previous->next = current->next;
            }
            if (current == tail) {
                tail = previous;
            }
            delete current;
            count--;
            removed = true;
        }
        return removed;
    }

    bool removeValue(const T& value) {
        ListNode<T>* previous = nullptr;
        ListNode<T>* current = head;
        while (current != nullptr && !(current->data == value)) {
            previous = current;
            current = current->next;
        }
        bool removed = current != nullptr;
        if (removed) {
            if (previous == nullptr) {
                head = current->next;
            } else {
                previous->next = current->next;
            }
            if (tail == current) {
                tail = previous;
            }
            delete current;
            count--;
        }
        return removed;
    }

    T* getAt(int index) {
        ListNode<T>* current = head;
        if (index < 0 || index >= count) {
            current = nullptr;
        } else {
            for (int i = 0; i < index; i++) {
                current = current->next;
            }
        }
        return current == nullptr ? nullptr : &current->data;
    }

    void clear() {
        // Guarda el proximo antes de borrar el nodo actual.
        while (head != nullptr) {
            ListNode<T>* old = head;
            head = head->next;
            delete old;
        }
        tail = nullptr;
        count = 0;
    }
};

#endif
