// test_bst.cpp - test harness for the Bst ADT.
//
// Uses only the public interface in bst.hpp. The traversals are collected
// into vectors: inorder checks the contents, preorder checks the shape.
// std::set serves as the model in the random test.
#include "bst.hpp"
#include "test_harness.hpp"

#include <cstddef>
#include <functional>
#include <set>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

using adt::Bst;
using Ints = std::vector<int>;

// ---- helpers ------------------------------------------------------------

enum class Order { In, Pre, Post, Level };

template <typename T, typename C>
static std::vector<T> walk(const Bst<T, C> &tree, Order order)
{
    std::vector<T> out;
    auto visit = [&out](const T &value) { out.push_back(value); };
    switch (order) {
    case Order::In:
        tree.inorder(visit);
        break;
    case Order::Pre:
        tree.preorder(visit);
        break;
    case Order::Post:
        tree.postorder(visit);
        break;
    case Order::Level:
        tree.levelorder(visit);
        break;
    }
    return out;
}

template <typename T, typename C>
static std::vector<T> inorder(const Bst<T, C> &tree)
{
    return walk(tree, Order::In);
}

template <typename T, typename C>
static std::vector<T> preorder(const Bst<T, C> &tree)
{
    return walk(tree, Order::Pre);
}

static Bst<int> make_tree(const Ints &values)
{
    Bst<int> tree;
    for (int v : values) {
        tree.insert(v);
    }
    return tree;
}

//        50
//      /    \.
//    30      70
//   /  \    /  \.
//  20  40  60  80
static const Ints balanced_7 = {50, 30, 70, 20, 40, 60, 80};

static unsigned long rng_state;

static void rng_seed(unsigned long seed)
{
    rng_state = seed;
}

static unsigned rng_next(unsigned bound)
{
    rng_state = rng_state * 1103515245UL + 12345UL;
    return static_cast<unsigned>((rng_state >> 16) % bound);
}

// ---- lifecycle ----------------------------------------------------------

TEST(test_new_tree_is_empty)
{
    Bst<int> tree;
    ASSERT_EQ(0, tree.size());
    ASSERT_TRUE(tree.empty());
    ASSERT_EQ(0, tree.height());
    ASSERT_FALSE(tree.contains(1));
    ASSERT_TRUE(tree.find(1) == nullptr);
}

TEST(test_min_and_max_on_empty_tree_throw)
{
    Bst<int> tree;
    ASSERT_THROWS(tree.min(), std::out_of_range);
    ASSERT_THROWS(tree.max(), std::out_of_range);
}

TEST(test_traversals_of_empty_tree_call_nothing)
{
    Bst<int> tree;
    for (Order o : {Order::In, Order::Pre, Order::Post, Order::Level}) {
        ASSERT_EQ(Ints{}, walk(tree, o));
    }
}

TEST(test_destroy_non_empty_tree)
{
    Bst<std::string> tree;
    tree.insert("m");
    tree.insert("c");
    tree.insert("x");
    // The destructor must free every node: check with `make test SANITIZE=1`.
}

// ---- insert, contains, find ---------------------------------------------

TEST(test_insert_one)
{
    Bst<int> tree;
    ASSERT_TRUE(tree.insert(5));
    ASSERT_EQ(1, tree.size());
    ASSERT_FALSE(tree.empty());
    ASSERT_EQ(1, tree.height());
    ASSERT_TRUE(tree.contains(5));
    ASSERT_EQ(5, tree.min());
    ASSERT_EQ(5, tree.max());
}

TEST(test_insert_duplicate_returns_false_and_changes_nothing)
{
    Bst<int> tree = make_tree({5, 3, 8});
    ASSERT_FALSE(tree.insert(3));
    ASSERT_FALSE(tree.insert(5));
    ASSERT_EQ(3, tree.size());
    ASSERT_EQ((Ints{5, 3, 8}), preorder(tree));
}

TEST(test_contains_and_find)
{
    Bst<int> tree = make_tree(balanced_7);
    for (int v : balanced_7) {
        ASSERT_TRUE(tree.contains(v));
        const int *found = tree.find(v);
        ASSERT_TRUE(found != nullptr);
        ASSERT_EQ(v, *found);
    }
    for (int v : {0, 25, 45, 55, 65, 75, 99}) {
        ASSERT_FALSE(tree.contains(v));
        ASSERT_TRUE(tree.find(v) == nullptr);
    }
}

TEST(test_find_returns_the_stored_string)
{
    Bst<std::string> tree;
    tree.insert("pear");
    tree.insert("apple");
    std::string key = "app";
    key += "le"; // a different string object with the same value
    const std::string *found = tree.find(key);
    ASSERT_TRUE(found != nullptr);
    ASSERT_EQ(std::string("apple"), *found);
    ASSERT_TRUE(found != &key);
}

TEST(test_min_and_max)
{
    Bst<int> tree = make_tree(balanced_7);
    ASSERT_EQ(20, tree.min());
    ASSERT_EQ(80, tree.max());
    tree.insert(5);
    tree.insert(95);
    ASSERT_EQ(5, tree.min());
    ASSERT_EQ(95, tree.max());
}

// ---- traversals and shape -----------------------------------------------

TEST(test_traversal_orders)
{
    Bst<int> tree = make_tree(balanced_7);
    ASSERT_EQ((Ints{20, 30, 40, 50, 60, 70, 80}), walk(tree, Order::In));
    ASSERT_EQ((Ints{50, 30, 20, 40, 70, 60, 80}), walk(tree, Order::Pre));
    ASSERT_EQ((Ints{20, 40, 30, 60, 80, 70, 50}), walk(tree, Order::Post));
    ASSERT_EQ((Ints{50, 30, 70, 20, 40, 60, 80}), walk(tree, Order::Level));
}

TEST(test_levelorder_of_uneven_tree)
{
    //     8
    //    / \.
    //   3   10
    //  / \    \.
    // 1   6    14
    //    / \   /
    //   4   7 13
    Bst<int> tree = make_tree({8, 3, 10, 1, 6, 14, 4, 7, 13});
    ASSERT_EQ((Ints{8, 3, 10, 1, 6, 14, 4, 7, 13}), walk(tree, Order::Level));
    ASSERT_EQ(4, tree.height());
}

TEST(test_height)
{
    ASSERT_EQ(3, make_tree(balanced_7).height());
    ASSERT_EQ(2, make_tree({2, 1}).height());
    ASSERT_EQ(2, make_tree({2, 1, 3}).height());
    ASSERT_EQ(3, make_tree({1, 2, 3}).height()); // a chain to the right
}

TEST(test_sorted_inserts_make_a_chain)
{
    const int n = 1000;
    Bst<int> tree;
    for (int i = 0; i < n; ++i) {
        ASSERT_TRUE(tree.insert(i));
    }
    ASSERT_EQ(n, tree.size());
    ASSERT_EQ(n, tree.height());
    ASSERT_EQ(0, tree.min());
    ASSERT_EQ(n - 1, tree.max());
    ASSERT_EQ(n, inorder(tree).size());
}

TEST(test_custom_comparator_reverses_the_order)
{
    Bst<int, std::greater<int>> tree;
    for (int v : balanced_7) {
        tree.insert(v);
    }
    ASSERT_EQ((Ints{80, 70, 60, 50, 40, 30, 20}), inorder(tree));
    ASSERT_EQ(80, tree.min()); // "min" is the value that orders first
    ASSERT_EQ(20, tree.max());
    ASSERT_FALSE(tree.insert(60));
    ASSERT_TRUE(tree.remove(80));
    ASSERT_EQ(70, tree.min());
}

TEST(test_strings_sort_alphabetically)
{
    Bst<std::string> tree;
    for (const char *word : {"pear", "apple", "fig", "banana", "kiwi"}) {
        tree.insert(word);
    }
    ASSERT_EQ((std::vector<std::string>{"apple", "banana", "fig", "kiwi",
                                        "pear"}),
              inorder(tree));
}

// ---- remove -------------------------------------------------------------

TEST(test_remove_leaf)
{
    Bst<int> tree = make_tree(balanced_7);
    ASSERT_TRUE(tree.remove(20));
    ASSERT_EQ(6, tree.size());
    ASSERT_FALSE(tree.contains(20));
    ASSERT_EQ((Ints{50, 30, 40, 70, 60, 80}), preorder(tree));
}

TEST(test_remove_node_with_only_a_left_child)
{
    Bst<int> tree = make_tree({50, 30, 70, 20});
    ASSERT_TRUE(tree.remove(30)); // 20 takes its place
    ASSERT_EQ((Ints{50, 20, 70}), preorder(tree));
}

TEST(test_remove_node_with_only_a_right_child)
{
    Bst<int> tree = make_tree({50, 30, 70, 80});
    ASSERT_TRUE(tree.remove(70)); // 80 takes its place
    ASSERT_EQ((Ints{50, 30, 80}), preorder(tree));
}

TEST(test_remove_node_with_two_children_uses_successor)
{
    Bst<int> tree = make_tree(balanced_7);
    ASSERT_TRUE(tree.remove(30)); // successor 40 takes its place
    ASSERT_EQ((Ints{50, 40, 20, 70, 60, 80}), preorder(tree));
    ASSERT_TRUE(tree.remove(50)); // successor 60 becomes the root
    ASSERT_EQ((Ints{60, 40, 20, 70, 80}), preorder(tree));
}

TEST(test_remove_successor_that_has_a_right_child)
{
    //     50                  60
    //    /  \                /  \.
    //  30    70     ->     30    70
    //       /  \                /  \.
    //     60    80            65    80
    //       \.
    //        65
    Bst<int> tree = make_tree({50, 30, 70, 60, 80, 65});
    ASSERT_TRUE(tree.remove(50));
    ASSERT_EQ((Ints{60, 30, 70, 65, 80}), preorder(tree));
    ASSERT_EQ(5, tree.size());
}

TEST(test_remove_root_of_each_shape)
{
    Bst<int> one = make_tree({1});
    ASSERT_TRUE(one.remove(1));
    ASSERT_TRUE(one.empty());
    ASSERT_EQ(0, one.height());
    ASSERT_TRUE(one.insert(2)); // usable again
    ASSERT_EQ((Ints{2}), preorder(one));

    Bst<int> left = make_tree({2, 1});
    ASSERT_TRUE(left.remove(2));
    ASSERT_EQ((Ints{1}), preorder(left));

    Bst<int> right = make_tree({1, 2});
    ASSERT_TRUE(right.remove(1));
    ASSERT_EQ((Ints{2}), preorder(right));
}

TEST(test_remove_absent_returns_false_and_changes_nothing)
{
    Bst<int> tree = make_tree(balanced_7);
    ASSERT_FALSE(tree.remove(45));
    ASSERT_FALSE(Bst<int>().remove(1));
    ASSERT_EQ(7, tree.size());
    ASSERT_EQ((Ints{50, 30, 20, 40, 70, 60, 80}), preorder(tree));
}

TEST(test_remove_everything_then_reuse)
{
    Bst<int> tree = make_tree(balanced_7);
    for (int v : balanced_7) {
        ASSERT_TRUE(tree.remove(v));
    }
    ASSERT_TRUE(tree.empty());
    ASSERT_EQ(0, tree.height());
    ASSERT_THROWS(tree.min(), std::out_of_range);
    tree.insert(7);
    ASSERT_EQ((Ints{7}), inorder(tree));
}

TEST(test_random_operations_match_a_set)
{
    Bst<int> tree;
    std::set<int> model;
    rng_seed(2024);
    for (int step = 0; step < 20000; ++step) {
        int value = static_cast<int>(rng_next(200));
        switch (rng_next(3)) {
        case 0:
            ASSERT_EQ(model.insert(value).second, tree.insert(value));
            break;
        case 1:
            ASSERT_EQ(model.erase(value) == 1, tree.remove(value));
            break;
        default:
            ASSERT_EQ(model.count(value) == 1, tree.contains(value));
            break;
        }
        ASSERT_EQ(model.size(), tree.size());
        if (step % 100 == 0) {
            ASSERT_EQ(Ints(model.begin(), model.end()), inorder(tree));
            if (!model.empty()) {
                ASSERT_EQ(*model.begin(), tree.min());
                ASSERT_EQ(*model.rbegin(), tree.max());
            }
        }
    }
}

// ---- clear --------------------------------------------------------------

TEST(test_clear_empties_tree_and_keeps_it_usable)
{
    Bst<int> tree = make_tree(balanced_7);
    tree.clear();
    ASSERT_TRUE(tree.empty());
    ASSERT_EQ(0, tree.height());
    ASSERT_FALSE(tree.contains(50));
    tree.clear(); // clearing an empty tree is fine
    tree.insert(3);
    tree.insert(1);
    ASSERT_EQ((Ints{3, 1}), preorder(tree));
}

// ---- copy and move ------------------------------------------------------

TEST(test_copy_keeps_shape_and_is_independent)
{
    Bst<int> a = make_tree(balanced_7);
    Bst<int> b(a);
    ASSERT_EQ(preorder(a), preorder(b));
    ASSERT_EQ(3, b.height());
    b.insert(10);
    b.remove(50);
    ASSERT_EQ((Ints{50, 30, 20, 40, 70, 60, 80}), preorder(a));
    ASSERT_EQ((Ints{60, 30, 20, 10, 40, 70, 80}), preorder(b));
}

TEST(test_copy_keeps_the_comparator)
{
    Bst<int, std::greater<int>> a;
    a.insert(1);
    a.insert(2);
    Bst<int, std::greater<int>> b(a);
    b.insert(3);
    ASSERT_EQ((Ints{3, 2, 1}), inorder(b));
}

TEST(test_copy_keeps_a_runtime_comparator)
{
    // Orders by the last digit only, so 13 and 23 are equivalent.
    adt::IntOrder by_last_digit = [](const int &a, const int &b) {
        return a % 10 < b % 10;
    };
    Bst<int, adt::IntOrder> a(by_last_digit);
    a.insert(13);
    a.insert(41);
    ASSERT_FALSE(a.insert(23));
    Bst<int, adt::IntOrder> b(a);
    ASSERT_FALSE(b.insert(53)); // b compares the same way
    b.insert(32);
    ASSERT_EQ((Ints{41, 32, 13}), inorder(b));
    Bst<int, adt::IntOrder> c([](const int &x, const int &y) { return x < y; });
    c = a; // assignment takes a's comparator too
    ASSERT_FALSE(c.insert(3));
}

TEST(test_copy_of_empty_tree)
{
    Bst<int> a;
    Bst<int> b(a);
    ASSERT_TRUE(b.empty());
    b.insert(1);
    ASSERT_TRUE(a.empty());
}

TEST(test_copy_assignment_replaces_contents)
{
    Bst<int> a = make_tree({2, 1, 3});
    Bst<int> b = make_tree(balanced_7);
    b = a;
    ASSERT_EQ((Ints{2, 1, 3}), preorder(b));
    a.insert(4);
    ASSERT_FALSE(b.contains(4));
}

TEST(test_self_assignment_keeps_contents)
{
    Bst<int> a = make_tree({2, 1, 3});
    Bst<int> &alias = a;
    a = alias;
    ASSERT_EQ((Ints{2, 1, 3}), preorder(a));
}

TEST(test_move_transfers_values)
{
    Bst<std::string> a;
    a.insert("m");
    a.insert("a");
    Bst<std::string> b(std::move(a));
    ASSERT_EQ((std::vector<std::string>{"a", "m"}), inorder(b));
    Bst<std::string> c;
    c.insert("old");
    c = std::move(b);
    ASSERT_EQ((std::vector<std::string>{"a", "m"}), inorder(c));
}

TEST(test_moved_from_tree_can_be_assigned_to)
{
    Bst<int> a = make_tree({1});
    Bst<int> b(std::move(a));
    Bst<int> c = make_tree({5, 6});
    a = c; // copy into the moved-from tree
    ASSERT_EQ((Ints{5, 6}), preorder(a));
    a = Bst<int>(); // move into it
    ASSERT_TRUE(a.empty());
    ASSERT_TRUE(b.contains(1));
}

int main()
{
    // lifecycle
    RUN_TEST(test_new_tree_is_empty);
    RUN_TEST(test_min_and_max_on_empty_tree_throw);
    RUN_TEST(test_traversals_of_empty_tree_call_nothing);
    RUN_TEST(test_destroy_non_empty_tree);
    // insert, contains, find
    RUN_TEST(test_insert_one);
    RUN_TEST(test_insert_duplicate_returns_false_and_changes_nothing);
    RUN_TEST(test_contains_and_find);
    RUN_TEST(test_find_returns_the_stored_string);
    RUN_TEST(test_min_and_max);
    // traversals and shape
    RUN_TEST(test_traversal_orders);
    RUN_TEST(test_levelorder_of_uneven_tree);
    RUN_TEST(test_height);
    RUN_TEST(test_sorted_inserts_make_a_chain);
    RUN_TEST(test_custom_comparator_reverses_the_order);
    RUN_TEST(test_strings_sort_alphabetically);
    // remove
    RUN_TEST(test_remove_leaf);
    RUN_TEST(test_remove_node_with_only_a_left_child);
    RUN_TEST(test_remove_node_with_only_a_right_child);
    RUN_TEST(test_remove_node_with_two_children_uses_successor);
    RUN_TEST(test_remove_successor_that_has_a_right_child);
    RUN_TEST(test_remove_root_of_each_shape);
    RUN_TEST(test_remove_absent_returns_false_and_changes_nothing);
    RUN_TEST(test_remove_everything_then_reuse);
    RUN_TEST(test_random_operations_match_a_set);
    // clear
    RUN_TEST(test_clear_empties_tree_and_keeps_it_usable);
    // copy and move
    RUN_TEST(test_copy_keeps_shape_and_is_independent);
    RUN_TEST(test_copy_keeps_the_comparator);
    RUN_TEST(test_copy_keeps_a_runtime_comparator);
    RUN_TEST(test_copy_of_empty_tree);
    RUN_TEST(test_copy_assignment_replaces_contents);
    RUN_TEST(test_self_assignment_keeps_contents);
    RUN_TEST(test_move_transfers_values);
    RUN_TEST(test_moved_from_tree_can_be_assigned_to);
    return TEST_SUMMARY();
}
