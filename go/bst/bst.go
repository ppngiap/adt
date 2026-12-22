// Package bst is the BST ADT (binary search tree, a sorted set).
//
// A [Tree] holds distinct values of type T, kept in order by a compare
// function: for every node, the values in its left subtree order before it
// and the values in its right subtree order after it. Two values are the
// same when compare returns 0, so the tree never holds two such.
//
// [New] uses the natural order of numbers and strings. [NewFunc] takes any
// compare function, of the kind [slices.SortFunc] takes: compare(a, b) is
// negative if a orders before b, positive if after, and 0 if they are the
// same.
//
// The tree is not balanced: its shape depends on the order of the inserts,
// and so does the cost of each operation, O(h) for a tree of height h:
// O(log n) for random inserts, O(n) for sorted ones.
//
// # Representation
//
// Hidden: the struct's fields are unexported, so the representation can
// change without changing any caller. The bodies below panic with "not
// implemented": write them until `make test-bst` passes.
//
// Suggested representation: nodes with a value and left and right pointers,
// and in Tree the root, the size and the compare function.
//
// Insert and remove both change a link that leads to a node: the root, or
// some node's left or right. Either walk down with a pointer to that link
// (link := &t.root, then link = &(*link).left), or write a recursive helper
// that takes a subtree and returns the new one.
//
// Remove follows one rule (the tests check the shape it leaves):
//   - a node with no child is unlinked;
//   - a node with one child is replaced by that child;
//   - a node with two children takes the value of its in-order successor
//     (the smallest value in its right subtree), and the successor's node is
//     removed in its place: it has no left child, so its right child
//     replaces it.
//
// LevelOrder needs a queue of nodes to visit: a slice will do.
//
// # Errors
//
// Operations that return a value return (value, ok), like a map lookup: ok
// is false if there is no such value. Check ok, not the value: the tree may
// hold a zero value. Nothing panics.
//
// # Memory
//
// The garbage collector frees the tree; there is nothing to destroy. The
// tree must not keep a reference to a value it no longer holds.
//
// # Use
//
// Make a tree with [New] or [NewFunc]; a Tree made any other way is not
// ready for use. Pass it around as a *Tree, and use [Tree.Clone] for a copy.
// Don't change, through a pointer, the part of a stored value that compare
// looks at: the tree would be out of order. A Tree is not safe for use by
// several goroutines at once, unless the caller locks around it.
package bst

import (
	"cmp"
	"iter"
)

// notImplemented is what the stubs panic with. Delete it with the last one.
const notImplemented = "not implemented"

// Tree is a binary search tree holding a set of distinct T.
type Tree[T any] struct {
	// Your representation goes here (including the compare function).
}

// New returns an empty tree in T's natural order (<). Cost: O(1).
func New[T cmp.Ordered]() *Tree[T] {
	return NewFunc(cmp.Compare[T])
}

// NewFunc returns an empty tree in the order that compare gives.
//
// Pre: compare is not nil, and is a consistent order (always the same answer
// for the same values; a before b and b before c means a before c).
// Post: IsEmpty(); Height() == 0. Cost: O(1).
func NewFunc[T any](compare func(a, b T) int) *Tree[T] {
	panic(notImplemented)
}

// ---- changing -------------------------------------------------------------

// Insert adds value as a new leaf and returns true. If the tree already
// holds the same value (compare returns 0), it returns false and changes
// nothing: the tree keeps the old value. Cost: O(h).
func (t *Tree[T]) Insert(value T) bool {
	panic(notImplemented)
}

// Remove removes the value that is the same as value, by the rule in the
// package comment, and returns the removed one; ok is false (and nothing
// changes) if there is none. Cost: O(h).
func (t *Tree[T]) Remove(value T) (removed T, ok bool) {
	panic(notImplemented)
}

// Clear removes every value.
//
// Post: IsEmpty(); the tree stays usable and keeps its order. Cost: O(1):
// dropping the root lets go of every node.
func (t *Tree[T]) Clear() {
	panic(notImplemented)
}

// ---- looking up -----------------------------------------------------------

// Contains reports whether the tree holds value. Cost: O(h).
func (t *Tree[T]) Contains(value T) bool {
	panic(notImplemented)
}

// Get returns the stored value that is the same as value (it may differ in
// ways compare ignores); ok is false if there is none. Cost: O(h).
func (t *Tree[T]) Get(value T) (stored T, ok bool) {
	panic(notImplemented)
}

// Min returns the value that orders first; ok is false if the tree is
// empty. Cost: O(h).
func (t *Tree[T]) Min() (value T, ok bool) {
	panic(notImplemented)
}

// Max returns the value that orders last; ok is false if the tree is empty.
// Cost: O(h).
func (t *Tree[T]) Max() (value T, ok bool) {
	panic(notImplemented)
}

// ---- traversals -----------------------------------------------------------
//
// Each returns an iterator to range over:
//
//	for v := range t.InOrder() { ... }
//
// It must stop when the loop does: yield returns false after a break, and
// must not be called again (the loop panics if it is). In a recursive
// helper, every level must pass that false up, so have the helper return a
// bool. The tree must not be changed while the loop runs.

// InOrder visits the left subtree, the node, then the right subtree: the
// values in order. Cost: O(n) for them all.
func (t *Tree[T]) InOrder() iter.Seq[T] {
	panic(notImplemented)
}

// PreOrder visits each node before its subtrees (node, left, right): the
// order that rebuilds the same shape when inserted into an empty tree.
// Cost: O(n) for them all.
func (t *Tree[T]) PreOrder() iter.Seq[T] {
	panic(notImplemented)
}

// PostOrder visits each node after its subtrees (left, right, node).
// Cost: O(n) for them all.
func (t *Tree[T]) PostOrder() iter.Seq[T] {
	panic(notImplemented)
}

// LevelOrder visits the nodes level by level from the root, each level left
// to right (breadth first). Cost: O(n) for them all, plus memory for the
// widest level.
func (t *Tree[T]) LevelOrder() iter.Seq[T] {
	panic(notImplemented)
}

// ---- size and copy --------------------------------------------------------

// Len returns the number of values. Cost: O(1).
func (t *Tree[T]) Len() int {
	panic(notImplemented)
}

// IsEmpty reports whether the tree holds no values. Cost: O(1).
func (t *Tree[T]) IsEmpty() bool {
	panic(notImplemented)
}

// Height returns the number of nodes on the longest path from the root down
// to a leaf: 0 for an empty tree, 1 for a single node. Cost: O(n).
func (t *Tree[T]) Height() int {
	panic(notImplemented)
}

// Clone returns a new tree with the same values, the same shape and the same
// order, independent of t: a change to one never shows in the other. The
// values themselves are copied by assignment. Cost: O(n): copy node by node,
// don't insert again.
func (t *Tree[T]) Clone() *Tree[T] {
	panic(notImplemented)
}
