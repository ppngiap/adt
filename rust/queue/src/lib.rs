//! The Queue ADT (first in, first out).
//!
//! [`Queue<T>`] holds values of type `T`. [`enqueue`](Queue::enqueue) adds
//! a value at the back; [`dequeue`](Queue::dequeue) removes the value at
//! the front, so values come out in the order they went in.
//!
//! # Representation
//!
//! Hidden: the struct's fields are private, so the representation can
//! change without changing any caller. Every body below is `todo!()`: write
//! them until `cargo test -p queue` passes.
//!
//! Suggested representations (pick one; the tests do not care which):
//! - a ring buffer: a `Vec<Option<T>>` used as a fixed array of slots, the
//!   index of the front, and the number of values. The back is at
//!   `(front + len) % capacity`. When it is full, allocate twice the slots
//!   and move the values over *in queue order*, starting at index 0.
//!   enqueue is amortized O(1), dequeue O(1).
//! - two stacks (two `Vec`s): enqueue pushes onto `back`; dequeue pops from
//!   `front`, first moving everything from `back` to `front` when `front`
//!   is empty. Both are amortized O(1).
//!
//! A singly linked list with a tail pointer needs a raw pointer to the last
//! node, so `unsafe`: only if you want that lesson.
//!
//! Don't wrap `std::collections::VecDeque` or `LinkedList`.
//!
//! # Errors
//!
//! Operations that need a value return `Option`: `None` on an empty queue.
//! Nothing panics.
//!
//! # Ownership
//!
//! The queue owns the values put in it. `dequeue` hands one back to the
//! caller; `clear` and dropping the queue drop the rest, each exactly once.

use std::marker::PhantomData;

/// A first-in, first-out queue of `T`.
pub struct Queue<T> {
    // Your representation goes here. Replace this placeholder.
    _todo: PhantomData<T>,
}

impl<T> Queue<T> {
    /// Creates an empty queue.
    ///
    /// Post: `is_empty()`. Cost: O(1).
    pub fn new() -> Self {
        todo!()
    }

    /// Adds `value` at the back.
    ///
    /// Post: `len()` grew by one; `value` comes out after every value
    /// already in the queue. Cost: O(1) (amortized, if an array grows).
    pub fn enqueue(&mut self, value: T) {
        let _ = value;
        todo!()
    }

    /// Removes the front value and returns it, or `None` if the queue is
    /// empty (and then changes nothing).
    ///
    /// Post: `len()` shrank by one, if a value was returned.
    /// Cost: O(1) (amortized, for two stacks).
    pub fn dequeue(&mut self) -> Option<T> {
        todo!()
    }

    /// The front value (the next to come out), without removing it, or
    /// `None` if the queue is empty.
    ///
    /// Cost: O(1). (With two stacks, keep it O(1) too: the front is the
    /// top of `front`, or else the *bottom* of `back`.)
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
    ///
    /// Cost: O(n).
    pub fn clear(&mut self) {
        todo!()
    }
}

impl<T> Default for Queue<T> {
    /// Same as [`Queue::new`].
    fn default() -> Self {
        Self::new()
    }
}

impl<T: Clone> Clone for Queue<T> {
    /// Deep copy: a new queue with clones of the values, in the same order,
    /// independent of the original. Cost: O(n).
    fn clone(&self) -> Self {
        todo!()
    }
}
