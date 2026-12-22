/**
 * The HashTable ADT (a map stored by hashing).
 *
 * A HashTable maps distinct keys to values. A key's hash picks the bucket it
 * lives in, so lookups, puts and removes cost O(1) on average. There is no
 * order: a loop visits the entries as the buckets hold them.
 *
 *     const table = new HashTable();
 *     table.put("one", 1); // true: a new key
 *     table.get("one"); // 1
 *     table.contains("two"); // false
 *
 * Keys
 *     JavaScript has no built-in hash that a program can call, so the table
 *     takes two functions: hash(key) gives a number and equals(a, b) tells
 *     whether two keys are the same. Keys that are the same must have the same
 *     hash. Equal hashes do not make keys the same: always ask equals as well.
 *     The defaults, written for you below, serve strings, numbers and other
 *     primitive values.
 *
 *     hash returns any safe integer: it may be negative, or too large for 32
 *     bits. JavaScript's % takes the sign of the left side, so -7 % 5 is -2,
 *     which is no index: make it one before you use it.
 *
 * Load factor
 *     These hold after every operation (the tests check them):
 *       - size * 4 <= bucketCount * 3, a load factor of at most 0.75: grow (to
 *         about twice the buckets) before a put would break it;
 *       - bucketCount <= 16 * max(1, peak), where peak is the largest size the
 *         table has had: no runaway growth. (An empty table may have 0 buckets
 *         and allocate on the first put.)
 *
 *     Growing puts every entry into the new buckets, which is O(n), but
 *     doubling makes put amortized O(1).
 *
 * Representation
 *     Hidden: every field and helper method you add must be #private, as in
 *     #buckets, so callers can only use the methods below and the
 *     representation can change without changing any caller. (A leading
 *     underscore, as in _items, is only a convention: any caller can still
 *     read such a field.) Every body throws "not implemented": write them
 *     until `make test-hashtable` passes.
 *
 *     Suggested representations (pick one; the tests do not care which):
 *       - separate chaining: an array of buckets, each an array or a linked
 *         list of entries. Make the buckets with
 *         Array.from({ length: n }, () => []): new Array(n).fill([]) is n
 *         times the same array.
 *       - open addressing with linear probing: an array of slots, each empty,
 *         full or deleted. A lookup probes from the key's slot until it finds
 *         the key or an empty slot; remove leaves a "deleted" mark (a
 *         tombstone), so later keys in the same run stay reachable. Count the
 *         tombstones too, and rehash (at the same size, if most of the load is
 *         tombstones) before they fill the table.
 *
 *     Don't wrap a Map, a Set or a plain object.
 *
 * Errors
 *     A lookup that finds nothing is an ordinary answer, not an error: get()
 *     and remove() return undefined then, as a Map's get() does. The table may
 *     hold undefined as a value, and as a key; contains() tells a stored
 *     undefined from a missing key.
 *
 * Memory
 *     JavaScript frees a value when nothing refers to it any more, so the
 *     table must not keep a reference to a key or value it no longer holds.
 */

/**
 * How a HashTable treats its keys.
 *
 * @template K
 * @typedef {object} HashTableOptions
 * @property {(key: K) => number} [hash] Gives a key's hash, a safe integer.
 *     The default is defaultHash.
 * @property {(a: K, b: K) => boolean} [equals] Tells whether two keys are the
 *     same. The default is defaultEquals.
 */

/**
 * Hashes a string, number, bigint, boolean, null or undefined.
 *
 * Keys that defaultEquals calls the same have the same hash. Returns an
 * integer in -2^31..2^31-1. Throws a TypeError for an object, a function or a
 * symbol: nothing about those can be turned into a number that stays the
 * same, so a table with such keys needs a hash function of its own.
 *
 * @param {unknown} key
 * @returns {number}
 */
export function defaultHash(key) {
  const type = typeof key;
  if ((type === "object" && key !== null) || type === "function" || type === "symbol") {
    throw new TypeError(`no default hash for a key of type ${type}`);
  }
  let hash = 0;
  if (typeof key === "number" && Number.isInteger(key)) {
    hash = key ^ Math.floor(key / 2 ** 32); // the low and the high 32 bits
  } else {
    const text = String(key);
    for (let i = 0; i < text.length; i++) {
      hash = (Math.imul(hash, 31) + text.charCodeAt(i)) | 0;
    }
  }
  // Spread the bits, so that keys such as 64, 128, 192 don't share a bucket.
  hash = Math.imul(hash ^ (hash >>> 16), 0x45d9f3b);
  return hash ^ (hash >>> 16);
}

/**
 * Tells whether two keys are ===, or both NaN: how a Map compares keys.
 *
 * @param {unknown} a
 * @param {unknown} b
 * @returns {boolean}
 */
export function defaultEquals(a, b) {
  return a === b || (Number.isNaN(a) && Number.isNaN(b));
}

/**
 * A hash table mapping keys K to values V.
 *
 * @template K
 * @template V
 */
export class HashTable {
  /**
   * Makes an empty table that treats its keys as hash and equals say.
   *
   * Pre: hash and equals always give the same answer for the same keys. Don't
   * change the part of a stored key that they look at. Post: isEmpty().
   * Cost: O(1) (O(b) if it allocates b buckets now).
   *
   * @param {HashTableOptions<K>} [options]
   */
  constructor({
    hash = defaultHash,
    equals = defaultEquals,
  } = {}) {
    throw new Error("not implemented");
  }

  // ---- changing -----------------------------------------------------------

  /**
   * Maps key to value; returns true if key is new.
   *
   * If the table already holds the same key, replaces its value (the table
   * keeps the old key, as a Map does) and returns false.
   * Post: get(key) returns value; size grew by one if key was new.
   * Cost: O(1) on average, amortized over growth.
   *
   * @param {K} key
   * @param {V} value
   * @returns {boolean}
   */
  put(key, value) {
    throw new Error("not implemented");
  }

  /**
   * Removes key and returns its value.
   *
   * Returns undefined, and changes nothing, if key is not there. Post: size
   * shrank by one if it was. Cost: O(1) on average.
   *
   * @param {K} key
   * @returns {V | undefined}
   */
  remove(key) {
    throw new Error("not implemented");
  }

  /**
   * Removes every entry.
   *
   * Post: isEmpty(); the table stays usable and keeps its hash and equals. It
   * may keep its buckets. Cost: O(bucketCount).
   */
  clear() {
    throw new Error("not implemented");
  }

  // ---- looking up ---------------------------------------------------------

  /**
   * Returns the value mapped to key, or undefined if key is not there.
   *
   * Cost: O(1) on average.
   *
   * @param {K} key
   * @returns {V | undefined}
   */
  get(key) {
    throw new Error("not implemented");
  }

  /**
   * Returns whether key is in the table. Cost: O(1) on average.
   *
   * @param {K} key
   * @returns {boolean}
   */
  contains(key) {
    throw new Error("not implemented");
  }

  /**
   * Returns a new iterator over the entries, in no particular order.
   *
   * This is what `for (const [key, value] of table)` calls, as with a Map.
   * Each entry is an array made for the caller, who may change it without
   * changing the table. The table must not be changed while a loop runs.
   * Cost: O(size + bucketCount) for them all.
   *
   * @returns {IterableIterator<[K, V]>}
   */
  [Symbol.iterator]() {
    throw new Error("not implemented");
  }

  /**
   * Returns a new iterator over the keys; otherwise as [Symbol.iterator].
   *
   * @returns {IterableIterator<K>}
   */
  keys() {
    throw new Error("not implemented");
  }

  // ---- size and copy ------------------------------------------------------

  /**
   * The number of entries. Cost: O(1).
   *
   * @type {number}
   */
  get size() {
    throw new Error("not implemented");
  }

  /**
   * Returns whether the table holds no entries. Cost: O(1).
   *
   * @returns {boolean}
   */
  isEmpty() {
    throw new Error("not implemented");
  }

  /**
   * The number of buckets, for the load-factor contract.
   *
   * That is chains, or slots for open addressing. Cost: O(1).
   *
   * @type {number}
   */
  get bucketCount() {
    throw new Error("not implemented");
  }

  /**
   * Returns a new table with the same entries, hash and equals.
   *
   * A change to one never shows in the other. The copy is shallow, as
   * new Map(map) is: both tables refer to the same keys and values.
   * Cost: O(size + bucketCount).
   *
   * @returns {HashTable<K, V>}
   */
  clone() {
    throw new Error("not implemented");
  }
}
