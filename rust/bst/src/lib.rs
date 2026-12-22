//! The Bst ADT (binary search tree, a sorted set).
//!
//! [`Bst<T>`] holds distinct values of type `T`, kept in order by `T`'s
//! [`Ord`]: for every node, the values in its left subtree order before
//! it and the values in its right subtree order after it. Two values are
//! the same when `cmp` says `Equal`, so the tree never holds two such.
//!
//! For another order, wrap the values: `Bst<std::cmp::Reverse<i32>>` keeps
//! the largest first; a newtype with its own `impl Ord` can order by a key.
//!
//! The tree is not balanced: its shape depends on the order of the inserts,
//! and so does the cost of each operation, O(h) for a tree of height h:
//! O(log n) for random inserts, O(n) for sorted ones.
//!
//! # Representation
//!
//! Hidden: the struct's fields are private, so the representation can
//! change without changing any caller. Every body below is `todo!()`: write
//! them until `cargo test -p bst` passes.
//!
//! Suggested representation:
//!
//! ```text
//! struct Node<T> { value: T, left: Link<T>, right: Link<T> }
//! type Link<T> = Option<Box<Node<T>>>;
//! root: Link<T>, len: usize
//! ```
//!
//! Insert, remove and lookup walk down `&mut Link<T>` / `&Link<T>` in a
//! loop, or recurse on a helper that takes a link. `Option::take` and
//! `std::mem::replace` move subtrees around without cloning.
//!
//! Remove follows one rule (the tests check the shape it leaves):
//! - a node with no child is unlinked;
//! - a node with one child is replaced by that child;
//! - a node with two children takes the value of its **in-order
//!   successor** (the smallest value in its right subtree), and that
//!   successor's node is removed in its place: it has no left child, so it
//!   is replaced by its right child.
//!
//! `levelorder` needs a queue of nodes to visit: `std::collections::VecDeque`
//! is fine for that. Don't wrap `BTreeSet` or `BTreeMap`.
//!
//! # Errors
//!
//! Lookups that may miss return `Option` or `bool`. Nothing panics.
//!
//! # Ownership
//!
//! The tree owns its values. `remove` hands the removed value back;
//! `insert` of a value already present drops the new one. `clear` and
//! dropping the tree drop the rest, each exactly once. References from
//! `get`, `min`, `max` and the traversals borrow the tree.
//!
//! Lookups take a borrowed form of the value (`&Q` where `T: Borrow<Q>`),
//! like the standard collections, so a `Bst<String>` can be searched with
//! a `&str`.

use std::borrow::Borrow;
use std::marker::PhantomData;

/// A binary search tree holding a set of distinct `T`, in `T`'s order.
pub struct Bst<T> {
    // Your representation goes here. Replace this placeholder.
    _todo: PhantomData<T>,
}

impl<T: Ord> Bst<T> {
    /// Creates an empty tree.
    ///
    /// Post: `is_empty()`; `height() == 0`. Cost: O(1).
    pub fn new() -> Self {
        todo!()
    }

    // ---- changing ---------------------------------------------------------

    /// Adds `value` as a new leaf, unless an equal value is already in the
    /// tree.
    ///
    /// Returns `true` if `value` was added. Returns `false` if an equal
    /// value was there: the tree is unchanged (it keeps the old value) and
    /// `value` is dropped. Cost: O(h).
    pub fn insert(&mut self, value: T) -> bool {
        let _ = value;
        todo!()
    }

    /// Removes the value equal to `value`, following the rule in the crate
    /// docs, and returns it; `None` (no change) if there is none.
    /// Cost: O(h).
    pub fn remove<Q>(&mut self, value: &Q) -> Option<T>
    where
        T: Borrow<Q>,
        Q: Ord + ?Sized,
    {
        let _ = value;
        todo!()
    }

    /// Drops every value. Post: `is_empty()`; the tree stays usable.
    /// Cost: O(n).
    pub fn clear(&mut self) {
        todo!()
    }

    // ---- looking up -------------------------------------------------------

    /// True if a value equal to `value` is in the tree. Cost: O(h).
    pub fn contains<Q>(&self, value: &Q) -> bool
    where
        T: Borrow<Q>,
        Q: Ord + ?Sized,
    {
        let _ = value;
        todo!()
    }

    /// The stored value equal to `value` (which may differ from `value` in
    /// ways `Ord` ignores), or `None`. Cost: O(h).
    pub fn get<Q>(&self, value: &Q) -> Option<&T>
    where
        T: Borrow<Q>,
        Q: Ord + ?Sized,
    {
        let _ = value;
        todo!()
    }

    /// The smallest value, or `None` if the tree is empty. Cost: O(h).
    pub fn min(&self) -> Option<&T> {
        todo!()
    }

    /// The largest value, or `None` if the tree is empty. Cost: O(h).
    pub fn max(&self) -> Option<&T> {
        todo!()
    }

    // ---- traversals: each calls visit once per value --------------------

    /// Visits the values in order (left subtree, node, right subtree), so
    /// smallest to largest. Cost: O(n).
    pub fn inorder(&self, visit: impl FnMut(&T)) {
        let _ = visit;
        todo!()
    }

    /// Visits each node before its subtrees (node, left, right): the order
    /// that rebuilds the same shape when inserted into an empty tree.
    /// Cost: O(n).
    pub fn preorder(&self, visit: impl FnMut(&T)) {
        let _ = visit;
        todo!()
    }

    /// Visits each node after its subtrees (left, right, node): the order
    /// in which a tree can be freed. Cost: O(n).
    pub fn postorder(&self, visit: impl FnMut(&T)) {
        let _ = visit;
        todo!()
    }

    /// Visits the nodes level by level from the root, each level left to
    /// right (breadth first). Cost: O(n), plus O(width) memory.
    pub fn levelorder(&self, visit: impl FnMut(&T)) {
        let _ = visit;
        todo!()
    }

    // ---- size -------------------------------------------------------------

    /// Number of values. Cost: O(1).
    pub fn len(&self) -> usize {
        todo!()
    }

    /// True if the tree holds no values. Cost: O(1).
    pub fn is_empty(&self) -> bool {
        todo!()
    }

    /// Number of nodes on the longest path from the root down to a leaf:
    /// 0 for an empty tree, 1 for a single node. Cost: O(n).
    pub fn height(&self) -> usize {
        todo!()
    }
}

impl<T: Ord> Default for Bst<T> {
    /// Same as [`Bst::new`].
    fn default() -> Self {
        Self::new()
    }
}

impl<T: Clone> Clone for Bst<T> {
    /// Deep copy with the **same shape**: every node is cloned in place
    /// (not re-inserted), so the copy's traversals match the original's.
    /// The copy is independent of the original. Cost: O(n).
    fn clone(&self) -> Self {
        todo!()
    }
}
