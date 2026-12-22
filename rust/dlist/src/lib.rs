//! The DList ADT (doubly linked list).
//!
//! [`DList<T>`] is a sequence of values of type `T`, numbered from 0 at
//! the front. Each node links to the node before it and the node after it,
//! so both ends are O(1), the list can be walked in either direction
//! ([`iter`](DList::iter) is double-ended: `list.iter().rev()`), and a
//! position is reached from whichever end is nearer.
//!
//! # Representation
//!
//! Hidden: the struct's fields are private, so the representation can
//! change without changing any caller. Every body below is `todo!()`: write
//! them until `cargo test -p dlist` passes.
//!
//! A doubly linked list is the classic hard case for Rust's ownership
//! rules: every node is pointed at from two sides, and `Box` allows one
//! owner. Pick one of:
//!
//! - **An arena** (safe Rust, recommended): keep the nodes in a `Vec` and
//!   link them by index instead of by pointer.
//!
//!   ```text
//!   struct Node<T> { value: T, prev: Option<usize>, next: Option<usize> }
//!   nodes: Vec<Option<Node<T>>>, free: Vec<usize>,
//!   head: Option<usize>, tail: Option<usize>, len: usize
//!   ```
//!
//!   A removed node's slot becomes `None` and its index goes on `free`, for
//!   the next insert to reuse.
//! - **Raw pointers** (`unsafe`, the way `std::collections::LinkedList` is
//!   written): `Option<NonNull<Node<T>>>` for head, tail, prev and next,
//!   with `Box::into_raw` / `Box::from_raw` at insert and remove. You then
//!   need `impl Drop`, and must uphold the borrow rules yourself.
//!
//! `Rc<RefCell<Node<T>>>` with `Weak` back links compiles, but cannot hand
//! out a plain `&T` (the value is inside a `RefCell`), so it can't meet
//! this interface.
//!
//! Don't wrap `std::collections::LinkedList`, `VecDeque` or a `Vec` of the
//! values in order: the lesson is the links.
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

/// A doubly linked list of `T`.
pub struct DList<T> {
    // Your representation goes here. Replace this placeholder.
    _todo: PhantomData<T>,
}

/// A double-ended iterator over references to a [`DList`]'s values: `next`
/// walks from the front, `next_back` from the back, and the two stop when
/// they meet. Made by [`DList::iter`].
pub struct Iter<'a, T> {
    // Your iterator's state goes here (e.g. the next node from each end,
    // and how many values are left between them).
    _todo: PhantomData<&'a T>,
}

impl<T> DList<T> {
    /// Creates an empty list.
    ///
    /// Post: `is_empty()`. Cost: O(1).
    pub fn new() -> Self {
        todo!()
    }

    // ---- adding -----------------------------------------------------------

    /// Adds `value` at the front.
    ///
    /// Post: `len()` grew by one; `front() == Some(&value)`. Cost: O(1)
    /// (amortized, for an arena that grows).
    pub fn push_front(&mut self, value: T) {
        let _ = value;
        todo!()
    }

    /// Adds `value` at the back.
    ///
    /// Post: `len()` grew by one; `back() == Some(&value)`. Cost: O(1)
    /// (amortized, for an arena that grows).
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
    /// Cost: O(min(index, len() - index)): walk from the nearer end.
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
    /// empty. Cost: O(1).
    pub fn pop_back(&mut self) -> Option<T> {
        todo!()
    }

    /// Removes the value at position `index` and returns it, moving later
    /// values one place forward; `None` (no change) if `index >= len()`.
    /// Cost: O(min(index, len() - index)).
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

    /// The back value, or `None` if the list is empty. Cost: O(1).
    pub fn back(&self) -> Option<&T> {
        todo!()
    }

    /// The value at position `index`, or `None` if `index >= len()`.
    /// Cost: O(min(index, len() - index)).
    pub fn get(&self, index: usize) -> Option<&T> {
        let _ = index;
        todo!()
    }

    /// The value at position `index`, to change in place, or `None` if
    /// `index >= len()`. Cost: O(min(index, len() - index)).
    pub fn get_mut(&mut self, index: usize) -> Option<&mut T> {
        let _ = index;
        todo!()
    }

    /// A double-ended iterator over the values, front to back (`.rev()` for
    /// back to front). Cost: O(1) to make, O(1) per value.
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

    /// Reverses the order of the values in place, by swapping each node's
    /// links and swapping head and tail (no value is moved, cloned or
    /// dropped). Cost: O(n).
    pub fn reverse(&mut self) {
        todo!()
    }
}

impl<T: PartialEq> DList<T> {
    /// The position of the first value equal to `value`, or `None` if
    /// there is none. Cost: O(n).
    pub fn find(&self, value: &T) -> Option<usize> {
        let _ = value;
        todo!()
    }
}

impl<'a, T> Iterator for Iter<'a, T> {
    type Item = &'a T;

    /// The next value from the front, or `None` once the front has met the
    /// back.
    fn next(&mut self) -> Option<&'a T> {
        todo!()
    }
}

impl<'a, T> DoubleEndedIterator for Iter<'a, T> {
    /// The next value from the back, or `None` once the back has met the
    /// front.
    fn next_back(&mut self) -> Option<&'a T> {
        todo!()
    }
}

impl<T> Default for DList<T> {
    /// Same as [`DList::new`].
    fn default() -> Self {
        Self::new()
    }
}

impl<T: Clone> Clone for DList<T> {
    /// Deep copy: a new list with clones of the values, in the same order,
    /// independent of the original. Cost: O(n).
    fn clone(&self) -> Self {
        todo!()
    }
}
