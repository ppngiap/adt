// test_pqueue.cpp - test harness for the PQueue ADT.
//
// Uses only the public interface in pqueue.hpp. A sorted copy of the
// inputs (std::sort) and std::multiset serve as models. Equivalent values
// may come out in any order, so the tests compare values, never which of
// several equal values came out first.
#include "pqueue.hpp"
#include "test_harness.hpp"

#include <algorithm>
#include <cstddef>
#include <functional>
#include <set>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

using adt::PQueue;
using Ints = std::vector<int>;

// ---- helpers ------------------------------------------------------------

// Pops every value; returns them in the order they came out.
template <typename T, typename C>
static std::vector<T> drain(PQueue<T, C> &pq)
{
    std::vector<T> out;
    while (!pq.empty()) {
        out.push_back(pq.pop());
    }
    return out;
}

template <typename C = std::less<int>>
static Ints sorted(Ints values, C cmp = C())
{
    std::sort(values.begin(), values.end(), cmp);
    return values;
}

static Ints random_values(std::size_t n, unsigned range);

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

static Ints random_values(std::size_t n, unsigned range)
{
    Ints out;
    for (std::size_t i = 0; i < n; ++i) {
        out.push_back(static_cast<int>(rng_next(range)));
    }
    return out;
}

// ---- lifecycle ----------------------------------------------------------

TEST(test_new_queue_is_empty)
{
    PQueue<int> pq;
    ASSERT_EQ(0, pq.size());
    ASSERT_TRUE(pq.empty());
}

TEST(test_pop_and_top_on_empty_queue_throw)
{
    PQueue<int> pq;
    ASSERT_THROWS(pq.pop(), std::out_of_range);
    ASSERT_THROWS(pq.top(), std::out_of_range);
    ASSERT_TRUE(pq.empty());
}

TEST(test_destroy_non_empty_queue)
{
    PQueue<std::string> pq;
    pq.push("b");
    pq.push(std::string(100, 'a'));
    // The destructor must free both: check with `make test SANITIZE=1`.
}

// ---- push, top, pop -----------------------------------------------------

TEST(test_push_one_then_top_and_pop)
{
    PQueue<int> pq;
    pq.push(42);
    ASSERT_EQ(1, pq.size());
    ASSERT_EQ(42, pq.top());
    ASSERT_EQ(1, pq.size()); // top does not remove
    ASSERT_EQ(42, pq.pop());
    ASSERT_TRUE(pq.empty());
}

TEST(test_smallest_comes_out_first)
{
    Ints values = {50, 30, 70, 20, 40, 60, 10};
    PQueue<int> pq;
    for (int v : values) {
        pq.push(v);
    }
    ASSERT_EQ(10, pq.top());
    ASSERT_EQ(sorted(values), drain(pq));
}

TEST(test_top_follows_each_push)
{
    PQueue<int> pq;
    Ints values = {50, 30, 40, 10, 20, 90};
    Ints expected_top = {50, 30, 30, 10, 10, 10};
    for (std::size_t i = 0; i < values.size(); ++i) {
        pq.push(values[i]);
        ASSERT_EQ(expected_top[i], pq.top());
    }
}

TEST(test_equal_values_all_come_out)
{
    Ints values = {5, 5, 5, 1, 1, 9, 9, 5};
    PQueue<int> pq;
    for (int v : values) {
        pq.push(v);
    }
    ASSERT_EQ(sorted(values), drain(pq));
}

TEST(test_greater_puts_the_largest_first)
{
    Ints values = {50, 30, 70, 20, 40, 60, 10};
    PQueue<int, std::greater<int>> pq;
    for (int v : values) {
        pq.push(v);
    }
    ASSERT_EQ(70, pq.top());
    ASSERT_EQ(sorted(values, std::greater<int>()), drain(pq));
}

TEST(test_strings_come_out_alphabetically)
{
    PQueue<std::string> pq;
    for (const char *word : {"pear", "apple", "fig", "banana", "kiwi"}) {
        pq.push(word);
    }
    ASSERT_EQ((std::vector<std::string>{"apple", "banana", "fig", "kiwi",
                                        "pear"}),
              drain(pq));
}

TEST(test_every_size_up_to_64)
{
    rng_seed(7);
    for (std::size_t n = 1; n <= 64; ++n) {
        Ints values = random_values(n, 20);
        PQueue<int> pq;
        for (int v : values) {
            pq.push(v);
        }
        ASSERT_EQ(n, pq.size());
        ASSERT_EQ(sorted(values), drain(pq));
    }
}

TEST(test_many_items)
{
    rng_seed(99);
    Ints values = random_values(10000, 1000000);
    PQueue<int, std::greater<int>> pq;
    for (int v : values) {
        pq.push(v);
    }
    ASSERT_EQ(sorted(values, std::greater<int>()), drain(pq));
}

TEST(test_random_operations_match_a_multiset)
{
    PQueue<int> pq;
    std::multiset<int> model;
    rng_seed(2024);
    for (int step = 0; step < 20000; ++step) {
        if (model.empty() || rng_next(5) < 3) {
            int value = static_cast<int>(rng_next(100));
            pq.push(value);
            model.insert(value);
        } else {
            ASSERT_EQ(*model.begin(), pq.pop());
            model.erase(model.begin());
        }
        ASSERT_EQ(model.size(), pq.size());
        if (!model.empty()) {
            ASSERT_EQ(*model.begin(), pq.top());
        }
    }
}

// ---- building from a vector ---------------------------------------------

TEST(test_build_from_vector)
{
    Ints values = {50, 30, 70, 20, 40, 60, 10};
    PQueue<int> pq(values);
    ASSERT_EQ(7, pq.size());
    ASSERT_EQ(10, pq.top());
    ASSERT_EQ(sorted(values), drain(pq));
    ASSERT_EQ(7, values.size()); // the caller's vector was copied
}

TEST(test_build_from_vector_every_size_up_to_64)
{
    rng_seed(11);
    for (std::size_t n = 0; n <= 64; ++n) {
        Ints values = random_values(n, 20);
        PQueue<int> min_first(values);
        PQueue<int, std::greater<int>> max_first(values);
        ASSERT_EQ(sorted(values), drain(min_first));
        ASSERT_EQ(sorted(values, std::greater<int>()), drain(max_first));
    }
}

TEST(test_build_from_empty_vector_then_push)
{
    PQueue<int> pq(Ints{});
    ASSERT_TRUE(pq.empty());
    pq.push(3);
    pq.push(1);
    ASSERT_EQ((Ints{1, 3}), drain(pq));
}

TEST(test_build_from_moved_vector_then_push)
{
    std::vector<std::string> words = {"m", "c", "x", "a"};
    PQueue<std::string> pq(std::move(words));
    pq.push("b");
    ASSERT_EQ((std::vector<std::string>{"a", "b", "c", "m", "x"}), drain(pq));
}

// ---- clear --------------------------------------------------------------

TEST(test_clear_empties_queue_and_keeps_it_usable)
{
    PQueue<int> pq(Ints{3, 1, 2});
    pq.clear();
    ASSERT_TRUE(pq.empty());
    ASSERT_THROWS(pq.top(), std::out_of_range);
    pq.clear(); // clearing an empty queue is fine
    pq.push(9);
    pq.push(8);
    ASSERT_EQ((Ints{8, 9}), drain(pq));
}

// ---- copy and move ------------------------------------------------------

TEST(test_copy_is_deep_and_independent)
{
    PQueue<int> a(Ints{5, 3, 8});
    PQueue<int> b(a);
    b.push(1);
    ASSERT_EQ(3, a.size());
    ASSERT_EQ((Ints{1, 3, 5, 8}), drain(b));
    ASSERT_EQ((Ints{3, 5, 8}), drain(a));
}

TEST(test_copy_keeps_the_comparator)
{
    adt::IntOrder by_last_digit = [](const int &a, const int &b) {
        return a % 10 < b % 10;
    };
    PQueue<int, adt::IntOrder> a(by_last_digit);
    a.push(13);
    a.push(41);
    PQueue<int, adt::IntOrder> b(a);
    b.push(32); // b compares the same way as a
    ASSERT_EQ((Ints{41, 32, 13}), drain(b));
    PQueue<int, adt::IntOrder> c([](const int &x, const int &y) { return x > y; });
    c = a; // assignment takes a's comparator too
    c.push(22);
    ASSERT_EQ((Ints{41, 22, 13}), drain(c));
}

TEST(test_copy_assignment_replaces_contents)
{
    PQueue<int> a(Ints{2, 1});
    PQueue<int> b(Ints{9, 8, 7});
    b = a;
    a.push(0);
    ASSERT_EQ((Ints{1, 2}), drain(b));
}

TEST(test_self_assignment_keeps_contents)
{
    PQueue<int> a(Ints{2, 1, 3});
    PQueue<int> &alias = a;
    a = alias;
    ASSERT_EQ((Ints{1, 2, 3}), drain(a));
}

TEST(test_move_transfers_values)
{
    PQueue<std::string> a;
    a.push("q");
    a.push("p");
    PQueue<std::string> b(std::move(a));
    PQueue<std::string> c;
    c.push("old");
    c = std::move(b);
    ASSERT_EQ((std::vector<std::string>{"p", "q"}), drain(c));
}

TEST(test_moved_from_queue_can_be_assigned_to)
{
    PQueue<int> a(Ints{1});
    PQueue<int> b(std::move(a));
    PQueue<int> c(Ints{6, 5});
    a = c; // copy into the moved-from queue
    ASSERT_EQ((Ints{5, 6}), drain(a));
    a = PQueue<int>(); // move into it
    ASSERT_TRUE(a.empty());
    ASSERT_EQ(1, b.pop());
}

int main()
{
    // lifecycle
    RUN_TEST(test_new_queue_is_empty);
    RUN_TEST(test_pop_and_top_on_empty_queue_throw);
    RUN_TEST(test_destroy_non_empty_queue);
    // push, top, pop
    RUN_TEST(test_push_one_then_top_and_pop);
    RUN_TEST(test_smallest_comes_out_first);
    RUN_TEST(test_top_follows_each_push);
    RUN_TEST(test_equal_values_all_come_out);
    RUN_TEST(test_greater_puts_the_largest_first);
    RUN_TEST(test_strings_come_out_alphabetically);
    RUN_TEST(test_every_size_up_to_64);
    RUN_TEST(test_many_items);
    RUN_TEST(test_random_operations_match_a_multiset);
    // building from a vector
    RUN_TEST(test_build_from_vector);
    RUN_TEST(test_build_from_vector_every_size_up_to_64);
    RUN_TEST(test_build_from_empty_vector_then_push);
    RUN_TEST(test_build_from_moved_vector_then_push);
    // clear
    RUN_TEST(test_clear_empties_queue_and_keeps_it_usable);
    // copy and move
    RUN_TEST(test_copy_is_deep_and_independent);
    RUN_TEST(test_copy_keeps_the_comparator);
    RUN_TEST(test_copy_assignment_replaces_contents);
    RUN_TEST(test_self_assignment_keeps_contents);
    RUN_TEST(test_move_transfers_values);
    RUN_TEST(test_moved_from_queue_can_be_assigned_to);
    return TEST_SUMMARY();
}
