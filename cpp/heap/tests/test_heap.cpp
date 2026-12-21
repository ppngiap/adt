// test_heap.cpp - test harness for the Heap ADT.
//
// Uses only the public interface in heap.hpp. A sorted copy of the inputs
// (std::sort) and std::multiset serve as models. Equivalent values may
// come out in any order, so the tests compare values, never which of
// several equal values came out first.
#include "heap.hpp"
#include "test_harness.hpp"

#include <algorithm>
#include <cstddef>
#include <functional>
#include <iterator>
#include <set>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

using adt::Heap;
using adt::HeapKind;
using adt::heap_sort;
using Ints = std::vector<int>;
using Strings = std::vector<std::string>;

static const HeapKind bad_kind = static_cast<HeapKind>(42);

// ---- helpers ------------------------------------------------------------

// Pops every value; returns them in the order they came out.
template <typename T, typename C>
static std::vector<T> drain(Heap<T, C> &heap)
{
    std::vector<T> out;
    while (!heap.empty()) {
        out.push_back(heap.pop());
    }
    return out;
}

// values in the order a heap of this kind hands them out.
static Ints in_heap_order(Ints values, HeapKind kind)
{
    if (kind == HeapKind::Min) {
        std::sort(values.begin(), values.end());
    } else {
        std::sort(values.begin(), values.end(), std::greater<int>());
    }
    return values;
}

static Heap<int> build_heap(HeapKind kind, const Ints &values)
{
    Heap<int> heap(kind);
    for (int v : values) {
        heap.push(v);
    }
    return heap;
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

static Ints random_values(std::size_t n, unsigned range)
{
    Ints out;
    for (std::size_t i = 0; i < n; ++i) {
        out.push_back(static_cast<int>(rng_next(range)));
    }
    return out;
}

static const HeapKind both_kinds[] = {HeapKind::Min, HeapKind::Max};

// ---- lifecycle ----------------------------------------------------------

TEST(test_new_heaps_are_empty)
{
    Heap<int> min(HeapKind::Min);
    Heap<int> max(HeapKind::Max);
    Heap<int> by_default;
    ASSERT_EQ(0, min.size());
    ASSERT_TRUE(min.empty());
    ASSERT_TRUE(max.empty());
    ASSERT_TRUE(min.kind() == HeapKind::Min);
    ASSERT_TRUE(max.kind() == HeapKind::Max);
    ASSERT_TRUE(by_default.kind() == HeapKind::Min);
}

TEST(test_invalid_kind_throws)
{
    ASSERT_THROWS(Heap<int>(bad_kind), std::invalid_argument);
    ASSERT_THROWS(Heap<int>(bad_kind, Ints{1, 2}), std::invalid_argument);
}

TEST(test_pop_top_and_replace_on_empty_heap_throw)
{
    Heap<int> heap;
    ASSERT_THROWS(heap.pop(), std::out_of_range);
    ASSERT_THROWS(heap.top(), std::out_of_range);
    ASSERT_THROWS(heap.replace(5), std::out_of_range);
    ASSERT_TRUE(heap.empty()); // replace did not add 5
}

TEST(test_destroy_non_empty_heap)
{
    Heap<std::string> heap(HeapKind::Max);
    heap.push("b");
    heap.push(std::string(100, 'a'));
    // The destructor must free both: check with `make test SANITIZE=1`.
}

// ---- push, top, pop -----------------------------------------------------

TEST(test_min_heap_puts_the_smallest_on_top)
{
    Ints values = {50, 30, 70, 20, 40, 60, 10};
    Heap<int> heap = build_heap(HeapKind::Min, values);
    ASSERT_EQ(7, heap.size());
    ASSERT_EQ(10, heap.top());
    ASSERT_EQ(7, heap.size()); // top does not remove
    ASSERT_EQ(in_heap_order(values, HeapKind::Min), drain(heap));
}

TEST(test_max_heap_puts_the_largest_on_top)
{
    Ints values = {50, 30, 70, 20, 40, 60, 10};
    Heap<int> heap = build_heap(HeapKind::Max, values); // same comparator
    ASSERT_EQ(70, heap.top());
    ASSERT_EQ(in_heap_order(values, HeapKind::Max), drain(heap));
}

TEST(test_top_follows_each_push)
{
    Ints values = {50, 30, 40, 10, 20, 90};
    Ints min_top = {50, 30, 30, 10, 10, 10};
    Ints max_top = {50, 50, 50, 50, 50, 90};
    Heap<int> min(HeapKind::Min);
    Heap<int> max(HeapKind::Max);
    for (std::size_t i = 0; i < values.size(); ++i) {
        min.push(values[i]);
        max.push(values[i]);
        ASSERT_EQ(min_top[i], min.top());
        ASSERT_EQ(max_top[i], max.top());
    }
}

TEST(test_equal_values_all_come_out)
{
    Ints values = {5, 5, 5, 1, 1, 9, 9, 5};
    for (HeapKind kind : both_kinds) {
        Heap<int> heap = build_heap(kind, values);
        ASSERT_EQ(in_heap_order(values, kind), drain(heap));
    }
}

TEST(test_strings_both_kinds)
{
    Strings words = {"pear", "apple", "fig", "banana", "kiwi"};
    Heap<std::string> min(HeapKind::Min);
    Heap<std::string> max(HeapKind::Max);
    for (const std::string &w : words) {
        min.push(w);
        max.push(w);
    }
    ASSERT_EQ((Strings{"apple", "banana", "fig", "kiwi", "pear"}), drain(min));
    ASSERT_EQ((Strings{"pear", "kiwi", "fig", "banana", "apple"}), drain(max));
}

TEST(test_every_size_up_to_64_both_kinds)
{
    rng_seed(7);
    for (HeapKind kind : both_kinds) {
        for (std::size_t n = 1; n <= 64; ++n) {
            Ints values = random_values(n, 20);
            Heap<int> heap = build_heap(kind, values);
            ASSERT_EQ(n, heap.size());
            ASSERT_EQ(in_heap_order(values, kind), drain(heap));
        }
    }
}

TEST(test_many_items)
{
    rng_seed(99);
    Ints values = random_values(10000, 1000000);
    Heap<int> heap = build_heap(HeapKind::Max, values);
    ASSERT_EQ(in_heap_order(values, HeapKind::Max), drain(heap));
}

// ---- building from a vector ---------------------------------------------

TEST(test_build_from_vector)
{
    Ints values = {50, 30, 70, 20, 40, 60, 10};
    Heap<int> heap(HeapKind::Max, values);
    ASSERT_EQ(7, heap.size());
    ASSERT_EQ(70, heap.top());
    ASSERT_EQ(in_heap_order(values, HeapKind::Max), drain(heap));
    ASSERT_EQ(7, values.size()); // the caller's vector was copied
}

TEST(test_build_from_vector_every_size_up_to_64_both_kinds)
{
    rng_seed(11);
    for (HeapKind kind : both_kinds) {
        for (std::size_t n = 0; n <= 64; ++n) {
            Ints values = random_values(n, 20);
            Heap<int> heap(kind, values);
            ASSERT_EQ(in_heap_order(values, kind), drain(heap));
        }
    }
}

TEST(test_build_from_empty_vector_then_push)
{
    Heap<int> heap(HeapKind::Min, Ints{});
    ASSERT_TRUE(heap.empty());
    heap.push(1);
    ASSERT_EQ(1, heap.pop());
}

// ---- replace ------------------------------------------------------------

TEST(test_replace_returns_old_top_and_adds_value)
{
    Heap<int> heap = build_heap(HeapKind::Min, {20, 50, 30});
    ASSERT_EQ(20, heap.replace(40));
    ASSERT_EQ(3, heap.size());
    ASSERT_EQ((Ints{30, 40, 50}), drain(heap));
}

TEST(test_replace_with_a_new_top)
{
    // Unlike pushpop, replace returns the old top even if value is better.
    Heap<int> heap = build_heap(HeapKind::Min, {20, 50, 30});
    ASSERT_EQ(20, heap.replace(5));
    ASSERT_EQ(5, heap.top());
    ASSERT_EQ((Ints{5, 30, 50}), drain(heap));
}

TEST(test_replace_on_max_heap)
{
    Heap<int> heap = build_heap(HeapKind::Max, {20, 50, 30});
    ASSERT_EQ(50, heap.replace(10));
    ASSERT_EQ((Ints{30, 20, 10}), drain(heap));
}

// ---- pushpop ------------------------------------------------------------

TEST(test_pushpop_returns_old_top_when_value_is_worse)
{
    Heap<int> heap = build_heap(HeapKind::Min, {20, 50, 30});
    ASSERT_EQ(20, heap.pushpop(40));
    ASSERT_EQ(3, heap.size());
    ASSERT_EQ(30, heap.top());
    ASSERT_EQ((Ints{30, 40, 50}), drain(heap));
}

TEST(test_pushpop_returns_value_when_it_would_be_on_top)
{
    Heap<int> heap = build_heap(HeapKind::Min, {20, 50, 30});
    ASSERT_EQ(5, heap.pushpop(5)); // straight back out
    ASSERT_EQ(3, heap.size());
    ASSERT_EQ((Ints{20, 30, 50}), drain(heap)); // unchanged
}

TEST(test_pushpop_on_empty_heap_returns_value)
{
    Heap<int> heap(HeapKind::Max);
    ASSERT_EQ(5, heap.pushpop(5));
    ASSERT_TRUE(heap.empty());
}

TEST(test_pushpop_on_max_heap)
{
    Heap<int> heap = build_heap(HeapKind::Max, {20, 50, 30});
    ASSERT_EQ(60, heap.pushpop(60));
    ASSERT_EQ(50, heap.pushpop(40));
    ASSERT_EQ(40, heap.top());
    ASSERT_EQ((Ints{40, 30, 20}), drain(heap));
}

TEST(test_pushpop_with_a_tie_returns_an_equal_value)
{
    Heap<int> heap = build_heap(HeapKind::Min, {20, 50});
    ASSERT_EQ(20, heap.pushpop(20)); // either 20 may come out
    ASSERT_EQ(2, heap.size());
    ASSERT_EQ((Ints{20, 50}), drain(heap));
}

// ---- random operations --------------------------------------------------

TEST(test_random_operations_match_a_multiset)
{
    // Mixes push, pop, replace and pushpop at random on a min heap and a
    // max heap, checking every result against a multiset.
    for (HeapKind kind : both_kinds) {
        Heap<int> heap(kind);
        std::multiset<int> model;
        auto model_top = [&model, kind]() {
            return kind == HeapKind::Min ? *model.begin() : *model.rbegin();
        };
        auto model_take_top = [&model, kind]() {
            model.erase(kind == HeapKind::Min ? model.begin()
                                              : std::prev(model.end()));
        };
        rng_seed(2024);
        for (int step = 0; step < 20000; ++step) {
            unsigned op = model.empty() ? 0 : rng_next(10);
            int value = static_cast<int>(rng_next(100));
            if (op < 4) {
                heap.push(value);
                model.insert(value);
            } else if (op < 7) {
                ASSERT_EQ(model_top(), heap.pop());
                model_take_top();
            } else if (op < 9) {
                ASSERT_EQ(model_top(), heap.replace(value));
                model_take_top();
                model.insert(value);
            } else {
                model.insert(value);
                ASSERT_EQ(model_top(), heap.pushpop(value));
                model_take_top();
            }
            ASSERT_EQ(model.size(), heap.size());
            if (!model.empty()) {
                ASSERT_EQ(model_top(), heap.top());
            }
        }
    }
}

// ---- merge --------------------------------------------------------------

TEST(test_merge_moves_every_value)
{
    Heap<int> heap = build_heap(HeapKind::Min, {50, 30, 70});
    Heap<int> other = build_heap(HeapKind::Min, {20, 40, 60, 10, 80});
    heap.merge(other);
    ASSERT_EQ(8, heap.size());
    ASSERT_TRUE(other.empty());
    other.push(5); // other still works
    ASSERT_EQ(5, other.pop());
    ASSERT_EQ((Ints{10, 20, 30, 40, 50, 60, 70, 80}), drain(heap));
}

TEST(test_merge_with_empty_heaps)
{
    Heap<int> heap = build_heap(HeapKind::Max, {3, 1, 2});
    Heap<int> empty(HeapKind::Max);
    Heap<int> target(HeapKind::Max);
    heap.merge(empty); // nothing to move
    ASSERT_EQ(3, heap.size());
    target.merge(heap); // into an empty heap
    ASSERT_TRUE(heap.empty());
    ASSERT_EQ((Ints{3, 2, 1}), drain(target));
}

TEST(test_merge_large_heaps)
{
    rng_seed(31);
    Ints values = random_values(10000, 1000000);
    Ints first(values.begin(), values.begin() + 3000);
    Ints second(values.begin() + 3000, values.end());
    Heap<int> heap = build_heap(HeapKind::Max, first);
    Heap<int> other = build_heap(HeapKind::Max, second);
    heap.merge(other);
    ASSERT_EQ(in_heap_order(values, HeapKind::Max), drain(heap));
}

TEST(test_merge_strings)
{
    Heap<std::string> a(HeapKind::Min);
    Heap<std::string> b(HeapKind::Min);
    a.push("m");
    a.push("c");
    b.push(std::string(100, 'b'));
    b.push("x");
    a.merge(b);
    ASSERT_EQ((Strings{std::string(100, 'b'), "c", "m", "x"}), drain(a));
}

TEST(test_bad_merges_throw_and_change_nothing)
{
    Heap<int> min = build_heap(HeapKind::Min, {1, 2});
    Heap<int> max = build_heap(HeapKind::Max, {3, 4});
    ASSERT_THROWS(min.merge(max), std::invalid_argument); // different kinds
    ASSERT_THROWS(min.merge(min), std::invalid_argument); // the same heap
    ASSERT_EQ((Ints{1, 2}), drain(min));
    ASSERT_EQ((Ints{4, 3}), drain(max));
}

// ---- clear --------------------------------------------------------------

TEST(test_clear_empties_heap_and_keeps_it_usable)
{
    Heap<int> heap = build_heap(HeapKind::Max, {3, 1, 2});
    heap.clear();
    ASSERT_TRUE(heap.empty());
    ASSERT_TRUE(heap.kind() == HeapKind::Max);
    ASSERT_THROWS(heap.top(), std::out_of_range);
    heap.clear(); // clearing an empty heap is fine
    heap.push(8);
    heap.push(9);
    ASSERT_EQ((Ints{9, 8}), drain(heap));
}

// ---- copy and move ------------------------------------------------------

TEST(test_copy_is_deep_and_independent)
{
    Heap<int> a = build_heap(HeapKind::Max, {5, 3, 8});
    Heap<int> b(a);
    ASSERT_TRUE(b.kind() == HeapKind::Max);
    b.push(10);
    ASSERT_EQ(3, a.size());
    ASSERT_EQ((Ints{10, 8, 5, 3}), drain(b));
    ASSERT_EQ((Ints{8, 5, 3}), drain(a));
}

TEST(test_copy_keeps_kind_and_comparator)
{
    adt::IntOrder by_last_digit = [](const int &a, const int &b) {
        return a % 10 < b % 10;
    };
    Heap<int, adt::IntOrder> a(HeapKind::Max, by_last_digit);
    a.push(13);
    a.push(41);
    Heap<int, adt::IntOrder> b(a);
    b.push(32); // b compares the same way as a
    ASSERT_EQ((Ints{13, 32, 41}), drain(b));
    Heap<int, adt::IntOrder> c(HeapKind::Min, std::less<int>());
    c = a; // assignment takes a's kind and comparator too
    ASSERT_TRUE(c.kind() == HeapKind::Max);
    c.push(29);
    ASSERT_EQ((Ints{29, 13, 41}), drain(c));
}

TEST(test_copy_assignment_replaces_contents)
{
    Heap<int> a = build_heap(HeapKind::Min, {2, 1});
    Heap<int> b = build_heap(HeapKind::Max, {9, 8, 7});
    b = a;
    a.push(0);
    ASSERT_TRUE(b.kind() == HeapKind::Min);
    ASSERT_EQ((Ints{1, 2}), drain(b));
}

TEST(test_self_assignment_keeps_contents)
{
    Heap<int> a = build_heap(HeapKind::Min, {2, 1, 3});
    Heap<int> &alias = a;
    a = alias;
    ASSERT_EQ((Ints{1, 2, 3}), drain(a));
}

TEST(test_move_transfers_values)
{
    Heap<int> a = build_heap(HeapKind::Max, {1, 3, 2});
    Heap<int> b(std::move(a));
    Heap<int> c;
    c.push(100);
    c = std::move(b);
    ASSERT_TRUE(c.kind() == HeapKind::Max);
    ASSERT_EQ((Ints{3, 2, 1}), drain(c));
}

TEST(test_moved_from_heap_can_be_assigned_to)
{
    Heap<int> a = build_heap(HeapKind::Min, {1});
    Heap<int> b(std::move(a));
    Heap<int> c = build_heap(HeapKind::Min, {6, 5});
    a = c; // copy into the moved-from heap
    ASSERT_EQ((Ints{5, 6}), drain(a));
    a = Heap<int>(HeapKind::Max); // move into it
    ASSERT_TRUE(a.empty());
    ASSERT_EQ(1, b.pop());
}

// ---- heap_sort ----------------------------------------------------------

TEST(test_sort_small_vector)
{
    Ints values = {50, 30, 70, 20, 40, 60, 10};
    heap_sort(values);
    ASSERT_EQ((Ints{10, 20, 30, 40, 50, 60, 70}), values);
}

TEST(test_sort_every_size_up_to_64)
{
    rng_seed(3);
    for (std::size_t n = 0; n <= 64; ++n) {
        Ints values = random_values(n, 20);
        Ints expected = in_heap_order(values, HeapKind::Min);
        heap_sort(values);
        ASSERT_EQ(expected, values);
    }
}

TEST(test_sort_special_orders)
{
    const int n = 200;
    for (int pattern = 0; pattern < 3; ++pattern) {
        Ints values;
        for (int i = 0; i < n; ++i) {
            values.push_back(pattern == 0   ? i      // already sorted
                             : pattern == 1 ? n - i  // reversed
                                            : 7);    // all equal
        }
        Ints expected = in_heap_order(values, HeapKind::Min);
        heap_sort(values);
        ASSERT_EQ(expected, values);
    }
}

TEST(test_sort_descending_with_greater)
{
    Ints values = {3, 9, 1, 7, 5};
    heap_sort(values, std::greater<int>());
    ASSERT_EQ((Ints{9, 7, 5, 3, 1}), values);
}

TEST(test_sort_strings)
{
    Strings words = {"pear", "apple", "fig", std::string(100, 'b'), "kiwi"};
    heap_sort(words);
    ASSERT_EQ((Strings{"apple", std::string(100, 'b'), "fig", "kiwi", "pear"}),
              words);
}

TEST(test_sort_many_items)
{
    rng_seed(77);
    Ints values = random_values(10000, 1000000);
    Ints expected = in_heap_order(values, HeapKind::Min);
    heap_sort(values);
    ASSERT_EQ(expected, values);
}

int main()
{
    // lifecycle
    RUN_TEST(test_new_heaps_are_empty);
    RUN_TEST(test_invalid_kind_throws);
    RUN_TEST(test_pop_top_and_replace_on_empty_heap_throw);
    RUN_TEST(test_destroy_non_empty_heap);
    // push, top, pop
    RUN_TEST(test_min_heap_puts_the_smallest_on_top);
    RUN_TEST(test_max_heap_puts_the_largest_on_top);
    RUN_TEST(test_top_follows_each_push);
    RUN_TEST(test_equal_values_all_come_out);
    RUN_TEST(test_strings_both_kinds);
    RUN_TEST(test_every_size_up_to_64_both_kinds);
    RUN_TEST(test_many_items);
    // building from a vector
    RUN_TEST(test_build_from_vector);
    RUN_TEST(test_build_from_vector_every_size_up_to_64_both_kinds);
    RUN_TEST(test_build_from_empty_vector_then_push);
    // replace
    RUN_TEST(test_replace_returns_old_top_and_adds_value);
    RUN_TEST(test_replace_with_a_new_top);
    RUN_TEST(test_replace_on_max_heap);
    // pushpop
    RUN_TEST(test_pushpop_returns_old_top_when_value_is_worse);
    RUN_TEST(test_pushpop_returns_value_when_it_would_be_on_top);
    RUN_TEST(test_pushpop_on_empty_heap_returns_value);
    RUN_TEST(test_pushpop_on_max_heap);
    RUN_TEST(test_pushpop_with_a_tie_returns_an_equal_value);
    // random operations
    RUN_TEST(test_random_operations_match_a_multiset);
    // merge
    RUN_TEST(test_merge_moves_every_value);
    RUN_TEST(test_merge_with_empty_heaps);
    RUN_TEST(test_merge_large_heaps);
    RUN_TEST(test_merge_strings);
    RUN_TEST(test_bad_merges_throw_and_change_nothing);
    // clear
    RUN_TEST(test_clear_empties_heap_and_keeps_it_usable);
    // copy and move
    RUN_TEST(test_copy_is_deep_and_independent);
    RUN_TEST(test_copy_keeps_kind_and_comparator);
    RUN_TEST(test_copy_assignment_replaces_contents);
    RUN_TEST(test_self_assignment_keeps_contents);
    RUN_TEST(test_move_transfers_values);
    RUN_TEST(test_moved_from_heap_can_be_assigned_to);
    // heap_sort
    RUN_TEST(test_sort_small_vector);
    RUN_TEST(test_sort_every_size_up_to_64);
    RUN_TEST(test_sort_special_orders);
    RUN_TEST(test_sort_descending_with_greater);
    RUN_TEST(test_sort_strings);
    RUN_TEST(test_sort_many_items);
    return TEST_SUMMARY();
}
