// heap.cpp - implementation of the Heap ADT. STUB: write the bodies.
//
// Every operation below throws std::logic_error("not implemented"), so the
// tests build and then fail. Replace each body until `make test` passes.
//
// Suggested representation: a binary heap stored in an array.
//   T *data (or a vector you only use as storage), size, capacity
//   HeapKind kind
//   Compare cmp
// The children of index i are 2i+1 and 2i+2; its parent is (i-1)/2.
//
// Suggested structure: one private helper decides which of two values
// belongs higher up,
//   above(a, b) = kind == Min ? cmp(a, b) : cmp(b, a)
// and sift_up, sift_down and heapify are written once, as helpers in an
// unnamed namespace that work on a plain array (T *a, size_t n) with such
// an `above` function. The Heap members call them on the heap's array,
// and heap_sort calls the same helpers on the caller's vector, with the
// Max order: one algorithm serves both.
//   - push: append, sift up.
//   - pop: take a[0], move the last value into index 0, shrink, sift down.
//   - heapify in O(n): sift down every index from n/2 - 1 down to 0.
//   - replace: remember a[0], put value at index 0, sift down.
//   - pushpop: if empty, or value belongs above a[0] (above(value, a[0])),
//     return value; otherwise swap value with a[0], sift down, return it.
//   - merge: append other's values (move them), heapify the whole array,
//     then clear other.
//   - heap_sort: heapify as a Max heap, then for end = n-1 down to 1: swap
//     a[0] with a[end], and sift a[0] down within a[0 .. end-1].
// Build it yourself. Don't wrap std::priority_queue, and don't use
// std::make_heap, std::push_heap, std::pop_heap, std::sort_heap or
// std::sort.
//
// Tips:
//   - Check the kind in the constructors: an enum class can still hold a
//     value that is neither enumerator (static_cast<HeapKind>(7)).
//   - Copy assignment can use copy-and-swap: copy other, then swap impl_
//     with the copy's. That gives the strong guarantee, makes
//     self-assignment safe, and works when *this was moved from (impl_ is
//     then null).
//   - The move operations are already done: `= default` moves impl_.
#include "heap.hpp"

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
struct Heap<T, Compare>::Impl {
    // Your representation goes here (including the kind and comparator).
};

template <typename T, typename Compare>
Heap<T, Compare>::Heap(HeapKind kind, Compare cmp)
    : impl_(std::make_unique<Impl>())
{
    (void)kind; // check it, keep it in Impl
    (void)cmp;  // keep it in Impl
    not_implemented();
}

template <typename T, typename Compare>
Heap<T, Compare>::Heap(HeapKind kind, std::vector<T> items, Compare cmp)
    : impl_(std::make_unique<Impl>())
{
    (void)kind;
    (void)items;
    (void)cmp;
    not_implemented();
}

template <typename T, typename Compare>
Heap<T, Compare>::~Heap() = default;

template <typename T, typename Compare>
Heap<T, Compare>::Heap(const Heap &other) : impl_(std::make_unique<Impl>())
{
    (void)other;
    not_implemented();
}

template <typename T, typename Compare>
Heap<T, Compare> &Heap<T, Compare>::operator=(const Heap &other)
{
    (void)other;
    not_implemented();
}

template <typename T, typename Compare>
Heap<T, Compare>::Heap(Heap &&other) noexcept = default;

template <typename T, typename Compare>
Heap<T, Compare> &Heap<T, Compare>::operator=(Heap &&other) noexcept = default;

template <typename T, typename Compare>
HeapKind Heap<T, Compare>::kind() const
{
    not_implemented();
}

template <typename T, typename Compare>
void Heap<T, Compare>::push(T value)
{
    (void)value;
    not_implemented();
}

template <typename T, typename Compare>
T Heap<T, Compare>::pop()
{
    not_implemented();
}

template <typename T, typename Compare>
const T &Heap<T, Compare>::top() const
{
    not_implemented();
}

template <typename T, typename Compare>
T Heap<T, Compare>::replace(T value)
{
    (void)value;
    not_implemented();
}

template <typename T, typename Compare>
T Heap<T, Compare>::pushpop(T value)
{
    (void)value;
    not_implemented();
}

template <typename T, typename Compare>
void Heap<T, Compare>::merge(Heap &other)
{
    (void)other;
    not_implemented();
}

template <typename T, typename Compare>
std::size_t Heap<T, Compare>::size() const
{
    not_implemented();
}

template <typename T, typename Compare>
bool Heap<T, Compare>::empty() const
{
    not_implemented();
}

template <typename T, typename Compare>
void Heap<T, Compare>::clear()
{
    not_implemented();
}

template <typename T, typename Compare>
void heap_sort(std::vector<T> &items, Compare cmp)
{
    (void)items;
    (void)cmp;
    not_implemented();
}

// The element types the tests use. Add lines for each type you need.
template class Heap<int>;
template class Heap<std::string>;
template class Heap<int, IntOrder>;
template void heap_sort<int, std::less<int>>(std::vector<int> &,
                                             std::less<int>);
template void heap_sort<int, std::greater<int>>(std::vector<int> &,
                                                std::greater<int>);
template void heap_sort<std::string, std::less<std::string>>(
    std::vector<std::string> &, std::less<std::string>);

} // namespace adt
