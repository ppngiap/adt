// heap.hpp - interface of the Heap ADT (binary heap).
//
// adt::Heap<T, Compare> is a priority queue that exposes heap operations
// beyond push and pop. Compare is an ordinary order (std::less<T> by
// default: a orders before b when cmp(a, b)). The HeapKind given to the
// constructor picks which end is on top:
//   HeapKind::Min  the value that orders first is on top (smallest first);
//   HeapKind::Max  the value that orders last is on top (largest first).
// So the same comparator serves both kinds. Equivalent values (neither
// orders before the other) may come out in any order.
//
// Beyond push, pop and top it offers:
//   replace   pop then push, in one sift;
//   pushpop   push then pop, in one sift (or none);
//   merge     move every value of another heap of the same kind in O(n+m);
//   heap_sort sort a vector in place with the heap algorithm.
//
// Representation: hidden. The class holds only a pointer to an Impl struct
// that src/heap.cpp defines (the pimpl idiom), so the representation can
// change without changing this header or any caller.
//
// Element types: the member functions are defined in src/heap.cpp, which
// instantiates Heap<int>, Heap<std::string> and Heap<int, IntOrder>, and
// heap_sort for vectors of int (with std::less and std::greater) and of
// std::string, explicitly. To use another type, add a line for it at the
// end of that file.
//
// Errors: pop(), top() and replace() throw std::out_of_range on an empty
// heap. An invalid HeapKind, or a bad merge, throws std::invalid_argument.
// Allocation failure throws std::bad_alloc. Every operation that throws
// leaves the heap (and, for merge, both heaps) unchanged (strong exception
// guarantee), unless T's own copy or move, or Compare, throws.
//
// Ownership: the heap owns copies of the values put in it and destroys
// them when they are popped or cleared, or when the heap is destroyed.
#ifndef ADT_HEAP_HPP
#define ADT_HEAP_HPP

#include <cstddef>
#include <functional>
#include <memory>
#include <vector>

namespace adt {

enum class HeapKind { Min, Max };

// An order chosen at run time, e.g.
//     Heap<int, IntOrder> by_last_digit(HeapKind::Min,
//         [](const int &a, const int &b) { return a % 10 < b % 10; });
using IntOrder = std::function<bool(const int &, const int &)>;

template <typename T, typename Compare = std::less<T>>
class Heap {
public:
    // Creates an empty heap of the given kind that orders values with cmp.
    // Pre: kind is HeapKind::Min or HeapKind::Max, otherwise throws
    // std::invalid_argument. Post: empty(). Cost: O(1).
    // Throws: std::invalid_argument, std::bad_alloc.
    explicit Heap(HeapKind kind = HeapKind::Min, Compare cmp = Compare());

    // Creates a heap holding items (taken by value: pass std::move(v) to
    // hand over a vector without copying it).
    // Pre: as above. Post: size() == items.size(). Cost: O(n), by building
    // the heap bottom-up (heapify), not by n pushes.
    // Throws: std::invalid_argument, std::bad_alloc.
    Heap(HeapKind kind, std::vector<T> items, Compare cmp = Compare());

    // Destroys every value. Cost: O(n).
    ~Heap();

    // Deep copy: the new heap holds copies of other's values, with other's
    // kind and a copy of its comparator, and is independent of other.
    // Cost: O(n). Throws: std::bad_alloc, or whatever T's copy throws.
    Heap(const Heap &other);

    // Replaces this heap's values, kind and comparator with copies of
    // other's. Post: *this equals other; other is unchanged.
    // Self-assignment is safe. Cost: O(n + m). Throws: as the copy
    // constructor; on a throw, *this is unchanged.
    Heap &operator=(const Heap &other);

    // Moves other's values into the new heap, without copying them.
    // Post: other may only be destroyed or assigned to.
    // Cost: O(1). Never throws.
    Heap(Heap &&other) noexcept;

    // Destroys this heap's values and takes other's.
    // Post: other may only be destroyed or assigned to. Never throws.
    Heap &operator=(Heap &&other) noexcept;

    // The kind given to the constructor. Cost: O(1). Never throws.
    HeapKind kind() const;

    // ---- the usual priority queue operations ----------------------------

    // Adds value. Pass an rvalue (std::move) to avoid a copy.
    // Post: size() grew by one. Cost: O(log n) (amortized, if the array
    // grows). Throws: std::bad_alloc.
    void push(T value);

    // Removes the top value and returns it.
    // Pre: !empty(), otherwise throws std::out_of_range.
    // Post: size() shrank by one. Cost: O(log n).
    T pop();

    // The top value, without removing it. The reference stays valid until
    // the heap is next changed.
    // Pre: !empty(), otherwise throws std::out_of_range. Cost: O(1).
    const T &top() const;

    // ---- heap-only operations -------------------------------------------

    // Removes the top value and adds value, then returns the old top. It
    // returns the old top even if value would be on top: unlike pushpop,
    // value always stays in the heap.
    // Pre: !empty(), otherwise throws std::out_of_range (and value is not
    // added). Post: size() unchanged. Cost: O(log n), one sift down.
    T replace(T value);

    // Adds value and then removes the top, returning it. If the heap is
    // empty, or value would itself be on top, value comes straight back
    // and the heap is not changed. On a tie with the top, either may come
    // out. Never fails on an empty heap.
    // Post: size() unchanged. Cost: O(log n), at most one sift down.
    T pushpop(T value);

    // Moves every value of other into this heap.
    // Pre: other is a different heap of the same kind(), otherwise throws
    // std::invalid_argument (both heaps unchanged). other's values are
    // ordered with this heap's comparator from then on.
    // Post: size() grew by other's old size; other is empty and stays
    // usable. Cost: O(n + m): append, then heapify (not m pushes).
    // Throws: std::invalid_argument, std::bad_alloc.
    void merge(Heap &other);

    // ---- size -----------------------------------------------------------

    // Number of values. Cost: O(1). Never throws.
    std::size_t size() const;

    // True if the heap holds no values. Cost: O(1). Never throws.
    bool empty() const;

    // Destroys every value. Post: empty(). The heap stays usable, and
    // keeps its kind. Cost: O(n). Never throws.
    void clear();

private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};

// Sorts items in place into ascending order by cmp (so std::greater<T>
// sorts descending), with the heap sort algorithm: heapify the vector as a
// Max heap, then repeatedly swap the top to the end of the unsorted part
// and sift down. Not stable: equivalent values may change their order.
// Never allocates. Cost: O(n log n). Never throws, unless T's move or
// Compare throws.
template <typename T, typename Compare = std::less<T>>
void heap_sort(std::vector<T> &items, Compare cmp = Compare());

} // namespace adt

#endif // ADT_HEAP_HPP
