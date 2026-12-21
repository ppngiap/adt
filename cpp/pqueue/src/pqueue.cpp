// pqueue.cpp - implementation of the PQueue ADT. STUB: write the bodies.
//
// Every operation below throws std::logic_error("not implemented"), so the
// tests build and then fail. Replace each body until `make test` passes.
//
// Suggested representation: a binary heap stored in an array.
//   T *data (or a vector you only use as storage), size, capacity
//   Compare cmp
// The children of index i are 2i+1 and 2i+2; its parent is (i-1)/2. The
// heap property: no child orders before its parent, so data[0] is the top.
//   - push: append, then sift up (swap with the parent while the new
//     value orders before it).
//   - pop: take data[0], move the last value into index 0, shrink, then
//     sift down (swap with the child that orders first, while that child
//     orders before the value).
//   - build from a vector in O(n): sift down every index from n/2 - 1 down
//     to 0.
// Build it yourself. Don't wrap std::priority_queue, and don't use
// std::make_heap, std::push_heap or std::pop_heap.
//
// Tips:
//   - Use only cmp to compare: a orders before b when cmp(a, b).
//   - Copy assignment can use copy-and-swap: copy other, then swap impl_
//     with the copy's. That gives the strong guarantee, makes
//     self-assignment safe, and works when *this was moved from (impl_ is
//     then null).
//   - The move operations are already done: `= default` moves impl_.
#include "pqueue.hpp"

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

template <typename T, typename Compare>
struct PQueue<T, Compare>::Impl {
    // Your representation goes here (including the comparator).
};

template <typename T, typename Compare>
PQueue<T, Compare>::PQueue(Compare cmp) : impl_(std::make_unique<Impl>())
{
    (void)cmp; // keep it in Impl
}

template <typename T, typename Compare>
PQueue<T, Compare>::PQueue(std::vector<T> items, Compare cmp)
    : impl_(std::make_unique<Impl>())
{
    (void)items;
    (void)cmp;
    not_implemented();
}

template <typename T, typename Compare>
PQueue<T, Compare>::~PQueue() = default;

template <typename T, typename Compare>
PQueue<T, Compare>::PQueue(const PQueue &other)
    : impl_(std::make_unique<Impl>())
{
    (void)other;
    not_implemented();
}

template <typename T, typename Compare>
PQueue<T, Compare> &PQueue<T, Compare>::operator=(const PQueue &other)
{
    (void)other;
    not_implemented();
}

template <typename T, typename Compare>
PQueue<T, Compare>::PQueue(PQueue &&other) noexcept = default;

template <typename T, typename Compare>
PQueue<T, Compare> &
PQueue<T, Compare>::operator=(PQueue &&other) noexcept = default;

template <typename T, typename Compare>
void PQueue<T, Compare>::push(T value)
{
    (void)value;
    not_implemented();
}

template <typename T, typename Compare>
T PQueue<T, Compare>::pop()
{
    not_implemented();
}

template <typename T, typename Compare>
const T &PQueue<T, Compare>::top() const
{
    not_implemented();
}

template <typename T, typename Compare>
std::size_t PQueue<T, Compare>::size() const
{
    not_implemented();
}

template <typename T, typename Compare>
bool PQueue<T, Compare>::empty() const
{
    not_implemented();
}

template <typename T, typename Compare>
void PQueue<T, Compare>::clear()
{
    not_implemented();
}

// The element types the tests use. Add a line for each type you need.
template class PQueue<int>;
template class PQueue<std::string>;
template class PQueue<int, std::greater<int>>;
template class PQueue<int, IntOrder>;

} // namespace adt
