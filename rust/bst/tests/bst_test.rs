//! Tests for the Bst ADT. They use only the crate's public API; a
//! `BTreeSet` serves as the model the tree is checked against. The shape
//! is checked through the traversals (preorder fixes the shape).

use bst::Bst;
use std::cell::Cell;
use std::cmp::{Ordering, Reverse};
use std::collections::BTreeSet;
use std::rc::Rc;

// ---- helpers ------------------------------------------------------------

fn inorder<T: Clone + Ord>(t: &Bst<T>) -> Vec<T> {
    let mut out = Vec::new();
    t.inorder(|v| out.push(v.clone()));
    out
}

fn preorder<T: Clone + Ord>(t: &Bst<T>) -> Vec<T> {
    let mut out = Vec::new();
    t.preorder(|v| out.push(v.clone()));
    out
}

fn postorder<T: Clone + Ord>(t: &Bst<T>) -> Vec<T> {
    let mut out = Vec::new();
    t.postorder(|v| out.push(v.clone()));
    out
}

fn levelorder<T: Clone + Ord>(t: &Bst<T>) -> Vec<T> {
    let mut out = Vec::new();
    t.levelorder(|v| out.push(v.clone()));
    out
}

fn make_tree(values: &[i32]) -> Bst<i32> {
    let mut t = Bst::new();
    for &v in values {
        assert!(t.insert(v), "insert {v}");
    }
    t
}

/// Shape:      50
///          30     70
///        20  40  60  80
const BALANCED_7: [i32; 7] = [50, 30, 70, 20, 40, 60, 80];

/// A string ordered by its length only, so two strings can be "equal".
#[derive(Clone, Debug, PartialEq, Eq)]
struct ByLen(String);

impl Ord for ByLen {
    fn cmp(&self, other: &Self) -> Ordering {
        self.0.len().cmp(&other.0.len())
    }
}

impl PartialOrd for ByLen {
    fn partial_cmp(&self, other: &Self) -> Option<Ordering> {
        Some(self.cmp(other))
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
}

// ---- lifecycle ----------------------------------------------------------

#[test]
fn new_tree_is_empty() {
    let t: Bst<i32> = Bst::new();
    assert_eq!(t.len(), 0);
    assert!(t.is_empty());
    assert_eq!(t.height(), 0);
    assert_eq!(t.min(), None);
    assert_eq!(t.max(), None);
    assert!(!t.contains(&1));
    assert_eq!(t.get(&1), None);
}

#[test]
fn default_is_empty() {
    let t: Bst<i32> = Bst::default();
    assert!(t.is_empty());
}

#[test]
fn traversals_of_empty_tree_visit_nothing() {
    let t: Bst<i32> = Bst::new();
    let mut calls = 0;
    t.inorder(|_| calls += 1);
    t.preorder(|_| calls += 1);
    t.postorder(|_| calls += 1);
    t.levelorder(|_| calls += 1);
    assert_eq!(calls, 0);
}

#[test]
fn dropping_a_tree_drops_every_value_once() {
    let drops = Rc::new(Cell::new(0));
    {
        let mut t = Bst::new();
        for key in [5, 3, 8, 1, 4] {
            assert!(t.insert(Tracked { key, drops: Rc::clone(&drops) }));
        }
        assert!(!t.insert(Tracked { key: 3, drops: Rc::clone(&drops) }));
        assert_eq!(drops.get(), 1); // the duplicate was dropped at once
        let removed = t.remove(&Tracked { key: 5, drops: Rc::clone(&drops) });
        assert_eq!(drops.get(), 2); // the probe passed to remove
        assert_eq!(removed.map(|r| r.key), Some(5));
        assert_eq!(drops.get(), 3); // the removed value, dropped by us
    }
    assert_eq!(drops.get(), 7); // and the 4 left in the tree
}

// ---- insert and look up -------------------------------------------------

#[test]
fn insert_one() {
    let mut t = Bst::new();
    assert!(t.insert(42));
    assert_eq!(t.len(), 1);
    assert_eq!(t.height(), 1);
    assert!(t.contains(&42));
    assert_eq!(t.min(), Some(&42));
    assert_eq!(t.max(), Some(&42));
}

#[test]
fn insert_rejects_an_equal_value() {
    let mut t = make_tree(&BALANCED_7);
    assert!(!t.insert(40));
    assert!(!t.insert(50));
    assert_eq!(t.len(), 7);
    assert_eq!(preorder(&t), vec![50, 30, 20, 40, 70, 60, 80]); // unchanged
}

#[test]
fn contains_and_get() {
    let t = make_tree(&BALANCED_7);
    for v in BALANCED_7 {
        assert!(t.contains(&v));
        assert_eq!(t.get(&v), Some(&v));
    }
    for v in [0, 25, 55, 90] {
        assert!(!t.contains(&v));
        assert_eq!(t.get(&v), None);
    }
}

#[test]
fn min_and_max() {
    let t = make_tree(&BALANCED_7);
    assert_eq!(t.min(), Some(&20));
    assert_eq!(t.max(), Some(&80));
    let chain = make_tree(&[3, 2, 1]);
    assert_eq!(chain.min(), Some(&1));
    assert_eq!(chain.max(), Some(&3)); // the root has no right child
}

#[test]
fn string_tree_searched_with_str() {
    let mut t = Bst::new();
    for w in ["pear", "apple", "fig", "kiwi"] {
        assert!(t.insert(String::from(w)));
    }
    assert!(t.contains("fig")); // &str, through Borrow
    assert!(!t.contains("plum"));
    assert_eq!(t.get("kiwi").map(String::as_str), Some("kiwi"));
    assert_eq!(inorder(&t), vec!["apple", "fig", "kiwi", "pear"]);
    assert_eq!(t.remove("apple").as_deref(), Some("apple"));
    assert_eq!(t.min().map(String::as_str), Some("fig"));
}

#[test]
fn get_returns_the_stored_value() {
    // ByLen orders by length, so "aa" and "zz" are the same value.
    let mut t = Bst::new();
    assert!(t.insert(ByLen("aa".into())));
    assert!(!t.insert(ByLen("zz".into()))); // equal: rejected
    assert!(t.insert(ByLen("abc".into())));
    assert_eq!(t.get(&ByLen("zz".into())), Some(&ByLen("aa".into())));
    assert_eq!(t.remove(&ByLen("xx".into())), Some(ByLen("aa".into())));
}

#[test]
fn reverse_order() {
    let mut t = Bst::new();
    for v in BALANCED_7 {
        assert!(t.insert(Reverse(v)));
    }
    let values: Vec<i32> = inorder(&t).into_iter().map(|r| r.0).collect();
    assert_eq!(values, vec![80, 70, 60, 50, 40, 30, 20]);
    assert_eq!(t.min(), Some(&Reverse(80)));
    // 30 orders after 50 now, so it went right
    assert_eq!(preorder(&t).into_iter().map(|r| r.0).collect::<Vec<_>>(),
               vec![50, 70, 80, 60, 30, 40, 20]);
}

// ---- traversals and height ----------------------------------------------

#[test]
fn traversal_orders_of_a_balanced_tree() {
    let t = make_tree(&BALANCED_7);
    assert_eq!(inorder(&t), vec![20, 30, 40, 50, 60, 70, 80]);
    assert_eq!(preorder(&t), vec![50, 30, 20, 40, 70, 60, 80]);
    assert_eq!(postorder(&t), vec![20, 40, 30, 60, 80, 70, 50]);
    assert_eq!(levelorder(&t), vec![50, 30, 70, 20, 40, 60, 80]);
    assert_eq!(t.height(), 3);
}

#[test]
fn traversal_orders_of_an_uneven_tree() {
    //        50
    //      30  70
    //    20      80
    //  10
    let t = make_tree(&[50, 30, 70, 20, 80, 10]);
    assert_eq!(levelorder(&t), vec![50, 30, 70, 20, 80, 10]);
    assert_eq!(preorder(&t), vec![50, 30, 20, 10, 70, 80]);
    assert_eq!(postorder(&t), vec![10, 20, 30, 80, 70, 50]);
    assert_eq!(t.height(), 4);
}

#[test]
fn sorted_inserts_make_a_chain() {
    let n = 1000;
    let values: Vec<i32> = (0..n).collect();
    let mut t = make_tree(&values);
    assert_eq!(t.height(), n as usize);
    assert_eq!(inorder(&t), values);
    assert_eq!(levelorder(&t), values);
    assert_eq!(t.min(), Some(&0));
    assert_eq!(t.max(), Some(&(n - 1)));
    for v in 0..n {
        assert_eq!(t.remove(&v), Some(v)); // always the root
    }
    assert!(t.is_empty());
    assert_eq!(t.height(), 0);
}

// ---- remove -------------------------------------------------------------

#[test]
fn remove_a_leaf() {
    let mut t = make_tree(&BALANCED_7);
    assert_eq!(t.remove(&20), Some(20));
    assert_eq!(t.len(), 6);
    assert!(!t.contains(&20));
    assert_eq!(preorder(&t), vec![50, 30, 40, 70, 60, 80]);
}

#[test]
fn remove_a_node_with_only_a_left_child() {
    let mut t = make_tree(&[50, 30, 70, 20]);
    assert_eq!(t.remove(&30), Some(30));
    assert_eq!(preorder(&t), vec![50, 20, 70]);
}

#[test]
fn remove_a_node_with_only_a_right_child() {
    let mut t = make_tree(&[50, 30, 70, 40]);
    assert_eq!(t.remove(&30), Some(30));
    assert_eq!(preorder(&t), vec![50, 40, 70]);
}

#[test]
fn remove_a_node_with_two_children_uses_the_successor() {
    let mut t = make_tree(&BALANCED_7);
    assert_eq!(t.remove(&50), Some(50));
    assert_eq!(preorder(&t), vec![60, 30, 20, 40, 70, 80]);
    assert_eq!(t.remove(&30), Some(30));
    assert_eq!(preorder(&t), vec![60, 40, 20, 70, 80]);
}

#[test]
fn remove_when_the_successor_has_a_right_child() {
    //      50                60
    //   30    70    ->    30    70
    //       60  80            65  80
    //         65
    let mut t = make_tree(&[50, 30, 70, 60, 80, 65]);
    assert_eq!(t.remove(&50), Some(50));
    assert_eq!(preorder(&t), vec![60, 30, 70, 65, 80]);
    assert_eq!(t.len(), 5);
}

#[test]
fn remove_when_the_successor_is_the_right_child() {
    let mut t = make_tree(&[50, 30, 70, 80]);
    assert_eq!(t.remove(&50), Some(50));
    assert_eq!(preorder(&t), vec![70, 30, 80]);
}

#[test]
fn remove_the_root_until_empty() {
    let mut t = make_tree(&BALANCED_7);
    let mut model: BTreeSet<i32> = BALANCED_7.into_iter().collect();
    while let Some(&root) = preorder(&t).first() {
        assert_eq!(t.remove(&root), Some(root));
        model.remove(&root);
        assert_eq!(inorder(&t), model.iter().copied().collect::<Vec<_>>());
    }
    assert!(t.is_empty());
    assert!(t.insert(1)); // still usable
}

#[test]
fn remove_a_missing_value_changes_nothing() {
    let mut t = make_tree(&BALANCED_7);
    assert_eq!(t.remove(&55), None);
    assert_eq!(t.remove(&10), None);
    assert_eq!(t.len(), 7);
    assert_eq!(preorder(&t), vec![50, 30, 20, 40, 70, 60, 80]);
    let mut empty: Bst<i32> = Bst::new();
    assert_eq!(empty.remove(&1), None);
}

#[test]
fn random_operations_match_a_btreeset() {
    let mut t = Bst::new();
    let mut model = BTreeSet::new();
    let mut rng = Rng(2024);
    for _ in 0..5000 {
        let v = rng.below(200) as i32;
        match rng.below(5) {
            0..=1 => assert_eq!(t.insert(v), model.insert(v)),
            2..=3 => assert_eq!(t.remove(&v), model.take(&v)),
            _ => assert_eq!(t.contains(&v), model.contains(&v)),
        }
        assert_eq!(t.len(), model.len());
        assert_eq!(t.min(), model.first());
        assert_eq!(t.max(), model.last());
        assert_eq!(inorder(&t), model.iter().copied().collect::<Vec<_>>());
    }
}

// ---- clear --------------------------------------------------------------

#[test]
fn clear_drops_every_value_and_keeps_the_tree_usable() {
    let drops = Rc::new(Cell::new(0));
    let mut t = Bst::new();
    for key in [2, 1, 3] {
        t.insert(Tracked { key, drops: Rc::clone(&drops) });
    }
    t.clear();
    assert_eq!(drops.get(), 3);
    assert!(t.is_empty());
    assert_eq!(t.height(), 0);
    t.clear(); // clearing an empty tree is fine
    let mut ints = make_tree(&BALANCED_7);
    ints.clear();
    assert!(ints.insert(5));
    assert_eq!(preorder(&ints), vec![5]);
}

// ---- clone --------------------------------------------------------------

#[test]
fn clone_keeps_the_shape() {
    let t = make_tree(&[50, 30, 70, 20, 80, 10]);
    let c = t.clone();
    assert_eq!(preorder(&c), preorder(&t));
    assert_eq!(levelorder(&c), levelorder(&t));
    assert_eq!(c.height(), 4);
    assert_eq!(c.len(), 6);
}

#[test]
fn clone_is_deep_and_independent() {
    let mut a = make_tree(&BALANCED_7);
    let mut b = a.clone();
    assert!(b.insert(65));
    assert_eq!(b.remove(&50), Some(50));
    assert!(!a.contains(&65));
    assert!(a.contains(&50));
    assert_eq!(preorder(&a), vec![50, 30, 20, 40, 70, 60, 80]);
    a.clear();
    assert_eq!(b.len(), 7);
}

#[test]
fn clone_of_empty_tree() {
    let a: Bst<String> = Bst::new();
    let mut b = a.clone();
    assert!(b.is_empty());
    assert!(b.insert("x".into()));
    assert!(a.is_empty());
}
