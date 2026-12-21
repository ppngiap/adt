// hashtable.cpp - implementation of the HashTable ADT. STUB: write the
// bodies.
//
// Every operation below throws std::logic_error("not implemented"), so the
// tests build and then fail. Replace each body until `make test` passes.
//
// Suggested representations (pick one; the tests do not care which):
//   - separate chaining: an array of buckets, each a singly linked list of
//     { K key; V value; Node *next; } nodes;
//   - open addressing with linear probing: an array of slots, each empty,
//     full, or a tombstone left by a removed entry. A lookup probes past
//     tombstones; a put may reuse one, but must first check the rest of
//     the probe sequence for the key. Count the tombstones, and rebuild
//     the table when entries + tombstones pass the load limit, or it fills
//     up with tombstones and never grows (bucket_count() would still be
//     small, but every put would probe the whole table).
// Either way: keep Hash and KeyEqual in Impl, pick a bucket with
// hash(key) % bucket_count, and grow (double the buckets, then reinsert
// every entry) before a new entry would push size() above 0.75 *
// bucket_count(). Build the table yourself. Don't wrap
// std::unordered_map or std::map.
//
// Tips:
//   - put must find out whether the key is already there before adding;
//     only an added entry can make the table grow.
//   - Copy assignment can use copy-and-swap: copy other, then swap impl_
//     with the copy's. That gives the strong guarantee, makes
//     self-assignment safe, and works when *this was moved from (impl_ is
//     then null).
//   - The move operations are already done: `= default` moves impl_.
#include "hashtable.hpp"

#include <stdexcept>
#include <string>
#include <utility>

namespace adt {

namespace {

[[noreturn]] void not_implemented()
{
    throw std::logic_error("not implemented");
}

} // namespace

template <typename K, typename V, typename Hash, typename KeyEqual>
struct HashTable<K, V, Hash, KeyEqual>::Impl {
    // Your representation goes here (including Hash and KeyEqual).
};

template <typename K, typename V, typename Hash, typename KeyEqual>
HashTable<K, V, Hash, KeyEqual>::HashTable(Hash hash, KeyEqual equal)
    : impl_(std::make_unique<Impl>())
{
    (void)hash;  // keep it in Impl
    (void)equal; // keep it in Impl
}

template <typename K, typename V, typename Hash, typename KeyEqual>
HashTable<K, V, Hash, KeyEqual>::~HashTable() = default;

template <typename K, typename V, typename Hash, typename KeyEqual>
HashTable<K, V, Hash, KeyEqual>::HashTable(const HashTable &other)
    : impl_(std::make_unique<Impl>())
{
    (void)other;
    not_implemented();
}

template <typename K, typename V, typename Hash, typename KeyEqual>
HashTable<K, V, Hash, KeyEqual> &
HashTable<K, V, Hash, KeyEqual>::operator=(const HashTable &other)
{
    (void)other;
    not_implemented();
}

template <typename K, typename V, typename Hash, typename KeyEqual>
HashTable<K, V, Hash, KeyEqual>::HashTable(HashTable &&other) noexcept =
    default;

template <typename K, typename V, typename Hash, typename KeyEqual>
HashTable<K, V, Hash, KeyEqual> &
HashTable<K, V, Hash, KeyEqual>::operator=(HashTable &&other) noexcept =
    default;

template <typename K, typename V, typename Hash, typename KeyEqual>
bool HashTable<K, V, Hash, KeyEqual>::put(K key, V value)
{
    (void)key;
    (void)value;
    not_implemented();
}

template <typename K, typename V, typename Hash, typename KeyEqual>
bool HashTable<K, V, Hash, KeyEqual>::remove(const K &key)
{
    (void)key;
    not_implemented();
}

template <typename K, typename V, typename Hash, typename KeyEqual>
void HashTable<K, V, Hash, KeyEqual>::clear()
{
    not_implemented();
}

template <typename K, typename V, typename Hash, typename KeyEqual>
V *HashTable<K, V, Hash, KeyEqual>::find(const K &key)
{
    (void)key;
    not_implemented();
}

template <typename K, typename V, typename Hash, typename KeyEqual>
const V *HashTable<K, V, Hash, KeyEqual>::find(const K &key) const
{
    (void)key;
    not_implemented();
}

template <typename K, typename V, typename Hash, typename KeyEqual>
const V &HashTable<K, V, Hash, KeyEqual>::at(const K &key) const
{
    (void)key;
    not_implemented();
}

template <typename K, typename V, typename Hash, typename KeyEqual>
bool HashTable<K, V, Hash, KeyEqual>::contains(const K &key) const
{
    (void)key;
    not_implemented();
}

template <typename K, typename V, typename Hash, typename KeyEqual>
void HashTable<K, V, Hash, KeyEqual>::for_each(
    const std::function<void(const K &, const V &)> &visit) const
{
    (void)visit;
    not_implemented();
}

template <typename K, typename V, typename Hash, typename KeyEqual>
std::size_t HashTable<K, V, Hash, KeyEqual>::size() const
{
    not_implemented();
}

template <typename K, typename V, typename Hash, typename KeyEqual>
bool HashTable<K, V, Hash, KeyEqual>::empty() const
{
    not_implemented();
}

template <typename K, typename V, typename Hash, typename KeyEqual>
std::size_t HashTable<K, V, Hash, KeyEqual>::bucket_count() const
{
    not_implemented();
}

// The key and value types the tests use. Add a line for each pair you need.
template class HashTable<std::string, int>;
template class HashTable<int, std::string>;
template class HashTable<int, int, IntHash>;

} // namespace adt
