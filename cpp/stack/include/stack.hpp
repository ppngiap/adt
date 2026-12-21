// stack.hpp - interface of the Stack ADT (last in, first out).
//
// adt::Stack<T> holds values of type T. The newest value is on top: push
// puts a value on top, pop removes and returns it.
//
// Representation: hidden. The class holds only a pointer to an Impl struct
// that src/stack.cpp defines (the pimpl idiom), so the representation can
// change without changing this header or any caller.
//
// Element types: the member functions are defined in src/stack.cpp, which
// instantiates Stack<int> and Stack<std::string> explicitly. To use another
// element type, add a line for it at the end of that file.
//
// Errors: operations that need an element (pop, top) throw
// std::out_of_range on an empty stack. Allocation failure throws
// std::bad_alloc. Every operation that throws leaves the stack unchanged
// (strong exception guarantee), unless T's own copy or move throws.
//
// Ownership: the stack owns copies of the values pushed onto it and
// destroys them when they are popped or cleared, or when the stack is
// destroyed.
#ifndef ADT_STACK_HPP
#define ADT_STACK_HPP

#include <cstddef>
#include <memory>

namespace adt {

template <typename T>
class Stack {
public:
    // Creates an empty stack.
    // Post: empty(). Cost: O(1). Throws: std::bad_alloc.
    Stack();

    // Destroys every element. Cost: O(n).
    ~Stack();

    // Deep copy: the new stack holds copies of other's elements, in the
    // same order, and is independent of other.
    // Cost: O(n). Throws: std::bad_alloc, or whatever T's copy throws.
    Stack(const Stack &other);

    // Replaces this stack's elements with copies of other's.
    // Post: *this equals other; other is unchanged. Self-assignment is safe.
    // Cost: O(n + m). Throws: as the copy constructor; on a throw, *this is
    // unchanged.
    Stack &operator=(const Stack &other);

    // Moves other's elements into the new stack, without copying them.
    // Post: other may only be destroyed or assigned to.
    // Cost: O(1). Never throws.
    Stack(Stack &&other) noexcept;

    // Destroys this stack's elements and takes other's.
    // Post: other may only be destroyed or assigned to.
    // Cost: O(n) for the elements destroyed. Never throws.
    Stack &operator=(Stack &&other) noexcept;

    // Puts value on top. Pass an rvalue (std::move) to avoid a copy.
    // Post: size() grew by one; top() == value.
    // Cost: O(1) (amortized O(1) if backed by a growing array).
    // Throws: std::bad_alloc.
    void push(T value);

    // Removes the top element and returns it.
    // Pre: !empty(), otherwise throws std::out_of_range.
    // Post: size() shrank by one. Cost: O(1).
    T pop();

    // Returns the top element without removing it. The reference stays
    // valid until the stack is next changed.
    // Pre: !empty(), otherwise throws std::out_of_range. Cost: O(1).
    const T &top() const;

    // Number of elements. Cost: O(1). Never throws.
    std::size_t size() const;

    // True if the stack holds no elements. Cost: O(1). Never throws.
    bool empty() const;

    // Destroys every element. Post: empty(). The stack stays usable.
    // Cost: O(n). Never throws.
    void clear();

private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};

} // namespace adt

#endif // ADT_STACK_HPP
