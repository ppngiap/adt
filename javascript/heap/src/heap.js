/**
 * The Heap ADT (binary heap, min or max).
 *
 * A Heap is a priority queue that exposes heap operations beyond push and
 * pop. Its kind picks which end of the order is on top:
 *   - "min": the value that orders first (the smallest);
 *   - "max": the value that orders last (the largest).
 *
 *     const h = new Heap("max", [10, 30, 20]);
 *     h.replace(5); // 30
 *     h.peek(); // 20
 *
 * Beyond push, pop and peek it offers:
 *   - replace(): pop then push, in one sift;
 *   - pushPop(): push then pop, in one sift (or none);
 *   - merge(): move in every value of another heap, in O(n+m);
 *   - heapSort(), a function: sort an array in place with the heap algorithm.
 *
 * Order
 *     A compare function like the one of an array's sort() gives the order:
 *     compare(a, b) is negative if a orders before b, positive if a orders
 *     after b, and 0 if they order alike. Only the sign counts: it need not be
 *     -1 or 1. One order serves both kinds. Values that order alike may come
 *     out in any order.
 *
 * Representation
 *     Hidden: every field and helper method you add must be #private, as in
 *     #items, so callers can only use the methods below and the representation
 *     can change without changing any caller. (A leading underscore, as in
 *     _items, is only a convention: any caller can still read such a field.) A
 *     helper function outside the class is hidden if it is not exported. Every
 *     body throws "not implemented": write them until `make test-heap` passes.
 *
 *     Suggested representation: a binary heap stored in an array, with the
 *     kind and the compare function. The children of index i are 2i+1 and
 *     2i+2; its parent is (i-1) >> 1.
 *
 *     Suggested structure: let one function decide which of two values belongs
 *     higher up,
 *
 *         above(a, b)  is  compare(a, b) < 0 for a min-heap,
 *                          compare(b, a) < 0 for a max-heap,
 *
 *     and write siftUp, siftDown and heapify once, as functions on a plain
 *     array that take such an above. The methods call them on the heap's
 *     array, and heapSort calls the same functions on the caller's array, as a
 *     max-heap: one algorithm serves both.
 *       - push: append, sift up.
 *       - pop: take index 0, move the last value there, shrink, sift down.
 *       - heapify in O(n): sift down every index from (n >> 1) - 1 down to 0.
 *       - replace: put value at index 0, sift down, return the old top.
 *       - pushPop: if the heap is empty, or the top does not belong above
 *         value, return value; otherwise do as replace does.
 *       - merge: append other's values, heapify the whole array, clear other.
 *         (Append in a loop: items.push(...values) passes every value as an
 *         argument, and runs out of stack for a large heap.)
 *       - heapSort: heapify as a max-heap, then for end = n-1 down to 1: swap
 *         index 0 with index end, and sift index 0 down within the first end
 *         values. (Give siftDown a size to stay within.)
 *
 *     Don't use an array's sort().
 *
 * Errors
 *     Operations that need a value throw a RangeError on an empty heap, and
 *     so do a kind that does not exist and a heap that can't be merged.
 *     Nothing changes then.
 *
 * Memory
 *     JavaScript frees a value when nothing refers to it any more, so the
 *     heap must not keep a reference to a value it no longer holds.
 */

/**
 * Which end of the order a Heap keeps on top.
 *
 * @typedef {"min" | "max"} Kind
 */

/**
 * Tells how a and b are ordered: negative, 0 or positive.
 *
 * @template T
 * @typedef {(a: T, b: T) => number} Compare
 */

/**
 * The order of < : for numbers, strings, bigints and dates.
 *
 * @template T
 * @param {T} a
 * @param {T} b
 * @returns {number}
 */
function ascending(a, b) {
  return a < b ? -1 : b < a ? 1 : 0;
}

/**
 * A binary heap of T.
 *
 * @template T
 */
export class Heap {
  /**
   * Makes a heap of this kind holding items, ordered by compare.
   *
   * items may be any iterable, a generator too: read it once. The heap makes
   * an array of its own, and neither changes the caller's nor sees later
   * changes to it. Throws a RangeError if kind is neither "min" nor "max".
   *
   * Pre: compare is consistent: if a orders before b, and b before c, then a
   * orders before c. Don't change the part of a stored value that decides its
   * order. Post: size is the number of items. Cost: O(n), by building the
   * heap bottom-up (heapify), not by n pushes.
   *
   * @param {Kind} kind
   * @param {Iterable<T>} [items]
   * @param {Compare<T>} [compare]
   */
  constructor(kind, items = [], compare = ascending) {
    throw new Error("not implemented");
  }

  /**
   * The kind given to the constructor. It can't be set.
   *
   * @type {Kind}
   */
  get kind() {
    throw new Error("not implemented");
  }

  // ---- the usual priority queue operations --------------------------------

  /**
   * Adds value.
   *
   * Post: size grew by one. Cost: O(log n) (amortized, as the array grows).
   *
   * @param {T} value
   */
  push(value) {
    throw new Error("not implemented");
  }

  /**
   * Removes the top value and returns it.
   *
   * Throws a RangeError if the heap is empty. Post: size shrank by one; the
   * heap no longer refers to the value. Cost: O(log n).
   *
   * @returns {T}
   */
  pop() {
    throw new Error("not implemented");
  }

  /**
   * Returns the top value without removing it.
   *
   * Throws a RangeError if the heap is empty. Cost: O(1).
   *
   * @returns {T}
   */
  peek() {
    throw new Error("not implemented");
  }

  // ---- heap-only operations -----------------------------------------------

  /**
   * Removes the top value, adds value, and returns the old top.
   *
   * It returns the old top even if value belongs above it: unlike with
   * pushPop, value always stays in the heap. Throws a RangeError if the heap
   * is empty: there is no top to replace, and value is not added.
   * Post: size is unchanged. Cost: O(log n), one sift down.
   *
   * @param {T} value
   * @returns {T}
   */
  replace(value) {
    throw new Error("not implemented");
  }

  /**
   * Adds value, then removes the top and returns it.
   *
   * If the heap is empty, or value itself would be on top, value comes
   * straight back and the heap does not change. On a tie with the top, either
   * may come out. Post: size is unchanged. Cost: O(log n), at most one sift
   * down.
   *
   * @param {T} value
   * @returns {T}
   */
  pushPop(value) {
    throw new Error("not implemented");
  }

  /**
   * Moves every value of other into this heap.
   *
   * They follow this heap's compare function from then on. Throws a
   * RangeError, and changes neither heap, if other is of another kind, or is
   * this heap itself. Post: size grew by other's old size; other is empty,
   * stays usable, and shares nothing with this heap. Cost: O(n+m): append,
   * then heapify (not m pushes).
   *
   * @param {Heap<T>} other
   */
  merge(other) {
    throw new Error("not implemented");
  }

  // ---- size and copy ------------------------------------------------------

  /**
   * The number of values. Cost: O(1).
   *
   * @type {number}
   */
  get size() {
    throw new Error("not implemented");
  }

  /**
   * Returns whether the heap holds no values. Cost: O(1).
   *
   * @returns {boolean}
   */
  isEmpty() {
    throw new Error("not implemented");
  }

  /**
   * Removes every value.
   *
   * Post: isEmpty(); the heap stays usable, keeps its kind and its order, and
   * no longer refers to the values it held. Cost: O(n) at most.
   */
  clear() {
    throw new Error("not implemented");
  }

  /**
   * Returns a new heap with the same values, kind and compare function.
   *
   * A change to one never shows in the other. The copy is shallow: both heaps
   * refer to the same values. Cost: O(n).
   *
   * @returns {Heap<T>}
   */
  clone() {
    throw new Error("not implemented");
  }
}

/**
 * Sorts items in place, in the order of compare, with the heap sort algorithm.
 *
 * Unlike an array's sort(), it compares with < by default, not as strings,
 * and it is not stable: values that order alike may change places.
 * Cost: O(n log n), without making another array.
 *
 * @template T
 * @param {T[]} items
 * @param {Compare<T>} [compare]
 */
export function heapSort(items, compare = ascending) {
  throw new Error("not implemented");
}
