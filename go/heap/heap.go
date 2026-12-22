// Package heap is the Heap ADT (binary heap, min or max).
//
// A [Heap] is a priority queue that exposes heap operations beyond push and
// pop. Its values are ordered by a compare function, and the [Kind] given to
// the constructor picks which end of that order is on top:
//   - [Min]: the value that orders first (the smallest);
//   - [Max]: the value that orders last (the largest).
//
// So one compare function serves both kinds. Values that compare as equal
// may come out in any order.
//
// [New] uses the natural order of numbers and strings. [NewFunc] takes any
// compare function, of the kind [slices.SortFunc] takes: compare(a, b) is
// negative if a orders before b, positive if after, and 0 if neither.
//
// Beyond Push, Pop and Peek it offers:
//   - [Heap.Replace]: pop then push, in one sift;
//   - [Heap.PushPop]: push then pop, in one sift (or none);
//   - [Heap.Merge]: move in every value of another heap, in O(n+m);
//   - [Sort] and [SortFunc]: sort a slice in place with the heap algorithm.
//
// # Representation
//
// Hidden: the struct's fields are unexported, so the representation can
// change without changing any caller. The bodies below panic with "not
// implemented": write them until `make test-heap` passes.
//
// Suggested representation: a binary heap stored in a slice, with the kind
// and the compare function. The children of index i are 2i+1 and 2i+2; its
// parent is (i-1)/2.
//
// Suggested structure: let one function decide which of two values belongs
// higher up,
//
//	above(a, b) = compare(a, b) < 0 for Min, compare(a, b) > 0 for Max
//
// and write siftUp, siftDown and heapify once, as unexported functions on a
// plain slice that take such an above. The methods call them on the heap's
// slice, and SortFunc calls the same functions on the caller's slice, as a
// Max heap: one algorithm serves both.
//   - Push: append, sift up.
//   - Pop: take index 0, move the last value there, shrink, sift down.
//   - heapify in O(n): sift down every index from n/2-1 down to 0.
//   - Replace: put value at index 0, sift down, return the old top.
//   - PushPop: if the heap is empty, or the top does not belong above value,
//     return value; otherwise do as Replace does.
//   - Merge: append other's values, heapify the whole slice, clear other.
//   - SortFunc: heapify as a Max heap, then for end = n-1 down to 1: swap
//     index 0 with index end, and sift index 0 down within items[:end].
//
// Don't use container/heap, or sort with the sort or slices package.
//
// # Errors
//
// Operations that need a value return (value, ok), like a map lookup: on an
// empty heap ok is false, and nothing changed. Merge returns an error,
// [ErrKindMismatch] or [ErrSameHeap], and then changes neither heap. Nothing
// panics.
//
// # Memory
//
// The garbage collector frees the heap; there is nothing to destroy. The
// heap must not keep a reference to a value it no longer holds: shrinking a
// slice hides its last value without letting go of it, so set the slot to
// the zero value first.
//
// # Use
//
// Make a heap with [New] or [NewFunc]; a Heap made any other way is not
// ready for use. Pass it around as a *Heap, and use [Heap.Clone] for a copy.
// Don't change, through a pointer, the part of a stored value that compare
// looks at. A Heap is not safe for use by several goroutines at once, unless
// the caller locks around it.
package heap

import (
	"cmp"
	"errors"
)

// Kind says which end of the order a Heap keeps on top. It is a bool, so
// that Min and Max are the only values it can have.
type Kind bool

const (
	// Min keeps the value that orders first (the smallest) on top.
	Min Kind = false
	// Max keeps the value that orders last (the largest) on top.
	Max Kind = true
)

// String returns "Min" or "Max".
func (k Kind) String() string {
	if k == Max {
		return "Max"
	}
	return "Min"
}

// Errors from Merge. Test for them with errors.Is.
var (
	ErrKindMismatch = errors.New("heap: cannot merge heaps of different kinds")
	ErrSameHeap     = errors.New("heap: cannot merge a heap with itself")
)

// notImplemented is what the stubs panic with. Delete it with the last one.
const notImplemented = "not implemented"

// Heap is a binary heap of T.
type Heap[T any] struct {
	// Your representation goes here (including the kind and the compare
	// function).
}

// New returns a heap of the given kind holding items, in their natural
// order (<); New[int](Min) is empty. Cost: as NewFunc.
func New[T cmp.Ordered](kind Kind, items ...T) *Heap[T] {
	return NewFunc(kind, cmp.Compare[T], items...)
}

// NewFunc returns a heap of the given kind holding items, in the order that
// compare gives. The items are copied: when a caller passes a slice (s...),
// items is that very slice, and the heap must neither change it nor see
// later changes.
//
// Pre: compare is not nil, and is a consistent order. Post: Len() ==
// len(items). Cost: O(n), by building the heap bottom-up (heapify), not by n
// pushes.
func NewFunc[T any](kind Kind, compare func(a, b T) int, items ...T) *Heap[T] {
	panic(notImplemented)
}

// Kind returns the kind given to the constructor. Cost: O(1).
func (h *Heap[T]) Kind() Kind {
	panic(notImplemented)
}

// ---- the usual priority queue operations ----------------------------------

// Push adds value.
//
// Post: Len() grew by one. Cost: O(log n) (amortized, as the slice grows).
func (h *Heap[T]) Push(value T) {
	panic(notImplemented)
}

// Pop removes the top value and returns it; ok is false (and nothing
// changes) if the heap is empty.
//
// Post: Len() shrank by one, if ok; the heap no longer refers to value.
// Cost: O(log n).
func (h *Heap[T]) Pop() (value T, ok bool) {
	panic(notImplemented)
}

// Peek returns the top value without removing it; ok is false if the heap is
// empty. Cost: O(1).
func (h *Heap[T]) Peek() (value T, ok bool) {
	panic(notImplemented)
}

// ---- heap-only operations -------------------------------------------------

// Replace removes the top value, adds value, and returns the old top. It
// returns the old top even if value belongs above it: unlike with PushPop,
// value always stays in the heap.
//
// ok is false if the heap is empty: there is no top to replace, and value is
// not added. Post: Len() is unchanged. Cost: O(log n), one sift down.
func (h *Heap[T]) Replace(value T) (old T, ok bool) {
	panic(notImplemented)
}

// PushPop adds value, then removes the top and returns it. If the heap is
// empty, or value itself would be on top, value comes straight back and the
// heap does not change. On a tie with the top, either may come out.
//
// Post: Len() is unchanged. Cost: O(log n), at most one sift down.
func (h *Heap[T]) PushPop(value T) T {
	panic(notImplemented)
}

// Merge moves every value of other into h. They follow h's compare function
// from then on.
//
// Pre: other is not nil; it is not h itself, otherwise Merge returns
// ErrSameHeap; and it is of the same kind, otherwise Merge returns
// ErrKindMismatch. On an error neither heap changes.
// Post: Len() grew by other's old Len(); other is empty, stays usable, and
// shares nothing with h. Cost: O(n+m): append, then heapify (not m pushes).
func (h *Heap[T]) Merge(other *Heap[T]) error {
	panic(notImplemented)
}

// ---- size and copy --------------------------------------------------------

// Len returns the number of values. Cost: O(1).
func (h *Heap[T]) Len() int {
	panic(notImplemented)
}

// IsEmpty reports whether the heap holds no values. Cost: O(1).
func (h *Heap[T]) IsEmpty() bool {
	panic(notImplemented)
}

// Clear removes every value.
//
// Post: IsEmpty(); the heap stays usable, keeps its kind and its order, and
// no longer refers to the values it held. Cost: O(n) at most.
func (h *Heap[T]) Clear() {
	panic(notImplemented)
}

// Clone returns a new heap with the same values, kind and order, independent
// of h: a change to one never shows in the other. The values themselves are
// copied by assignment. Cost: O(n).
func (h *Heap[T]) Clone() *Heap[T] {
	panic(notImplemented)
}

// ---- heap sort ------------------------------------------------------------

// Sort sorts items in place, smallest first, with the heap sort algorithm.
// Cost: as SortFunc.
func Sort[T cmp.Ordered](items []T) {
	SortFunc(items, cmp.Compare[T])
}

// SortFunc sorts items in place, in the order that compare gives, with the
// heap sort algorithm. It is not stable: equal values may change their
// order. Cost: O(n log n), without allocating.
func SortFunc[T any](items []T, compare func(a, b T) int) {
	panic(notImplemented)
}
