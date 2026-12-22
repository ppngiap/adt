// Package hashtable is the HashTable ADT (a map stored by hashing).
//
// A [Table] maps distinct keys of type K to values of type V. A key's hash
// picks the bucket it lives in, so lookups, puts and removes cost O(1) on
// average. Keys are the same when == says so. There is no order: [Table.All]
// visits the entries in whatever order the buckets hold them.
//
// [New] hashes with the standard library's hash/maphash, seeded at random
// for each table, so nobody can choose keys that all collide. [NewFunc]
// takes your own hash function; the tests pass one that makes keys collide
// on purpose.
//
// # Load factor
//
// These hold after every operation (the tests check them):
//   - Len()*4 <= BucketCount()*3, a load factor of at most 0.75: grow (to
//     about twice the buckets) before a put would break it;
//   - BucketCount() <= 16 * max(1, peak), where peak is the largest Len()
//     the table has had: no runaway growth. (An empty table may have 0
//     buckets and allocate on the first put.)
//
// Growing puts every entry into the new buckets, which is O(n), but doubling
// makes Put amortized O(1).
//
// # Representation
//
// Hidden: the struct's fields are unexported, so the representation can
// change without changing any caller. The bodies below panic with "not
// implemented": write them until `make test-hashtable` passes.
//
// Suggested representations (pick one; the tests do not care which):
//   - separate chaining: a slice of buckets, each a slice or a linked list
//     of entries; a key's bucket is hash(key) % len(buckets).
//   - open addressing with linear probing: a slice of slots, each empty,
//     full or deleted. A lookup probes from the key's slot until it finds
//     the key or an empty slot; Remove leaves a "deleted" mark (a
//     tombstone), so later keys in the same run stay reachable. Count the
//     tombstones too, and rehash (at the same size, if most of the load is
//     tombstones) before they fill the table.
//
// The hash is a uint64: take the remainder first and convert to int after.
// The other way round, int(hash) may be negative, and so may its remainder.
//
// Don't wrap a Go map.
//
// # Errors
//
// Operations that return a value return (value, ok), like a map lookup: ok
// is false if the key is not there. Check ok, not the value: the table may
// hold zero values and nils. Nothing panics.
//
// # Memory
//
// The garbage collector frees the table; there is nothing to destroy. The
// table must not keep a reference to a key or value it no longer holds: set
// the slot of a removed entry to the zero value.
//
// # Use
//
// Make a table with [New] or [NewFunc]; a Table made any other way is not
// ready for use. Pass it around as a *Table, and use [Table.Clone] for a
// copy. A Table is not safe for use by several goroutines at once, unless
// the caller locks around it.
package hashtable

import (
	"hash/maphash"
	"iter"
)

// notImplemented is what the stubs panic with. Delete it with the last one.
const notImplemented = "not implemented"

// Table is a hash table mapping keys K to values V.
type Table[K comparable, V any] struct {
	// Your representation goes here (including the hash function).
}

// New returns an empty table that hashes with a new random seed.
// Cost: as NewFunc.
func New[K comparable, V any]() *Table[K, V] {
	seed := maphash.MakeSeed()
	return NewFunc[K, V](func(key K) uint64 {
		return maphash.Comparable(seed, key)
	})
}

// NewFunc returns an empty table that hashes with hash.
//
// Pre: hash is not nil, and returns the same number for the same key every
// time. Post: IsEmpty(). Cost: O(1) (O(b) if it allocates b buckets now).
func NewFunc[K comparable, V any](hash func(key K) uint64) *Table[K, V] {
	panic(notImplemented)
}

// ---- changing -------------------------------------------------------------

// Put maps key to value. If key was already there, it replaces the value and
// returns the old one and true; otherwise it adds an entry and returns V's
// zero value and false.
//
// Post: Get(key) returns value; Len() grew by one if replaced is false.
// Cost: O(1) on average, amortized over growth.
func (t *Table[K, V]) Put(key K, value V) (old V, replaced bool) {
	panic(notImplemented)
}

// Remove removes key and returns its value; ok is false (and nothing
// changes) if it is not there.
//
// Post: Len() shrank by one, if ok. Cost: O(1) on average.
func (t *Table[K, V]) Remove(key K) (value V, ok bool) {
	panic(notImplemented)
}

// Clear removes every entry.
//
// Post: IsEmpty(); the table stays usable and keeps its hash function. It
// may keep its buckets. Cost: O(BucketCount()).
func (t *Table[K, V]) Clear() {
	panic(notImplemented)
}

// ---- looking up -----------------------------------------------------------

// Get returns the value mapped to key; ok is false if key is not there.
// Cost: O(1) on average.
func (t *Table[K, V]) Get(key K) (value V, ok bool) {
	panic(notImplemented)
}

// Contains reports whether key is in the table. Cost: O(1) on average.
func (t *Table[K, V]) Contains(key K) bool {
	panic(notImplemented)
}

// All returns an iterator over the entries, in no particular order:
//
//	for k, v := range t.All() { ... }
//
// It must stop when the loop does: yield returns false after a break, and
// must not be called again (the loop panics if it is). The table must not be
// changed while the loop runs. Cost: O(Len() + BucketCount()) for them all.
func (t *Table[K, V]) All() iter.Seq2[K, V] {
	panic(notImplemented)
}

// ---- size and copy --------------------------------------------------------

// Len returns the number of entries. Cost: O(1).
func (t *Table[K, V]) Len() int {
	panic(notImplemented)
}

// IsEmpty reports whether the table holds no entries. Cost: O(1).
func (t *Table[K, V]) IsEmpty() bool {
	panic(notImplemented)
}

// BucketCount returns the number of buckets (chains, or slots for open
// addressing), for the load-factor contract. Cost: O(1).
func (t *Table[K, V]) BucketCount() int {
	panic(notImplemented)
}

// Clone returns a new table with the same entries and the same hash
// function, independent of t: a change to one never shows in the other. The
// keys and values themselves are copied by assignment.
// Cost: O(Len() + BucketCount()).
func (t *Table[K, V]) Clone() *Table[K, V] {
	panic(notImplemented)
}
