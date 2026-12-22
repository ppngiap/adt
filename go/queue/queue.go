// Package queue is the Queue ADT (first in, first out).
//
// A [Queue] holds values of any type T. [Queue.Enqueue] adds a value at the
// back; [Queue.Dequeue] removes the value at the front, so values come out
// in the order they went in.
//
// # Representation
//
// Hidden: the struct's fields are unexported, so the representation can
// change without changing any caller. Every body below panics with "not
// implemented": write them until `make test-queue` passes.
//
// Suggested representations (pick one; the tests do not care which):
//   - a ring buffer: a slice used as a fixed array of slots, the index of
//     the front, and the number of values. The back is at
//     (front + size) % len(slots). When it is full, allocate twice the slots
//     and copy the values over in queue order, starting at index 0. Enqueue
//     is amortized O(1), dequeue O(1).
//   - a singly linked list with pointers to its first and last node: enqueue
//     links after the last, dequeue unlinks the first. Both are O(1).
//     Dequeuing the only value must reset both pointers.
//
// A plain slice with q = q[1:] works too, but look at what it costs: the
// array in front of q can't be reused, so append keeps moving to new ones.
//
// Don't wrap container/list, container/ring or a channel.
//
// # Errors
//
// Operations that need a value return (value, ok), like a map lookup: on an
// empty queue they return T's zero value and false, and change nothing.
// Check ok, not the value: the queue may hold zero values and nils.
// Nothing panics.
//
// # Memory
//
// The garbage collector frees the queue; there is nothing to destroy. But
// it can only free what nothing refers to: the queue must not keep a
// reference to a value it no longer holds. In a ring buffer, set the slot of
// a dequeued value to the zero value.
//
// # Use
//
// Make a queue with [New]; a Queue made any other way is not ready for use.
// Pass it around as a *Queue: copying the struct shares its insides, so use
// [Queue.Clone] for a copy. A Queue is not safe for use by several
// goroutines at once, unless the caller locks around it.
package queue

// notImplemented is what the stubs panic with. Delete it with the last one.
const notImplemented = "not implemented"

// Queue is a first-in, first-out queue of T.
type Queue[T any] struct {
	// Your representation goes here.
}

// New returns an empty queue.
//
// Post: IsEmpty(). Cost: O(1).
func New[T any]() *Queue[T] {
	panic(notImplemented)
}

// Enqueue adds value at the back.
//
// Post: Len() grew by one; value comes out after every value already in the
// queue. Cost: O(1) (amortized, if an array grows).
func (q *Queue[T]) Enqueue(value T) {
	panic(notImplemented)
}

// Dequeue removes the front value and returns it; ok is false (and nothing
// changes) if the queue is empty.
//
// Post: Len() shrank by one, if ok; the queue no longer refers to value.
// Cost: O(1).
func (q *Queue[T]) Dequeue() (value T, ok bool) {
	panic(notImplemented)
}

// Peek returns the front value (the next to come out) without removing it;
// ok is false if the queue is empty. Cost: O(1).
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
// Post: IsEmpty(); the queue stays usable, and no longer refers to the
// values it held. Cost: O(n) at most.
func (q *Queue[T]) Clear() {
	panic(notImplemented)
}

// Clone returns a new queue with the same values in the same order,
// independent of q: a change to one never shows in the other. The values
// themselves are copied by assignment, so if T is a pointer both queues
// point to the same things. Cost: O(n).
func (q *Queue[T]) Clone() *Queue[T] {
	panic(notImplemented)
}
