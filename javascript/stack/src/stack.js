/**
 * The Stack ADT (last in, first out).
 *
 * A Stack holds values of any type. The newest value is on top: push() puts a
 * value on top, pop() removes and returns it.
 *
 *     const s = new Stack();
 *     s.push("a");
 *     s.push("b");
 *     s.pop(); // "b"
 *     s.size; // 1
 *
 * Representation
 *     Hidden: every field and helper method you add must be #private, as in
 *     #items, so callers can only use the methods below and the representation
 *     can change without changing any caller. (A leading underscore, as in
 *     _items, is only a convention: any caller can still read such a field.)
 *     Every body throws "not implemented": write them until `make test-stack`
 *     passes, and add a constructor if your fields need one.
 *
 *     Suggested representations (pick one; the tests do not care which):
 *       - an array, with the top at the end: push() and pop() there are
 *         amortized O(1), while at the front every other value would move;
 *       - a singly linked list of nodes with the top as the head: push and
 *         pop are O(1).
 *
 * Errors
 *     Operations that need a value throw a RangeError on an empty stack, and
 *     change nothing. Don't return undefined instead, as an array's pop()
 *     does: undefined is a value a stack may hold.
 *
 * Memory
 *     JavaScript frees a value when nothing refers to it any more, so the
 *     stack must not keep a reference to a value it no longer holds.
 */

/**
 * A last-in, first-out stack of T. A new one is empty.
 *
 * @template T
 */
export class Stack {
  /**
   * Puts value on top.
   *
   * Post: size grew by one; peek() returns value.
   * Cost: O(1) (amortized, if backed by an array).
   *
   * @param {T} value
   */
  push(value) {
    throw new Error("not implemented");
  }

  /**
   * Removes the top value and returns it.
   *
   * Throws a RangeError if the stack is empty. Post: size shrank by one; the
   * stack no longer refers to the value. Cost: O(1).
   *
   * @returns {T}
   */
  pop() {
    throw new Error("not implemented");
  }

  /**
   * Returns the top value without removing it.
   *
   * Throws a RangeError if the stack is empty. Cost: O(1).
   *
   * @returns {T}
   */
  peek() {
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
   * Returns whether the stack holds no values. Cost: O(1).
   *
   * @returns {boolean}
   */
  isEmpty() {
    throw new Error("not implemented");
  }

  /**
   * Removes every value.
   *
   * Post: isEmpty(); the stack stays usable, and no longer refers to the
   * values it held. Cost: O(n) at most.
   */
  clear() {
    throw new Error("not implemented");
  }

  /**
   * Returns a new stack with the same values in the same order.
   *
   * A push or pop on one never shows in the other. The copy is shallow, as an
   * array's slice() is: both stacks refer to the same values. Cost: O(n).
   *
   * @returns {Stack<T>}
   */
  clone() {
    throw new Error("not implemented");
  }
}
