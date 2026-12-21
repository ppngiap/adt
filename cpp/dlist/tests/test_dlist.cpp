// test_dlist.cpp - test harness for the DList ADT.
//
// Uses only the public interface in dlist.hpp. std::vector serves as the
// model the list is checked against. check() compares a list with the
// expected elements through every read operation (size, empty, for_each,
// for_each_reverse, get, front, back), so a next or prev link that was not
// updated shows up at once.
#include "dlist.hpp"
#include "test_harness.hpp"

#include <cstddef>
#include <optional>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

template <typename T>
using List = adt::DList<T>;

// ---- helpers ------------------------------------------------------------

template <typename T>
static std::vector<T> to_vector(const List<T> &list)
{
    std::vector<T> out;
    list.for_each([&out](const T &value) { out.push_back(value); });
    return out;
}

template <typename T>
static std::vector<T> to_vector_reverse(const List<T> &list)
{
    std::vector<T> out;
    list.for_each_reverse([&out](const T &value) { out.push_back(value); });
    return out;
}

// Returns "" if list holds exactly `expected`, or a description of the
// first difference.
template <typename T>
static std::string check(const List<T> &list, const std::vector<T> &expected)
{
    if (list.size() != expected.size()) {
        return "size() is " + th::show(list.size()) + ", expected " +
               th::show(expected.size());
    }
    if (list.empty() != expected.empty()) {
        return "empty() disagrees with size()";
    }
    if (to_vector(list) != expected) {
        return "for_each gives " + th::show(to_vector(list));
    }
    if (to_vector_reverse(list) !=
        std::vector<T>(expected.rbegin(), expected.rend())) {
        return "for_each_reverse gives " + th::show(to_vector_reverse(list));
    }
    for (std::size_t i = 0; i < expected.size(); ++i) {
        if (!(list.get(i) == expected[i])) {
            return "get(" + th::show(i) + ") is " + th::show(list.get(i));
        }
    }
    if (!expected.empty()) {
        if (!(list.front() == expected.front())) {
            return "front() is " + th::show(list.front());
        }
        if (!(list.back() == expected.back())) {
            return "back() is " + th::show(list.back());
        }
    }
    return "";
}

#define ASSERT_LIST(list, ...)                                                \
    ASSERT_EQ(std::string(), check((list), __VA_ARGS__))

using Ints = std::vector<int>;
using Strings = std::vector<std::string>;

static List<int> make_list(const Ints &values)
{
    List<int> list;
    for (int v : values) {
        list.push_back(v);
    }
    return list;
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

TEST(test_new_list_is_empty)
{
    List<int> list;
    ASSERT_EQ(0, list.size());
    ASSERT_TRUE(list.empty());
    ASSERT_LIST(list, Ints{});
}

TEST(test_destroy_non_empty_list)
{
    List<std::string> list;
    list.push_back("one");
    list.push_back("two");
    // The destructor must free both: check with `make test SANITIZE=1`.
}

// ---- push_front, push_back, insert --------------------------------------

TEST(test_push_front_adds_in_reverse)
{
    List<int> list;
    list.push_front(1);
    list.push_front(2);
    list.push_front(3);
    ASSERT_LIST(list, Ints{3, 2, 1});
}

TEST(test_push_back_adds_in_order)
{
    List<int> list;
    list.push_back(1);
    ASSERT_LIST(list, Ints{1});
    list.push_back(2);
    list.push_back(3);
    ASSERT_LIST(list, Ints{1, 2, 3});
}

TEST(test_push_front_then_push_back)
{
    // push_front on an empty list must set the tail too.
    List<int> list;
    list.push_front(2);
    list.push_back(3);
    list.push_front(1);
    ASSERT_LIST(list, Ints{1, 2, 3});
}

TEST(test_insert_at_front_middle_and_end)
{
    List<int> list;
    list.insert(0, 20); // into an empty list
    list.insert(0, 10); // front
    list.insert(2, 40); // end (index == size)
    list.insert(2, 30); // middle
    ASSERT_LIST(list, Ints{10, 20, 30, 40});
    list.push_back(50); // the tail must be the node insert added last
    ASSERT_LIST(list, Ints{10, 20, 30, 40, 50});
}

TEST(test_insert_past_the_end_throws_and_changes_nothing)
{
    List<int> list = make_list({1, 2});
    ASSERT_THROWS(list.insert(3, 9), std::out_of_range);
    List<int> empty;
    ASSERT_THROWS(empty.insert(1, 9), std::out_of_range);
    ASSERT_LIST(list, Ints{1, 2});
    ASSERT_LIST(empty, Ints{});
}

// ---- pop_front, pop_back, remove ----------------------------------------

TEST(test_pop_front_returns_elements_in_order)
{
    List<int> list = make_list({1, 2, 3});
    ASSERT_EQ(1, list.pop_front());
    ASSERT_LIST(list, Ints{2, 3});
    ASSERT_EQ(2, list.pop_front());
    ASSERT_EQ(3, list.pop_front());
    ASSERT_LIST(list, Ints{});
}

TEST(test_pop_back_returns_elements_in_reverse)
{
    List<int> list = make_list({1, 2, 3});
    ASSERT_EQ(3, list.pop_back());
    ASSERT_LIST(list, Ints{1, 2});
    ASSERT_EQ(2, list.pop_back());
    ASSERT_EQ(1, list.pop_back());
    ASSERT_LIST(list, Ints{});
}

TEST(test_pop_on_empty_list_throws)
{
    List<int> list;
    ASSERT_THROWS(list.pop_front(), std::out_of_range);
    ASSERT_THROWS(list.pop_back(), std::out_of_range);
    ASSERT_LIST(list, Ints{});
}

TEST(test_push_back_after_popping_to_empty)
{
    // A stale tail after the last pop makes the next push_back go astray.
    List<int> list = make_list({1, 2});
    list.pop_back();
    list.pop_back();
    list.push_back(7);
    ASSERT_LIST(list, Ints{7});
    list.pop_front();
    list.push_back(8);
    list.push_back(9);
    ASSERT_LIST(list, Ints{8, 9});
}

TEST(test_remove_front_middle_and_last)
{
    List<int> list = make_list({10, 20, 30, 40, 50});
    ASSERT_EQ(10, list.remove(0));
    ASSERT_LIST(list, Ints{20, 30, 40, 50});
    ASSERT_EQ(30, list.remove(1));
    ASSERT_LIST(list, Ints{20, 40, 50});
    ASSERT_EQ(50, list.remove(2)); // the last: the tail must move back
    ASSERT_LIST(list, Ints{20, 40});
    list.push_back(60);
    ASSERT_LIST(list, Ints{20, 40, 60});
}

TEST(test_remove_only_element)
{
    List<int> list = make_list({5});
    ASSERT_EQ(5, list.remove(0));
    ASSERT_LIST(list, Ints{});
    list.push_back(6);
    ASSERT_LIST(list, Ints{6});
}

TEST(test_remove_out_of_range_throws_and_changes_nothing)
{
    List<int> list = make_list({1, 2});
    ASSERT_THROWS(list.remove(2), std::out_of_range);
    List<int> empty;
    ASSERT_THROWS(empty.remove(0), std::out_of_range);
    ASSERT_LIST(list, Ints{1, 2});
}

// ---- front, back, get, set ----------------------------------------------

TEST(test_front_and_back_on_empty_list_throw)
{
    List<int> list;
    ASSERT_THROWS(list.front(), std::out_of_range);
    ASSERT_THROWS(list.back(), std::out_of_range);
}

TEST(test_get_out_of_range_throws)
{
    List<int> list = make_list({1, 2, 3});
    ASSERT_EQ(3, list.get(2));
    ASSERT_THROWS(list.get(3), std::out_of_range);
    ASSERT_THROWS(List<int>().get(0), std::out_of_range);
}

TEST(test_set_replaces_one_element)
{
    List<int> list = make_list({1, 2, 3});
    list.set(0, 10);
    list.set(2, 30); // the last element: back() must see it
    ASSERT_LIST(list, Ints{10, 2, 30});
    ASSERT_THROWS(list.set(3, 0), std::out_of_range);
    ASSERT_LIST(list, Ints{10, 2, 30});
}

// ---- find, for_each -----------------------------------------------------

TEST(test_find_returns_first_matching_index)
{
    List<int> list = make_list({5, 7, 9, 7});
    ASSERT_EQ(std::optional<std::size_t>(0), list.find(5));
    ASSERT_EQ(std::optional<std::size_t>(1), list.find(7)); // not 3
    ASSERT_EQ(std::optional<std::size_t>(2), list.find(9));
    ASSERT_EQ(std::optional<std::size_t>(), list.find(8));
    ASSERT_EQ(std::optional<std::size_t>(), List<int>().find(8));
}

TEST(test_find_compares_strings_by_value)
{
    List<std::string> list;
    list.push_back("apple");
    list.push_back("pear");
    std::string key = "pe";
    key += "ar"; // a different string object with the same value
    ASSERT_EQ(std::optional<std::size_t>(1), list.find(key));
}

TEST(test_for_each_on_empty_list_calls_nothing)
{
    List<int> list;
    int calls = 0;
    list.for_each([&calls](const int &) { ++calls; });
    ASSERT_EQ(0, calls);
}

TEST(test_for_each_reverse_on_empty_list_calls_nothing)
{
    List<int> list;
    int calls = 0;
    list.for_each_reverse([&calls](const int &) { ++calls; });
    ASSERT_EQ(0, calls);
}

// ---- positions near the back (reached from the tail) --------------------

TEST(test_get_and_set_every_position)
{
    const int n = 101;
    List<int> list;
    Ints expected;
    for (int i = 0; i < n; ++i) {
        list.push_back(i);
        expected.push_back(i);
    }
    for (int i = 0; i < n; ++i) {
        ASSERT_EQ(i, list.get(static_cast<std::size_t>(i)));
    }
    for (int i = 0; i < n; i += 7) {
        list.set(static_cast<std::size_t>(i), -i);
        expected[static_cast<std::size_t>(i)] = -i;
    }
    list.set(n - 1, 1000); // the very last
    expected[n - 1] = 1000;
    ASSERT_LIST(list, expected);
}

TEST(test_insert_and_remove_near_the_back)
{
    List<int> list = make_list({0, 1, 2, 3, 4, 5, 6, 7, 8, 9});
    list.insert(9, 85);  // before the last
    list.insert(8, 75);  // in the back half
    ASSERT_LIST(list, Ints{0, 1, 2, 3, 4, 5, 6, 7, 75, 8, 85, 9});
    ASSERT_EQ(85, list.remove(10));
    ASSERT_EQ(7, list.remove(7));
    ASSERT_EQ(9, list.remove(9)); // the last: the tail moves back
    ASSERT_LIST(list, Ints{0, 1, 2, 3, 4, 5, 6, 75, 8});
    list.push_back(10);
    ASSERT_LIST(list, Ints{0, 1, 2, 3, 4, 5, 6, 75, 8, 10});
}

TEST(test_pop_back_many)
{
    const int n = 10000;
    List<int> list;
    for (int i = 0; i < n; ++i) {
        list.push_front(i);
    }
    for (int i = 0; i < n; ++i) {
        ASSERT_EQ(i, list.pop_back());
    }
    ASSERT_LIST(list, Ints{});
}

// ---- reverse ------------------------------------------------------------

TEST(test_reverse_empty_and_one)
{
    List<int> list;
    list.reverse();
    ASSERT_LIST(list, Ints{});
    list.push_back(1);
    list.reverse();
    ASSERT_LIST(list, Ints{1});
}

TEST(test_reverse_many_then_use_both_ends)
{
    List<int> list = make_list({1, 2, 3, 4, 5});
    list.reverse();
    ASSERT_LIST(list, Ints{5, 4, 3, 2, 1});
    list.push_back(0); // the old front is the new tail
    list.push_front(6);
    ASSERT_LIST(list, Ints{6, 5, 4, 3, 2, 1, 0});
    list.reverse();
    ASSERT_LIST(list, Ints{0, 1, 2, 3, 4, 5, 6});
}

// ---- clear --------------------------------------------------------------

TEST(test_clear_empties_list_and_keeps_it_usable)
{
    List<std::string> list;
    list.push_back("a");
    list.push_back("b");
    list.clear();
    ASSERT_LIST(list, Strings{});
    list.clear(); // clearing an empty list is fine
    list.push_back("c");
    list.push_front("b");
    ASSERT_LIST(list, Strings{"b", "c"});
}

// ---- larger and random --------------------------------------------------

TEST(test_many_items)
{
    const int n = 10000;
    List<int> list;
    for (int i = 0; i < n; ++i) {
        list.push_back(i);
    }
    ASSERT_EQ(n, list.size());
    ASSERT_EQ(n - 1, list.back());
    list.reverse();
    for (int i = n - 1; i >= 0; --i) {
        ASSERT_EQ(i, list.pop_front());
    }
    ASSERT_TRUE(list.empty());
    // A 100000-node list must also be destroyed without a stack overflow.
    for (int i = 0; i < 100000; ++i) {
        list.push_front(i);
    }
}

TEST(test_random_operations_match_a_vector)
{
    List<int> list;
    Ints model;
    rng_seed(2024);
    for (int step = 0; step < 4000; ++step) {
        unsigned op = model.empty() ? rng_next(3) : rng_next(8);
        int value = static_cast<int>(rng_next(1000));
        std::size_t n = model.size();
        switch (op) {
        case 0:
            list.push_front(value);
            model.insert(model.begin(), value);
            break;
        case 1:
            list.push_back(value);
            model.push_back(value);
            break;
        case 2: {
            std::size_t i = rng_next(static_cast<unsigned>(n + 1));
            list.insert(i, value);
            model.insert(model.begin() + static_cast<long>(i), value);
            break;
        }
        case 3:
            ASSERT_EQ(model.front(), list.pop_front());
            model.erase(model.begin());
            break;
        case 4:
            ASSERT_EQ(model.back(), list.pop_back());
            model.pop_back();
            break;
        case 5: {
            std::size_t i = rng_next(static_cast<unsigned>(n));
            ASSERT_EQ(model[i], list.remove(i));
            model.erase(model.begin() + static_cast<long>(i));
            break;
        }
        case 6: {
            std::size_t i = rng_next(static_cast<unsigned>(n));
            list.set(i, value);
            model[i] = value;
            break;
        }
        default:
            list.reverse();
            model = Ints(model.rbegin(), model.rend());
            break;
        }
        if (step % 50 == 0) {
            ASSERT_LIST(list, model);
        }
    }
    ASSERT_LIST(list, model);
}

// ---- copy and move ------------------------------------------------------

TEST(test_copy_is_deep_and_independent)
{
    List<std::string> a;
    a.push_back("x");
    a.push_back("y");
    List<std::string> b(a);
    ASSERT_LIST(b, Strings{"x", "y"});
    b.push_back("z"); // the copy needs its own tail
    b.set(0, "w");
    ASSERT_LIST(a, Strings{"x", "y"});
    ASSERT_LIST(b, Strings{"w", "y", "z"});
}

TEST(test_copy_of_empty_list)
{
    List<int> a;
    List<int> b(a);
    ASSERT_LIST(b, Ints{});
    b.push_back(1);
    ASSERT_LIST(a, Ints{});
    ASSERT_LIST(b, Ints{1});
}

TEST(test_copy_assignment_replaces_contents)
{
    List<int> a = make_list({1, 2});
    List<int> b = make_list({9, 8, 7});
    b = a;
    ASSERT_LIST(b, Ints{1, 2});
    a.pop_front();
    b.push_back(3);
    ASSERT_LIST(a, Ints{2});
    ASSERT_LIST(b, Ints{1, 2, 3});
}

TEST(test_self_assignment_keeps_contents)
{
    List<int> a = make_list({1, 2});
    List<int> &alias = a;
    a = alias;
    ASSERT_LIST(a, Ints{1, 2});
}

TEST(test_move_transfers_elements)
{
    List<std::string> a;
    a.push_back("p");
    a.push_back("q");
    List<std::string> b(std::move(a));
    ASSERT_LIST(b, Strings{"p", "q"});
    List<std::string> c;
    c.push_back("old");
    c = std::move(b);
    ASSERT_LIST(c, Strings{"p", "q"});
}

TEST(test_moved_from_list_can_be_assigned_to)
{
    List<int> a = make_list({1});
    List<int> b(std::move(a));
    List<int> c = make_list({5, 6});
    a = c; // copy into the moved-from list
    ASSERT_LIST(a, Ints{5, 6});
    a = List<int>(); // move into it
    ASSERT_LIST(a, Ints{});
    ASSERT_LIST(b, Ints{1});
}

int main()
{
    // lifecycle
    RUN_TEST(test_new_list_is_empty);
    RUN_TEST(test_destroy_non_empty_list);
    // push_front, push_back, insert
    RUN_TEST(test_push_front_adds_in_reverse);
    RUN_TEST(test_push_back_adds_in_order);
    RUN_TEST(test_push_front_then_push_back);
    RUN_TEST(test_insert_at_front_middle_and_end);
    RUN_TEST(test_insert_past_the_end_throws_and_changes_nothing);
    // pop_front, pop_back, remove
    RUN_TEST(test_pop_front_returns_elements_in_order);
    RUN_TEST(test_pop_back_returns_elements_in_reverse);
    RUN_TEST(test_pop_on_empty_list_throws);
    RUN_TEST(test_push_back_after_popping_to_empty);
    RUN_TEST(test_remove_front_middle_and_last);
    RUN_TEST(test_remove_only_element);
    RUN_TEST(test_remove_out_of_range_throws_and_changes_nothing);
    // front, back, get, set
    RUN_TEST(test_front_and_back_on_empty_list_throw);
    RUN_TEST(test_get_out_of_range_throws);
    RUN_TEST(test_set_replaces_one_element);
    // find, for_each
    RUN_TEST(test_find_returns_first_matching_index);
    RUN_TEST(test_find_compares_strings_by_value);
    RUN_TEST(test_for_each_on_empty_list_calls_nothing);
    RUN_TEST(test_for_each_reverse_on_empty_list_calls_nothing);
    // positions near the back
    RUN_TEST(test_get_and_set_every_position);
    RUN_TEST(test_insert_and_remove_near_the_back);
    RUN_TEST(test_pop_back_many);
    // reverse
    RUN_TEST(test_reverse_empty_and_one);
    RUN_TEST(test_reverse_many_then_use_both_ends);
    // clear
    RUN_TEST(test_clear_empties_list_and_keeps_it_usable);
    // larger and random
    RUN_TEST(test_many_items);
    RUN_TEST(test_random_operations_match_a_vector);
    // copy and move
    RUN_TEST(test_copy_is_deep_and_independent);
    RUN_TEST(test_copy_of_empty_list);
    RUN_TEST(test_copy_assignment_replaces_contents);
    RUN_TEST(test_self_assignment_keeps_contents);
    RUN_TEST(test_move_transfers_elements);
    RUN_TEST(test_moved_from_list_can_be_assigned_to);
    return TEST_SUMMARY();
}
