// queue.hpp - interface of the Queue ADT (first in, first out).
//
// adt::Queue<T> holds values of type T in arrival order: enqueue adds a
// value at the back, dequeue removes and returns the one at the front.
//
// Representation: hidden. The class holds only a pointer to an Impl struct
// that src/queue.cpp defines (the pimpl idiom), so the representation can
// change without changing this header or any caller.
//
// Element types: the member functions are defined in src/queue.cpp, which
// instantiates Queue<int> and Queue<std::string> explicitly. To use another
// element type, add a line for it at the end of that file.
//
// Errors: operations that need an element (dequeue, front) throw
// std::out_of_range on an empty queue. Allocation failure throws
// std::bad_alloc. Every operation that throws leaves the queue unchanged
// (strong exception guarantee), unless T's own copy or move throws.
//
// Ownership: the queue owns copies of the values enqueued and destroys
// them when they are dequeued or cleared, or when the queue is destroyed.
#ifndef ADT_QUEUE_HPP
#define ADT_QUEUE_HPP

#include <cstddef>
#include <memory>

namespace adt {

template <typename T>
class Queue {
public:
    // Creates an empty queue.
    // Post: empty(). Cost: O(1). Throws: std::bad_alloc.
    Queue();

    // Destroys every element. Cost: O(n).
    ~Queue();

    // Deep copy: the new queue holds copies of other's elements, in the
    // same order, and is independent of other.
    // Cost: O(n). Throws: std::bad_alloc, or whatever T's copy throws.
    Queue(const Queue &other);

    // Replaces this queue's elements with copies of other's.
    // Post: *this equals other; other is unchanged. Self-assignment is safe.
    // Cost: O(n + m). Throws: as the copy constructor; on a throw, *this is
    // unchanged.
    Queue &operator=(const Queue &other);

    // Moves other's elements into the new queue, without copying them.
    // Post: other may only be destroyed or assigned to.
    // Cost: O(1). Never throws.
    Queue(Queue &&other) noexcept;

    // Destroys this queue's elements and takes other's.
    // Post: other may only be destroyed or assigned to.
    // Cost: O(n) for the elements destroyed. Never throws.
    Queue &operator=(Queue &&other) noexcept;

    // Adds value at the back. Pass an rvalue (std::move) to avoid a copy.
    // Post: size() grew by one; the elements already queued keep their
    // order and come out before value.
    // Cost: O(1) (amortized O(1) if backed by a growing ring buffer).
    // Throws: std::bad_alloc.
    void enqueue(T value);

    // Removes the front element (the oldest) and returns it.
    // Pre: !empty(), otherwise throws std::out_of_range.
    // Post: size() shrank by one. Cost: O(1).
    T dequeue();

    // Returns the front element without removing it. The reference stays
    // valid until the queue is next changed.
    // Pre: !empty(), otherwise throws std::out_of_range. Cost: O(1).
    const T &front() const;

    // Number of elements. Cost: O(1). Never throws.
    std::size_t size() const;

    // True if the queue holds no elements. Cost: O(1). Never throws.
    bool empty() const;

    // Destroys every element. Post: empty(). The queue stays usable.
    // Cost: O(n). Never throws.
    void clear();

private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};

} // namespace adt

#endif // ADT_QUEUE_HPP
