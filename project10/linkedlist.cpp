#include <iostream>
#include <stdexcept>
#include <utility>
#include "linkedlist.h"

LinkedList::LinkedList(const LinkedList &other) {
    copyFrom(other);
}

LinkedList& LinkedList::operator=(const LinkedList &other) {
    if (this != &other) {
        head.reset(); 
        copyFrom(other);
    }
    return *this;
}

void LinkedList::copyFrom(const LinkedList &other) {
    std::unique_ptr<Node> *tail = &head;
    for (Node *cur = other.head.get(); cur != nullptr; cur = cur->next.get()) {
        *tail = std::make_unique<Node>(cur->data);
        tail = &(*tail)->next;
    }
}

void LinkedList::push(int value) {
    auto n = std::make_unique<Node>(value);
    n->next = std::move(head);
    head = std::move(n);
}

int LinkedList::pop() {
    if (!head)
        throw std::runtime_error("pop on empty list");

    int value = head->data;
    head = std::move(head->next);
    return value;
}

void LinkedList::pushBack(int value) {
    auto n = std::make_unique<Node>(value);

    if (!head) {
        head = std::move(n);
        return;
    }

    Node *cur = head.get();
    while (cur->next)
        cur = cur->next.get();
    cur->next = std::move(n);
}

int LinkedList::popBack() {
    if (!head)
        throw std::runtime_error("popback on empty list");

    if (!head->next) {
        int value = head->data;
        head.reset();
        return value;
    }

    Node *prev = head.get();
    while (prev->next->next)
        prev = prev->next.get();

    int value = prev->next->data;
    prev->next.reset();
    return value;
}

bool LinkedList::remove(int value) {
    if (!head)
        return false;

    if (head->data == value) {
        head = std::move(head->next);
        return true;
    }

    Node *prev = head.get();
    while (prev->next) {
        if (prev->next->data == value) {
            prev->next = std::move(prev->next->next);
            return true;
        }
        prev = prev->next.get();
    }

    return false;
}

void LinkedList::print() const {
    if (!head) {
        std::cout << "[EMPTY]" << std::endl;
        return;
    }

    for (Node *cur = head.get(); cur != nullptr; cur = cur->next.get()) {
        std::cout << "(" << cur->data << ")";
        if (cur->next)
            std::cout << "->";
    }
    std::cout << std::endl;
}
