/**
 * The BST ADT (binary search tree, a sorted set).
 *
 * A BST holds distinct values, kept in order: for every node, the values in
 * its left subtree order before it and the values in its right subtree order
 * after it.
 *
 *     const tree = new BST();
 *     tree.insert(50);
 *     tree.insert(30);
 *     tree.insert(70);
 *     [...tree.inOrder()]; // [30, 50, 70]
 *
 * Order
 *     A compare function like the one of an array's sort() gives the order:
 *     compare(a, b) is negative if a orders before b, positive if a orders
 *     after b, and 0 if they are the same. Only the sign counts: it need not
 *     be -1 or 1. Two values are the same when compare says so, not when they
 *     are ===; the tree never holds two such.
 *
 *     The tree is not balanced: its shape depends on the order of the
 *     inserts, and so does the cost of each operation, O(h) for a tree of
 *     height h: O(log n) for random inserts, O(n) for sorted ones.
 *
 * Representation
 *     Hidden: every field and helper method you add must be #private, as in
 *     #root, and a node class, if you write one, must not be exported, so
 *     callers can only use the methods below and the representation can change
 *     without changing any caller. (A leading underscore, as in _items, is
 *     only a convention: any caller can still read such a field.) Every body
 *     throws "not implemented": write them until `make test-bst` passes.
 *
 *     Suggested representation: nodes with a value, a left and a right (null
 *     where there is no child), and in the BST the root, the size and the
 *     compare function.
 *
 *     Remove follows one rule (the tests check the shape it leaves):
 *       - a node with no child is unlinked;
 *       - a node with one child is replaced by that child;
 *       - a node with two children takes the value of its in-order successor
 *         (the smallest value in its right subtree), and the successor's node
 *         is removed in its place: it has no left child, so its right child
 *         replaces it.
 *
 *     Recursion runs out of stack at a depth of some 10,000 calls, and a tree
 *     made by sorted inserts is as tall as it has values. insert, remove,
 *     contains, get, min and max must therefore loop. The traversals, height
 *     and clone may recurse: the tests don't use them on a tree that tall.
 *     (With a stack of nodes of your own they need not.)
 *
 * Errors
 *     min() and max() throw a RangeError on an empty tree. A lookup that
 *     finds nothing is an ordinary answer, not an error: get() and remove()
 *     return undefined then, as a Map's get() does.
 *
 * Memory
 *     JavaScript frees a value when nothing refers to it any more, so the
 *     tree must not keep a reference to a value it no longer holds.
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
 * A binary search tree holding a set of distinct T.
 *
 * @template T
 */
export class BST {
  /**
   * Makes an empty tree, ordered by compare.
   *
   * Pre: compare is consistent: if a orders before b, and b before c, then a
   * orders before c. Don't change the part of a stored value that decides its
   * order. Post: isEmpty(); height() is 0. Cost: O(1).
   *
   * @param {Compare<T>} [compare]
   */
  constructor(compare = ascending) {
    throw new Error("not implemented");
  }

  // ---- changing -----------------------------------------------------------

  /**
   * Adds value as a new leaf and returns true.
   *
   * If the tree already holds the same value, returns false and changes
   * nothing: the tree keeps the old value. Cost: O(h).
   *
   * @param {T} value
   * @returns {boolean}
   */
  insert(value) {
    throw new Error("not implemented");
  }

  /**
   * Removes the value that is the same as value, and returns it.
   *
   * Follows the rule at the top of this file. Returns undefined, and changes
   * nothing, if there is none. Cost: O(h).
   *
   * @param {T} value
   * @returns {T | undefined}
   */
  remove(value) {
    throw new Error("not implemented");
  }

  /**
   * Removes every value.
   *
   * Post: isEmpty(); the tree stays usable and keeps its order. Cost: O(1):
   * the garbage collector frees the nodes.
   */
  clear() {
    throw new Error("not implemented");
  }

  // ---- looking up ---------------------------------------------------------

  /**
   * Returns whether the tree holds value. Cost: O(h).
   *
   * @param {T} value
   * @returns {boolean}
   */
  contains(value) {
    throw new Error("not implemented");
  }

  /**
   * Returns the stored value that is the same as value, or undefined.
   *
   * It may differ from value in ways that compare ignores. Cost: O(h).
   *
   * @param {T} value
   * @returns {T | undefined}
   */
  get(value) {
    throw new Error("not implemented");
  }

  /**
   * Returns the value that orders first.
   *
   * Throws a RangeError if the tree is empty. Cost: O(h).
   *
   * @returns {T}
   */
  min() {
    throw new Error("not implemented");
  }

  /**
   * Returns the value that orders last.
   *
   * Throws a RangeError if the tree is empty. Cost: O(h).
   *
   * @returns {T}
   */
  max() {
    throw new Error("not implemented");
  }

  // ---- traversals ---------------------------------------------------------
  //
  // Each returns a new iterator, for a for...of loop: write them as
  // generators (a method with a * before its name and yield in its body). The
  // tree must not be changed while the loop runs.

  /**
   * Visits the left subtree, the node, then the right subtree.
   *
   * That is every value in order. Cost: O(n) for them all, if each level of
   * the tree is walked once (yield* in a recursive generator costs O(h) per
   * value).
   *
   * @returns {IterableIterator<T>}
   */
  inOrder() {
    throw new Error("not implemented");
  }

  /**
   * Visits each node before its subtrees: node, left, right.
   *
   * Inserted into an empty tree in this order, the values rebuild the same
   * shape. Cost: as inOrder.
   *
   * @returns {IterableIterator<T>}
   */
  preOrder() {
    throw new Error("not implemented");
  }

  /**
   * Visits each node after its subtrees: left, right, node.
   *
   * Cost: as inOrder.
   *
   * @returns {IterableIterator<T>}
   */
  postOrder() {
    throw new Error("not implemented");
  }

  /**
   * Visits the nodes level by level from the root, left to right.
   *
   * Cost: O(n) for them all, plus memory for the widest level.
   *
   * @returns {IterableIterator<T>}
   */
  levelOrder() {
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
   * Returns whether the tree holds no values. Cost: O(1).
   *
   * @returns {boolean}
   */
  isEmpty() {
    throw new Error("not implemented");
  }

  /**
   * Returns the number of nodes on the longest path down to a leaf.
   *
   * 0 for an empty tree, 1 for a single node. Cost: O(n).
   *
   * @returns {number}
   */
  height() {
    throw new Error("not implemented");
  }

  /**
   * Returns a new tree with the same values, shape and compare function.
   *
   * A change to one never shows in the other. The copy is shallow: both trees
   * refer to the same values, but each has its own nodes. Cost: O(n): copy
   * node by node, don't insert again.
   *
   * @returns {BST<T>}
   */
  clone() {
    throw new Error("not implemented");
  }
}
