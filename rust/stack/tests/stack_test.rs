//! Tests for the Stack ADT. They use only the crate's public API; a `Vec`
//! serves as the model the stack is checked against.

use stack::Stack;
use std::cell::Cell;
use std::rc::Rc;

// ---- helpers ------------------------------------------------------------

/// Pops every value; returns them in the order they came out.
fn drain<T>(s: &mut Stack<T>) -> Vec<T> {
    let mut out = Vec::new();
    while let Some(v) = s.pop() {
        out.push(v);
    }
    out
}

/// A value that counts how many times it has been dropped.
struct Tracked {
    drops: Rc<Cell<usize>>,
}

impl Drop for Tracked {
    fn drop(&mut self) {
        self.drops.set(self.drops.get() + 1);
    }
}

/// A small fixed pseudo-random generator, so every run is the same.
struct Rng(u64);

impl Rng {
    fn next(&mut self, bound: u64) -> u64 {
        self.0 = self.0.wrapping_mul(6364136223846793005).wrapping_add(1442695040888963407);
        (self.0 >> 33) % bound
    }
}

// ---- lifecycle ----------------------------------------------------------

#[test]
fn new_stack_is_empty() {
    let s: Stack<i32> = Stack::new();
    assert_eq!(s.len(), 0);
    assert!(s.is_empty());
    assert_eq!(s.peek(), None);
}

#[test]
fn default_is_empty() {
    let s: Stack<i32> = Stack::default();
    assert!(s.is_empty());
}

#[test]
fn dropping_a_stack_drops_every_value_once() {
    let drops = Rc::new(Cell::new(0));
    {
        let mut s = Stack::new();
        for _ in 0..5 {
            s.push(Tracked { drops: Rc::clone(&drops) });
        }
        drop(s.pop()); // one handed back and dropped by the caller
        assert_eq!(drops.get(), 1);
    }
    assert_eq!(drops.get(), 5);
}

// ---- push, peek, pop ----------------------------------------------------

#[test]
fn push_one_then_peek_and_pop() {
    let mut s = Stack::new();
    s.push(42);
    assert_eq!(s.len(), 1);
    assert!(!s.is_empty());
    assert_eq!(s.peek(), Some(&42));
    assert_eq!(s.len(), 1); // peek does not remove
    assert_eq!(s.pop(), Some(42));
    assert!(s.is_empty());
}

#[test]
fn pop_returns_last_in_first_out() {
    let mut s = Stack::new();
    for i in 1..=5 {
        s.push(i);
        assert_eq!(s.peek(), Some(&i));
    }
    assert_eq!(s.len(), 5);
    assert_eq!(drain(&mut s), vec![5, 4, 3, 2, 1]);
}

#[test]
fn pop_and_peek_on_empty_stack_return_none() {
    let mut s: Stack<i32> = Stack::new();
    assert_eq!(s.pop(), None);
    assert_eq!(s.peek(), None);
    assert!(s.is_empty());
}

#[test]
fn pop_until_empty_then_push_again() {
    let mut s = Stack::new();
    s.push(1);
    s.push(2);
    assert_eq!(s.pop(), Some(2));
    assert_eq!(s.pop(), Some(1));
    assert_eq!(s.pop(), None);
    s.push(3);
    assert_eq!(s.peek(), Some(&3));
    assert_eq!(s.len(), 1);
}

#[test]
fn strings_are_owned_by_the_stack() {
    let mut s = Stack::new();
    let word = String::from("hello");
    s.push(word); // moved in: the stack owns it now
    s.push("x".repeat(100));
    assert_eq!(s.pop().as_deref(), Some("x".repeat(100).as_str()));
    assert_eq!(s.pop().as_deref(), Some("hello"));
}

#[test]
fn many_items() {
    let n = 10_000;
    let mut s = Stack::new();
    for i in 0..n {
        s.push(i);
    }
    assert_eq!(s.len(), n);
    for i in (0..n).rev() {
        assert_eq!(s.pop(), Some(i));
    }
    assert!(s.is_empty());
}

#[test]
fn long_stack_drops_without_overflowing() {
    // A linked list whose nodes drop recursively overflows the stack here.
    let mut s = Stack::new();
    for i in 0..200_000 {
        s.push(i);
    }
}

#[test]
fn random_operations_match_a_vec() {
    let mut s = Stack::new();
    let mut model = Vec::new();
    let mut rng = Rng(2024);
    for _ in 0..20_000 {
        if model.is_empty() || rng.next(3) != 0 {
            let value = rng.next(1000);
            s.push(value);
            model.push(value);
        } else {
            assert_eq!(s.pop(), model.pop());
        }
        assert_eq!(s.len(), model.len());
        assert_eq!(s.peek(), model.last());
    }
}

// ---- clear --------------------------------------------------------------

#[test]
fn clear_drops_every_value_and_keeps_the_stack_usable() {
    let drops = Rc::new(Cell::new(0));
    let mut s = Stack::new();
    for _ in 0..3 {
        s.push(Tracked { drops: Rc::clone(&drops) });
    }
    s.clear();
    assert_eq!(drops.get(), 3);
    assert!(s.is_empty());
    assert!(s.peek().is_none());
    s.clear(); // clearing an empty stack is fine
    s.push(Tracked { drops: Rc::clone(&drops) });
    assert_eq!(s.len(), 1);
}

// ---- clone --------------------------------------------------------------

#[test]
fn clone_is_deep_and_independent() {
    let mut a = Stack::new();
    a.push(String::from("x"));
    a.push(String::from("y"));
    let mut b = a.clone();
    assert_eq!(b.len(), 2);
    b.push(String::from("z"));
    assert_eq!(a.len(), 2); // a is unchanged
    assert_eq!(drain(&mut b), vec!["z", "y", "x"]);
    assert_eq!(drain(&mut a), vec!["y", "x"]);
}

#[test]
fn clone_of_empty_stack() {
    let a: Stack<i32> = Stack::new();
    let mut b = a.clone();
    assert!(b.is_empty());
    b.push(1);
    assert!(a.is_empty());
}
