//! The Heap ADT (binary heap, min or max).
//!
//! [`Heap<T>`] is a priority queue that exposes heap operations beyond push
//! and pop. Values are ordered by `T`'s [`Ord`]; the [`HeapKind`] given to
//! the constructor picks which end is on top:
//! - [`HeapKind::Min`]: the smallest value is on top;
//! - [`HeapKind::Max`]: the largest value is on top.
//!
//! So one `Ord` serves both kinds. Equal values may come out in any order.
//!
//! Beyond push, pop and peek it offers:
//! - [`replace`](Heap::replace): pop then push, in one sift;
//! - [`pushpop`](Heap::pushpop): push then pop, in one sift (or none);
//! - [`merge`](Heap::merge): move every value of another heap of the same
//!   kind in O(n + m);
//! - [`heap_sort`]: sort a slice in place with the heap algorithm.
//!
//! # Representation
//!
//! Hidden: the struct's fields are private, so the representation can
//! change without changing any caller. Every body below is `todo!()`: write
//! them until `cargo test -p heap` passes.
//!
//! Suggested representation: a binary heap stored in a `Vec<T>`, plus the
//! kind. The children of index i are 2i+1 and 2i+2; its parent is (i-1)/2.
//!
//! Suggested structure: one private function decides which of two values
//! belongs higher up,
//!
//! ```text
//! above(kind, a, b) = match kind { Min => a < b, Max => a > b }
//! ```
//!
//! and `sift_up`, `sift_down` and `heapify` are written once, as private
//! functions on a plain slice `&mut [T]` that take such an `above`. The
//! `Heap` methods call them on the heap's `Vec`, and `heap_sort` calls the
//! same functions on the caller's slice, as a max heap: one algorithm
//! serves both.
//! - push: append, sift up.
//! - pop: `swap_remove(0)`, then sift down from 0.
//! - heapify in O(n): sift down every index from n/2 - 1 down to 0.
//! - replace: swap value into index 0, sift down, return the old top.
//! - pushpop: if empty, or value belongs above the top, return value;
//!   otherwise swap it with the top, sift down, and return the old top.
//! - merge: append other's values (`Vec::append`), heapify the whole `Vec`.
//! - heap_sort: heapify as a max heap, then for end = n-1 down to 1: swap
//!   index 0 with index end, and sift index 0 down within `[..end]`.
//!
//! Build it yourself: don't wrap `std::collections::BinaryHeap`, and don't
//! use `sort`, `sort_unstable` or `select_nth_unstable`.
//!
//! # Errors
//!
//! Operations that need a value return `Option`, or `Result` when they
//! must hand an argument back: `replace` on an empty heap returns
//! `Err(value)`. `merge` of heaps of different kinds returns
//! `Err(`[`KindMismatch`]`)`. Nothing panics.
//!
//! # Ownership
//!
//! The heap owns its values. `pop`, `replace` and `pushpop` hand one back;
//! `clear` and dropping the heap drop the rest, each exactly once. `merge`
//! moves values from one heap to the other without cloning them.

use std::fmt;
use std::marker::PhantomData;

/// Which end of the order a [`Heap`] keeps on top.
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum HeapKind {
    /// The smallest value is on top.
    Min,
    /// The largest value is on top.
    Max,
}

/// The error from [`Heap::merge`] when the two heaps are of different
/// kinds. Neither heap was changed.
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub struct KindMismatch;

impl fmt::Display for KindMismatch {
    fn fmt(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result {
        f.write_str("cannot merge heaps of different kinds")
    }
}

impl std::error::Error for KindMismatch {}

/// A binary heap of `T`, with the smallest or the largest on top.
pub struct Heap<T> {
    // Your representation goes here (including the kind). Replace this
    // placeholder.
    _todo: PhantomData<T>,
}

impl<T: Ord> Heap<T> {
    /// Creates an empty heap of the given kind.
    ///
    /// Post: `is_empty()`; `kind() == kind`. Cost: O(1).
    pub fn new(kind: HeapKind) -> Self {
        let _ = kind;
        todo!()
    }

    /// Creates a heap of the given kind holding `items` (taken over, not
    /// copied).
    ///
    /// Post: `len() == items.len()`. Cost: O(n), by building the heap
    /// bottom-up (heapify), not by n pushes.
    pub fn from_vec(kind: HeapKind, items: Vec<T>) -> Self {
        let _ = (kind, items);
        todo!()
    }

    /// The kind given to the constructor. Cost: O(1).
    pub fn kind(&self) -> HeapKind {
        todo!()
    }

    // ---- the usual priority queue operations ----------------------------

    /// Adds `value`.
    ///
    /// Post: `len()` grew by one. Cost: O(log n) (amortized, as the `Vec`
    /// grows).
    pub fn push(&mut self, value: T) {
        let _ = value;
        todo!()
    }

    /// Removes the top value and returns it, or `None` if the heap is empty
    /// (and then changes nothing).
    ///
    /// Post: `len()` shrank by one, if a value was returned.
    /// Cost: O(log n).
    pub fn pop(&mut self) -> Option<T> {
        todo!()
    }

    /// The top value, without removing it, or `None` if the heap is empty.
    /// Cost: O(1).
    pub fn peek(&self) -> Option<&T> {
        todo!()
    }

    // ---- heap-only operations -------------------------------------------

    /// Removes the top value and adds `value`, then returns the old top as
    /// `Ok`. It returns the old top even if `value` would be on top:
    /// unlike `pushpop`, `value` always stays in the heap.
    ///
    /// On an empty heap there is no top: returns `Err(value)`, handing the
    /// value back, and the heap stays empty.
    /// Post: `len()` unchanged. Cost: O(log n), one sift down.
    pub fn replace(&mut self, value: T) -> Result<T, T> {
        let _ = value;
        todo!()
    }

    /// Adds `value` and then removes the top, returning it. If the heap is
    /// empty, or `value` would itself be on top, `value` comes straight
    /// back and the heap is not changed. On a tie with the top, either may
    /// come out.
    ///
    /// Post: `len()` unchanged. Cost: O(log n), at most one sift down.
    pub fn pushpop(&mut self, value: T) -> T {
        let _ = value;
        todo!()
    }

    /// Moves every value of `other` into this heap.
    ///
    /// Pre: `other.kind() == self.kind()`, otherwise returns
    /// `Err(KindMismatch)` and changes neither heap. (Merging a heap with
    /// itself can't be written: the borrow checker refuses `h.merge(&mut h)`.)
    /// Post: `len()` grew by other's old `len()`; `other` is empty and
    /// stays usable. Cost: O(n + m): append, then heapify (not m pushes).
    pub fn merge(&mut self, other: &mut Heap<T>) -> Result<(), KindMismatch> {
        let _ = other;
        todo!()
    }

    // ---- size -----------------------------------------------------------

    /// Number of values. Cost: O(1).
    pub fn len(&self) -> usize {
        todo!()
    }

    /// True if the heap holds no values. Cost: O(1).
    pub fn is_empty(&self) -> bool {
        todo!()
    }

    /// Drops every value. Post: `is_empty()`; the heap stays usable and
    /// keeps its kind. Cost: O(n).
    pub fn clear(&mut self) {
        todo!()
    }
}

impl<T: Ord> Default for Heap<T> {
    /// An empty [`HeapKind::Min`] heap.
    fn default() -> Self {
        Self::new(HeapKind::Min)
    }
}

impl<T: Clone> Clone for Heap<T> {
    /// Deep copy: a new heap with clones of the values and the same kind,
    /// independent of the original. Cost: O(n).
    fn clone(&self) -> Self {
        todo!()
    }
}

/// Sorts `items` in place into ascending order, with the heap sort
/// algorithm: heapify the slice as a max heap, then repeatedly swap the top
/// to the end of the unsorted part and sift down. (For descending order,
/// sort a slice of `std::cmp::Reverse` values.)
///
/// Not stable: equal values may change their order. Never allocates.
/// Cost: O(n log n).
pub fn heap_sort<T: Ord>(items: &mut [T]) {
    let _ = items;
    todo!()
}
