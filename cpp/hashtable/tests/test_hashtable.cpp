// test_hashtable.cpp - test harness for the HashTable ADT.
//
// Uses only the public interface in hashtable.hpp. std::map serves as the
// model the table is checked against. HashTable<int, int, adt::IntHash>
// takes its hash at run time, so some tests make keys collide on purpose.
#include "hashtable.hpp"
#include "test_harness.hpp"

#include <cstddef>
#include <map>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

using adt::HashTable;
using StrInt = HashTable<std::string, int>;
using IntStr = HashTable<int, std::string>;
using IntInt = HashTable<int, int, adt::IntHash>;

// ---- helpers ------------------------------------------------------------

static std::size_t plain_hash(const int &key)
{
    return static_cast<std::size_t>(key) * 2654435761u;
}

static std::size_t constant_hash(const int &)
{
    return 42; // every key collides
}

static std::size_t mod_7_hash(const int &key)
{
    return static_cast<std::size_t>(key % 7); // many keys collide
}

// The table's entries, sorted by key (the table's own order is
// unspecified). Fails the comparison if a key is visited twice.
template <typename K, typename V, typename H, typename E>
static std::map<K, V> entries(const HashTable<K, V, H, E> &table)
{
    std::map<K, V> out;
    bool twice = false;
    table.for_each([&](const K &key, const V &value) {
        twice = twice || !out.emplace(key, value).second;
    });
    if (twice) {
        out.clear();
    }
    return out;
}

// True if the load factor guarantee holds.
template <typename T>
static bool load_ok(const T &table)
{
    return table.size() * 4 <= table.bucket_count() * 3;
}

static std::string key_for(int i)
{
    return "key-" + std::to_string(i);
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

TEST(test_new_table_is_empty)
{
    StrInt table;
    ASSERT_EQ(0, table.size());
    ASSERT_TRUE(table.empty());
    ASSERT_TRUE(load_ok(table));
    ASSERT_FALSE(table.contains("a"));
    ASSERT_TRUE(table.find("a") == nullptr);
    ASSERT_THROWS(table.at("a"), std::out_of_range);
    ASSERT_TRUE(entries(table).empty());
}

TEST(test_destroy_non_empty_table)
{
    IntStr table;
    table.put(1, "one");
    table.put(2, std::string(100, 'x'));
    // The destructor must free every entry: check with `make test SANITIZE=1`.
}

// ---- put, find, at, contains --------------------------------------------

TEST(test_put_one_then_look_it_up)
{
    StrInt table;
    ASSERT_TRUE(table.put("apple", 3));
    ASSERT_EQ(1, table.size());
    ASSERT_FALSE(table.empty());
    ASSERT_TRUE(load_ok(table));
    ASSERT_TRUE(table.contains("apple"));
    ASSERT_EQ(3, table.at("apple"));
    const int *found = table.find("apple");
    ASSERT_TRUE(found != nullptr);
    ASSERT_EQ(3, *found);
    ASSERT_FALSE(table.contains("pear"));
}

TEST(test_put_existing_key_replaces_value)
{
    StrInt table;
    ASSERT_TRUE(table.put("apple", 3));
    ASSERT_TRUE(table.put("pear", 5));
    ASSERT_FALSE(table.put("apple", 30));
    ASSERT_EQ(2, table.size());
    ASSERT_EQ(30, table.at("apple"));
    ASSERT_EQ(5, table.at("pear"));
}

TEST(test_keys_compare_by_value)
{
    StrInt table;
    table.put("pear", 1);
    std::string key = "pe";
    key += "ar"; // a different string object with the same value
    ASSERT_TRUE(table.contains(key));
    ASSERT_FALSE(table.put(key, 2));
    ASSERT_EQ(1, table.size());
}

TEST(test_find_gives_a_changeable_value)
{
    IntStr table;
    table.put(7, "seven");
    std::string *value = table.find(7);
    ASSERT_TRUE(value != nullptr);
    *value += "!";
    ASSERT_EQ(std::string("seven!"), table.at(7));
    const IntStr &read_only = table;
    ASSERT_EQ(std::string("seven!"), *read_only.find(7));
}

TEST(test_many_keys_and_the_load_factor)
{
    const int n = 10000;
    StrInt table;
    for (int i = 0; i < n; ++i) {
        ASSERT_TRUE(table.put(key_for(i), i));
        ASSERT_TRUE(load_ok(table));
    }
    ASSERT_EQ(n, table.size());
    for (int i = 0; i < n; ++i) {
        ASSERT_EQ(i, table.at(key_for(i)));
    }
    ASSERT_FALSE(table.contains(key_for(n)));
    ASSERT_EQ(n, entries(table).size());
}

// ---- remove -------------------------------------------------------------

TEST(test_remove_existing_and_absent)
{
    StrInt table;
    table.put("a", 1);
    table.put("b", 2);
    table.put("c", 3);
    ASSERT_TRUE(table.remove("b"));
    ASSERT_EQ(2, table.size());
    ASSERT_FALSE(table.contains("b"));
    ASSERT_THROWS(table.at("b"), std::out_of_range);
    ASSERT_EQ(1, table.at("a"));
    ASSERT_EQ(3, table.at("c"));
    ASSERT_FALSE(table.remove("b"));
    ASSERT_FALSE(table.remove("zzz"));
    ASSERT_FALSE(StrInt().remove("a"));
    ASSERT_EQ(2, table.size());
}

TEST(test_remove_then_put_again)
{
    StrInt table;
    table.put("a", 1);
    ASSERT_TRUE(table.remove("a"));
    ASSERT_TRUE(table.empty());
    ASSERT_TRUE(table.put("a", 2)); // a new entry again
    ASSERT_EQ(2, table.at("a"));
    ASSERT_EQ(1, table.size());
}

TEST(test_remove_every_key)
{
    const int n = 1000;
    StrInt table;
    for (int i = 0; i < n; ++i) {
        table.put(key_for(i), i);
    }
    for (int i = 0; i < n; i += 2) {
        ASSERT_TRUE(table.remove(key_for(i)));
    }
    ASSERT_EQ(n / 2, table.size());
    for (int i = 0; i < n; ++i) {
        ASSERT_EQ(i % 2 == 1, table.contains(key_for(i)));
    }
    for (int i = 1; i < n; i += 2) {
        ASSERT_TRUE(table.remove(key_for(i)));
    }
    ASSERT_TRUE(table.empty());
    ASSERT_TRUE(entries(table).empty());
}

// ---- collisions ---------------------------------------------------------

TEST(test_all_keys_colliding)
{
    const int n = 200;
    IntInt table(constant_hash);
    for (int i = 0; i < n; ++i) {
        ASSERT_TRUE(table.put(i, i * 10));
    }
    ASSERT_EQ(n, table.size());
    for (int i = 0; i < n; i += 3) { // remove from the middle of the chain
        ASSERT_TRUE(table.remove(i));
    }
    for (int i = 0; i < n; ++i) {
        if (i % 3 == 0) {
            ASSERT_FALSE(table.contains(i));
        } else {
            ASSERT_EQ(i * 10, table.at(i));
        }
    }
}

TEST(test_put_after_removing_an_earlier_colliding_key)
{
    // With open addressing, 3 sits past 1's slot. Once 1 is removed, a put
    // of 3 must still find 3 and replace it, not add a second 3.
    IntInt table(constant_hash);
    table.put(1, 10);
    table.put(2, 20);
    table.put(3, 30);
    ASSERT_TRUE(table.remove(1));
    ASSERT_FALSE(table.put(3, 300));
    ASSERT_EQ(2, table.size());
    ASSERT_EQ(300, table.at(3));
    ASSERT_TRUE(table.remove(3));
    ASSERT_FALSE(table.contains(3)); // no stale second copy
    ASSERT_EQ(20, table.at(2));
}

TEST(test_random_operations_match_a_map)
{
    for (adt::IntHash hash : {adt::IntHash(plain_hash), adt::IntHash(mod_7_hash)}) {
        IntInt table(hash);
        std::map<int, int> model;
        rng_seed(2024);
        for (int step = 0; step < 20000; ++step) {
            int key = static_cast<int>(rng_next(300));
            int value = static_cast<int>(rng_next(1000));
            switch (rng_next(3)) {
            case 0: {
                bool added = model.find(key) == model.end();
                model[key] = value;
                ASSERT_EQ(added, table.put(key, value));
                break;
            }
            case 1:
                ASSERT_EQ(model.erase(key) == 1, table.remove(key));
                break;
            default: {
                const int *found = table.find(key);
                auto it = model.find(key);
                ASSERT_EQ(it != model.end(), found != nullptr);
                if (found != nullptr) {
                    ASSERT_EQ(it->second, *found);
                }
                break;
            }
            }
            ASSERT_EQ(model.size(), table.size());
            ASSERT_TRUE(load_ok(table));
        }
        ASSERT_EQ(model, entries(table));
    }
}

TEST(test_churn_does_not_keep_growing_the_table)
{
    // At most `window` keys are held at once, but 100000 different keys
    // pass through. A table that never reuses removed slots grows anyway.
    const int window = 8;
    IntInt table(plain_hash);
    for (int i = 0; i < 100000; ++i) {
        table.put(i, i);
        if (i >= window) {
            ASSERT_TRUE(table.remove(i - window));
        }
    }
    ASSERT_EQ(window, table.size());
    ASSERT_TRUE(table.bucket_count() <= 16 * (window + 1));
    for (int i = 100000 - window; i < 100000; ++i) {
        ASSERT_EQ(i, table.at(i));
    }
}

// ---- for_each, clear ----------------------------------------------------

TEST(test_for_each_visits_each_entry_once)
{
    StrInt table;
    std::map<std::string, int> expected;
    for (int i = 0; i < 50; ++i) {
        table.put(key_for(i), i);
        expected[key_for(i)] = i;
    }
    ASSERT_EQ(expected, entries(table));
    int calls = 0;
    StrInt().for_each([&calls](const std::string &, const int &) { ++calls; });
    ASSERT_EQ(0, calls);
}

TEST(test_clear_empties_table_and_keeps_it_usable)
{
    StrInt table;
    for (int i = 0; i < 100; ++i) {
        table.put(key_for(i), i);
    }
    table.clear();
    ASSERT_TRUE(table.empty());
    ASSERT_FALSE(table.contains(key_for(5)));
    ASSERT_TRUE(entries(table).empty());
    table.clear(); // clearing an empty table is fine
    ASSERT_TRUE(table.put(key_for(5), 55));
    ASSERT_EQ(55, table.at(key_for(5)));
    ASSERT_TRUE(load_ok(table));
}

// ---- copy and move ------------------------------------------------------

TEST(test_copy_is_deep_and_independent)
{
    StrInt a;
    a.put("x", 1);
    a.put("y", 2);
    StrInt b(a);
    ASSERT_EQ(a.size(), b.size());
    b.put("z", 3);
    b.put("x", 10);
    b.remove("y");
    ASSERT_EQ((std::map<std::string, int>{{"x", 1}, {"y", 2}}), entries(a));
    ASSERT_EQ((std::map<std::string, int>{{"x", 10}, {"z", 3}}), entries(b));
}

TEST(test_copy_keeps_the_hash_function)
{
    IntInt a(constant_hash);
    a.put(1, 1);
    a.put(2, 2);
    IntInt b(a);
    b.put(3, 3); // calls b's hash, which must be a's
    ASSERT_EQ(3, b.at(3));
    IntInt c(plain_hash);
    c = a;
    c.put(4, 4);
    ASSERT_EQ(4, c.at(4));
    ASSERT_EQ(2, a.size());
}

TEST(test_copy_of_empty_table)
{
    StrInt a;
    StrInt b(a);
    ASSERT_TRUE(b.empty());
    b.put("k", 1);
    ASSERT_TRUE(a.empty());
}

TEST(test_copy_assignment_replaces_contents)
{
    StrInt a;
    a.put("a", 1);
    StrInt b;
    b.put("p", 7);
    b.put("q", 8);
    b = a;
    ASSERT_EQ((std::map<std::string, int>{{"a", 1}}), entries(b));
    a.put("a", 2);
    ASSERT_EQ(1, b.at("a"));
}

TEST(test_self_assignment_keeps_contents)
{
    StrInt a;
    a.put("a", 1);
    a.put("b", 2);
    StrInt &alias = a;
    a = alias;
    ASSERT_EQ((std::map<std::string, int>{{"a", 1}, {"b", 2}}), entries(a));
}

TEST(test_move_transfers_entries)
{
    IntStr a;
    a.put(1, "one");
    IntStr b(std::move(a));
    ASSERT_EQ(std::string("one"), b.at(1));
    IntStr c;
    c.put(9, "nine");
    c = std::move(b);
    ASSERT_EQ(std::string("one"), c.at(1));
    ASSERT_FALSE(c.contains(9));
}

TEST(test_moved_from_table_can_be_assigned_to)
{
    StrInt a;
    a.put("a", 1);
    StrInt b(std::move(a));
    StrInt c;
    c.put("c", 3);
    a = c; // copy into the moved-from table
    ASSERT_EQ(3, a.at("c"));
    a = StrInt(); // move into it
    ASSERT_TRUE(a.empty());
    ASSERT_EQ(1, b.at("a"));
}

int main()
{
    // lifecycle
    RUN_TEST(test_new_table_is_empty);
    RUN_TEST(test_destroy_non_empty_table);
    // put, find, at, contains
    RUN_TEST(test_put_one_then_look_it_up);
    RUN_TEST(test_put_existing_key_replaces_value);
    RUN_TEST(test_keys_compare_by_value);
    RUN_TEST(test_find_gives_a_changeable_value);
    RUN_TEST(test_many_keys_and_the_load_factor);
    // remove
    RUN_TEST(test_remove_existing_and_absent);
    RUN_TEST(test_remove_then_put_again);
    RUN_TEST(test_remove_every_key);
    // collisions
    RUN_TEST(test_all_keys_colliding);
    RUN_TEST(test_put_after_removing_an_earlier_colliding_key);
    RUN_TEST(test_random_operations_match_a_map);
    RUN_TEST(test_churn_does_not_keep_growing_the_table);
    // for_each, clear
    RUN_TEST(test_for_each_visits_each_entry_once);
    RUN_TEST(test_clear_empties_table_and_keeps_it_usable);
    // copy and move
    RUN_TEST(test_copy_is_deep_and_independent);
    RUN_TEST(test_copy_keeps_the_hash_function);
    RUN_TEST(test_copy_of_empty_table);
    RUN_TEST(test_copy_assignment_replaces_contents);
    RUN_TEST(test_self_assignment_keeps_contents);
    RUN_TEST(test_move_transfers_entries);
    RUN_TEST(test_moved_from_table_can_be_assigned_to);
    return TEST_SUMMARY();
}
