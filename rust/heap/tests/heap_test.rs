//! Tests for the Heap ADT. They use only the crate's public API; a sorted
//! copy of the inputs and `BTreeMap` (as a multiset) serve as models. Equal
//! values may come out in any order, so the tests compare values only.

use heap::{Heap, HeapKind, KindMismatch, heap_sort};
use std::cell::Cell;
use std::cmp::{Ordering, Reverse};
use std::collections::BTreeMap;
use std::rc::Rc;

const BOTH_KINDS: [HeapKind; 2] = [HeapKind::Min, HeapKind::Max];

// ---- helpers ------------------------------------------------------------

/// Pops every value; returns them in the order they came out.
fn drain<T: Ord>(h: &mut Heap<T>) -> Vec<T> {
    let mut out = Vec::new();
    while let Some(v) = h.pop() {
        out.push(v);
    }
    out
}

/// `values` in the order a heap of this kind hands them out.
fn in_heap_order(mut values: Vec<i32>, kind: HeapKind) -> Vec<i32> {
    values.sort();
    if kind == HeapKind::Max {
        values.reverse();
    }
    values
}

fn make_heap(kind: HeapKind, values: &[i32]) -> Heap<i32> {
    let mut h = Heap::new(kind);
    for &v in values {
        h.push(v);
    }
    h
}

/// A multiset: value -> how many times it is in.
struct Multiset(BTreeMap<u64, usize>, usize);

impl Multiset {
    fn insert(&mut self, v: u64) {
        *self.0.entry(v).or_insert(0) += 1;
        self.1 += 1;
    }
    fn top(&self, kind: HeapKind) -> Option<u64> {
        match kind {
            HeapKind::Min => self.0.keys().next().copied(),
            HeapKind::Max => self.0.keys().next_back().copied(),
        }
    }
    fn take_top(&mut self, kind: HeapKind) -> Option<u64> {
        let v = self.top(kind)?;
        let count = self.0.get_mut(&v).unwrap();
        *count -= 1;
        if *count == 0 {
            self.0.remove(&v);
        }
        self.1 -= 1;
        Some(v)
    }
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
fn new_heaps_are_empty() {
    let min: Heap<i32> = Heap::new(HeapKind::Min);
    let max: Heap<i32> = Heap::new(HeapKind::Max);
    let by_default: Heap<i32> = Heap::default();
    assert_eq!(min.len(), 0);
    assert!(min.is_empty());
    assert!(max.is_empty());
    assert_eq!(min.kind(), HeapKind::Min);
    assert_eq!(max.kind(), HeapKind::Max);
    assert_eq!(by_default.kind(), HeapKind::Min);
}

#[test]
fn pop_peek_and_replace_on_empty_heap() {
    let mut h = Heap::new(HeapKind::Max);
    assert_eq!(h.pop(), None);
    assert_eq!(h.peek(), None);
    assert_eq!(h.replace(5), Err(5)); // handed back, not added
    assert!(h.is_empty());
}

#[test]
fn dropping_a_heap_drops_every_value_once() {
    let drops = Rc::new(Cell::new(0));
    {
        let mut h = Heap::new(HeapKind::Max);
        for key in [5, 3, 8, 1, 4] {
            h.push(Tracked { key, drops: Rc::clone(&drops) });
        }
        assert_eq!(h.pop().map(|t| t.key), Some(8));
        assert_eq!(drops.get(), 1);
    }
    assert_eq!(drops.get(), 5);
}

// ---- push, peek, pop ----------------------------------------------------

#[test]
fn min_heap_puts_the_smallest_on_top() {
    let values = vec![50, 30, 70, 20, 40, 60, 10];
    let mut h = make_heap(HeapKind::Min, &values);
    assert_eq!(h.len(), 7);
    assert_eq!(h.peek(), Some(&10));
    assert_eq!(h.len(), 7); // peek does not remove
    assert_eq!(drain(&mut h), in_heap_order(values, HeapKind::Min));
}

#[test]
fn max_heap_puts_the_largest_on_top() {
    let values = vec![50, 30, 70, 20, 40, 60, 10];
    let mut h = make_heap(HeapKind::Max, &values);
    assert_eq!(h.peek(), Some(&70));
    assert_eq!(drain(&mut h), in_heap_order(values, HeapKind::Max));
}

#[test]
fn top_follows_each_push() {
    let values = [50, 30, 40, 10, 20, 90];
    let min_top = [50, 30, 30, 10, 10, 10];
    let max_top = [50, 50, 50, 50, 50, 90];
    let mut min = Heap::new(HeapKind::Min);
    let mut max = Heap::new(HeapKind::Max);
    for i in 0..values.len() {
        min.push(values[i]);
        max.push(values[i]);
        assert_eq!(min.peek(), Some(&min_top[i]));
        assert_eq!(max.peek(), Some(&max_top[i]));
    }
}

#[test]
fn equal_values_all_come_out() {
    let values = vec![5, 5, 5, 1, 1, 9, 9, 5];
    for kind in BOTH_KINDS {
        let mut h = make_heap(kind, &values);
        assert_eq!(drain(&mut h), in_heap_order(values.clone(), kind));
    }
}

#[test]
fn strings_both_kinds() {
    let words = ["pear", "apple", "fig", "banana", "kiwi"];
    let mut min = Heap::new(HeapKind::Min);
    let mut max = Heap::new(HeapKind::Max);
    for w in words {
        min.push(String::from(w));
        max.push(String::from(w));
    }
    assert_eq!(drain(&mut min), vec!["apple", "banana", "fig", "kiwi", "pear"]);
    assert_eq!(drain(&mut max), vec!["pear", "kiwi", "fig", "banana", "apple"]);
}

#[test]
fn every_size_up_to_64_both_kinds() {
    let mut rng = Rng(7);
    for kind in BOTH_KINDS {
        for n in 1..=64 {
            let values = rng.values(n, 20);
            let mut h = make_heap(kind, &values);
            assert_eq!(h.len(), n);
            assert_eq!(drain(&mut h), in_heap_order(values, kind));
        }
    }
}

#[test]
fn many_items() {
    let values = Rng(99).values(10_000, 1_000_000);
    let mut h = make_heap(HeapKind::Max, &values);
    assert_eq!(drain(&mut h), in_heap_order(values, HeapKind::Max));
}

// ---- building from a vector ---------------------------------------------

#[test]
fn from_vec() {
    let values = vec![50, 30, 70, 20, 40, 60, 10];
    let mut h = Heap::from_vec(HeapKind::Max, values.clone());
    assert_eq!(h.len(), 7);
    assert_eq!(h.kind(), HeapKind::Max);
    assert_eq!(h.peek(), Some(&70));
    assert_eq!(drain(&mut h), in_heap_order(values, HeapKind::Max));
}

#[test]
fn from_vec_every_size_up_to_64_both_kinds() {
    let mut rng = Rng(11);
    for kind in BOTH_KINDS {
        for n in 0..=64 {
            let values = rng.values(n, 20);
            let mut h = Heap::from_vec(kind, values.clone());
            assert_eq!(drain(&mut h), in_heap_order(values, kind));
        }
    }
}

#[test]
fn from_empty_vec_then_push() {
    let mut h = Heap::from_vec(HeapKind::Min, Vec::new());
    assert!(h.is_empty());
    h.push(1);
    assert_eq!(h.pop(), Some(1));
}

// ---- replace ------------------------------------------------------------

#[test]
fn replace_returns_the_old_top_and_adds_the_value() {
    let mut h = make_heap(HeapKind::Min, &[20, 50, 30]);
    assert_eq!(h.replace(40), Ok(20));
    assert_eq!(h.len(), 3);
    assert_eq!(drain(&mut h), vec![30, 40, 50]);
}

#[test]
fn replace_with_a_new_top() {
    // Unlike pushpop, replace returns the old top even if value is better.
    let mut h = make_heap(HeapKind::Min, &[20, 50, 30]);
    assert_eq!(h.replace(5), Ok(20));
    assert_eq!(h.peek(), Some(&5));
    assert_eq!(drain(&mut h), vec![5, 30, 50]);
}

#[test]
fn replace_on_max_heap() {
    let mut h = make_heap(HeapKind::Max, &[20, 50, 30]);
    assert_eq!(h.replace(10), Ok(50));
    assert_eq!(drain(&mut h), vec![30, 20, 10]);
}

// ---- pushpop ------------------------------------------------------------

#[test]
fn pushpop_returns_the_old_top_when_value_is_worse() {
    let mut h = make_heap(HeapKind::Min, &[20, 50, 30]);
    assert_eq!(h.pushpop(40), 20);
    assert_eq!(h.len(), 3);
    assert_eq!(h.peek(), Some(&30));
    assert_eq!(drain(&mut h), vec![30, 40, 50]);
}

#[test]
fn pushpop_returns_the_value_when_it_would_be_on_top() {
    let mut h = make_heap(HeapKind::Min, &[20, 50, 30]);
    assert_eq!(h.pushpop(5), 5); // straight back out
    assert_eq!(h.len(), 3);
    assert_eq!(drain(&mut h), vec![20, 30, 50]); // unchanged
}

#[test]
fn pushpop_on_empty_heap_returns_the_value() {
    let mut h = Heap::new(HeapKind::Max);
    assert_eq!(h.pushpop(5), 5);
    assert!(h.is_empty());
}

#[test]
fn pushpop_on_max_heap() {
    let mut h = make_heap(HeapKind::Max, &[20, 50, 30]);
    assert_eq!(h.pushpop(60), 60);
    assert_eq!(h.pushpop(40), 50);
    assert_eq!(h.peek(), Some(&40));
    assert_eq!(drain(&mut h), vec![40, 30, 20]);
}

#[test]
fn pushpop_with_a_tie_returns_an_equal_value() {
    let mut h = make_heap(HeapKind::Min, &[20, 50]);
    assert_eq!(h.pushpop(20), 20); // either 20 may come out
    assert_eq!(h.len(), 2);
    assert_eq!(drain(&mut h), vec![20, 50]);
}

// ---- random operations --------------------------------------------------

#[test]
fn random_operations_match_a_multiset() {
    // Mixes push, pop, replace and pushpop at random on a min heap and a
    // max heap, checking every result against a multiset.
    for kind in BOTH_KINDS {
        let mut h = Heap::new(kind);
        let mut model = Multiset(BTreeMap::new(), 0);
        let mut rng = Rng(2024);
        for _ in 0..20_000 {
            let op = if model.1 == 0 { 0 } else { rng.below(10) };
            let v = rng.below(100);
            match op {
                0..=3 => {
                    h.push(v);
                    model.insert(v);
                }
                4..=6 => assert_eq!(h.pop(), model.take_top(kind)),
                7..=8 => {
                    let old = model.take_top(kind).unwrap();
                    model.insert(v);
                    assert_eq!(h.replace(v), Ok(old));
                }
                _ => {
                    model.insert(v);
                    assert_eq!(Some(h.pushpop(v)), model.take_top(kind));
                }
            }
            assert_eq!(h.len(), model.1);
            assert_eq!(h.peek().copied(), model.top(kind));
        }
    }
}

// ---- merge --------------------------------------------------------------

#[test]
fn merge_moves_every_value() {
    let mut h = make_heap(HeapKind::Min, &[50, 30, 70]);
    let mut other = make_heap(HeapKind::Min, &[20, 40, 60, 10, 80]);
    assert_eq!(h.merge(&mut other), Ok(()));
    assert_eq!(h.len(), 8);
    assert!(other.is_empty());
    other.push(5); // other still works
    assert_eq!(other.pop(), Some(5));
    assert_eq!(drain(&mut h), vec![10, 20, 30, 40, 50, 60, 70, 80]);
}

#[test]
fn merge_with_empty_heaps() {
    let mut h = make_heap(HeapKind::Max, &[3, 1, 2]);
    let mut empty = Heap::new(HeapKind::Max);
    let mut target = Heap::new(HeapKind::Max);
    assert_eq!(h.merge(&mut empty), Ok(())); // nothing to move
    assert_eq!(h.len(), 3);
    assert_eq!(target.merge(&mut h), Ok(())); // into an empty heap
    assert!(h.is_empty());
    assert_eq!(drain(&mut target), vec![3, 2, 1]);
}

#[test]
fn merge_large_heaps() {
    let values = Rng(31).values(10_000, 1_000_000);
    let mut h = make_heap(HeapKind::Max, &values[..3000]);
    let mut other = make_heap(HeapKind::Max, &values[3000..]);
    assert_eq!(h.merge(&mut other), Ok(()));
    assert_eq!(drain(&mut h), in_heap_order(values, HeapKind::Max));
}

#[test]
fn merge_moves_values_without_cloning_or_dropping() {
    let drops = Rc::new(Cell::new(0));
    let mut a = Heap::new(HeapKind::Min);
    let mut b = Heap::new(HeapKind::Min);
    for key in [5, 1, 9] {
        a.push(Tracked { key, drops: Rc::clone(&drops) });
        b.push(Tracked { key: key + 1, drops: Rc::clone(&drops) });
    }
    assert_eq!(a.merge(&mut b), Ok(())); // Tracked has no Clone: moved
    assert_eq!(drops.get(), 0);
    let keys: Vec<i32> = drain(&mut a).iter().map(|t| t.key).collect();
    assert_eq!(keys, vec![1, 2, 5, 6, 9, 10]);
}

#[test]
fn merge_of_different_kinds_changes_nothing() {
    let mut min = make_heap(HeapKind::Min, &[1, 2]);
    let mut max = make_heap(HeapKind::Max, &[3, 4]);
    assert_eq!(min.merge(&mut max), Err(KindMismatch));
    assert_eq!(max.merge(&mut min), Err(KindMismatch));
    assert_eq!(drain(&mut min), vec![1, 2]);
    assert_eq!(drain(&mut max), vec![4, 3]);
    assert!(!KindMismatch.to_string().is_empty());
}

// ---- clear --------------------------------------------------------------

#[test]
fn clear_empties_the_heap_and_keeps_it_usable() {
    let mut h = make_heap(HeapKind::Max, &[3, 1, 2]);
    h.clear();
    assert!(h.is_empty());
    assert_eq!(h.kind(), HeapKind::Max);
    assert_eq!(h.peek(), None);
    h.clear(); // clearing an empty heap is fine
    h.push(8);
    h.push(9);
    assert_eq!(drain(&mut h), vec![9, 8]);
}

#[test]
fn clear_drops_every_value() {
    let drops = Rc::new(Cell::new(0));
    let mut h = Heap::new(HeapKind::Min);
    for key in [3, 1, 2] {
        h.push(Tracked { key, drops: Rc::clone(&drops) });
    }
    h.clear();
    assert_eq!(drops.get(), 3);
}

// ---- clone --------------------------------------------------------------

#[test]
fn clone_is_deep_and_keeps_the_kind() {
    let mut a = make_heap(HeapKind::Max, &[5, 3, 8]);
    let mut b = a.clone();
    assert_eq!(b.kind(), HeapKind::Max);
    b.push(10);
    assert_eq!(a.len(), 3);
    assert_eq!(drain(&mut b), vec![10, 8, 5, 3]);
    assert_eq!(drain(&mut a), vec![8, 5, 3]);
}

#[test]
fn clone_of_empty_heap() {
    let a: Heap<String> = Heap::new(HeapKind::Max);
    let mut b = a.clone();
    assert!(b.is_empty());
    assert_eq!(b.kind(), HeapKind::Max);
    b.push(String::from("x"));
    assert!(a.is_empty());
}

// ---- heap_sort ----------------------------------------------------------

#[test]
fn sort_a_small_slice() {
    let mut values = vec![50, 30, 70, 20, 40, 60, 10];
    heap_sort(&mut values);
    assert_eq!(values, vec![10, 20, 30, 40, 50, 60, 70]);
}

#[test]
fn sort_every_size_up_to_64() {
    let mut rng = Rng(3);
    for n in 0..=64 {
        let mut values = rng.values(n, 20);
        let expected = in_heap_order(values.clone(), HeapKind::Min);
        heap_sort(&mut values);
        assert_eq!(values, expected);
    }
}

#[test]
fn sort_special_orders() {
    let n = 200;
    let ascending: Vec<i32> = (0..n).collect();
    let descending: Vec<i32> = (0..n).rev().collect();
    let equal = vec![7; n as usize];
    for mut values in [ascending, descending, equal] {
        let expected = in_heap_order(values.clone(), HeapKind::Min);
        heap_sort(&mut values);
        assert_eq!(values, expected);
    }
}

#[test]
fn sort_part_of_a_slice() {
    let mut values = [9, 8, 7, 6, 5, 4, 3];
    heap_sort(&mut values[2..5]);
    assert_eq!(values, [9, 8, 5, 6, 7, 4, 3]);
}

#[test]
fn sort_descending_with_reverse() {
    let mut values: Vec<Reverse<i32>> = [3, 9, 1, 7, 5].into_iter().map(Reverse).collect();
    heap_sort(&mut values);
    assert_eq!(values.into_iter().map(|r| r.0).collect::<Vec<_>>(), vec![9, 7, 5, 3, 1]);
}

#[test]
fn sort_strings() {
    let mut words: Vec<String> =
        ["pear", "apple", "fig", "kiwi"].map(String::from).into_iter().chain(["b".repeat(100)]).collect();
    heap_sort(&mut words);
    assert_eq!(words, vec!["apple".to_string(), "b".repeat(100), "fig".into(), "kiwi".into(), "pear".into()]);
}

#[test]
fn sort_many_items() {
    let mut values = Rng(77).values(10_000, 1_000_000);
    let expected = in_heap_order(values.clone(), HeapKind::Min);
    heap_sort(&mut values);
    assert_eq!(values, expected);
}
