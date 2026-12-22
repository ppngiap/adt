//! The SList ADT (singly linked list).
//!
//! [`SList<T>`] is a sequence of values of type `T`, numbered from 0 at
//! the front. Values can be added and removed at the front, at the back and
//! at any position, and read with [`get`](SList::get) or
//! [`iter`](SList::iter).
//!
//! # Representation
//!
//! Hidden: the struct's fields are private, so the representation can
//! change without changing any caller. Every body below is `todo!()`: write
//! them until `cargo test -p slist` passes.
//!
//! Suggested representation: a chain of boxed nodes,
//!
//! ```text
//! struct Node<T> { value: T, next: Option<Box<Node<T>>> }
//! head: Option<Box<Node<T>>>, len: usize
//! ```
//!
//! `Option::take`, `as_ref`, `as_mut` and `as_deref` do most of the work.
//! Walking to position i is a loop over `&mut Option<Box<Node<T>>>` links.
//!
//! A tail pointer (for O(1) `push_back`) is not possible with `Box` alone:
//! the last node is already owned by the node before it. Either accept
//! O(n) `push_back` and `back` (the tests allow it), or keep a raw
//! `*mut Node<T>` to the last node and use `unsafe`, or store the nodes in a
//! `Vec` and link them by index (an arena) instead of by `Box`.
//!
//! The default drop of a `Box` chain recurses once per node and overflows
//! the stack on a long list: write `impl Drop for SList<T>` that unlinks
//! the nodes in a loop. (The stub has no `Drop`, so a stub list that is
//! never built is never dropped.)
//!
//! Don't wrap `std::collections::LinkedList`, `VecDeque` or a `Vec` of the
//! values themselves: the lesson is the links.
//!
//! # Errors
//!
//! Operations that need a value, or a position that might not exist, return
//! `Option`: `None` changes nothing. `insert` returns `Err(value)`, handing
//! the value back, when the position is past the end. Nothing panics.
//!
//! # Ownership
//!
//! The list owns its values. `pop_front`, `pop_back` and `remove` hand one
//! back to the caller; `clear` and dropping the list drop the rest, each
//! exactly once. References from `get`, `front`, `back` and `iter` borrow
//! the list, so the borrow checker stops the list changing while they live.

use std::marker::PhantomData;

/// A singly linked list of `T`.
pub struct SList<T> {
    // Your representation goes here. Replace this placeholder.
    _todo: PhantomData<T>,
}

/// An iterator over references to an [`SList`]'s values, front to back.
/// Made by [`SList::iter`].
pub struct Iter<'a, T> {
    // Your iterator's state goes here (e.g. the next node to visit).
    _todo: PhantomData<&'a T>,
}

impl<T> SList<T> {
    /// Creates an empty list.
    ///
    /// Post: `is_empty()`. Cost: O(1).
    pub fn new() -> Self {
        todo!()
    }

    // ---- adding -----------------------------------------------------------

    /// Adds `value` at the front.
    ///
    /// Post: `len()` grew by one; `front() == Some(&value)`. Cost: O(1).
    pub fn push_front(&mut self, value: T) {
        let _ = value;
        todo!()
    }

    /// Adds `value` at the back.
    ///
    /// Post: `len()` grew by one; `back() == Some(&value)`.
    /// Cost: O(1) with a tail pointer or arena, O(n) without one.
    pub fn push_back(&mut self, value: T) {
        let _ = value;
        todo!()
    }

    /// Inserts `value` so that it ends up at position `index`, moving the
    /// values from `index` on one place back. `index == len()` adds at the
    /// back.
    ///
    /// Pre: `index <= len()`, otherwise returns `Err(value)` and changes
    /// nothing. Post: `get(index) == Some(&value)`; `len()` grew by one.
    /// Cost: O(index) (O(n) for the back without a tail pointer).
    pub fn insert(&mut self, index: usize, value: T) -> Result<(), T> {
        let _ = (index, value);
        todo!()
    }

    // ---- removing ---------------------------------------------------------

    /// Removes the front value and returns it, or `None` if the list is
    /// empty. Cost: O(1).
    pub fn pop_front(&mut self) -> Option<T> {
        todo!()
    }

    /// Removes the back value and returns it, or `None` if the list is
    /// empty. Cost: O(n): a singly linked list must walk to the node before
    /// the last.
    pub fn pop_back(&mut self) -> Option<T> {
        todo!()
    }

    /// Removes the value at position `index` and returns it, moving later
    /// values one place forward; `None` (no change) if `index >= len()`.
    /// Cost: O(index).
    pub fn remove(&mut self, index: usize) -> Option<T> {
        let _ = index;
        todo!()
    }

    /// Drops every value. Post: `is_empty()`; the list stays usable.
    /// Cost: O(n).
    pub fn clear(&mut self) {
        todo!()
    }

    // ---- reading ----------------------------------------------------------

    /// The front value, or `None` if the list is empty. Cost: O(1).
    pub fn front(&self) -> Option<&T> {
        todo!()
    }

    /// The back value, or `None` if the list is empty.
    /// Cost: O(1) with a tail pointer or arena, O(n) without one.
    pub fn back(&self) -> Option<&T> {
        todo!()
    }

    /// The value at position `index`, or `None` if `index >= len()`.
    /// Cost: O(index).
    pub fn get(&self, index: usize) -> Option<&T> {
        let _ = index;
        todo!()
    }

    /// The value at position `index`, to change in place, or `None` if
    /// `index >= len()`. Cost: O(index).
    pub fn get_mut(&mut self, index: usize) -> Option<&mut T> {
        let _ = index;
        todo!()
    }

    /// An iterator over the values, front to back. Cost: O(1) to make,
    /// O(1) per value.
    pub fn iter(&self) -> Iter<'_, T> {
        todo!()
    }

    /// Number of values. Cost: O(1).
    pub fn len(&self) -> usize {
        todo!()
    }

    /// True if the list holds no values. Cost: O(1).
    pub fn is_empty(&self) -> bool {
        todo!()
    }

    // ---- rearranging ------------------------------------------------------

    /// Reverses the order of the values in place, by relinking the nodes
    /// (no value is moved, cloned or dropped). Cost: O(n).
    pub fn reverse(&mut self) {
        todo!()
    }
}

impl<T: PartialEq> SList<T> {
    /// The position of the first value equal to `value`, or `None` if
    /// there is none. Cost: O(n).
    pub fn find(&self, value: &T) -> Option<usize> {
        let _ = value;
        todo!()
    }
}

impl<'a, T> Iterator for Iter<'a, T> {
    type Item = &'a T;

    /// The next value, front to back, or `None` after the last.
    fn next(&mut self) -> Option<&'a T> {
        todo!()
    }
}

impl<T> Default for SList<T> {
    /// Same as [`SList::new`].
    fn default() -> Self {
        Self::new()
    }
}

impl<T: Clone> Clone for SList<T> {
    /// Deep copy: a new list with clones of the values, in the same order,
    /// independent of the original. Cost: O(n) (keep it O(n) even without a
    /// tail pointer: don't build the copy with n calls to `push_back`).
    fn clone(&self) -> Self {
        todo!()
    }
}
