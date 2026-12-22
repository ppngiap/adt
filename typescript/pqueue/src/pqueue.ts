/**
 * The PQueue ADT (priority queue, smallest first).
 *
 * A PQueue holds values and hands them out in order, the one that orders
 * first coming out first. Values that order alike may come out in any order.
 *
 *     const q = new PQueue([30, 10]);
 *     q.push(20);
 *     q.pop(); // 10
 *     q.size; // 2
 *
 * Order
 *     A compare function like the one of an array's sort() gives the order:
 *     compare(a, b) is negative if a orders before b, positive if a orders
 *     after b, and 0 if they order alike. Only the sign counts: it need not be
 *     -1 or 1. For numbers, (a, b) => b - a puts the largest first.
 *
 * Representation
 *     Hidden: every field and helper method you add must be #private, as in
 *     #items, so callers can only use the methods below and the
 *     representation can change without changing any caller. (TypeScript's
 *     own `private` is not enough: it is gone when the program runs.) Every
 *     body throws "not implemented": write them until `make test-pqueue`
 *     passes.
 *
 *     Suggested representation: a binary min-heap stored in an array. The
 *     children of index i are 2i+1 and 2i+2, its parent is (i-1) >> 1, and no
 *     value orders before its parent, so the first one is at index 0.
 *       - push: append, then sift up (swap with the parent while it orders
 *         before it).
 *       - pop: take index 0, move the last value there, shrink, then sift down
 *         (swap with the child that orders first, while that orders before
 *         it).
 *       - the constructor with items, in O(n): sift down every index from
 *         (n >> 1) - 1 down to 0 (heapify), not n pushes.
 *
 *     Don't sort.
 *
 * Errors
 *     Operations that need a value throw a RangeError on an empty queue, and
 *     change nothing. Don't return undefined instead, as an array's pop()
 *     does.
 *
 * Memory
 *     JavaScript frees a value when nothing refers to it any more, so the
 *     queue must not keep a reference to a value it no longer holds.
 */

/** Tells how a and b are ordered: negative, 0 or positive. */
export type Compare<T> = (a: T, b: T) => number;

/** The order of < : for numbers, strings, bigints and dates. */
function ascending<T>(a: T, b: T): number {
  return a < b ? -1 : b < a ? 1 : 0;
}

/** A priority queue of T. */
export class PQueue<T> {
  /**
   * Makes a queue holding items, ordered by compare.
   *
   * items may be any iterable, a generator too: read it once. The queue makes
   * an array of its own, and neither changes the caller's nor sees later
   * changes to it.
   *
   * Pre: compare is consistent: if a orders before b, and b before c, then a
   * orders before c. Don't change the part of a stored value that decides its
   * order. Post: size is the number of items. Cost: O(n), by building the
   * heap bottom-up (heapify).
   */
  constructor(items: Iterable<T> = [], compare: Compare<T> = ascending) {
    throw new Error("not implemented");
  }

  /**
   * Adds value.
   *
   * Post: size grew by one. Cost: O(log n) (amortized, as the array grows).
   */
  push(value: T): void {
    throw new Error("not implemented");
  }

  /**
   * Removes the value that orders first and returns it.
   *
   * Throws a RangeError if the queue is empty. Post: size shrank by one; the
   * queue no longer refers to the value. Cost: O(log n).
   */
  pop(): T {
    throw new Error("not implemented");
  }

  /**
   * Returns the value that orders first without removing it.
   *
   * Throws a RangeError if the queue is empty. Cost: O(1).
   */
  peek(): T {
    throw new Error("not implemented");
  }

  /** The number of values. Cost: O(1). */
  get size(): number {
    throw new Error("not implemented");
  }

  /** Returns whether the queue holds no values. Cost: O(1). */
  isEmpty(): boolean {
    throw new Error("not implemented");
  }

  /**
   * Removes every value.
   *
   * Post: isEmpty(); the queue stays usable and keeps its order, and no
   * longer refers to the values it held. Cost: O(n) at most.
   */
  clear(): void {
    throw new Error("not implemented");
  }

  /**
   * Returns a new queue with the same values and compare function.
   *
   * A change to one never shows in the other. The copy is shallow: both
   * queues refer to the same values. Cost: O(n).
   */
  clone(): PQueue<T> {
    throw new Error("not implemented");
  }
}
