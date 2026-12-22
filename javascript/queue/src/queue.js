/**
 * The Queue ADT (first in, first out).
 *
 * A Queue holds values of any type. enqueue() adds a value at the back,
 * dequeue() removes and returns the one at the front, which has waited
 * longest.
 *
 *     const q = new Queue();
 *     q.enqueue("a");
 *     q.enqueue("b");
 *     q.dequeue(); // "a"
 *     q.size; // 1
 *
 * Representation
 *     Hidden: every field and helper method you add must be #private, as in
 *     #front, so callers can only use the methods below and the representation
 *     can change without changing any caller. (A leading underscore, as in
 *     _items, is only a convention: any caller can still read such a field.)
 *     Every body throws "not implemented": write them until `make test-queue`
 *     passes, and add a constructor if your fields need one.
 *
 *     Suggested representations (pick one; the tests do not care which):
 *       - a ring buffer: an array used as a fixed number of slots, the index
 *         of the front, and the number of values. The back is at
 *         (front + size) % slots.length. When it is full, make an array of
 *         twice the slots and copy the values over in queue order, starting
 *         at index 0. Enqueue is amortized O(1), dequeue O(1).
 *       - a singly linked list with references to its first and last node:
 *         enqueue links after the last, dequeue unlinks the first. Both are
 *         O(1). Dequeuing the only value must reset both references.
 *
 *     Don't use an array's shift(): it may move every value that is left,
 *     which is O(n).
 *
 * Errors
 *     Operations that need a value throw a RangeError on an empty queue, and
 *     change nothing. Don't return undefined instead, and don't tell a free
 *     slot by the undefined in it: undefined is a value a queue may hold.
 *
 * Memory
 *     JavaScript frees a value when nothing refers to it any more, so the
 *     queue must not keep a reference to a value it no longer holds. In a
 *     ring buffer, set the slot of a dequeued value back to undefined.
 */

/**
 * A first-in, first-out queue of T. A new one is empty.
 *
 * @template T
 */
export class Queue {
  /**
   * Adds value at the back.
   *
   * Post: size grew by one; value comes out after every value already in the
   * queue. Cost: O(1) (amortized, if an array grows).
   *
   * @param {T} value
   */
  enqueue(value) {
    throw new Error("not implemented");
  }

  /**
   * Removes the front value and returns it.
   *
   * Throws a RangeError if the queue is empty. Post: size shrank by one; the
   * queue no longer refers to the value. Cost: O(1).
   *
   * @returns {T}
   */
  dequeue() {
    throw new Error("not implemented");
  }

  /**
   * Returns the front value (the next to come out) without removing it.
   *
   * Throws a RangeError if the queue is empty. Cost: O(1).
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
   * Returns whether the queue holds no values. Cost: O(1).
   *
   * @returns {boolean}
   */
  isEmpty() {
    throw new Error("not implemented");
  }

  /**
   * Removes every value.
   *
   * Post: isEmpty(); the queue stays usable, and no longer refers to the
   * values it held. Cost: O(n) at most.
   */
  clear() {
    throw new Error("not implemented");
  }

  /**
   * Returns a new queue with the same values in the same order.
   *
   * A change to one never shows in the other. The copy is shallow, as an
   * array's slice() is: both queues refer to the same values. Cost: O(n).
   *
   * @returns {Queue<T>}
   */
  clone() {
    throw new Error("not implemented");
  }
}
