"""The HashTable ADT (a map stored by hashing).

A HashTable maps distinct keys to values. A key's hash picks the bucket it
lives in, so lookups, puts and removes cost O(1) on average. There is no
order: a loop visits the entries as the buckets hold them.

    >>> table = HashTable()
    >>> table.put("one", 1)
    True
    >>> table.get("one"), "two" in table
    (1, False)

Keys
    A key needs __hash__ and __eq__, as in a dict. Two keys are the same when
    they are ==, and then their hashes must be equal too. Lists and other
    values that can change have no hash: hash(key) raises TypeError for them,
    before the table changes. Equal hashes do not make keys the same: always
    compare with == as well.

    hash() returns any int, negative ones included. Python's % takes the sign
    of the divisor, so hash(key) % n is always in 0..n-1. (In C, C++, Go and
    Rust it is not.)

Load factor
    These hold after every operation (the tests check them):
      - len(table) * 4 <= bucket_count() * 3, a load factor of at most 0.75:
        grow (to about twice the buckets) before a put would break it;
      - bucket_count() <= 16 * max(1, peak), where peak is the largest len()
        the table has had: no runaway growth. (An empty table may have 0
        buckets and allocate on the first put.)

    Growing puts every entry into the new buckets, which is O(n), but
    doubling makes put amortized O(1).

Representation
    Hidden. Python does not enforce that; by convention, a name that starts
    with an underscore is private. Name every attribute and helper that way,
    so callers know to keep to the methods below and the representation can
    change without changing any caller. Every body raises
    NotImplementedError: write them until `make test-hashtable` passes.

    Suggested representations (pick one; the tests do not care which):
      - separate chaining: a list of buckets, each a list or a linked list of
        entries; a key's bucket is hash(key) % len(buckets). Make the buckets
        with [[] for _ in range(n)]: [[]] * n is n times the same list.
      - open addressing with linear probing: a list of slots, each empty,
        full or deleted. A lookup probes from the key's slot until it finds
        the key or an empty slot; remove leaves a "deleted" mark (a
        tombstone), so later keys in the same run stay reachable. Count the
        tombstones too, and rehash (at the same size, if most of the load is
        tombstones) before they fill the table. Mark such slots with private
        objects (_DELETED = object()) and test for them with `is`.

    Don't wrap a dict or a set.

Errors
    get() and remove() raise KeyError for a key that is not there, as a dict
    does, and change nothing. None is a value, and a key, that the table may
    hold: never take it for a missing one.

Memory
    Python frees a value when nothing refers to it any more, so the table
    must not keep a reference to a key or value it no longer holds.
"""

from collections.abc import Hashable, Iterator

__all__ = ["HashTable"]


class HashTable[K: Hashable, V]:
    """A hash table mapping keys K to values V."""

    def __init__(self) -> None:
        """Make an empty table.

        Post: is_empty(). Cost: O(1) (O(b) if it allocates b buckets now).
        """
        raise NotImplementedError

    # ---- changing ----------------------------------------------------------

    def put(self, key: K, value: V) -> bool:
        """Map key to value; return True if key is new.

        If the table already holds the same key, replace its value (the
        table keeps the old key, as a dict does) and return False.
        Post: get(key) returns value; len() grew by one if key was new.
        Cost: O(1) on average, amortized over growth.
        """
        raise NotImplementedError

    def remove(self, key: K) -> V:
        """Remove key and return its value.

        Raises KeyError, and changes nothing, if it is not there.
        Post: len() shrank by one. Cost: O(1) on average.
        """
        raise NotImplementedError

    def clear(self) -> None:
        """Remove every entry.

        Post: is_empty(); the table stays usable. It may keep its buckets.
        Cost: O(bucket_count()).
        """
        raise NotImplementedError

    # ---- looking up --------------------------------------------------------

    def get(self, key: K) -> V:
        """Return the value mapped to key.

        Raises KeyError if key is not there. Cost: O(1) on average.
        """
        raise NotImplementedError

    def __contains__(self, key: K) -> bool:
        """Return whether key is in the table: key in table.

        Without this method Python would answer by looping over __iter__,
        which is O(n). Cost: O(1) on average.
        """
        raise NotImplementedError

    def __iter__(self) -> Iterator[K]:
        """Return a new iterator over the keys, in no particular order.

        This is what `for key in table` calls. The table must not be changed
        while a loop runs. Cost: O(len() + bucket_count()) for them all.
        """
        raise NotImplementedError

    def items(self) -> Iterator[tuple[K, V]]:
        """Return a new iterator over the entries, as (key, value) pairs.

        For `for key, value in table.items()`. Otherwise as __iter__.
        """
        raise NotImplementedError

    # ---- size and copy -----------------------------------------------------

    def __len__(self) -> int:
        """Return the number of entries: len(table). Cost: O(1)."""
        raise NotImplementedError

    def is_empty(self) -> bool:
        """Return whether the table holds no entries. Cost: O(1)."""
        raise NotImplementedError

    def bucket_count(self) -> int:
        """Return the number of buckets, for the load-factor contract.

        That is chains, or slots for open addressing. Cost: O(1).
        """
        raise NotImplementedError

    def copy(self) -> "HashTable[K, V]":
        """Return a new table with the same entries.

        A change to one never shows in the other. The copy is shallow, as
        dict.copy() is: both tables refer to the same keys and values.
        Cost: O(len() + bucket_count()).
        """
        raise NotImplementedError
