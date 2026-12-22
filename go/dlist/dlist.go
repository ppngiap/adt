// Package dlist is the DList ADT (doubly linked list).
//
// A [List] is a sequence of values of any type T, numbered from 0 at the
// front. Each node links to the node before it and the node after it, so
// both ends are O(1), the list can be walked in either direction
// ([List.All] and [List.Backward]), and a position is reached from whichever
// end is nearer.
//
// # Representation
//
// Hidden: the struct's fields are unexported, so the representation can
// change without changing any caller. Every body below panics with "not
// implemented": write them until `make test-dlist` passes.
//
// Suggested representation: a chain of nodes,
//
//	type node[T any] struct {
//		value      T
//		prev, next *node[T]
//	}
//
// with head and tail pointers and a size in List. Keep these true after
// every operation:
//   - head and tail are both nil exactly when size is 0;
//   - head.prev and tail.next are nil;
//   - n.next.prev == n and n.prev.next == n, wherever those exist.
//
// Write the linking once: one helper that puts a node before a given one,
// one that unlinks a node, and one that walks to a position from the nearer
// end. Every other operation is a line or two on top of them. A sentinel
// node (a dummy that links the last node to the first) removes the special
// cases at the ends.
//
// Don't wrap container/list or a slice of the values: the lesson is the
// links.
//
// # Errors
//
// Operations that return a value return (value, ok), like a map lookup: ok
// is false if there is no such value, and then nothing changed. Check ok,
// not the value: the list may hold zero values and nils. Set and Insert
// return [ErrOutOfRange] for a position that does not exist, and then
// change nothing. A negative index is out of range too. Nothing panics.
//
// # Memory
//
// The garbage collector frees the list; there is nothing to destroy. But it
// can only free what nothing refers to: the list must not keep a reference
// to a value it no longer holds (a stale head or tail pointer would).
// Nodes that point at each other in a cycle are no problem: the collector
// frees them once nothing outside the cycle refers to them.
//
// # Use
//
// Make a list with [New]; a List made any other way is not ready for use.
// Pass it around as a *List: copying the struct shares its nodes, so use
// [List.Clone] for a copy. A List is not safe for use by several goroutines
// at once, unless the caller locks around it.
package dlist

import (
	"errors"
	"iter"
)

// ErrOutOfRange is returned for a position that is not in the list. Test
// for it with errors.Is.
var ErrOutOfRange = errors.New("dlist: index out of range")

// notImplemented is what the stubs panic with. Delete it with the last one.
const notImplemented = "not implemented"

// List is a doubly linked list of T.
type List[T any] struct {
	// Your representation goes here.
}

// New returns an empty list.
//
// Post: IsEmpty(). Cost: O(1).
func New[T any]() *List[T] {
	panic(notImplemented)
}

// ---- adding ---------------------------------------------------------------

// PushFront adds value at the front.
//
// Post: Len() grew by one; Front() returns value. Cost: O(1).
func (l *List[T]) PushFront(value T) {
	panic(notImplemented)
}

// PushBack adds value at the back.
//
// Post: Len() grew by one; Back() returns value. Cost: O(1).
func (l *List[T]) PushBack(value T) {
	panic(notImplemented)
}

// Insert puts value at position index, moving the values from index on one
// place back. Index Len() adds at the back.
//
// Pre: 0 <= index <= Len(), otherwise it returns ErrOutOfRange and changes
// nothing. Post: Get(index) returns value; Len() grew by one.
// Cost: O(min(index, Len()-index)).
func (l *List[T]) Insert(index int, value T) error {
	panic(notImplemented)
}

// ---- removing -------------------------------------------------------------

// PopFront removes the front value and returns it; ok is false if the list
// is empty. Cost: O(1).
func (l *List[T]) PopFront() (value T, ok bool) {
	panic(notImplemented)
}

// PopBack removes the back value and returns it; ok is false if the list is
// empty. Cost: O(1).
func (l *List[T]) PopBack() (value T, ok bool) {
	panic(notImplemented)
}

// Remove removes the value at position index and returns it, moving the
// later values one place forward; ok is false (and nothing changes) unless
// 0 <= index < Len(). Cost: O(min(index, Len()-index)).
func (l *List[T]) Remove(index int) (value T, ok bool) {
	panic(notImplemented)
}

// Clear removes every value.
//
// Post: IsEmpty(); the list stays usable, and no longer refers to the values
// it held. Cost: O(1): dropping the head lets go of the whole chain.
func (l *List[T]) Clear() {
	panic(notImplemented)
}

// ---- reading and changing in place ----------------------------------------

// Front returns the front value; ok is false if the list is empty.
// Cost: O(1).
func (l *List[T]) Front() (value T, ok bool) {
	panic(notImplemented)
}

// Back returns the back value; ok is false if the list is empty.
// Cost: O(1).
func (l *List[T]) Back() (value T, ok bool) {
	panic(notImplemented)
}

// Get returns the value at position index; ok is false unless
// 0 <= index < Len(). Cost: O(min(index, Len()-index)).
func (l *List[T]) Get(index int) (value T, ok bool) {
	panic(notImplemented)
}

// Set replaces the value at position index.
//
// Pre: 0 <= index < Len(), otherwise it returns ErrOutOfRange and changes
// nothing. Cost: O(min(index, Len()-index)).
func (l *List[T]) Set(index int, value T) error {
	panic(notImplemented)
}

// All returns an iterator over the values, front to back:
//
//	for v := range l.All() { ... }
//
// It must stop when the loop does: yield returns false after a break, and
// must not be called again (the loop panics if it is). The list must not be
// changed while the loop runs. Cost: O(1) per value.
func (l *List[T]) All() iter.Seq[T] {
	panic(notImplemented)
}

// Backward returns an iterator over the values, back to front. The rules of
// All hold for it too. Cost: O(1) per value.
func (l *List[T]) Backward() iter.Seq[T] {
	panic(notImplemented)
}

// Find returns the position of the first value equal to value; ok is false
// if there is none. It is a function and not a method because it needs a T
// that can be compared with ==, which List does not. Cost: O(n).
func Find[T comparable](l *List[T], value T) (index int, ok bool) {
	panic(notImplemented)
}

// Len returns the number of values. Cost: O(1).
func (l *List[T]) Len() int {
	panic(notImplemented)
}

// IsEmpty reports whether the list holds no values. Cost: O(1).
func (l *List[T]) IsEmpty() bool {
	panic(notImplemented)
}

// ---- the whole list -------------------------------------------------------

// Reverse reverses the order of the values in place, by swapping
// each node's links, and head with tail. Cost: O(n), without allocating.
func (l *List[T]) Reverse() {
	panic(notImplemented)
}

// Clone returns a new list with the same values in the same order,
// independent of l: a change to one never shows in the other. The values
// themselves are copied by assignment, so if T is a pointer both lists point
// to the same things. Cost: O(n).
func (l *List[T]) Clone() *List[T] {
	panic(notImplemented)
}
