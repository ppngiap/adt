// slist.cpp - implementation of the SList ADT. STUB: write the bodies.
//
// Every operation below throws std::logic_error("not implemented"), so the
// tests build and then fail. Replace each body until `make test` passes.
//
// Suggested representation:
//   struct Node { T value; Node *next; };   (or std::unique_ptr<Node> next)
//   Node *head;     first node, or nullptr when empty
//   Node *tail;     last node, so push_back and back() are O(1)
//   size_t size;
// Build the structure yourself. Don't wrap std::list or std::forward_list.
//
// Tips:
//   - Keep the invariants in one place and check them after every change:
//     head == nullptr exactly when size == 0; tail is the last node, and
//     tail->next == nullptr. Most list bugs are a stale tail after
//     pop_back, remove(size()-1), reverse or clear.
//   - A helper that returns the node *before* position i makes insert and
//     remove short. Treat index 0 separately, or start from a dummy node.
//   - Copy assignment can use copy-and-swap: copy other, then swap impl_
//     with the copy's. That gives the strong guarantee, makes
//     self-assignment safe, and works when *this was moved from (impl_ is
//     then null).
//   - The move operations are already done: `= default` moves impl_.
//   - If you use unique_ptr for next, a long list's destructor recurses
//     once per node and can overflow the stack: free the nodes in a loop.
#include "slist.hpp"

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
struct SList<T>::Impl {
    // Your representation goes here.
};

template <typename T>
SList<T>::SList() : impl_(std::make_unique<Impl>())
{
}

template <typename T>
SList<T>::~SList() = default;

template <typename T>
SList<T>::SList(const SList &other) : impl_(std::make_unique<Impl>())
{
    (void)other;
    not_implemented();
}

template <typename T>
SList<T> &SList<T>::operator=(const SList &other)
{
    (void)other;
    not_implemented();
}

template <typename T>
SList<T>::SList(SList &&other) noexcept = default;

template <typename T>
SList<T> &SList<T>::operator=(SList &&other) noexcept = default;

template <typename T>
void SList<T>::push_front(T value)
{
    (void)value;
    not_implemented();
}

template <typename T>
void SList<T>::push_back(T value)
{
    (void)value;
    not_implemented();
}

template <typename T>
void SList<T>::insert(std::size_t index, T value)
{
    (void)index;
    (void)value;
    not_implemented();
}

template <typename T>
T SList<T>::pop_front()
{
    not_implemented();
}

template <typename T>
T SList<T>::pop_back()
{
    not_implemented();
}

template <typename T>
T SList<T>::remove(std::size_t index)
{
    (void)index;
    not_implemented();
}

template <typename T>
void SList<T>::clear()
{
    not_implemented();
}

template <typename T>
const T &SList<T>::front() const
{
    not_implemented();
}

template <typename T>
const T &SList<T>::back() const
{
    not_implemented();
}

template <typename T>
const T &SList<T>::get(std::size_t index) const
{
    (void)index;
    not_implemented();
}

template <typename T>
void SList<T>::set(std::size_t index, T value)
{
    (void)index;
    (void)value;
    not_implemented();
}

template <typename T>
std::optional<std::size_t> SList<T>::find(const T &value) const
{
    (void)value;
    not_implemented();
}

template <typename T>
void SList<T>::for_each(const std::function<void(const T &)> &visit) const
{
    (void)visit;
    not_implemented();
}

template <typename T>
void SList<T>::reverse()
{
    not_implemented();
}

template <typename T>
std::size_t SList<T>::size() const
{
    not_implemented();
}

template <typename T>
bool SList<T>::empty() const
{
    not_implemented();
}

// The element types the tests use. Add a line for each type you need.
template class SList<int>;
template class SList<std::string>;

} // namespace adt
