#pragma once

#include "criterion.h"
#include "selection.h"

#include <cstddef>
#include <memory>

class OrderTree {
public:
    OrderTree();
    OrderTree(const OrderTree&) = delete;
    OrderTree& operator=(const OrderTree&) = delete;
    OrderTree(OrderTree&& other) noexcept;
    OrderTree& operator=(OrderTree&& other) noexcept;
    ~OrderTree();

    bool insert(const Order& order);
    std::weak_ptr<const Order> find(const Order& key) const;
    bool remove(const Order& key);
    std::size_t size() const noexcept;
    std::size_t height() const noexcept;
    Selection inorder() const;
    Selection reverseOrder() const;
    Selection select(const Criterion& criterion) const;

private:
    struct Node;
    std::unique_ptr<Node> root_;
    std::size_t size_ = 0;
    std::unique_ptr<Node>& locate(const Order& key);
    static std::size_t nodeHeight(const Node* node) noexcept;
    static void traverse(const Node* node, const Criterion* criterion,
                         Selection& result, bool reverse);
};
