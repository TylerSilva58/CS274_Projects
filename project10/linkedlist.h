#pragma once

#include <memory>
#include "node.h"

class LinkedList {
private:
    std::unique_ptr<Node> head;

    void copyFrom(const LinkedList &other);

public:
    LinkedList() = default;

    // extra credit
    LinkedList(const LinkedList &other);
    LinkedList& operator=(const LinkedList &other);

    void push(int value);
    int pop();
    void pushBack(int value);
    int popBack();
    bool remove(int value);
    void print() const;
};
