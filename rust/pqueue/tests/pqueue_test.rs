//! Tests for the PQueue ADT. They use only the crate's public API; a
//! sorted copy of the inputs and `BinaryHeap` serve as models. Equal
//! values may come out in any order, so the tests compare values only.

use pqueue::PQueue;
use std::cell::Cell;
use std::cmp::{Ordering, Reverse};
use std::collections::BinaryHeap;
use std::rc::Rc;

// ---- helpers ------------------------------------------------------------

/// Pops every value; returns them in the order they came out.
fn drain<T: Ord>(q: &mut PQueue<T>) -> Vec<T> {
    let mut out = Vec::new();
    while let Some(v) = q.pop() {
        out.push(v);
    }
    out
}

fn sorted(mut values: Vec<i32>) -> Vec<i32> {
    values.sort();
    values
}

fn make_queue(values: &[i32]) -> PQueue<i32> {
    let mut q = PQueue::new();
    for &v in values {
        q.push(v);
    }
    q
}

/// A value ordered by `key` that counts how many times it has been dropped.
struct Tracked {
    key: i32,
    drops: Rc<Cell<usize>>,
}

impl Drop for Tracked {
    fn drop(&mut self) {
        self.drops.set(self.drops.get() + 1);
    }
}

impl PartialEq for Tracked {
    fn eq(&self, other: &Self) -> bool {
        self.key == other.key
    }
}

impl Eq for Tracked {}

impl Ord for Tracked {
    fn cmp(&self, other: &Self) -> Ordering {
        self.key.cmp(&other.key)
    }
}

impl PartialOrd for Tracked {
    fn partial_cmp(&self, other: &Self) -> Option<Ordering> {
        Some(self.cmp(other))
    }
}

/// A small fixed pseudo-random generator, so every run is the same.
struct Rng(u64);

impl Rng {
    fn below(&mut self, bound: u64) -> u64 {
        self.0 = self.0.wrapping_mul(6364136223846793005).wrapping_add(1442695040888963407);
        (self.0 >> 33) % bound
    }

    fn values(&mut self, n: usize, range: u64) -> Vec<i32> {
        (0..n).map(|_| self.below(range) as i32).collect()
    }
}

// ---- lifecycle ----------------------------------------------------------

#[test]
fn new_queue_is_empty() {
    let mut q: PQueue<i32> = PQueue::new();
    assert_eq!(q.len(), 0);
    assert!(q.is_empty());
    assert_eq!(q.peek(), None);
    assert_eq!(q.pop(), None);
    assert!(q.is_empty());
}

#[test]
fn default_is_empty() {
    let q: PQueue<i32> = PQueue::default();
    assert!(q.is_empty());
}

#[test]
fn dropping_a_queue_drops_every_value_once() {
    let drops = Rc::new(Cell::new(0));
    {
        let mut q = PQueue::new();
        for key in [5, 3, 8, 1, 4] {
            q.push(Tracked { key, drops: Rc::clone(&drops) });
        }
        assert_eq!(q.pop().map(|t| t.key), Some(1));
        assert_eq!(drops.get(), 1);
    }
    assert_eq!(drops.get(), 5);
}

// ---- push, peek, pop ----------------------------------------------------

#[test]
fn push_one_then_peek_and_pop() {
    let mut q = PQueue::new();
    q.push(42);
    assert_eq!(q.len(), 1);
    assert_eq!(q.peek(), Some(&42));
    assert_eq!(q.len(), 1); // peek does not remove
    assert_eq!(q.pop(), Some(42));
    assert!(q.is_empty());
}

#[test]
fn pop_returns_smallest_first() {
    let values = vec![50, 30, 70, 20, 40, 60, 10];
    let mut q = make_queue(&values);
    assert_eq!(q.len(), 7);
    assert_eq!(q.peek(), Some(&10));
    assert_eq!(drain(&mut q), sorted(values));
}

#[test]
fn peek_follows_each_push() {
    let values = [50, 30, 40, 10, 20, 90];
    let smallest = [50, 30, 30, 10, 10, 10];
    let mut q = PQueue::new();
    for (v, s) in values.iter().zip(smallest) {
        q.push(*v);
        assert_eq!(q.peek(), Some(&s));
    }
}

#[test]
fn equal_values_all_come_out() {
    let values = vec![5, 5, 5, 1, 1, 9, 9, 5];
    let mut q = make_queue(&values);
    assert_eq!(drain(&mut q), sorted(values));
}

#[test]
fn strings() {
    let mut q = PQueue::new();
    for w in ["pear", "apple", "fig", "banana", "kiwi"] {
        q.push(String::from(w));
    }
    assert_eq!(drain(&mut q), vec!["apple", "banana", "fig", "kiwi", "pear"]);
}

#[test]
fn reverse_gives_largest_first() {
    let mut q = PQueue::new();
    for v in [3, 9, 1, 7, 5] {
        q.push(Reverse(v));
    }
    assert_eq!(q.peek(), Some(&Reverse(9)));
    let out: Vec<i32> = drain(&mut q).into_iter().map(|r| r.0).collect();
    assert_eq!(out, vec![9, 7, 5, 3, 1]);
}

#[test]
fn every_size_up_to_64() {
    let mut rng = Rng(7);
    for n in 1..=64 {
        let values = rng.values(n, 20);
        let mut q = make_queue(&values);
        assert_eq!(q.len(), n);
        assert_eq!(drain(&mut q), sorted(values));
    }
}

#[test]
fn interleaved_push_and_pop() {
    let mut q = make_queue(&[5, 3]);
    assert_eq!(q.pop(), Some(3));
    q.push(1);
    q.push(4);
    assert_eq!(q.pop(), Some(1));
    q.push(2);
    assert_eq!(drain(&mut q), vec![2, 4, 5]);
    q.push(6);
    assert_eq!(q.peek(), Some(&6));
}

#[test]
fn many_items() {
    let values = Rng(99).values(10_000, 1_000_000);
    let mut q = make_queue(&values);
    assert_eq!(drain(&mut q), sorted(values));
}

// ---- building from a vector ---------------------------------------------

#[test]
fn from_vec() {
    let values = vec![50, 30, 70, 20, 40, 60, 10];
    let mut q = PQueue::from_vec(values.clone());
    assert_eq!(q.len(), 7);
    assert_eq!(q.peek(), Some(&10));
    assert_eq!(drain(&mut q), sorted(values));
}

#[test]
fn from_vec_every_size_up_to_64() {
    let mut rng = Rng(11);
    for n in 0..=64 {
        let values = rng.values(n, 20);
        let mut q = PQueue::from_vec(values.clone());
        assert_eq!(q.len(), n);
        assert_eq!(drain(&mut q), sorted(values));
    }
}

#[test]
fn from_vec_of_special_orders() {
    let n = 200;
    let ascending: Vec<i32> = (0..n).collect();
    let descending: Vec<i32> = (0..n).rev().collect();
    let equal = vec![7; n as usize];
    for values in [ascending, descending, equal] {
        let mut q = PQueue::from_vec(values.clone());
        assert_eq!(drain(&mut q), sorted(values));
    }
}

#[test]
fn from_empty_vec_then_push() {
    let mut q = PQueue::from_vec(Vec::new());
    assert!(q.is_empty());
    q.push(1);
    assert_eq!(q.pop(), Some(1));
}

#[test]
fn from_vec_then_push_and_pop() {
    let mut q = PQueue::from_vec(vec![9, 4, 7]);
    q.push(1);
    q.push(8);
    assert_eq!(drain(&mut q), vec![1, 4, 7, 8, 9]);
}

// ---- random operations --------------------------------------------------

#[test]
fn random_operations_match_a_binary_heap() {
    let mut q = PQueue::new();
    let mut model = BinaryHeap::new(); // a max-heap: Reverse makes it min
    let mut rng = Rng(2024);
    for _ in 0..20_000 {
        if model.is_empty() || rng.below(5) < 3 {
            let v = rng.below(100);
            q.push(v);
            model.push(Reverse(v));
        } else {
            assert_eq!(q.pop(), model.pop().map(|r| r.0));
        }
        assert_eq!(q.len(), model.len());
        assert_eq!(q.peek(), model.peek().map(|r| &r.0));
    }
}

// ---- clear --------------------------------------------------------------

#[test]
fn clear_drops_every_value_and_keeps_the_queue_usable() {
    let drops = Rc::new(Cell::new(0));
    let mut q = PQueue::new();
    for key in [3, 1, 2] {
        q.push(Tracked { key, drops: Rc::clone(&drops) });
    }
    q.clear();
    assert_eq!(drops.get(), 3);
    assert!(q.is_empty());
    assert!(q.peek().is_none());
    q.clear(); // clearing an empty queue is fine
    let mut ints = make_queue(&[3, 1, 2]);
    ints.clear();
    ints.push(8);
    ints.push(9);
    assert_eq!(drain(&mut ints), vec![8, 9]);
}

// ---- clone --------------------------------------------------------------

#[test]
fn clone_is_deep_and_independent() {
    let mut a = make_queue(&[5, 3, 8]);
    let mut b = a.clone();
    b.push(1);
    assert_eq!(a.len(), 3);
    assert_eq!(drain(&mut b), vec![1, 3, 5, 8]);
    assert_eq!(drain(&mut a), vec![3, 5, 8]);
}

#[test]
fn clone_of_empty_queue() {
    let a: PQueue<String> = PQueue::new();
    let mut b = a.clone();
    assert!(b.is_empty());
    b.push(String::from("x"));
    assert!(a.is_empty());
}
