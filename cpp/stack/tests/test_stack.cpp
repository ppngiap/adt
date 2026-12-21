// test_stack.cpp - test harness for the Stack ADT.
//
// Uses only the public interface in stack.hpp. std::vector serves as the
// model the stack is checked against.
#include "stack.hpp"
#include "test_harness.hpp"

#include <cstddef>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

using adt::Stack;

// ---- helpers ------------------------------------------------------------

// Pops every element; returns them in the order they came out.
template <typename T>
static std::vector<T> drain(Stack<T> &s)
{
    std::vector<T> out;
    while (!s.empty()) {
        out.push_back(s.pop());
    }
    return out;
}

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

TEST(test_new_stack_is_empty)
{
    Stack<int> s;
    ASSERT_EQ(0, s.size());
    ASSERT_TRUE(s.empty());
}

TEST(test_destroy_non_empty_stack)
{
    Stack<std::string> s;
    s.push("one");
    s.push("two");
    // The destructor must free both strings: check with `make test SANITIZE=1`.
}

// ---- push, top, pop -----------------------------------------------------

TEST(test_push_one_then_top_and_pop)
{
    Stack<int> s;
    s.push(42);
    ASSERT_EQ(1, s.size());
    ASSERT_FALSE(s.empty());
    ASSERT_EQ(42, s.top());
    ASSERT_EQ(1, s.size()); // top does not remove
    ASSERT_EQ(42, s.pop());
    ASSERT_TRUE(s.empty());
}

TEST(test_pop_returns_last_in_first_out)
{
    Stack<int> s;
    for (int i = 1; i <= 5; ++i) {
        s.push(i);
        ASSERT_EQ(i, s.top());
    }
    ASSERT_EQ(5, s.size());
    ASSERT_EQ((std::vector<int>{5, 4, 3, 2, 1}), drain(s));
}

TEST(test_pop_and_top_on_empty_stack_throw)
{
    Stack<int> s;
    ASSERT_THROWS(s.pop(), std::out_of_range);
    ASSERT_THROWS(s.top(), std::out_of_range);
    ASSERT_TRUE(s.empty());
}

TEST(test_pop_until_empty_then_push_again)
{
    Stack<int> s;
    s.push(1);
    s.push(2);
    ASSERT_EQ(2, s.pop());
    ASSERT_EQ(1, s.pop());
    ASSERT_THROWS(s.pop(), std::out_of_range);
    s.push(3);
    ASSERT_EQ(3, s.top());
    ASSERT_EQ(1, s.size());
}

TEST(test_strings_are_stored_by_value)
{
    Stack<std::string> s;
    std::string word = "hello";
    s.push(word);
    word = "changed"; // the stack holds its own copy
    s.push(std::string(100, 'x')); // long enough to need heap storage
    ASSERT_EQ(std::string(100, 'x'), s.pop());
    ASSERT_EQ(std::string("hello"), s.pop());
}

TEST(test_many_items)
{
    const int n = 10000;
    Stack<int> s;
    for (int i = 0; i < n; ++i) {
        s.push(i);
    }
    ASSERT_EQ(n, s.size());
    for (int i = n - 1; i >= 0; --i) {
        ASSERT_EQ(i, s.pop());
    }
    ASSERT_TRUE(s.empty());
}

TEST(test_random_operations_match_a_vector)
{
    Stack<int> s;
    std::vector<int> model;
    rng_seed(2024);
    for (int step = 0; step < 20000; ++step) {
        if (model.empty() || rng_next(3) != 0) {
            int value = static_cast<int>(rng_next(1000));
            s.push(value);
            model.push_back(value);
        } else {
            ASSERT_EQ(model.back(), s.pop());
            model.pop_back();
        }
        ASSERT_EQ(model.size(), s.size());
        if (!model.empty()) {
            ASSERT_EQ(model.back(), s.top());
        }
    }
}

// ---- clear --------------------------------------------------------------

TEST(test_clear_empties_stack_and_keeps_it_usable)
{
    Stack<std::string> s;
    s.push("a");
    s.push("b");
    s.clear();
    ASSERT_TRUE(s.empty());
    ASSERT_THROWS(s.top(), std::out_of_range);
    s.clear(); // clearing an empty stack is fine
    s.push("c");
    ASSERT_EQ(std::string("c"), s.pop());
}

// ---- copy and move ------------------------------------------------------

TEST(test_copy_is_deep_and_independent)
{
    Stack<std::string> a;
    a.push("x");
    a.push("y");
    Stack<std::string> b(a);
    ASSERT_EQ(2, b.size());
    b.push("z");
    ASSERT_EQ(2, a.size()); // a is unchanged
    ASSERT_EQ((std::vector<std::string>{"z", "y", "x"}), drain(b));
    ASSERT_EQ((std::vector<std::string>{"y", "x"}), drain(a));
}

TEST(test_copy_of_empty_stack)
{
    Stack<int> a;
    Stack<int> b(a);
    ASSERT_TRUE(b.empty());
    b.push(1);
    ASSERT_TRUE(a.empty());
}

TEST(test_copy_assignment_replaces_contents)
{
    Stack<int> a;
    Stack<int> b;
    a.push(1);
    a.push(2);
    b.push(9);
    b.push(8);
    b.push(7);
    b = a;
    ASSERT_EQ(2, b.size());
    a.pop();
    ASSERT_EQ((std::vector<int>{2, 1}), drain(b));
}

TEST(test_self_assignment_keeps_contents)
{
    Stack<int> a;
    a.push(1);
    a.push(2);
    Stack<int> &alias = a;
    a = alias;
    ASSERT_EQ((std::vector<int>{2, 1}), drain(a));
}

TEST(test_move_transfers_elements)
{
    Stack<std::string> a;
    a.push("p");
    a.push("q");
    Stack<std::string> b(std::move(a));
    ASSERT_EQ((std::vector<std::string>{"q", "p"}), drain(b));
    Stack<std::string> c;
    c.push("old");
    c = std::move(b); // b is empty now; c takes that
    ASSERT_TRUE(c.empty());
}

TEST(test_moved_from_stack_can_be_assigned_to)
{
    Stack<int> a;
    a.push(1);
    Stack<int> b(std::move(a));
    Stack<int> c;
    c.push(5);
    a = c; // copy into the moved-from stack
    ASSERT_EQ(5, a.pop());
    a = Stack<int>(); // move into it
    ASSERT_TRUE(a.empty());
    ASSERT_EQ(1, b.pop());
}

int main()
{
    // lifecycle
    RUN_TEST(test_new_stack_is_empty);
    RUN_TEST(test_destroy_non_empty_stack);
    // push, top, pop
    RUN_TEST(test_push_one_then_top_and_pop);
    RUN_TEST(test_pop_returns_last_in_first_out);
    RUN_TEST(test_pop_and_top_on_empty_stack_throw);
    RUN_TEST(test_pop_until_empty_then_push_again);
    RUN_TEST(test_strings_are_stored_by_value);
    RUN_TEST(test_many_items);
    RUN_TEST(test_random_operations_match_a_vector);
    // clear
    RUN_TEST(test_clear_empties_stack_and_keeps_it_usable);
    // copy and move
    RUN_TEST(test_copy_is_deep_and_independent);
    RUN_TEST(test_copy_of_empty_stack);
    RUN_TEST(test_copy_assignment_replaces_contents);
    RUN_TEST(test_self_assignment_keeps_contents);
    RUN_TEST(test_move_transfers_elements);
    RUN_TEST(test_moved_from_stack_can_be_assigned_to);
    return TEST_SUMMARY();
}
