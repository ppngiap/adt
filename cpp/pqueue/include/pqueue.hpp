// pqueue.hpp - interface of the PQueue ADT (priority queue).
//
// adt::PQueue<T, Compare> holds values of type T and always hands out the
// one that orders *first* by Compare: with the default std::less<T>, the
// smallest value comes out first. (This is the opposite of
// std::priority_queue, whose top is the largest under std::less.) Pass
// std::greater<T> to get the largest first. Values that are equivalent
// (neither orders before the other) may come out in any order.
//
// Representation: hidden. The class holds only a pointer to an Impl struct
// that src/pqueue.cpp defines (the pimpl idiom), so the representation can
// change without changing this header or any caller.
//
// Element types: the member functions are defined in src/pqueue.cpp,
// which instantiates PQueue<int>, PQueue<std::string>,
// PQueue<int, std::greater<int>> and PQueue<int, IntOrder> explicitly.
// IntOrder, a std::function, lets a program pick the order at run time.
// To use another type, add a line for it at the end of that file.
//
// Errors: pop() and top() throw std::out_of_range on an empty queue.
// Allocation failure throws std::bad_alloc. Every operation that throws
// leaves the queue unchanged (strong exception guarantee), unless T's own
// copy or move, or Compare, throws.
//
// Ownership: the queue owns copies of the values pushed and destroys them
// when they are popped or cleared, or when the queue is destroyed.
#ifndef ADT_PQUEUE_HPP
#define ADT_PQUEUE_HPP

#include <cstddef>
#include <functional>
#include <memory>
#include <vector>

namespace adt {

// An order chosen at run time, e.g. PQueue<int, IntOrder> by_last_digit(
//     [](const int &a, const int &b) { return a % 10 < b % 10; });
using IntOrder = std::function<bool(const int &, const int &)>;

template <typename T, typename Compare = std::less<T>>
class PQueue {
public:
    // Creates an empty queue that orders values with cmp.
    // Post: empty(). Cost: O(1). Throws: std::bad_alloc.
    explicit PQueue(Compare cmp = Compare());

    // Creates a queue holding items (taken by value: pass std::move(v) to
    // hand over a vector without copying it).
    // Post: size() == items.size(). Cost: O(n), by building the heap
    // bottom-up, not by n pushes. Throws: std::bad_alloc.
    explicit PQueue(std::vector<T> items, Compare cmp = Compare());

    // Destroys every element. Cost: O(n).
    ~PQueue();

    // Deep copy: the new queue holds copies of other's values, with a copy
    // of other's comparator, and is independent of other.
    // Cost: O(n). Throws: std::bad_alloc, or whatever T's copy throws.
    PQueue(const PQueue &other);

    // Replaces this queue's values (and comparator) with copies of other's.
    // Post: *this equals other; other is unchanged. Self-assignment is
    // safe. Cost: O(n + m). Throws: as the copy constructor; on a throw,
    // *this is unchanged.
    PQueue &operator=(const PQueue &other);

    // Moves other's values into the new queue, without copying them.
    // Post: other may only be destroyed or assigned to.
    // Cost: O(1). Never throws.
    PQueue(PQueue &&other) noexcept;

    // Destroys this queue's values and takes other's.
    // Post: other may only be destroyed or assigned to. Never throws.
    PQueue &operator=(PQueue &&other) noexcept;

    // Adds value. Pass an rvalue (std::move) to avoid a copy.
    // Post: size() grew by one. Cost: O(log n) (amortized, if the array
    // grows). Throws: std::bad_alloc.
    void push(T value);

    // Removes the value that orders first and returns it.
    // Pre: !empty(), otherwise throws std::out_of_range.
    // Post: size() shrank by one. Cost: O(log n).
    T pop();

    // The value that orders first, without removing it. The reference
    // stays valid until the queue is next changed.
    // Pre: !empty(), otherwise throws std::out_of_range. Cost: O(1).
    const T &top() const;

    // Number of values. Cost: O(1). Never throws.
    std::size_t size() const;

    // True if the queue holds no values. Cost: O(1). Never throws.
    bool empty() const;

    // Destroys every value. Post: empty(). The queue stays usable.
    // Cost: O(n). Never throws.
    void clear();

private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};

} // namespace adt

#endif // ADT_PQUEUE_HPP
