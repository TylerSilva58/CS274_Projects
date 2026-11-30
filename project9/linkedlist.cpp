#include <iostream>
#include <stdexcept>
#include "linkedlist.h"

LinkedList::LinkedList() : head(nullptr) {}

LinkedList::~LinkedList() {
    clear();
}

LinkedList::LinkedList(const LinkedList &other) : head(nullptr) {
    copyFrom(other);
}

LinkedList& LinkedList::operator=(const LinkedList &other) {
    if (this != &other) {
        clear();
        copyFrom(other);
    }
    return *this;
}

void LinkedList::clear() {
    Node *cur = head;
    while (cur != nullptr) {
        Node *next = cur->next;
        delete cur;
        cur = next;
    }
    head = nullptr;
}

void LinkedList::copyFrom(const LinkedList &other) {
    Node *tail = nullptr;
    for (Node *cur = other.head; cur != nullptr; cur = cur->next) {
        Node *n = new Node(cur->data);
        if (tail == nullptr)
            head = n;
        else
            tail->next = n;
        tail = n;
    }
}

void LinkedList::push(int value) {
    head = new Node(value, head);
}

int LinkedList::pop() {
    if (head == nullptr)
        throw std::runtime_error("pop on empty list");

    Node *old = head;
    int value = old->data;
    head = old->next;
    delete old;
    return value;
}

void LinkedList::pushBack(int value) {
    Node *n = new Node(value);

    if (head == nullptr) {
        head = n;
        return;
    }

    Node *cur = head;
    while (cur->next != nullptr)
        cur = cur->next;
    cur->next = n;
}

int LinkedList::popBack() {
    if (head == nullptr)
        throw std::runtime_error("popback on empty list");

    if (head->next == nullptr) {
        int value = head->data;
        delete head;
        head = nullptr;
        return value;
    }

    Node *prev = head;
    while (prev->next->next != nullptr)
        prev = prev->next;

    int value = prev->next->data;
    delete prev->next;
    prev->next = nullptr;
    return value;
}

bool LinkedList::remove(int value) {
    if (head == nullptr)
        return false;

    if (head->data == value) {
        Node *old = head;
        head = head->next;
        delete old;
        return true;
    }

    Node *prev = head;
    Node *cur = head->next;
    while (cur != nullptr) {
        if (cur->data == value) {
            prev->next = cur->next;
            delete cur;
            return true;
        }
        prev = cur;
        cur = cur->next;
    }

    return false;
}

void LinkedList::print() const {
    if (head == nullptr) {
        std::cout << "[EMPTY]" << std::endl;
        return;
    }

    for (Node *cur = head; cur != nullptr; cur = cur->next) {
        std::cout << "(" << cur->data << ")";
        if (cur->next != nullptr)
            std::cout << "->";
    }
    std::cout << std::endl;
}
