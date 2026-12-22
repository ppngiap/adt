//! The HashTable ADT (a map stored by hashing).
//!
//! [`HashTable<K, V, S>`] maps distinct keys of type `K` to values of type
//! `V`. A key's hash, made by the [`BuildHasher`] `S`, picks the bucket it
//! lives in, so lookups, inserts and removes cost O(1) on average. Keys
//! are the same when `==` says so (`K: Eq`); equal keys must hash the same
//! (the contract of [`Hash`]). There is no order: [`for_each`] visits the
//! entries in whatever order the buckets hold them.
//!
//! `S` defaults to [`RandomState`], the standard library's DoS-resistant
//! hasher. Tests pass their own `S` to force collisions.
//!
//! [`for_each`]: HashTable::for_each
//!
//! # Load factor
//!
//! These hold after every operation (the tests check them):
//! - `len() * 4 <= bucket_count() * 3`, a load factor of at most 0.75:
//!   grow (to about twice the buckets) before an insert would break it;
//! - `bucket_count() <= 16 * max(1, peak)`, where `peak` is the largest
//!   `len()` the table has had: no runaway growth. (An empty table may
//!   have 0 buckets and allocate on the first insert.)
//!
//! Growing rehashes every entry into the new buckets, which is O(n), but
//! doubling makes inserts amortized O(1).
//!
//! # Representation
//!
//! Hidden: the struct's fields are private, so the representation can
//! change without changing any caller. Every body below is `todo!()`: write
//! them until `cargo test -p hashtable` passes.
//!
//! Suggested representations (pick one; the tests do not care which):
//! - **separate chaining**: `buckets: Vec<Vec<(K, V)>>`; the bucket of a
//!   key is `hash % buckets.len()`. Remove with `swap_remove`.
//! - **open addressing with linear probing**: `slots: Vec<Slot<K, V>>`
//!   where `enum Slot { Empty, Deleted, Full(K, V) }`. A lookup probes from
//!   the key's slot until it finds the key or an `Empty`; remove leaves a
//!   `Deleted` tombstone, so later keys in the same run stay reachable.
//!   Count tombstones too, and rehash (at the same size, if most of the load
//!   is tombstones) before they fill the table.
//!
//! Hash a key with `self.hasher.hash_one(key)` ([`BuildHasher::hash_one`]).
//! Don't wrap `std::collections::HashMap` or `HashSet`.
//!
//! # Errors
//!
//! Lookups that may miss return `Option` or `bool`. Nothing panics.
//!
//! # Ownership
//!
//! The table owns its keys and values. `insert` of a key already present
//! keeps the old key, stores the new value and hands the old value back;
//! `remove` hands the value back and drops the key. `clear` and dropping
//! the table drop the rest, each exactly once.
//!
//! Lookups take a borrowed form of the key (`&Q` where `K: Borrow<Q>`),
//! like the standard collections, so a `HashTable<String, _>` can be
//! searched with a `&str`. `Borrow` promises that `Q` hashes and compares
//! the same as `K`.

use std::borrow::Borrow;
use std::hash::{BuildHasher, Hash, RandomState};
use std::marker::PhantomData;

/// A hash table mapping keys `K` to values `V`, hashed by `S`.
pub struct HashTable<K, V, S = RandomState> {
    // Your representation goes here (including the hasher, `S`). Replace
    // this placeholder.
    _todo: PhantomData<(K, V, S)>,
}

impl<K, V> HashTable<K, V, RandomState> {
    /// Creates an empty table that hashes with a new [`RandomState`].
    ///
    /// Post: `is_empty()`. Cost: O(1) (O(b) if it allocates b buckets now).
    pub fn new() -> Self {
        todo!()
    }
}

impl<K, V, S> HashTable<K, V, S> {
    /// Creates an empty table that hashes with `hasher`.
    ///
    /// Post: `is_empty()`. Cost: as [`HashTable::new`].
    pub fn with_hasher(hasher: S) -> Self {
        let _ = hasher;
        todo!()
    }

    /// Number of entries. Cost: O(1).
    pub fn len(&self) -> usize {
        todo!()
    }

    /// True if the table holds no entries. Cost: O(1).
    pub fn is_empty(&self) -> bool {
        todo!()
    }

    /// Number of buckets (chains, or slots for open addressing), for the
    /// load-factor contract in the crate docs. Cost: O(1).
    pub fn bucket_count(&self) -> usize {
        todo!()
    }

    /// Calls `visit` once for each entry, in no particular order.
    /// Cost: O(n + bucket_count()).
    pub fn for_each(&self, visit: impl FnMut(&K, &V)) {
        let _ = visit;
        todo!()
    }

    /// Drops every entry. Post: `is_empty()`; the table stays usable and
    /// keeps its hasher. It may keep its buckets. Cost: O(bucket_count()).
    pub fn clear(&mut self) {
        todo!()
    }
}

impl<K: Hash + Eq, V, S: BuildHasher> HashTable<K, V, S> {
    /// Maps `key` to `value`.
    ///
    /// Returns `None` if `key` was new (`len()` grew by one), or
    /// `Some(old value)` if `key` was already there (the old key is kept,
    /// `len()` is unchanged). Post: `get(&key) == Some(&value)`.
    /// Cost: O(1) on average, amortized over growth.
    pub fn insert(&mut self, key: K, value: V) -> Option<V> {
        let _ = (key, value);
        todo!()
    }

    /// The value mapped to `key`, or `None`. Cost: O(1) on average.
    pub fn get<Q>(&self, key: &Q) -> Option<&V>
    where
        K: Borrow<Q>,
        Q: Hash + Eq + ?Sized,
    {
        let _ = key;
        todo!()
    }

    /// The value mapped to `key`, to change in place, or `None`.
    /// Cost: O(1) on average.
    pub fn get_mut<Q>(&mut self, key: &Q) -> Option<&mut V>
    where
        K: Borrow<Q>,
        Q: Hash + Eq + ?Sized,
    {
        let _ = key;
        todo!()
    }

    /// True if `key` is in the table. Cost: O(1) on average.
    pub fn contains_key<Q>(&self, key: &Q) -> bool
    where
        K: Borrow<Q>,
        Q: Hash + Eq + ?Sized,
    {
        let _ = key;
        todo!()
    }

    /// Removes `key` and returns its value, or `None` (no change) if it is
    /// not there. Post: `len()` shrank by one if a value was returned.
    /// Cost: O(1) on average.
    pub fn remove<Q>(&mut self, key: &Q) -> Option<V>
    where
        K: Borrow<Q>,
        Q: Hash + Eq + ?Sized,
    {
        let _ = key;
        todo!()
    }
}

impl<K, V, S: Default> Default for HashTable<K, V, S> {
    /// An empty table with `S::default()` as its hasher.
    fn default() -> Self {
        Self::with_hasher(S::default())
    }
}

impl<K: Clone, V: Clone, S: Clone> Clone for HashTable<K, V, S> {
    /// Deep copy: a new table with clones of the entries and of the hasher,
    /// independent of the original. Cost: O(n + bucket_count()).
    fn clone(&self) -> Self {
        todo!()
    }
}
