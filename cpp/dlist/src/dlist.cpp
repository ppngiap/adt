// dlist.cpp - implementation of the DList ADT. STUB: write the bodies.
//
// Every operation below throws std::logic_error("not implemented"), so the
// tests build and then fail. Replace each body until `make test` passes.
//
// Suggested representation:
//   struct Node { T value; Node *prev; Node *next; };
//   Node *head;     first node, or nullptr when empty
//   Node *tail;     last node
//   size_t size;
// or a circular list around one sentinel node, which removes most of the
// nullptr special cases (the sentinel needs no value: give the nodes a base
// struct with just the links). Build the structure yourself. Don't wrap
// std::list or std::deque.
//
// Tips:
//   - Keep the invariants in one place and check them after every change:
//     head == nullptr exactly when size == 0; head->prev and tail->next are
//     nullptr; for every node x, x->next->prev == x. Most bugs are one
//     link of a pair not updated, which the tests see as for_each and
//     for_each_reverse disagreeing.
//   - A helper that returns the node at position i, walking from the head
//     when i < size/2 and from the tail otherwise, serves get, set, insert
//     and remove.
//   - Copy assignment can use copy-and-swap: copy other, then swap impl_
//     with the copy's. That gives the strong guarantee, makes
//     self-assignment safe, and works when *this was moved from (impl_ is
//     then null).
//   - The move operations are already done: `= default` moves impl_.
//   - Free the nodes in a loop: a destructor that recurses once per node
//     can overflow the stack on a long list.
#include "dlist.hpp"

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
struct DList<T>::Impl {
    // Your representation goes here.
};

template <typename T>
DList<T>::DList() : impl_(std::make_unique<Impl>())
{
}

template <typename T>
DList<T>::~DList() = default;

template <typename T>
DList<T>::DList(const DList &other) : impl_(std::make_unique<Impl>())
{
    (void)other;
    not_implemented();
}

template <typename T>
DList<T> &DList<T>::operator=(const DList &other)
{
    (void)other;
    not_implemented();
}

template <typename T>
DList<T>::DList(DList &&other) noexcept = default;

template <typename T>
DList<T> &DList<T>::operator=(DList &&other) noexcept = default;

template <typename T>
void DList<T>::push_front(T value)
{
    (void)value;
    not_implemented();
}

template <typename T>
void DList<T>::push_back(T value)
{
    (void)value;
    not_implemented();
}

template <typename T>
void DList<T>::insert(std::size_t index, T value)
{
    (void)index;
    (void)value;
    not_implemented();
}

template <typename T>
T DList<T>::pop_front()
{
    not_implemented();
}

template <typename T>
T DList<T>::pop_back()
{
    not_implemented();
}

template <typename T>
T DList<T>::remove(std::size_t index)
{
    (void)index;
    not_implemented();
}

template <typename T>
void DList<T>::clear()
{
    not_implemented();
}

template <typename T>
const T &DList<T>::front() const
{
    not_implemented();
}

template <typename T>
const T &DList<T>::back() const
{
    not_implemented();
}

template <typename T>
const T &DList<T>::get(std::size_t index) const
{
    (void)index;
    not_implemented();
}

template <typename T>
void DList<T>::set(std::size_t index, T value)
{
    (void)index;
    (void)value;
    not_implemented();
}

template <typename T>
std::optional<std::size_t> DList<T>::find(const T &value) const
{
    (void)value;
    not_implemented();
}

template <typename T>
void DList<T>::for_each(const std::function<void(const T &)> &visit) const
{
    (void)visit;
    not_implemented();
}

template <typename T>
void DList<T>::for_each_reverse(
    const std::function<void(const T &)> &visit) const
{
    (void)visit;
    not_implemented();
}

template <typename T>
void DList<T>::reverse()
{
    not_implemented();
}

template <typename T>
std::size_t DList<T>::size() const
{
    not_implemented();
}

template <typename T>
bool DList<T>::empty() const
{
    not_implemented();
}

// The element types the tests use. Add a line for each type you need.
template class DList<int>;
template class DList<std::string>;

} // namespace adt
