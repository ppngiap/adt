//! Tests for the HashTable ADT. They use only the crate's public API; a
//! `BTreeMap` serves as the model the table is checked against. `ModHash`
//! is a hasher that tests pass in to make keys collide on purpose.

use hashtable::HashTable;
use std::cell::Cell;
use std::collections::BTreeMap;
use std::hash::{BuildHasher, Hasher};
use std::rc::Rc;

// ---- helpers ------------------------------------------------------------

/// Builds hashers whose hash is the key modulo `self.0`: `ModHash(1)`
/// sends every key to the same hash.
#[derive(Clone)]
struct ModHash(u64);

struct ModHasher {
    modulus: u64,
    hash: u64,
}

impl BuildHasher for ModHash {
    type Hasher = ModHasher;
    fn build_hasher(&self) -> ModHasher {
        ModHasher { modulus: self.0, hash: 0 }
    }
}

impl Hasher for ModHasher {
    fn finish(&self) -> u64 {
        self.hash % self.modulus
    }
    fn write(&mut self, bytes: &[u8]) {
        for &b in bytes {
            self.hash = self.hash.wrapping_mul(31).wrapping_add(u64::from(b));
        }
    }
    fn write_i32(&mut self, i: i32) {
        self.hash = u64::from(i as u32);
    }
}

/// Checks the load-factor contract.
#[track_caller]
fn check_load<K, V, S>(t: &HashTable<K, V, S>, peak: usize) {
    assert!(t.len() * 4 <= t.bucket_count() * 3, "len {} > 0.75 * {} buckets", t.len(), t.bucket_count());
    assert!(t.bucket_count() <= 16 * peak.max(1), "{} buckets for a peak of {peak}", t.bucket_count());
}

/// Every entry, sorted by key.
fn entries<K: Clone + Ord, V: Clone, S>(t: &HashTable<K, V, S>) -> Vec<(K, V)> {
    let mut out = Vec::new();
    t.for_each(|k, v| out.push((k.clone(), v.clone())));
    out.sort_by(|a, b| a.0.cmp(&b.0));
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
fn new_table_is_empty() {
    let t: HashTable<i32, i32> = HashTable::new();
    assert_eq!(t.len(), 0);
    assert!(t.is_empty());
    assert_eq!(t.get(&1), None);
    assert!(!t.contains_key(&1));
    check_load(&t, 0);
    let mut visits = 0;
    t.for_each(|_, _| visits += 1);
    assert_eq!(visits, 0);
}

#[test]
fn default_and_with_hasher_are_empty() {
    let a: HashTable<i32, i32> = HashTable::default();
    let b: HashTable<i32, i32, ModHash> = HashTable::with_hasher(ModHash(7));
    assert!(a.is_empty());
    assert!(b.is_empty());
    check_load(&b, 0);
}

#[test]
fn dropping_a_table_drops_every_value_once() {
    let drops = Rc::new(Cell::new(0));
    {
        let mut t = HashTable::new();
        for k in 0..5 {
            t.insert(k, Tracked { drops: Rc::clone(&drops) });
        }
        let old = t.insert(2, Tracked { drops: Rc::clone(&drops) });
        assert!(old.is_some());
        drop(old); // the replaced value was handed back to us
        assert_eq!(drops.get(), 1);
        drop(t.remove(&4));
        assert_eq!(drops.get(), 2);
    }
    assert_eq!(drops.get(), 6);
}

// ---- insert and look up -------------------------------------------------

#[test]
fn insert_new_keys() {
    let mut t = HashTable::new();
    assert_eq!(t.insert(1, "one"), None);
    assert_eq!(t.insert(2, "two"), None);
    assert_eq!(t.len(), 2);
    assert_eq!(t.get(&1), Some(&"one"));
    assert_eq!(t.get(&2), Some(&"two"));
    assert_eq!(t.get(&3), None);
    assert!(t.contains_key(&2));
    assert!(!t.contains_key(&3));
    check_load(&t, 2);
}

#[test]
fn insert_existing_key_replaces_the_value() {
    let mut t = HashTable::new();
    t.insert(1, String::from("one"));
    assert_eq!(t.insert(1, String::from("uno")), Some(String::from("one")));
    assert_eq!(t.len(), 1);
    assert_eq!(t.get(&1).map(String::as_str), Some("uno"));
}

#[test]
fn get_mut_changes_a_value_in_place() {
    let mut t = HashTable::new();
    t.insert("a", 1);
    *t.get_mut("a").unwrap() += 10;
    assert_eq!(t.get("a"), Some(&11));
    assert_eq!(t.get_mut("b"), None);
}

#[test]
fn string_keys_searched_with_str() {
    let mut t = HashTable::new();
    t.insert(String::from("apple"), 1);
    t.insert(String::from("pear"), 2);
    assert_eq!(t.get("apple"), Some(&1)); // &str, through Borrow
    assert!(t.contains_key("pear"));
    assert_eq!(t.remove("apple"), Some(1));
    assert_eq!(t.get("apple"), None);
    assert_eq!(t.len(), 1);
}

#[test]
fn remove_returns_the_value() {
    let mut t = HashTable::new();
    for k in 0..10 {
        t.insert(k, k * 100);
    }
    assert_eq!(t.remove(&3), Some(300));
    assert_eq!(t.remove(&3), None); // already gone
    assert_eq!(t.remove(&42), None);
    assert_eq!(t.len(), 9);
    assert!(!t.contains_key(&3));
    for k in (0..10).filter(|&k| k != 3) {
        assert_eq!(t.get(&k), Some(&(k * 100)));
    }
}

#[test]
fn remove_everything_then_reuse() {
    let mut t = HashTable::new();
    for k in 0..100 {
        t.insert(k, k);
    }
    for k in 0..100 {
        assert_eq!(t.remove(&k), Some(k));
    }
    assert!(t.is_empty());
    check_load(&t, 100);
    for k in 0..100 {
        assert_eq!(t.insert(k, -k), None);
    }
    assert_eq!(t.len(), 100);
    assert_eq!(t.get(&50), Some(&-50));
}

#[test]
fn for_each_visits_every_entry_once() {
    let mut t = HashTable::new();
    for k in 0..50 {
        t.insert(k, k * 2);
    }
    t.remove(&10);
    let expected: Vec<(i32, i32)> = (0..50).filter(|&k| k != 10).map(|k| (k, k * 2)).collect();
    assert_eq!(entries(&t), expected);
}

// ---- growth -------------------------------------------------------------

#[test]
fn grows_and_keeps_every_entry() {
    let mut t = HashTable::new();
    for k in 0..10_000 {
        assert_eq!(t.insert(k, k + 1), None);
        check_load(&t, (k + 1) as usize);
    }
    assert_eq!(t.len(), 10_000);
    for k in 0..10_000 {
        assert_eq!(t.get(&k), Some(&(k + 1)));
    }
}

#[test]
fn churn_does_not_grow_without_bound() {
    // Never more than 9 entries, but 100,000 different keys come and go:
    // tombstones must not pile up and force the table to keep growing.
    let window = 8;
    let mut t = HashTable::new();
    for k in 0..100_000 {
        t.insert(k, k);
        if k >= window {
            assert_eq!(t.remove(&(k - window)), Some(k - window));
        }
        check_load(&t, window as usize + 1);
    }
    assert_eq!(t.len(), window as usize);
}

// ---- collisions ---------------------------------------------------------

#[test]
fn all_keys_colliding() {
    let mut t = HashTable::with_hasher(ModHash(1)); // every key hashes to 0
    for k in 0..200 {
        assert_eq!(t.insert(k, k * 3), None);
    }
    assert_eq!(t.len(), 200);
    for k in 0..200 {
        assert_eq!(t.get(&k), Some(&(k * 3)));
    }
    for k in (0..200).step_by(2) {
        assert_eq!(t.remove(&k), Some(k * 3));
    }
    for k in 0..200 {
        assert_eq!(t.get(&k).copied(), if k % 2 == 0 { None } else { Some(k * 3) });
    }
    check_load(&t, 200);
}

#[test]
fn insert_after_removing_an_earlier_colliding_key() {
    // With open addressing, 2 sits after 1 in the probe run. Once 1 is
    // removed, inserting 2 again must find the existing 2, not stop at the
    // first free slot and add a second 2.
    let mut t = HashTable::with_hasher(ModHash(1));
    t.insert(1, "a");
    t.insert(2, "b");
    assert_eq!(t.remove(&1), Some("a"));
    assert_eq!(t.insert(2, "c"), Some("b"));
    assert_eq!(t.len(), 1);
    assert_eq!(t.remove(&2), Some("c"));
    assert_eq!(t.get(&2), None); // no second 2 left behind
    assert!(t.is_empty());
}

fn random_operations<S: BuildHasher>(mut t: HashTable<i32, u64, S>, seed: u64) {
    let mut model = BTreeMap::new();
    let mut rng = Rng(seed);
    let mut peak = 0;
    for _ in 0..20_000 {
        let k = rng.below(300) as i32;
        let v = rng.below(1000);
        match rng.below(6) {
            0..=2 => assert_eq!(t.insert(k, v), model.insert(k, v)),
            3..=4 => assert_eq!(t.remove(&k), model.remove(&k)),
            _ => assert_eq!(t.get(&k), model.get(&k)),
        }
        peak = peak.max(model.len());
        assert_eq!(t.len(), model.len());
        check_load(&t, peak);
    }
    assert_eq!(entries(&t), model.into_iter().collect::<Vec<_>>());
}

#[test]
fn random_operations_match_a_btreemap() {
    random_operations(HashTable::new(), 2024);
}

#[test]
fn random_operations_with_many_collisions() {
    random_operations(HashTable::with_hasher(ModHash(7)), 99);
}

// ---- clear --------------------------------------------------------------

#[test]
fn clear_drops_every_value_and_keeps_the_table_usable() {
    let drops = Rc::new(Cell::new(0));
    let mut t = HashTable::with_hasher(ModHash(3));
    for k in 0..20 {
        t.insert(k, Tracked { drops: Rc::clone(&drops) });
    }
    t.clear();
    assert_eq!(drops.get(), 20);
    assert!(t.is_empty());
    assert!(t.get(&5).is_none());
    check_load(&t, 20);
    t.clear(); // clearing an empty table is fine
    t.insert(5, Tracked { drops: Rc::clone(&drops) });
    assert!(t.contains_key(&5));
    assert_eq!(t.len(), 1);
}

// ---- clone --------------------------------------------------------------

#[test]
fn clone_is_deep_and_independent() {
    let mut a = HashTable::with_hasher(ModHash(7));
    for k in 0..30 {
        a.insert(k, k.to_string());
    }
    let mut b = a.clone();
    b.insert(100, String::from("new"));
    b.remove(&0);
    *b.get_mut(&1).unwrap() = String::from("changed");
    assert_eq!(a.len(), 30);
    assert_eq!(a.get(&0).map(String::as_str), Some("0"));
    assert_eq!(a.get(&1).map(String::as_str), Some("1"));
    assert!(!a.contains_key(&100));
    assert_eq!(b.len(), 30);
    for k in 2..30 {
        assert_eq!(b.get(&k), Some(&k.to_string())); // the copy hashes alike
    }
}

#[test]
fn clone_of_empty_table() {
    let a: HashTable<String, i32> = HashTable::new();
    let mut b = a.clone();
    assert!(b.is_empty());
    b.insert(String::from("x"), 1);
    assert!(a.is_empty());
}

#[test]
fn hash_trait_is_all_the_key_needs() {
    // Any key type with Hash + Eq works, including a struct.
    #[derive(Hash, PartialEq, Eq)]
    struct Point {
        x: i32,
        y: i32,
    }
    let mut t = HashTable::new();
    t.insert(Point { x: 1, y: 2 }, "a");
    t.insert(Point { x: 2, y: 1 }, "b");
    assert_eq!(t.get(&Point { x: 1, y: 2 }), Some(&"a"));
    assert_eq!(t.get(&Point { x: 2, y: 1 }), Some(&"b"));
    assert!(!t.contains_key(&Point { x: 0, y: 0 }));
}
