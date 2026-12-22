/**
 * The DList ADT (doubly linked list).
 *
 * A DList is a sequence of values of any type, numbered from 0 at the front.
 * Values can be added and removed at the front, at the back and at any
 * position, and read with get() or a for...of loop.
 *
 *     const list = new DList<string>();
 *     list.pushBack("b");
 *     list.pushFront("a");
 *     [...list]; // ["a", "b"]
 *
 * Representation
 *     Hidden: every field and helper method you add must be #private, as in
 *     #head, and the node type must not be exported, so callers can only use
 *     the methods below and the representation can change without changing
 *     any caller. (TypeScript's own `private` is not enough: it is gone when
 *     the program runs.) Every body throws "not implemented": write them
 *     until `make test-dlist` passes.
 *
 *     Suggested representation: a chain of nodes,
 *
 *         interface Node<T> {
 *           value: T;
 *           prev: Node<T> | null;
 *           next: Node<T> | null;
 *         }
 *
 *     with a head, a tail and a size in the DList. Keep these true after every
 *     operation:
 *       - head and tail are both null exactly when size is 0;
 *       - head.prev and tail.next are null;
 *       - n.next.prev is n and n.prev.next is n, wherever those exist.
 *
 *     Write the linking once: one helper that puts a node before a given one,
 *     one that unlinks a node, and one that walks to a position from the
 *     nearer end. Every other operation is a line or two on top of them. A
 *     sentinel node (a dummy that links the last node to the first) removes
 *     the special cases at the ends.
 *
 *     Write [Symbol.iterator] and reversed as generators (methods with a *
 *     before their names and yield in their bodies): each loop then gets an
 *     iterator of its own.
 *
 *     Don't wrap an array: the lesson is the links.
 *
 * Errors
 *     A position that does not exist throws a RangeError, and so does taking
 *     a value from an empty list; nothing changes then. Unlike with an array,
 *     a negative index is out of range too, and so is one that is not an
 *     integer (1.5, NaN). The list may hold undefined and null, so never take
 *     such a value for a missing one.
 *
 * Memory
 *     JavaScript frees a value when nothing refers to it any more, so the
 *     list must not keep a reference to a value it no longer holds (a stale
 *     head or tail would). Two nodes that refer to each other are a cycle;
 *     the garbage collector frees those too, once nothing outside the cycle
 *     refers to them.
 */

/** A doubly linked list of T. A new one is empty. */
export class DList<T> {
  // ---- adding -------------------------------------------------------------

  /**
   * Adds value at the front.
   *
   * Post: size grew by one; front() returns value. Cost: O(1).
   */
  pushFront(value: T): void {
    throw new Error("not implemented");
  }

  /**
   * Adds value at the back.
   *
   * Post: size grew by one; back() returns value. Cost: O(1).
   */
  pushBack(value: T): void {
    throw new Error("not implemented");
  }

  /**
   * Puts value at position index, moving the later values one back.
   *
   * Index size adds at the back. Throws a RangeError, and changes nothing,
   * unless index is an integer in 0..size. Post: get(index) returns value;
   * size grew by one. Cost: O(min(index, size - index)).
   */
  insert(index: number, value: T): void {
    throw new Error("not implemented");
  }

  // ---- removing -----------------------------------------------------------

  /**
   * Removes the front value and returns it.
   *
   * Throws a RangeError if the list is empty. Cost: O(1).
   */
  popFront(): T {
    throw new Error("not implemented");
  }

  /**
   * Removes the back value and returns it.
   *
   * Throws a RangeError if the list is empty. Cost: O(1).
   */
  popBack(): T {
    throw new Error("not implemented");
  }

  /**
   * Removes the value at position index and returns it.
   *
   * The later values move one place forward. Throws a RangeError, and changes
   * nothing, unless index is an integer in 0..size-1.
   * Cost: O(min(index, size - index)).
   */
  remove(index: number): T {
    throw new Error("not implemented");
  }

  /**
   * Removes every value.
   *
   * Post: isEmpty(); the list stays usable, and no longer refers to the
   * values it held. Cost: O(1): the garbage collector frees the nodes.
   */
  clear(): void {
    throw new Error("not implemented");
  }

  // ---- reading and changing in place --------------------------------------

  /**
   * Returns the front value.
   *
   * Throws a RangeError if the list is empty. Cost: O(1).
   */
  front(): T {
    throw new Error("not implemented");
  }

  /**
   * Returns the back value.
   *
   * Throws a RangeError if the list is empty. Cost: O(1).
   */
  back(): T {
    throw new Error("not implemented");
  }

  /**
   * Returns the value at position index.
   *
   * Throws a RangeError unless index is an integer in 0..size-1.
   * Cost: O(min(index, size - index)).
   */
  get(index: number): T {
    throw new Error("not implemented");
  }

  /**
   * Replaces the value at position index.
   *
   * Throws a RangeError, and changes nothing, unless index is an integer in
   * 0..size-1. Cost: O(min(index, size - index)).
   */
  set(index: number, value: T): void {
    throw new Error("not implemented");
  }

  /**
   * Returns the position of the first value that is the same as value, or -1.
   *
   * The same means what it does to an array's includes(): ===, except that
   * NaN is the same as NaN. So two objects are the same only if they are one
   * object. Cost: O(n).
   */
  find(value: T): number {
    throw new Error("not implemented");
  }

  /**
   * Returns a new iterator over the values, front to back.
   *
   * This is what `for (const value of list)` and `[...list]` call. Every call
   * starts at the front, and loops may be nested. The list must not be
   * changed while a loop runs. Cost: O(1) per value.
   */
  [Symbol.iterator](): IterableIterator<T> {
    throw new Error("not implemented");
  }

  /**
   * Returns a new iterator over the values, back to front.
   *
   * For `for (const value of list.reversed())`; otherwise it is as
   * [Symbol.iterator]. Cost: O(1) per value.
   */
  reversed(): IterableIterator<T> {
    throw new Error("not implemented");
  }

  /** The number of values. Cost: O(1). */
  get size(): number {
    throw new Error("not implemented");
  }

  /** Returns whether the list holds no values. Cost: O(1). */
  isEmpty(): boolean {
    throw new Error("not implemented");
  }

  // ---- the whole list -----------------------------------------------------

  /**
   * Reverses the order of the values in place, by relinking the nodes.
   *
   * Cost: O(n), without making new nodes.
   */
  reverse(): void {
    throw new Error("not implemented");
  }

  /**
   * Returns a new list with the same values in the same order.
   *
   * A change to one never shows in the other. The copy is shallow, as an
   * array's slice() is: both lists refer to the same values, but each has its
   * own nodes. Cost: O(n).
   */
  clone(): DList<T> {
    throw new Error("not implemented");
  }
}
