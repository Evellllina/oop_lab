#include "order_tree.h"
#include "selectors.h"

#include <gtest/gtest.h>

#include <sstream>
#include <stdexcept>
#include <utility>

namespace {

void fillTree(OrderTree& tree) {
    tree.insert(Order(1, "Anna", 100, "paid"));
    tree.insert(Order(2, "Boris", 50, "new"));
    tree.insert(Order(3, "Vera", 150, "paid"));
    tree.insert(Order(4, "Egor", 125, "paid"));
    tree.insert(Order(5, "Ivan", 200, "paid"));
}

std::string amounts(const Selection& selection) {
    std::ostringstream out;
    for (std::size_t i = 0; i < selection.size(); ++i) {
        if (const auto order = selection.at(i).lock()) {
            out << order->amount() << ' ';
        } else {
            out << "expired ";
        }
    }
    return out.str();
}

}

TEST(OrderTest, KeyAndLifetime) {
    ASSERT_EQ(Order::liveCount(), 0u);
    {
        Order first(1, "Anna", 100, "paid");
        Order second(2, "Boris", 100, "new");
        EXPECT_TRUE(first == second);
        EXPECT_FALSE(first < second);
        EXPECT_FALSE(second < first);
        Order copy(first);
        Order moved(std::move(copy));
        EXPECT_EQ(Order::liveCount(), 4u);
        EXPECT_EQ(moved.client(), "Anna");
        EXPECT_THROW(Order(-1), std::invalid_argument);
    }
    EXPECT_EQ(Order::liveCount(), 0u);
}

TEST(TreeTest, InsertAndDuplicate) {
    OrderTree tree;
    EXPECT_TRUE(tree.insert(Order(1, "Anna", 100, "paid")));
    EXPECT_FALSE(tree.insert(Order(2, "Boris", 100, "new")));
    EXPECT_EQ(tree.size(), 1u);
    EXPECT_EQ(amounts(tree.inorder()), "100 ");
}

TEST(TreeTest, Find) {
    OrderTree tree;
    tree.insert(Order(8, "Anna", 100, "paid"));
    {
        const auto found = tree.find(Order(100)).lock();
        ASSERT_NE(found, nullptr);
        EXPECT_EQ(found->id(), 8);
        EXPECT_EQ(found->client(), "Anna");
    }
    EXPECT_TRUE(tree.find(Order(99)).expired());
    tree.remove(Order(100));
    EXPECT_TRUE(tree.find(Order(100)).expired());
}

TEST(TreeTest, Height) {
    OrderTree tree;
    EXPECT_EQ(tree.height(), 0u);
    tree.insert(Order(100));
    EXPECT_EQ(tree.height(), 1u);
    tree.insert(Order(50));
    tree.insert(Order(25));
    EXPECT_EQ(tree.height(), 3u);
}

TEST(TreeTest, Traversal) {
    OrderTree tree;
    fillTree(tree);
    EXPECT_EQ(amounts(tree.inorder()), "50 100 125 150 200 ");
    EXPECT_EQ(amounts(tree.reverseOrder()), "200 150 125 100 50 ");
}

TEST(TreeTest, RemoveLeaf) {
    OrderTree tree;
    fillTree(tree);
    EXPECT_TRUE(tree.remove(Order(50)));
    EXPECT_EQ(tree.size(), 4u);
    EXPECT_EQ(amounts(tree.inorder()), "100 125 150 200 ");
}

TEST(TreeTest, RemoveWithOneChild) {
    OrderTree tree;
    tree.insert(Order(100));
    tree.insert(Order(50));
    tree.insert(Order(25));
    EXPECT_TRUE(tree.remove(Order(50)));
    EXPECT_EQ(tree.size(), 2u);
    EXPECT_EQ(amounts(tree.inorder()), "25 100 ");
}

TEST(TreeTest, RemoveWithTwoChildren) {
    OrderTree tree;
    fillTree(tree);
    tree.insert(Order(130));
    const auto successor = tree.find(Order(125));
    EXPECT_TRUE(tree.remove(Order(100)));
    EXPECT_EQ(tree.size(), 5u);
    EXPECT_FALSE(successor.expired());
    EXPECT_EQ(amounts(tree.inorder()), "50 125 130 150 200 ");
}

TEST(TreeTest, RemoveMissingKey) {
    OrderTree tree;
    EXPECT_FALSE(tree.remove(Order(10)));
    tree.insert(Order(100));
    EXPECT_FALSE(tree.remove(Order(99)));
    EXPECT_EQ(tree.size(), 1u);
    EXPECT_EQ(amounts(tree.inorder()), "100 ");
}

TEST(CriterionTest, AmountAndStatus) {
    OrderTree tree;
    fillTree(tree);
    tree.insert(Order(6, "Olga", 175, "new"));
    const Selection result = tree.select(AmountStatusCriterion(100, "paid"));
    EXPECT_EQ(result.size(), 3u);
    EXPECT_EQ(amounts(result), "125 150 200 ");
}

TEST(CriterionTest, EmptyResults) {
    OrderTree tree;
    const AmountStatusCriterion criterion(500, "paid");
    EXPECT_TRUE(tree.select(criterion).empty());
    EXPECT_TRUE(tree.inorder().empty());
    fillTree(tree);
    const Selection result = tree.select(criterion);
    EXPECT_TRUE(result.empty());
    EXPECT_THROW(result.at(0), std::out_of_range);
}

TEST(CriterionTest, DifferentCriteriaAndUnchangedTree) {
    OrderTree tree;
    fillTree(tree);
    const auto before = amounts(tree.inorder());
    const auto height = tree.height();
    EXPECT_EQ(amounts(tree.select(AllOrdersCriterion())), before);
    EXPECT_EQ(amounts(tree.select(AmountStatusCriterion(100, "paid"))), "125 150 200 ");
    EXPECT_EQ(tree.size(), 5u);
    EXPECT_EQ(tree.height(), height);
    EXPECT_EQ(amounts(tree.inorder()), before);
}

TEST(SelectionTest, Move) {
    OrderTree tree;
    fillTree(tree);
    Selection original = tree.inorder();
    Selection moved(std::move(original));
    EXPECT_TRUE(original.empty());
    EXPECT_EQ(original.capacity(), 0u);
    Selection assigned;
    assigned = std::move(moved);
    EXPECT_TRUE(moved.empty());
    EXPECT_EQ(moved.capacity(), 0u);
    EXPECT_EQ(amounts(assigned), "50 100 125 150 200 ");
}

TEST(SelectionTest, CopyAndLifetime) {
    EXPECT_EQ(Order::liveCount(), 0u);
    Selection saved;
    {
        OrderTree tree;
        tree.insert(Order(100));
        saved = tree.inorder();
        Selection copy(saved);
        EXPECT_NE(&copy.at(0), &saved.at(0));
        EXPECT_EQ(Order::liveCount(), 1u);
        EXPECT_TRUE(tree.remove(Order(100)));
        EXPECT_EQ(saved.size(), 1u);
        EXPECT_EQ(copy.size(), 1u);
        EXPECT_EQ(saved.at(0).lock(), nullptr);
        EXPECT_EQ(copy.at(0).lock(), nullptr);
        EXPECT_EQ(Order::liveCount(), 0u);
        tree.insert(Order(200));
    }
    EXPECT_EQ(Order::liveCount(), 0u);
}
