/**
 * The SList ADT (singly linked list).
 *
 * An SList is a sequence of values of any type, numbered from 0 at the front.
 * Values can be added and removed at the front, at the back and at any
 * position, and read with get() or a for...of loop.
 *
 *     const list = new SList();
 *     list.pushBack("b");
 *     list.pushFront("a");
 *     [...list]; // ["a", "b"]
 *
 * Representation
 *     Hidden: every field and helper method you add must be #private, as in
 *     #head, and a node class, if you write one, must not be exported, so
 *     callers can only use the methods below and the representation can change
 *     without changing any caller. (A leading underscore, as in _items, is
 *     only a convention: any caller can still read such a field.) Every body
 *     throws "not implemented": write them until `make test-slist` passes.
 *
 *     Suggested representation: a chain of nodes,
 *
 *         { value, next }
 *
 *     with a head, a tail and a size in the SList. Keep these true after every
 *     operation:
 *       - head and tail are both null exactly when size is 0;
 *       - tail.next is null, and tail is reached from head in size-1 steps.
 *
 *     The cases to watch are the ones where tail changes: adding to an empty
 *     list, inserting at the end, removing the last value, and reversing.
 *
 *     Write [Symbol.iterator] as a generator (a method with a * before its
 *     name and yield in its body): each loop then gets an iterator of its
 *     own.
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
 *     tail would).
 */

/**
 * A singly linked list of T. A new one is empty.
 *
 * @template T
 */
export class SList {
  // ---- adding -------------------------------------------------------------

  /**
   * Adds value at the front.
   *
   * Post: size grew by one; front() returns value. Cost: O(1).
   *
   * @param {T} value
   */
  pushFront(value) {
    throw new Error("not implemented");
  }

  /**
   * Adds value at the back.
   *
   * Post: size grew by one; back() returns value. Cost: O(1).
   *
   * @param {T} value
   */
  pushBack(value) {
    throw new Error("not implemented");
  }

  /**
   * Puts value at position index, moving the later values one back.
   *
   * Index size adds at the back. Throws a RangeError, and changes nothing,
   * unless index is an integer in 0..size. Post: get(index) returns value;
   * size grew by one. Cost: O(index), and O(1) at the back.
   *
   * @param {number} index
   * @param {T} value
   */
  insert(index, value) {
    throw new Error("not implemented");
  }

  // ---- removing -----------------------------------------------------------

  /**
   * Removes the front value and returns it.
   *
   * Throws a RangeError if the list is empty. Cost: O(1).
   *
   * @returns {T}
   */
  popFront() {
    throw new Error("not implemented");
  }

  /**
   * Removes the back value and returns it.
   *
   * Throws a RangeError if the list is empty. Cost: O(n): the new
   * tail is found by walking from the head.
   *
   * @returns {T}
   */
  popBack() {
    throw new Error("not implemented");
  }

  /**
   * Removes the value at position index and returns it.
   *
   * The later values move one place forward. Throws a RangeError, and changes
   * nothing, unless index is an integer in 0..size-1.
   * Cost: O(index).
   *
   * @param {number} index
   * @returns {T}
   */
  remove(index) {
    throw new Error("not implemented");
  }

  /**
   * Removes every value.
   *
   * Post: isEmpty(); the list stays usable, and no longer refers to the
   * values it held. Cost: O(1): the garbage collector frees the nodes.
   */
  clear() {
    throw new Error("not implemented");
  }

  // ---- reading and changing in place --------------------------------------

  /**
   * Returns the front value.
   *
   * Throws a RangeError if the list is empty. Cost: O(1).
   *
   * @returns {T}
   */
  front() {
    throw new Error("not implemented");
  }

  /**
   * Returns the back value.
   *
   * Throws a RangeError if the list is empty. Cost: O(1).
   *
   * @returns {T}
   */
  back() {
    throw new Error("not implemented");
  }

  /**
   * Returns the value at position index.
   *
   * Throws a RangeError unless index is an integer in 0..size-1.
   * Cost: O(index).
   *
   * @param {number} index
   * @returns {T}
   */
  get(index) {
    throw new Error("not implemented");
  }

  /**
   * Replaces the value at position index.
   *
   * Throws a RangeError, and changes nothing, unless index is an integer in
   * 0..size-1. Cost: O(index).
   *
   * @param {number} index
   * @param {T} value
   */
  set(index, value) {
    throw new Error("not implemented");
  }

  /**
   * Returns the position of the first value that is the same as value, or -1.
   *
   * The same means what it does to an array's includes(): ===, except that
   * NaN is the same as NaN. So two objects are the same only if they are one
   * object. Cost: O(n).
   *
   * @param {T} value
   * @returns {number}
   */
  find(value) {
    throw new Error("not implemented");
  }

  /**
   * Returns a new iterator over the values, front to back.
   *
   * This is what `for (const value of list)` and `[...list]` call. Every call
   * starts at the front, and loops may be nested. The list must not be
   * changed while a loop runs. Cost: O(1) per value.
   *
   * @returns {IterableIterator<T>}
   */
  [Symbol.iterator]() {
    throw new Error("not implemented");
  }

  /**
   * The number of values. Cost: O(1).
   *
   * @type {number}
   */
  get size() {
    throw new Error("not implemented");
  }

  /**
   * Returns whether the list holds no values. Cost: O(1).
   *
   * @returns {boolean}
   */
  isEmpty() {
    throw new Error("not implemented");
  }

  // ---- the whole list -----------------------------------------------------

  /**
   * Reverses the order of the values in place, by relinking the nodes.
   *
   * Cost: O(n), without making new nodes.
   */
  reverse() {
    throw new Error("not implemented");
  }

  /**
   * Returns a new list with the same values in the same order.
   *
   * A change to one never shows in the other. The copy is shallow, as an
   * array's slice() is: both lists refer to the same values, but each has its
   * own nodes. Cost: O(n).
   *
   * @returns {SList<T>}
   */
  clone() {
    throw new Error("not implemented");
  }
}
