#include "order_tree.h"
#include "selectors.h"

#include <exception>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

namespace {

void demo() {
    {
        OrderTree tree;
        tree.insert(Order(1, "Anna", 1000, "paid"));
        tree.insert(Order(2, "Boris", 500, "new"));
        tree.insert(Order(3, "Vera", 1500, "paid"));
        tree.insert(Order(4, "Egor", 1250, "paid"));
        tree.insert(Order(5, "Ivan", 2000, "paid"));
        std::cout << "Inorder traversal:\n" << tree.inorder();
        const Selection selected = tree.select(AmountStatusCriterion(1000, "paid"));
        std::cout << "\nAmount > 1000 and status = paid:\n" << selected;
        tree.remove(Order(1500));
        std::cout << "\nOld selection after removing 1500:\n" << selected;
        std::cout << "\nCurrent tree:\n" << tree.inorder();
    }
    std::cout << "Live records after tree destruction: " << Order::liveCount() << '\n';
}

void requireEnd(std::istream& in) {
    if (in.fail()) {
        throw std::invalid_argument("invalid arguments");
    }
    if (!in.eof()) {
        in >> std::ws;
        if (!in.eof()) {
            throw std::invalid_argument("unexpected extra arguments");
        }
    }
}

void help() {
    std::cout << "add id client amount status\nfind amount\nremove amount\n"
                 "select minimum status\nlist\nreverse\nsize\nhelp\nquit\n"
                 "Example: add 1 Anna 1500 paid\n";
}

void interactive() {
    OrderTree tree;
    Selection selected;
    help();
    std::string line;
    while (std::cout << "> " && std::getline(std::cin, line)) {
        std::istringstream in(line);
        std::string command;
        if (!(in >> command)) {
            continue;
        }
        try {
            if (command == "add") {
                int id = 0;
                double amount = 0.0;
                std::string client, status;
                in >> id >> client >> amount >> status;
                requireEnd(in);
                std::cout << (tree.insert(Order(id, client, amount, status)) ? "Added\n" : "Duplicate key\n");
            } else if (command == "find" || command == "remove") {
                double amount = 0.0;
                in >> amount;
                requireEnd(in);
                if (command == "find") {
                    if (const auto order = tree.find(Order(amount)).lock()) {
                        std::cout << *order << '\n';
                    } else {
                        std::cout << "Not found\n";
                    }
                } else {
                    std::cout << (tree.remove(Order(amount)) ? "Removed\n" : "Not found\n");
                    std::cout << "Saved selection:\n" << selected;
                }
            } else if (command == "select") {
                double minimum = 0.0;
                std::string status;
                in >> minimum >> status;
                requireEnd(in);
                selected = tree.select(AmountStatusCriterion(minimum, status));
                std::cout << selected;
            } else {
                requireEnd(in);
                if (command == "list") {
                    std::cout << tree.inorder();
                } else if (command == "reverse") {
                    std::cout << tree.reverseOrder();
                } else if (command == "size") {
                    std::cout << "Size: " << tree.size() << " Height: " << tree.height() << '\n';
                } else if (command == "help") {
                    help();
                } else if (command == "quit") {
                    return;
                } else {
                    throw std::invalid_argument("unknown command; enter help");
                }
            }
        } catch (const std::exception& error) {
            std::cout << "Error: " << error.what() << '\n';
        }
    }
}

}

int main(int argc, char* argv[]) {
    try {
        if (argc == 1 || (argc == 2 && std::string(argv[1]) == "--demo")) {
            demo();
        } else if (argc == 2 && std::string(argv[1]) == "--interactive") {
            interactive();
        } else {
            std::cerr << "Usage: lab_05_main [--demo|--interactive]\n";
            return 1;
        }
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }
}

//cd ~/oop_lab/lab5
//cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug -DENABLE_SANITIZERS=ON
//cmake --build build -j 4

//./build/lab_05_main

//./build/lab_05_main --interactive
