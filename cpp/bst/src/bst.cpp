// bst.cpp - implementation of the Bst ADT. STUB: write the bodies.
//
// Every operation below throws std::logic_error("not implemented"), so the
// tests build and then fail. Replace each body until `make test` passes.
//
// Suggested representation:
//   struct Node { T value; Node *left; Node *right; };
//   Node *root;       nullptr when empty
//   size_t size;
//   Compare cmp;      store the comparator given to the constructor
// Build the tree yourself. Don't wrap std::set or std::map. Using
// std::queue (or your own queue) inside levelorder is fine.
//
// Tips:
//   - Use only cmp to compare: a goes left of b when cmp(a, b); a and b
//     are equivalent when !cmp(a, b) && !cmp(b, a). Never use == or <.
//   - Recursive helpers that take a Node * (or a Node *& to replace a
//     link) keep insert, remove and the traversals short. They recurse
//     h deep, which is fine for the tests (a chain of 1000 nodes).
//   - remove has three cases: a leaf, a node with one child, and a node
//     with two children. For the last, copy (or move) the in-order
//     successor's value into the node, then remove the successor, which
//     has no left child.
//   - Copy the tree node by node, recursively, so the copy has the same
//     shape. Inserting other's values in order would build a chain.
//   - Copy assignment can use copy-and-swap: copy other, then swap impl_
//     with the copy's. That gives the strong guarantee, makes
//     self-assignment safe, and works when *this was moved from (impl_ is
//     then null).
//   - The move operations are already done: `= default` moves impl_.
#include "bst.hpp"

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
struct Bst<T, Compare>::Impl {
    // Your representation goes here (including the comparator).
};

template <typename T, typename Compare>
Bst<T, Compare>::Bst(Compare cmp) : impl_(std::make_unique<Impl>())
{
    (void)cmp; // keep it in Impl
}

template <typename T, typename Compare>
Bst<T, Compare>::~Bst() = default;

template <typename T, typename Compare>
Bst<T, Compare>::Bst(const Bst &other) : impl_(std::make_unique<Impl>())
{
    (void)other;
    not_implemented();
}

template <typename T, typename Compare>
Bst<T, Compare> &Bst<T, Compare>::operator=(const Bst &other)
{
    (void)other;
    not_implemented();
}

template <typename T, typename Compare>
Bst<T, Compare>::Bst(Bst &&other) noexcept = default;

template <typename T, typename Compare>
Bst<T, Compare> &Bst<T, Compare>::operator=(Bst &&other) noexcept = default;

template <typename T, typename Compare>
bool Bst<T, Compare>::insert(T value)
{
    (void)value;
    not_implemented();
}

template <typename T, typename Compare>
bool Bst<T, Compare>::remove(const T &value)
{
    (void)value;
    not_implemented();
}

template <typename T, typename Compare>
void Bst<T, Compare>::clear()
{
    not_implemented();
}

template <typename T, typename Compare>
bool Bst<T, Compare>::contains(const T &value) const
{
    (void)value;
    not_implemented();
}

template <typename T, typename Compare>
const T *Bst<T, Compare>::find(const T &value) const
{
    (void)value;
    not_implemented();
}

template <typename T, typename Compare>
const T &Bst<T, Compare>::min() const
{
    not_implemented();
}

template <typename T, typename Compare>
const T &Bst<T, Compare>::max() const
{
    not_implemented();
}

template <typename T, typename Compare>
void Bst<T, Compare>::inorder(
    const std::function<void(const T &)> &visit) const
{
    (void)visit;
    not_implemented();
}

template <typename T, typename Compare>
void Bst<T, Compare>::preorder(
    const std::function<void(const T &)> &visit) const
{
    (void)visit;
    not_implemented();
}

template <typename T, typename Compare>
void Bst<T, Compare>::postorder(
    const std::function<void(const T &)> &visit) const
{
    (void)visit;
    not_implemented();
}

template <typename T, typename Compare>
void Bst<T, Compare>::levelorder(
    const std::function<void(const T &)> &visit) const
{
    (void)visit;
    not_implemented();
}

template <typename T, typename Compare>
std::size_t Bst<T, Compare>::size() const
{
    not_implemented();
}

template <typename T, typename Compare>
bool Bst<T, Compare>::empty() const
{
    not_implemented();
}

template <typename T, typename Compare>
std::size_t Bst<T, Compare>::height() const
{
    not_implemented();
}

// The element types the tests use. Add a line for each type you need.
template class Bst<int>;
template class Bst<std::string>;
template class Bst<int, std::greater<int>>;
template class Bst<int, IntOrder>;

} // namespace adt
