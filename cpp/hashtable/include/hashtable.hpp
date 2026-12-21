// hashtable.hpp - interface of the HashTable ADT (a map from keys to
// values, stored by hashing).
//
// adt::HashTable<K, V, Hash, KeyEqual> maps distinct keys of type K to
// values of type V. Hash (std::hash<K> by default) turns a key into a
// number that picks its bucket; KeyEqual (std::equal_to<K> by default)
// decides whether two keys are the same. Keys that are equal must hash the
// same. Iteration order is unspecified.
//
// Representation: hidden. The class holds only a pointer to an Impl struct
// that src/hashtable.cpp defines (the pimpl idiom), so the representation
// can change (chaining or open addressing) without changing this header or
// any caller.
//
// Element types: the member functions are defined in src/hashtable.cpp,
// which instantiates HashTable<std::string, int>,
// HashTable<int, std::string> and HashTable<int, int, IntHash> explicitly.
// IntHash, a std::function, lets a program pick the hash at run time (the
// tests use it to force collisions). To use other types, add a line for
// them at the end of that file.
//
// Costs: "O(1)" means expected O(1) with a hash that spreads the keys
// well; when every key collides, operations on one key are O(n).
//
// Errors: at() throws std::out_of_range for a missing key. Allocation
// failure throws std::bad_alloc. Every operation that throws leaves the
// table unchanged (strong exception guarantee), unless K's or V's copy or
// move, Hash or KeyEqual throws.
//
// Ownership: the table owns copies of the keys and values put in it and
// destroys them when they are removed or replaced, when the table is
// cleared, or when it is destroyed.
#ifndef ADT_HASHTABLE_HPP
#define ADT_HASHTABLE_HPP

#include <cstddef>
#include <functional>
#include <memory>

namespace adt {

// A hash chosen at run time, e.g. HashTable<int, int, IntHash> t(
//     [](const int &key) { return static_cast<std::size_t>(key % 7); });
using IntHash = std::function<std::size_t(const int &)>;

template <typename K, typename V, typename Hash = std::hash<K>,
          typename KeyEqual = std::equal_to<K>>
class HashTable {
public:
    // Creates an empty table that uses hash and equal.
    // Post: empty(). Cost: O(1). Throws: std::bad_alloc.
    explicit HashTable(Hash hash = Hash(), KeyEqual equal = KeyEqual());

    // Destroys every key and value. Cost: O(n + bucket_count()).
    ~HashTable();

    // Deep copy: the new table holds copies of other's entries, with
    // copies of other's Hash and KeyEqual, and is independent of other.
    // Cost: O(n + bucket_count()). Throws: std::bad_alloc, or whatever a
    // copy throws.
    HashTable(const HashTable &other);

    // Replaces this table's entries (and Hash and KeyEqual) with copies of
    // other's. Post: *this equals other; other is unchanged.
    // Self-assignment is safe. Throws: as the copy constructor; on a
    // throw, *this is unchanged.
    HashTable &operator=(const HashTable &other);

    // Moves other's entries into the new table, without copying them.
    // Post: other may only be destroyed or assigned to.
    // Cost: O(1). Never throws.
    HashTable(HashTable &&other) noexcept;

    // Destroys this table's entries and takes other's.
    // Post: other may only be destroyed or assigned to. Never throws.
    HashTable &operator=(HashTable &&other) noexcept;

    // ---- changing -------------------------------------------------------

    // Maps key to value. If the table already holds key, its value is
    // replaced (the stored key stays); otherwise a new entry is added,
    // growing the table first if needed (see bucket_count()). Pass rvalues
    // (std::move) to avoid copies.
    // Returns: true if a new entry was added; false if an existing value
    // was replaced (size() unchanged).
    // Cost: O(1), amortized over growth. Throws: std::bad_alloc.
    bool put(K key, V value);

    // Removes key and its value, if the table holds key.
    // Returns: true if an entry was removed; false (table unchanged)
    // otherwise. Cost: O(1). Never throws, unless Hash or KeyEqual throws.
    bool remove(const K &key);

    // Destroys every entry. Post: empty(). The table stays usable.
    // Cost: O(n + bucket_count()). Never throws.
    void clear();

    // ---- looking up -----------------------------------------------------

    // A pointer to the value mapped to key, or nullptr if there is none.
    // The value may be changed through the non-const version. The pointer
    // stays valid until that entry is removed, the table next grows or is
    // rebuilt (any put that adds an entry may do so), or the table is
    // cleared or destroyed. Cost: O(1).
    V *find(const K &key);
    const V *find(const K &key) const;

    // The value mapped to key.
    // Pre: contains(key), otherwise throws std::out_of_range. Cost: O(1).
    const V &at(const K &key) const;

    // True if the table holds key. Cost: O(1).
    bool contains(const K &key) const;

    // Calls visit(key, value) once for each entry, in an unspecified
    // order. visit must not change the table. Cost: O(n + bucket_count()).
    void for_each(
        const std::function<void(const K &, const V &)> &visit) const;

    // ---- size -----------------------------------------------------------

    // Number of entries. Cost: O(1). Never throws.
    std::size_t size() const;

    // True if the table holds no entries. Cost: O(1). Never throws.
    bool empty() const;

    // Number of buckets (chains or slots) the table has now.
    // Guarantees, checked by the tests:
    //   - load factor: size() <= 0.75 * bucket_count() at all times, so a
    //     table with entries always has buckets;
    //   - no runaway growth: bucket_count() is at most 16 times the
    //     largest size() the table has had, however many entries were
    //     put and removed (an open-addressing table must reuse or clear
    //     the slots of removed entries).
    // Cost: O(1). Never throws.
    std::size_t bucket_count() const;

private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};

} // namespace adt

#endif // ADT_HASHTABLE_HPP
