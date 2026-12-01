#include "order_tree.h"

#include <algorithm>
#include <utility>

struct OrderTree::Node {
    explicit Node(const Order& value) : order(std::make_shared<Order>(value)) {}
    std::shared_ptr<Order> order;
    std::unique_ptr<Node> left;
    std::unique_ptr<Node> right;
};

OrderTree::OrderTree() = default;
OrderTree::~OrderTree() = default;

OrderTree::OrderTree(OrderTree&& other) noexcept
    : root_(std::move(other.root_)), size_(std::exchange(other.size_, 0)) {}

OrderTree& OrderTree::operator=(OrderTree&& other) noexcept {
    if (this != &other) {
        root_ = std::move(other.root_);
        size_ = std::exchange(other.size_, 0);
    }
    return *this;
}

std::unique_ptr<OrderTree::Node>& OrderTree::locate(const Order& key) {
    auto* link = &root_;
    while (*link && !(key == *(*link)->order)) {
        link = key < *(*link)->order ? &(*link)->left : &(*link)->right;
    }
    return *link;
}

bool OrderTree::insert(const Order& order) {
    auto& node = locate(order);
    if (node) {
        return false;
    }
    node = std::make_unique<Node>(order);
    ++size_;
    return true;
}

std::weak_ptr<const Order> OrderTree::find(const Order& key) const {
    const Node* node = root_.get();
    while (node && !(key == *node->order)) {
        node = key < *node->order ? node->left.get() : node->right.get();
    }
    return node ? std::weak_ptr<const Order>(node->order) : std::weak_ptr<const Order>();
}

bool OrderTree::remove(const Order& key) {
    auto& node = locate(key);
    if (!node) {
        return false;
    }
    if (!node->left || !node->right) {
        auto removed = std::move(node);
        node = std::move(removed->left ? removed->left : removed->right);
    } else {
        auto* successor = &node->right;
        while ((*successor)->left) {
            successor = &(*successor)->left;
        }
        node->order = std::move((*successor)->order);
        auto removed = std::move(*successor);
        *successor = std::move(removed->right);
    }
    --size_;
    return true;
}

std::size_t OrderTree::size() const noexcept { return size_; }

std::size_t OrderTree::nodeHeight(const Node* node) noexcept {
    return node ? 1 + std::max(nodeHeight(node->left.get()), nodeHeight(node->right.get())) : 0;
}

std::size_t OrderTree::height() const noexcept { return nodeHeight(root_.get()); }

void OrderTree::traverse(const Node* node, const Criterion* criterion,
                         Selection& result, bool reverse) {
    if (!node) {
        return;
    }
    traverse(reverse ? node->right.get() : node->left.get(), criterion, result, reverse);
    if (!criterion || criterion->matches(*node->order)) {
        result.add(node->order);
    }
    traverse(reverse ? node->left.get() : node->right.get(), criterion, result, reverse);
}

Selection OrderTree::inorder() const {
    Selection result;
    traverse(root_.get(), nullptr, result, false);
    return result;
}

Selection OrderTree::reverseOrder() const {
    Selection result;
    traverse(root_.get(), nullptr, result, true);
    return result;
}

Selection OrderTree::select(const Criterion& criterion) const {
    Selection result;
    traverse(root_.get(), &criterion, result, false);
    return result;
}
