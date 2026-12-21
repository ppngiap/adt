// test_queue.cpp - test harness for the Queue ADT.
//
// Uses only the public interface in queue.hpp. std::deque serves as the
// model the queue is checked against.
#include "queue.hpp"
#include "test_harness.hpp"

#include <cstddef>
#include <deque>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

using adt::Queue;

// ---- helpers ------------------------------------------------------------

// Dequeues every element; returns them in the order they came out.
template <typename T>
static std::vector<T> drain(Queue<T> &q)
{
    std::vector<T> out;
    while (!q.empty()) {
        out.push_back(q.dequeue());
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

TEST(test_new_queue_is_empty)
{
    Queue<int> q;
    ASSERT_EQ(0, q.size());
    ASSERT_TRUE(q.empty());
}

TEST(test_destroy_non_empty_queue)
{
    Queue<std::string> q;
    q.enqueue("one");
    q.enqueue("two");
    // The destructor must free both strings: check with `make test SANITIZE=1`.
}

// ---- enqueue, front, dequeue --------------------------------------------

TEST(test_enqueue_one_then_front_and_dequeue)
{
    Queue<int> q;
    q.enqueue(42);
    ASSERT_EQ(1, q.size());
    ASSERT_FALSE(q.empty());
    ASSERT_EQ(42, q.front());
    ASSERT_EQ(1, q.size()); // front does not remove
    ASSERT_EQ(42, q.dequeue());
    ASSERT_TRUE(q.empty());
}

TEST(test_dequeue_returns_first_in_first_out)
{
    Queue<int> q;
    for (int i = 1; i <= 5; ++i) {
        q.enqueue(i);
        ASSERT_EQ(1, q.front()); // the front stays the oldest
    }
    ASSERT_EQ(5, q.size());
    ASSERT_EQ((std::vector<int>{1, 2, 3, 4, 5}), drain(q));
}

TEST(test_dequeue_and_front_on_empty_queue_throw)
{
    Queue<int> q;
    ASSERT_THROWS(q.dequeue(), std::out_of_range);
    ASSERT_THROWS(q.front(), std::out_of_range);
    ASSERT_TRUE(q.empty());
}

TEST(test_dequeue_until_empty_then_enqueue_again)
{
    Queue<int> q;
    q.enqueue(1);
    q.enqueue(2);
    ASSERT_EQ(1, q.dequeue());
    ASSERT_EQ(2, q.dequeue());
    ASSERT_THROWS(q.dequeue(), std::out_of_range);
    q.enqueue(3);
    ASSERT_EQ(3, q.front());
    ASSERT_EQ(1, q.size());
}

TEST(test_strings_are_stored_by_value)
{
    Queue<std::string> q;
    std::string word = "hello";
    q.enqueue(word);
    word = "changed"; // the queue holds its own copy
    q.enqueue(std::string(100, 'x')); // long enough to need heap storage
    ASSERT_EQ(std::string("hello"), q.dequeue());
    ASSERT_EQ(std::string(100, 'x'), q.dequeue());
}

// ---- wrapping around (for a ring buffer) --------------------------------

TEST(test_steady_state_keeps_order)
{
    // Enqueue one, dequeue one, many times over: a ring buffer's head and
    // tail go round and round without the queue ever growing.
    Queue<int> q;
    for (int i = 0; i < 3; ++i) {
        q.enqueue(i);
    }
    for (int i = 3; i < 1000; ++i) {
        q.enqueue(i);
        ASSERT_EQ(i - 3, q.dequeue());
        ASSERT_EQ(3, q.size());
    }
}

TEST(test_every_offset_and_fill_keeps_order)
{
    // Moves the front forward by `offset`, then fills the queue with
    // `fill` items, so the items wrap around (and grow the buffer) at
    // every possible point.
    for (int offset = 0; offset < 40; ++offset) {
        for (int fill = 1; fill <= 40; ++fill) {
            Queue<int> q;
            std::vector<int> expected;
            for (int i = 0; i < offset; ++i) {
                q.enqueue(-1);
            }
            for (int i = 0; i < offset; ++i) {
                q.dequeue();
            }
            for (int i = 0; i < fill; ++i) {
                q.enqueue(i);
                expected.push_back(i);
            }
            ASSERT_EQ(expected, drain(q));
        }
    }
}

TEST(test_many_items)
{
    const int n = 10000;
    Queue<int> q;
    for (int i = 0; i < n; ++i) {
        q.enqueue(i);
    }
    ASSERT_EQ(n, q.size());
    for (int i = 0; i < n; ++i) {
        ASSERT_EQ(i, q.dequeue());
    }
    ASSERT_TRUE(q.empty());
}

TEST(test_random_operations_match_a_deque)
{
    Queue<int> q;
    std::deque<int> model;
    rng_seed(2024);
    for (int step = 0; step < 20000; ++step) {
        if (model.empty() || rng_next(3) != 0) {
            int value = static_cast<int>(rng_next(1000));
            q.enqueue(value);
            model.push_back(value);
        } else {
            ASSERT_EQ(model.front(), q.dequeue());
            model.pop_front();
        }
        ASSERT_EQ(model.size(), q.size());
        if (!model.empty()) {
            ASSERT_EQ(model.front(), q.front());
        }
    }
}

// ---- clear --------------------------------------------------------------

TEST(test_clear_empties_queue_and_keeps_it_usable)
{
    Queue<std::string> q;
    q.enqueue("a");
    q.enqueue("b");
    q.dequeue(); // so a ring buffer's front is not at the start
    q.enqueue("c");
    q.clear();
    ASSERT_TRUE(q.empty());
    ASSERT_THROWS(q.front(), std::out_of_range);
    q.clear(); // clearing an empty queue is fine
    q.enqueue("d");
    q.enqueue("e");
    ASSERT_EQ((std::vector<std::string>{"d", "e"}), drain(q));
}

// ---- copy and move ------------------------------------------------------

TEST(test_copy_is_deep_and_independent)
{
    Queue<std::string> a;
    a.enqueue("x");
    a.enqueue("y");
    Queue<std::string> b(a);
    ASSERT_EQ(2, b.size());
    b.enqueue("z");
    ASSERT_EQ(2, a.size()); // a is unchanged
    ASSERT_EQ((std::vector<std::string>{"x", "y", "z"}), drain(b));
    ASSERT_EQ((std::vector<std::string>{"x", "y"}), drain(a));
}

TEST(test_copy_of_wrapped_queue_keeps_order)
{
    Queue<int> a;
    for (int i = 0; i < 6; ++i) {
        a.enqueue(i);
    }
    for (int i = 0; i < 4; ++i) {
        a.dequeue();
    }
    for (int i = 6; i < 10; ++i) {
        a.enqueue(i); // a ring buffer has wrapped around by now
    }
    Queue<int> b(a);
    ASSERT_EQ((std::vector<int>{4, 5, 6, 7, 8, 9}), drain(b));
    ASSERT_EQ(6, a.size());
}

TEST(test_copy_of_empty_queue)
{
    Queue<int> a;
    Queue<int> b(a);
    ASSERT_TRUE(b.empty());
    b.enqueue(1);
    ASSERT_TRUE(a.empty());
}

TEST(test_copy_assignment_replaces_contents)
{
    Queue<int> a;
    Queue<int> b;
    a.enqueue(1);
    a.enqueue(2);
    b.enqueue(9);
    b.enqueue(8);
    b.enqueue(7);
    b = a;
    ASSERT_EQ(2, b.size());
    a.dequeue();
    ASSERT_EQ((std::vector<int>{1, 2}), drain(b));
}

TEST(test_self_assignment_keeps_contents)
{
    Queue<int> a;
    a.enqueue(1);
    a.enqueue(2);
    Queue<int> &alias = a;
    a = alias;
    ASSERT_EQ((std::vector<int>{1, 2}), drain(a));
}

TEST(test_move_transfers_elements)
{
    Queue<std::string> a;
    a.enqueue("p");
    a.enqueue("q");
    Queue<std::string> b(std::move(a));
    ASSERT_EQ((std::vector<std::string>{"p", "q"}), drain(b));
    Queue<std::string> c;
    c.enqueue("old");
    c = std::move(b); // b is empty now; c takes that
    ASSERT_TRUE(c.empty());
}

TEST(test_moved_from_queue_can_be_assigned_to)
{
    Queue<int> a;
    a.enqueue(1);
    Queue<int> b(std::move(a));
    Queue<int> c;
    c.enqueue(5);
    a = c; // copy into the moved-from queue
    ASSERT_EQ(5, a.dequeue());
    a = Queue<int>(); // move into it
    ASSERT_TRUE(a.empty());
    ASSERT_EQ(1, b.dequeue());
}

int main()
{
    // lifecycle
    RUN_TEST(test_new_queue_is_empty);
    RUN_TEST(test_destroy_non_empty_queue);
    // enqueue, front, dequeue
    RUN_TEST(test_enqueue_one_then_front_and_dequeue);
    RUN_TEST(test_dequeue_returns_first_in_first_out);
    RUN_TEST(test_dequeue_and_front_on_empty_queue_throw);
    RUN_TEST(test_dequeue_until_empty_then_enqueue_again);
    RUN_TEST(test_strings_are_stored_by_value);
    // wrapping around
    RUN_TEST(test_steady_state_keeps_order);
    RUN_TEST(test_every_offset_and_fill_keeps_order);
    RUN_TEST(test_many_items);
    RUN_TEST(test_random_operations_match_a_deque);
    // clear
    RUN_TEST(test_clear_empties_queue_and_keeps_it_usable);
    // copy and move
    RUN_TEST(test_copy_is_deep_and_independent);
    RUN_TEST(test_copy_of_wrapped_queue_keeps_order);
    RUN_TEST(test_copy_of_empty_queue);
    RUN_TEST(test_copy_assignment_replaces_contents);
    RUN_TEST(test_self_assignment_keeps_contents);
    RUN_TEST(test_move_transfers_elements);
    RUN_TEST(test_moved_from_queue_can_be_assigned_to);
    return TEST_SUMMARY();
}
