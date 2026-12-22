//! The Stack ADT (last in, first out).
//!
//! [`Stack<T>`] holds values of type `T`. The newest value is on top:
//! [`push`](Stack::push) puts a value on top, [`pop`](Stack::pop) removes
//! and returns it.
//!
//! # Representation
//!
//! Hidden: the struct's fields are private, so the representation can
//! change without changing any caller. Every body below is `todo!()`: write
//! them until `cargo test -p stack` passes.
//!
//! Suggested representations (pick one; the tests do not care which):
//! - a `Vec<T>` used as a growable array, with the top at the end: push and
//!   pop are amortized O(1);
//! - a singly linked list, `Option<Box<Node<T>>>` with the top as the head:
//!   push and pop are O(1). Free a long list in a loop in `Drop`: the
//!   default drop of nested boxes recurses once per node and can overflow
//!   the stack.
//!
//! Don't wrap `std::collections::VecDeque` or `LinkedList`. Whether a `Vec`
//! may serve as the array is up to your instructor.
//!
//! # Errors
//!
//! Operations that need an element return `Option`: `None` on an empty
//! stack. Nothing panics.
//!
//! # Ownership
//!
//! The stack owns the values pushed onto it. `pop` hands one back to the
//! caller; `clear` and dropping the stack drop the rest, each exactly once.

use std::marker::PhantomData;

/// A last-in, first-out stack of `T`.
pub struct Stack<T> {
    // Your representation goes here. Replace this placeholder.
    _todo: PhantomData<T>,
}

impl<T> Stack<T> {
    /// Creates an empty stack.
    ///
    /// Post: `is_empty()`. Cost: O(1).
    pub fn new() -> Self {
        todo!()
    }

    /// Puts `value` on top.
    ///
    /// Post: `len()` grew by one; `peek() == Some(&value)`.
    /// Cost: O(1) (amortized, if backed by a growing array).
    pub fn push(&mut self, value: T) {
        let _ = value;
        todo!()
    }

    /// Removes the top value and returns it, or `None` if the stack is
    /// empty (and then changes nothing).
    ///
    /// Post: `len()` shrank by one, if a value was returned. Cost: O(1).
    pub fn pop(&mut self) -> Option<T> {
        todo!()
    }

    /// The top value, without removing it, or `None` if the stack is empty.
    ///
    /// Cost: O(1).
    pub fn peek(&self) -> Option<&T> {
        todo!()
    }

    /// Number of values. Cost: O(1).
    pub fn len(&self) -> usize {
        todo!()
    }

    /// True if the stack holds no values. Cost: O(1).
    pub fn is_empty(&self) -> bool {
        todo!()
    }

    /// Drops every value. Post: `is_empty()`; the stack stays usable.
    ///
    /// Cost: O(n).
    pub fn clear(&mut self) {
        todo!()
    }
}

impl<T> Default for Stack<T> {
    /// Same as [`Stack::new`].
    fn default() -> Self {
        Self::new()
    }
}

impl<T: Clone> Clone for Stack<T> {
    /// Deep copy: a new stack with clones of the values, in the same order,
    /// independent of the original. Cost: O(n).
    fn clone(&self) -> Self {
        todo!()
    }
}
