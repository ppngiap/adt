//! Tests for the Queue ADT. They use only the crate's public API; a
//! `VecDeque` serves as the model the queue is checked against.

use queue::Queue;
use std::cell::Cell;
use std::collections::VecDeque;
use std::rc::Rc;

// ---- helpers ------------------------------------------------------------

/// Dequeues every value; returns them in the order they came out.
fn drain<T>(q: &mut Queue<T>) -> Vec<T> {
    let mut out = Vec::new();
    while let Some(v) = q.dequeue() {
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
    fn below(&mut self, bound: u64) -> u64 {
        self.0 = self.0.wrapping_mul(6364136223846793005).wrapping_add(1442695040888963407);
        (self.0 >> 33) % bound
    }
}

// ---- lifecycle ----------------------------------------------------------

#[test]
fn new_queue_is_empty() {
    let q: Queue<i32> = Queue::new();
    assert_eq!(q.len(), 0);
    assert!(q.is_empty());
    assert_eq!(q.peek(), None);
}

#[test]
fn default_is_empty() {
    let q: Queue<i32> = Queue::default();
    assert!(q.is_empty());
}

#[test]
fn dropping_a_queue_drops_every_value_once() {
    let drops = Rc::new(Cell::new(0));
    {
        let mut q = Queue::new();
        for _ in 0..5 {
            q.enqueue(Tracked { drops: Rc::clone(&drops) });
        }
        drop(q.dequeue());
        assert_eq!(drops.get(), 1);
    }
    assert_eq!(drops.get(), 5);
}

// ---- enqueue, peek, dequeue ---------------------------------------------

#[test]
fn enqueue_one_then_peek_and_dequeue() {
    let mut q = Queue::new();
    q.enqueue(42);
    assert_eq!(q.len(), 1);
    assert!(!q.is_empty());
    assert_eq!(q.peek(), Some(&42));
    assert_eq!(q.len(), 1); // peek does not remove
    assert_eq!(q.dequeue(), Some(42));
    assert!(q.is_empty());
}

#[test]
fn dequeue_returns_first_in_first_out() {
    let mut q = Queue::new();
    for i in 1..=5 {
        q.enqueue(i);
        assert_eq!(q.peek(), Some(&1)); // the front stays the first
    }
    assert_eq!(q.len(), 5);
    assert_eq!(drain(&mut q), vec![1, 2, 3, 4, 5]);
}

#[test]
fn dequeue_and_peek_on_empty_queue_return_none() {
    let mut q: Queue<i32> = Queue::new();
    assert_eq!(q.dequeue(), None);
    assert_eq!(q.peek(), None);
    assert!(q.is_empty());
}

#[test]
fn interleaved_operations_keep_order() {
    let mut q = Queue::new();
    q.enqueue(1);
    q.enqueue(2);
    assert_eq!(q.dequeue(), Some(1));
    q.enqueue(3);
    assert_eq!(q.peek(), Some(&2));
    assert_eq!(q.dequeue(), Some(2));
    assert_eq!(q.dequeue(), Some(3));
    assert_eq!(q.dequeue(), None);
    q.enqueue(4);
    assert_eq!(q.peek(), Some(&4));
}

#[test]
fn steady_state_keeps_order() {
    // Two in, one out, many times: a ring buffer wraps around again and
    // again; two stacks move values between them again and again.
    let mut q = Queue::new();
    let mut next_in = 0;
    let mut next_out = 0;
    for _ in 0..1000 {
        q.enqueue(next_in);
        q.enqueue(next_in + 1);
        next_in += 2;
        assert_eq!(q.dequeue(), Some(next_out));
        next_out += 1;
        assert_eq!(q.peek(), Some(&next_out));
    }
    assert_eq!(q.len(), 1000);
}

#[test]
fn every_offset_and_fill() {
    // Starts the front at each offset 0..40, then fills 1..=40 values, so
    // a ring buffer grows while it is wrapped at every possible point.
    for offset in 0..40 {
        for fill in 1..=40 {
            let mut q = Queue::new();
            for i in 0..offset {
                q.enqueue(i);
            }
            for i in 0..offset {
                assert_eq!(q.dequeue(), Some(i));
            }
            for i in 0..fill {
                q.enqueue(100 + i);
            }
            assert_eq!(q.len(), fill as usize);
            assert_eq!(drain(&mut q), (100..100 + fill).collect::<Vec<_>>());
        }
    }
}

#[test]
fn strings_are_owned_by_the_queue() {
    let mut q = Queue::new();
    q.enqueue(String::from("hello"));
    q.enqueue("x".repeat(100));
    assert_eq!(q.dequeue().as_deref(), Some("hello"));
    assert_eq!(q.dequeue(), Some("x".repeat(100)));
}

#[test]
fn many_items() {
    let n = 10_000;
    let mut q = Queue::new();
    for i in 0..n {
        q.enqueue(i);
    }
    assert_eq!(q.len(), n);
    for i in 0..n {
        assert_eq!(q.dequeue(), Some(i));
    }
    assert!(q.is_empty());
}

#[test]
fn long_queue_drops_without_overflowing() {
    // A linked list whose nodes drop recursively overflows the stack here.
    let mut q = Queue::new();
    for i in 0..200_000 {
        q.enqueue(i);
    }
}

#[test]
fn random_operations_match_a_vecdeque() {
    let mut q = Queue::new();
    let mut model = VecDeque::new();
    let mut rng = Rng(2024);
    for _ in 0..20_000 {
        if model.is_empty() || rng.below(5) < 3 {
            let value = rng.below(1000);
            q.enqueue(value);
            model.push_back(value);
        } else {
            assert_eq!(q.dequeue(), model.pop_front());
        }
        assert_eq!(q.len(), model.len());
        assert_eq!(q.peek(), model.front());
    }
}

// ---- clear --------------------------------------------------------------

#[test]
fn clear_drops_every_value_and_keeps_the_queue_usable() {
    let drops = Rc::new(Cell::new(0));
    let mut q = Queue::new();
    for _ in 0..3 {
        q.enqueue(Tracked { drops: Rc::clone(&drops) });
    }
    q.clear();
    assert_eq!(drops.get(), 3);
    assert!(q.is_empty());
    assert!(q.peek().is_none());
    q.clear(); // clearing an empty queue is fine
    q.enqueue(Tracked { drops: Rc::clone(&drops) });
    assert_eq!(q.len(), 1);
}

#[test]
fn clear_then_reuse_keeps_order() {
    let mut q = Queue::new();
    for i in 0..10 {
        q.enqueue(i);
    }
    for _ in 0..7 {
        q.dequeue();
    }
    q.clear();
    for i in 20..25 {
        q.enqueue(i);
    }
    assert_eq!(drain(&mut q), vec![20, 21, 22, 23, 24]);
}

// ---- clone --------------------------------------------------------------

#[test]
fn clone_is_deep_and_independent() {
    let mut a = Queue::new();
    a.enqueue(String::from("x"));
    a.enqueue(String::from("y"));
    let mut b = a.clone();
    assert_eq!(b.len(), 2);
    b.enqueue(String::from("z"));
    assert_eq!(a.len(), 2); // a is unchanged
    assert_eq!(drain(&mut b), vec!["x", "y", "z"]);
    assert_eq!(drain(&mut a), vec!["x", "y"]);
}

#[test]
fn clone_of_a_wrapped_queue_keeps_order() {
    let mut a = Queue::new();
    for i in 0..6 {
        a.enqueue(i);
    }
    for _ in 0..4 {
        a.dequeue();
    }
    for i in 6..10 {
        a.enqueue(i); // a ring buffer has wrapped by now
    }
    let mut b = a.clone();
    b.enqueue(10);
    assert_eq!(drain(&mut b), vec![4, 5, 6, 7, 8, 9, 10]);
    assert_eq!(drain(&mut a), vec![4, 5, 6, 7, 8, 9]);
}

#[test]
fn clone_of_empty_queue() {
    let a: Queue<i32> = Queue::new();
    let mut b = a.clone();
    assert!(b.is_empty());
    b.enqueue(1);
    assert!(a.is_empty());
}
