#pragma once

#include <memory>

class Node {
public:
    int data;
    std::unique_ptr<Node> next;

    Node(int value) : data(value), next(nullptr) {}
};

