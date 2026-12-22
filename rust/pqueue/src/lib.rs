//! The PQueue ADT (priority queue, smallest first).
//!
//! [`PQueue<T>`] holds values of type `T` and hands them out smallest
//! first, by `T`'s [`Ord`]. That is the opposite of
//! `std::collections::BinaryHeap`, which hands out the largest first. For
//! largest first, wrap the values: `PQueue<std::cmp::Reverse<i32>>`.
//! Equal values may come out in any order.
//!
//! # Representation
//!
//! Hidden: the struct's fields are private, so the representation can
//! change without changing any caller. Every body below is `todo!()`: write
//! them until `cargo test -p pqueue` passes.
//!
//! Suggested representation: a binary min-heap stored in a `Vec<T>`. The
//! children of index i are 2i+1 and 2i+2, its parent (i-1)/2, and every
//! value is <= its children's, so the smallest is at index 0.
//! - push: append, then sift up (swap with the parent while smaller);
//! - pop: `swap_remove(0)` takes the root and moves the last value into
//!   index 0; then sift down (swap with the smaller child while larger);
//! - from_vec in O(n): sift down every index from n/2 - 1 down to 0
//!   (bottom-up heapify), not n pushes.
//!
//! Don't wrap `std::collections::BinaryHeap`, and don't sort.
//!
//! # Errors
//!
//! Operations that need a value return `Option`: `None` on an empty queue.
//! Nothing panics.
//!
//! # Ownership
//!
//! The queue owns its values. `pop` hands one back; `clear` and dropping
//! the queue drop the rest, each exactly once.

use std::marker::PhantomData;

/// A priority queue of `T`, smallest first.
pub struct PQueue<T> {
    // Your representation goes here. Replace this placeholder.
    _todo: PhantomData<T>,
}

impl<T: Ord> PQueue<T> {
    /// Creates an empty queue.
    ///
    /// Post: `is_empty()`. Cost: O(1).
    pub fn new() -> Self {
        todo!()
    }

    /// Creates a queue holding `items` (taken over, not copied).
    ///
    /// Post: `len() == items.len()`. Cost: O(n), by building the heap
    /// bottom-up (heapify), not by n pushes.
    pub fn from_vec(items: Vec<T>) -> Self {
        let _ = items;
        todo!()
    }

    /// Adds `value`.
    ///
    /// Post: `len()` grew by one. Cost: O(log n) (amortized, as the `Vec`
    /// grows).
    pub fn push(&mut self, value: T) {
        let _ = value;
        todo!()
    }

    /// Removes the smallest value and returns it, or `None` if the queue is
    /// empty (and then changes nothing).
    ///
    /// Post: `len()` shrank by one, if a value was returned.
    /// Cost: O(log n).
    pub fn pop(&mut self) -> Option<T> {
        todo!()
    }

    /// The smallest value, without removing it, or `None` if the queue is
    /// empty. Cost: O(1).
    pub fn peek(&self) -> Option<&T> {
        todo!()
    }

    /// Number of values. Cost: O(1).
    pub fn len(&self) -> usize {
        todo!()
    }

    /// True if the queue holds no values. Cost: O(1).
    pub fn is_empty(&self) -> bool {
        todo!()
    }

    /// Drops every value. Post: `is_empty()`; the queue stays usable.
    /// Cost: O(n).
    pub fn clear(&mut self) {
        todo!()
    }
}

impl<T: Ord> Default for PQueue<T> {
    /// Same as [`PQueue::new`].
    fn default() -> Self {
        Self::new()
    }
}

impl<T: Clone> Clone for PQueue<T> {
    /// Deep copy: a new queue with clones of the values, independent of the
    /// original. Cost: O(n).
    fn clone(&self) -> Self {
        todo!()
    }
}
