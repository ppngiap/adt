// queue.cpp - implementation of the Queue ADT. STUB: write the bodies.
//
// Every operation below throws std::logic_error("not implemented"), so the
// tests build and then fail. Replace each body until `make test` passes.
//
// Suggested representations (pick one; the tests do not care which):
//   - a singly linked list with head and tail pointers: enqueue at the
//     tail, dequeue at the head, both O(1);
//   - a ring buffer (T *data, head, size, capacity): the element at
//     position i is data[(head + i) % capacity]. When it is full, allocate
//     a bigger array and copy the elements across *in queue order*, so the
//     ones that had wrapped around to the start come after the others.
// Build the structure yourself. Don't wrap std::queue, std::deque or
// std::list, which already are this ADT. Whether std::vector may serve as
// the raw array is up to your instructor.
//
// Tips:
//   - Impl holds the representation. Queue only owns a unique_ptr to it.
//   - Copy assignment can use copy-and-swap: make a copy of other, then
//     swap impl_ with the copy's. That gives the strong guarantee, makes
//     self-assignment safe, and works when *this was moved from (impl_ is
//     then null).
//   - The move operations are already done: `= default` moves impl_.
#include "queue.hpp"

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

template <typename T>
struct Queue<T>::Impl {
    // Your representation goes here.
};

template <typename T>
Queue<T>::Queue() : impl_(std::make_unique<Impl>())
{
}

template <typename T>
Queue<T>::~Queue() = default;

template <typename T>
Queue<T>::Queue(const Queue &other) : impl_(std::make_unique<Impl>())
{
    (void)other;
    not_implemented();
}

template <typename T>
Queue<T> &Queue<T>::operator=(const Queue &other)
{
    (void)other;
    not_implemented();
}

template <typename T>
Queue<T>::Queue(Queue &&other) noexcept = default;

template <typename T>
Queue<T> &Queue<T>::operator=(Queue &&other) noexcept = default;

template <typename T>
void Queue<T>::enqueue(T value)
{
    (void)value;
    not_implemented();
}

template <typename T>
T Queue<T>::dequeue()
{
    not_implemented();
}

template <typename T>
const T &Queue<T>::front() const
{
    not_implemented();
}

template <typename T>
std::size_t Queue<T>::size() const
{
    not_implemented();
}

template <typename T>
bool Queue<T>::empty() const
{
    not_implemented();
}

template <typename T>
void Queue<T>::clear()
{
    not_implemented();
}

// The element types the tests use. Add a line for each type you need.
template class Queue<int>;
template class Queue<std::string>;

} // namespace adt
