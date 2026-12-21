// dlist.hpp - interface of the DList ADT (doubly linked list).
//
// adt::DList<T> is a sequence of values of type T, indexed 0 .. size()-1
// from front to back. Each node links to the next and the previous one, so
// both ends are cheap to change, the list can be walked in either
// direction, and a position is reached from whichever end is nearer.
//
// Representation: hidden. The class holds only a pointer to an Impl struct
// that src/dlist.cpp defines (the pimpl idiom), so the representation can
// change without changing this header or any caller.
//
// Element types: the member functions are defined in src/dlist.cpp, which
// instantiates DList<int> and DList<std::string> explicitly. To use another
// element type, add a line for it at the end of that file. find() needs
// T to have operator==.
//
// Errors: an operation on an empty list that needs an element, or an index
// out of range, throws std::out_of_range. Allocation failure throws
// std::bad_alloc. Every operation that throws leaves the list unchanged
// (strong exception guarantee), unless T's own copy or move throws.
//
// Ownership: the list owns copies of the values put in it and destroys
// them when they are removed or cleared, or when the list is destroyed.
#ifndef ADT_DLIST_HPP
#define ADT_DLIST_HPP

#include <cstddef>
#include <functional>
#include <memory>
#include <optional>

namespace adt {

template <typename T>
class DList {
public:
    // Creates an empty list.
    // Post: empty(). Cost: O(1). Throws: std::bad_alloc.
    DList();

    // Destroys every element. Cost: O(n).
    ~DList();

    // Deep copy: the new list holds copies of other's elements, in the
    // same order, and is independent of other.
    // Cost: O(n). Throws: std::bad_alloc, or whatever T's copy throws.
    DList(const DList &other);

    // Replaces this list's elements with copies of other's.
    // Post: *this equals other; other is unchanged. Self-assignment is safe.
    // Cost: O(n + m). Throws: as the copy constructor; on a throw, *this is
    // unchanged.
    DList &operator=(const DList &other);

    // Moves other's elements into the new list, without copying them.
    // Post: other may only be destroyed or assigned to.
    // Cost: O(1). Never throws.
    DList(DList &&other) noexcept;

    // Destroys this list's elements and takes other's.
    // Post: other may only be destroyed or assigned to.
    // Cost: O(n) for the elements destroyed. Never throws.
    DList &operator=(DList &&other) noexcept;

    // ---- adding ---------------------------------------------------------
    // Each takes value by value: pass an rvalue (std::move) to avoid a copy.

    // Inserts value at the front (index 0).
    // Post: size() grew by one; front() == value. Cost: O(1).
    // Throws: std::bad_alloc.
    void push_front(T value);

    // Appends value at the back (index size()).
    // Post: size() grew by one; back() == value. Cost: O(1).
    // Throws: std::bad_alloc.
    void push_back(T value);

    // Inserts value so that it ends up at position index; the elements
    // from index on move one place back. index == size() appends.
    // Pre: index <= size(), otherwise throws std::out_of_range.
    // Post: size() grew by one; get(index) == value.
    // Cost: O(min(index, size() - index)).
    // Throws: std::out_of_range, std::bad_alloc.
    void insert(std::size_t index, T value);

    // ---- removing -------------------------------------------------------

    // Removes the front element and returns it.
    // Pre: !empty(), otherwise throws std::out_of_range.
    // Post: size() shrank by one. Cost: O(1).
    T pop_front();

    // Removes the back element and returns it.
    // Pre: !empty(), otherwise throws std::out_of_range.
    // Post: size() shrank by one. Cost: O(1).
    T pop_back();

    // Removes the element at index and returns it; the elements after it
    // move one place forward.
    // Pre: index < size(), otherwise throws std::out_of_range.
    // Post: size() shrank by one. Cost: O(min(index, size() - index)).
    T remove(std::size_t index);

    // Destroys every element. Post: empty(). The list stays usable.
    // Cost: O(n). Never throws.
    void clear();

    // ---- reading and changing elements ----------------------------------
    // A returned reference stays valid until that element is removed or
    // set, or the list is cleared or destroyed.

    // The element at index 0.
    // Pre: !empty(), otherwise throws std::out_of_range. Cost: O(1).
    const T &front() const;

    // The element at index size()-1.
    // Pre: !empty(), otherwise throws std::out_of_range. Cost: O(1).
    const T &back() const;

    // The element at index.
    // Pre: index < size(), otherwise throws std::out_of_range.
    // Cost: O(min(index, size() - index)).
    const T &get(std::size_t index) const;

    // Replaces the element at index with value.
    // Pre: index < size(), otherwise throws std::out_of_range.
    // Post: get(index) == value; size() unchanged.
    // Cost: O(min(index, size() - index)).
    void set(std::size_t index, T value);

    // The index of the first element equal to value (by operator==), or
    // std::nullopt if there is none. Cost: O(n). Never throws, unless T's
    // operator== throws.
    std::optional<std::size_t> find(const T &value) const;

    // Calls visit(element) for each element, front to back. visit must not
    // change the list. Cost: O(n) calls.
    void for_each(const std::function<void(const T &)> &visit) const;

    // Calls visit(element) for each element, back to front. visit must not
    // change the list. Cost: O(n) calls.
    void for_each_reverse(const std::function<void(const T &)> &visit) const;

    // Reverses the order of the elements in place, by swapping each node's
    // links (no element is copied or moved).
    // Post: the old front is the back and vice versa. Cost: O(n).
    // Never throws.
    void reverse();

    // ---- size -----------------------------------------------------------

    // Number of elements. Cost: O(1). Never throws.
    std::size_t size() const;

    // True if the list holds no elements. Cost: O(1). Never throws.
    bool empty() const;

private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};

} // namespace adt

#endif // ADT_DLIST_HPP
