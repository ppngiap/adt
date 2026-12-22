// Package stack is the Stack ADT (last in, first out).
//
// A [Stack] holds values of any type T. The newest value is on top:
// [Stack.Push] puts a value on top, [Stack.Pop] removes and returns it.
//
// # Representation
//
// Hidden: the struct's fields are unexported, so the representation can
// change without changing any caller. Every body below panics with "not
// implemented": write them until `make test-stack` passes.
//
// Suggested representations (pick one; the tests do not care which):
//   - a slice, with the top at the end: push and pop are amortized O(1);
//   - a singly linked list of nodes with the top as the head: push and pop
//     are O(1).
//
// Don't wrap container/list.
//
// # Errors
//
// Operations that need a value return (value, ok), like a map lookup: on an
// empty stack they return T's zero value and false, and change nothing.
// Check ok, not the value: the stack may hold zero values and nils.
// Nothing panics.
//
// # Memory
//
// The garbage collector frees the stack; there is nothing to destroy. But
// it can only free what nothing refers to: the stack must not keep a
// reference to a value it no longer holds. With a slice, s[:len(s)-1] hides
// the popped value without letting go of it: set its slot to the zero value
// first.
//
// # Use
//
// Make a stack with [New]; a Stack made any other way is not ready for use.
// Pass it around as a *Stack: copying the struct shares its insides, so use
// [Stack.Clone] for a copy. A Stack is not safe for use by several
// goroutines at once, unless the caller locks around it.
package stack

// notImplemented is what the stubs panic with. Delete it with the last one.
const notImplemented = "not implemented"

// Stack is a last-in, first-out stack of T.
type Stack[T any] struct {
	// Your representation goes here.
}

// New returns an empty stack.
//
// Post: IsEmpty(). Cost: O(1).
func New[T any]() *Stack[T] {
	panic(notImplemented)
}

// Push puts value on top.
//
// Post: Len() grew by one; Peek() returns value. Cost: O(1) (amortized, if
// backed by a growing slice).
func (s *Stack[T]) Push(value T) {
	panic(notImplemented)
}

// Pop removes the top value and returns it; ok is false (and nothing
// changes) if the stack is empty.
//
// Post: Len() shrank by one, if ok; the stack no longer refers to value.
// Cost: O(1).
func (s *Stack[T]) Pop() (value T, ok bool) {
	panic(notImplemented)
}

// Peek returns the top value without removing it; ok is false if the stack
// is empty. Cost: O(1).
func (s *Stack[T]) Peek() (value T, ok bool) {
	panic(notImplemented)
}

// Len returns the number of values. Cost: O(1).
func (s *Stack[T]) Len() int {
	panic(notImplemented)
}

// IsEmpty reports whether the stack holds no values. Cost: O(1).
func (s *Stack[T]) IsEmpty() bool {
	panic(notImplemented)
}

// Clear removes every value.
//
// Post: IsEmpty(); the stack stays usable, and no longer refers to the
// values it held. Cost: O(n) at most.
func (s *Stack[T]) Clear() {
	panic(notImplemented)
}

// Clone returns a new stack with the same values in the same order,
// independent of s: a push or pop on one never shows in the other. The
// values themselves are copied by assignment, so if T is a pointer both
// stacks point to the same things. Cost: O(n).
func (s *Stack[T]) Clone() *Stack[T] {
	panic(notImplemented)
}
