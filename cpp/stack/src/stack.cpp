// stack.cpp - implementation of the Stack ADT. STUB: write the bodies.
//
// Every operation below throws std::logic_error("not implemented"), so the
// tests build and then fail. Replace each body until `make test` passes.
//
// Suggested representations (pick one; the tests do not care which):
//   - a singly linked list of nodes, with top as the head: push and pop
//     are O(1);
//   - a dynamic array (T *data, size, capacity) that doubles when full:
//     push is amortized O(1), and the elements sit next to each other.
// Build the structure yourself. Don't wrap std::stack, std::deque or
// std::list, which already are this ADT. Whether std::vector may serve as
// the raw array is up to your instructor.
//
// Tips:
//   - Impl holds the representation. Stack only owns a unique_ptr to it.
//   - Copy assignment can use copy-and-swap: make a copy of other, then
//     swap impl_ with the copy's. That gives the strong guarantee, makes
//     self-assignment safe, and works when *this was moved from (impl_ is
//     then null).
//   - The move operations are already done: `= default` moves impl_.
#include "stack.hpp"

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
struct Stack<T>::Impl {
    // Your representation goes here.
};

template <typename T>
Stack<T>::Stack() : impl_(std::make_unique<Impl>())
{
}

template <typename T>
Stack<T>::~Stack() = default;

template <typename T>
Stack<T>::Stack(const Stack &other) : impl_(std::make_unique<Impl>())
{
    (void)other;
    not_implemented();
}

template <typename T>
Stack<T> &Stack<T>::operator=(const Stack &other)
{
    (void)other;
    not_implemented();
}

template <typename T>
Stack<T>::Stack(Stack &&other) noexcept = default;

template <typename T>
Stack<T> &Stack<T>::operator=(Stack &&other) noexcept = default;

template <typename T>
void Stack<T>::push(T value)
{
    (void)value;
    not_implemented();
}

template <typename T>
T Stack<T>::pop()
{
    not_implemented();
}

template <typename T>
const T &Stack<T>::top() const
{
    not_implemented();
}

template <typename T>
std::size_t Stack<T>::size() const
{
    not_implemented();
}

template <typename T>
bool Stack<T>::empty() const
{
    not_implemented();
}

template <typename T>
void Stack<T>::clear()
{
    not_implemented();
}

// The element types the tests use. Add a line for each type you need.
template class Stack<int>;
template class Stack<std::string>;

} // namespace adt
