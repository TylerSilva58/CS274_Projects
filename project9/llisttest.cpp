#include <iostream>
#include <string>
#include <stdexcept>
#include "linkedlist.h"

static int parseValue(int argc, char *argv[], int &i, const std::string &cmd) {
    if (i + 1 >= argc)
        throw std::runtime_error(cmd + ": missing value");

    std::string arg = argv[++i];
    std::size_t pos;
    int value;

    try {
        value = std::stoi(arg, &pos);
    } catch (const std::exception &) {
        throw std::runtime_error(cmd + ": invalid value '" + arg + "'");
    }

    if (pos != arg.size())
        throw std::runtime_error(cmd + ": invalid value '" + arg + "'");

    return value;
}

int main(int argc, char *argv[]) {
    LinkedList list;

    try {
        for (int i = 1; i < argc; i++) {
            std::string cmd = argv[i];

            if (cmd == "push")
                list.push(parseValue(argc, argv, i, cmd));
            else if (cmd == "pop")
                list.pop();
            else if (cmd == "pushback")
                list.pushBack(parseValue(argc, argv, i, cmd));
            else if (cmd == "popback")
                list.popBack();
            else if (cmd == "delete")
                list.remove(parseValue(argc, argv, i, cmd));
            else if (cmd == "print")
                list.print();
            else
                throw std::runtime_error("unknown command '" + cmd + "'");
        }
    } catch (const std::exception &e) {
        std::cerr << "error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
