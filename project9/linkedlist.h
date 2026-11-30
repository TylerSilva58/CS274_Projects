#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include "node.h"

class LinkedList {
private:
    Node *head;

    void clear();
    void copyFrom(const LinkedList &other);

public:
    LinkedList();
    ~LinkedList();

    LinkedList(const LinkedList &other);
    LinkedList& operator=(const LinkedList &other);

    void push(int value);
    int pop();
    void pushBack(int value);
    int popBack();
    bool remove(int value);
    void print() const;
};

#endif
