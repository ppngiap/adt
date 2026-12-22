// Package pqueue is the PQueue ADT (priority queue, smallest first).
//
// A [Queue] holds values of type T and hands them out in the order of a
// compare function, the one that orders first coming out first. Values that
// compare as equal may come out in any order.
//
// [New] uses the natural order of numbers and strings, so the smallest comes
// out first. [NewFunc] takes any compare function, of the kind
// [slices.SortFunc] takes: compare(a, b) is negative if a comes out before
// b, positive if after, and 0 if it does not matter. For largest first, swap
// the arguments: func(a, b int) int { return cmp.Compare(b, a) }.
//
// # Representation
//
// Hidden: the struct's fields are unexported, so the representation can
// change without changing any caller. The bodies below panic with "not
// implemented": write them until `make test-pqueue` passes.
//
// Suggested representation: a binary min-heap stored in a slice. The
// children of index i are 2i+1 and 2i+2, its parent is (i-1)/2, and no value
// orders before its parent, so the first one is at index 0.
//   - Push: append, then sift up (swap with the parent while it orders
//     before it).
//   - Pop: take index 0, move the last value there, shrink, then sift down
//     (swap with the child that orders first, while that orders before it).
//   - NewFunc with items, in O(n): sift down every index from n/2-1 down to
//     0 (heapify), not n pushes.
//
// Don't use container/heap, and don't sort.
//
// # Errors
//
// Operations that need a value return (value, ok), like a map lookup: on an
// empty queue they return T's zero value and false, and change nothing.
// Check ok, not the value. Nothing panics.
//
// # Memory
//
// The garbage collector frees the queue; there is nothing to destroy. The
// queue must not keep a reference to a value it no longer holds: shrinking a
// slice hides its last value without letting go of it, so set the slot to
// the zero value first.
//
// # Use
//
// Make a queue with [New] or [NewFunc]; a Queue made any other way is not
// ready for use. Pass it around as a *Queue, and use [Queue.Clone] for a
// copy. Don't change, through a pointer, the part of a stored value that
// compare looks at. A Queue is not safe for use by several goroutines at
// once, unless the caller locks around it.
package pqueue

import "cmp"

// notImplemented is what the stubs panic with. Delete it with the last one.
const notImplemented = "not implemented"

// Queue is a priority queue of T.
type Queue[T any] struct {
	// Your representation goes here (including the compare function).
}

// New returns a queue holding items, smallest first; New[int]() is empty.
// Cost: as NewFunc.
func New[T cmp.Ordered](items ...T) *Queue[T] {
	return NewFunc(cmp.Compare[T], items...)
}

// NewFunc returns a queue holding items, in the order that compare gives.
// The items are copied: when a caller passes a slice (s...), items is that
// very slice, and the queue must neither change it nor see later changes.
//
// Pre: compare is not nil, and is a consistent order. Post: Len() ==
// len(items). Cost: O(n), by building the heap bottom-up (heapify).
func NewFunc[T any](compare func(a, b T) int, items ...T) *Queue[T] {
	panic(notImplemented)
}

// Push adds value.
//
// Post: Len() grew by one. Cost: O(log n) (amortized, as the slice grows).
func (q *Queue[T]) Push(value T) {
	panic(notImplemented)
}

// Pop removes the value that orders first and returns it; ok is false (and
// nothing changes) if the queue is empty.
//
// Post: Len() shrank by one, if ok; the queue no longer refers to value.
// Cost: O(log n).
func (q *Queue[T]) Pop() (value T, ok bool) {
	panic(notImplemented)
}

// Peek returns the value that orders first without removing it; ok is false
// if the queue is empty. Cost: O(1).
func (q *Queue[T]) Peek() (value T, ok bool) {
	panic(notImplemented)
}

// Len returns the number of values. Cost: O(1).
func (q *Queue[T]) Len() int {
	panic(notImplemented)
}

// IsEmpty reports whether the queue holds no values. Cost: O(1).
func (q *Queue[T]) IsEmpty() bool {
	panic(notImplemented)
}

// Clear removes every value.
//
// Post: IsEmpty(); the queue stays usable and keeps its order, and no longer
// refers to the values it held. Cost: O(n) at most.
func (q *Queue[T]) Clear() {
	panic(notImplemented)
}

// Clone returns a new queue with the same values and the same order,
// independent of q: a change to one never shows in the other. The values
// themselves are copied by assignment. Cost: O(n).
func (q *Queue[T]) Clone() *Queue[T] {
	panic(notImplemented)
}
