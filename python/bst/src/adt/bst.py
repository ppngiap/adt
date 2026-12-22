"""The BST ADT (binary search tree, a sorted set).

A BST holds distinct values, kept in order: for every node, the values in its
left subtree order before it and the values in its right subtree order after
it.

    >>> tree = BST()
    >>> for value in (50, 30, 70):
    ...     tree.insert(value)
    True
    True
    True
    >>> list(tree.in_order()), 30 in tree
    ([30, 50, 70], True)

Order
    Values are ordered by <, or, given a key function, by the < of their
    keys, as in sorted(values, key=...). Compare with < only: it is all that
    sorted() asks of a value, so it is all a value may have. Two values are
    the same when neither orders before the other; the tree never holds two
    such.

    The tree is not balanced: its shape depends on the order of the inserts,
    and so does the cost of each operation, O(h) for a tree of height h:
    O(log n) for random inserts, O(n) for sorted ones.

Representation
    Hidden. Python does not enforce that; by convention, a name that starts
    with an underscore is private. Name every attribute and helper that way,
    so callers know to keep to the methods below and the representation can
    change without changing any caller. Every body raises
    NotImplementedError: write them until `make test-bst` passes.

    Suggested representation: nodes with a value, a left and a right (a
    _Node class with __slots__), and in the BST the root, the size and the
    key function.

    Remove follows one rule (the tests check the shape it leaves):
      - a node with no child is unlinked;
      - a node with one child is replaced by that child;
      - a node with two children takes the value of its in-order successor
        (the smallest value in its right subtree), and the successor's node
        is removed in its place: it has no left child, so its right child
        replaces it.

    Write the traversals as generators. In a recursive one, `yield from`
    passes on what the call for a subtree yields. level_order needs a queue
    of nodes to visit; collections.deque is fine for that.

Recursion
    Python stops a recursion at about 1000 calls with RecursionError, and
    sorted inserts make a tree of any height. So insert, remove, get, min,
    max and `in` must work with a loop, on a tree of any height. The
    traversals, height and copy may recurse, and fail on a tree that is
    taller than the limit. (With a stack of nodes of your own they need not.)

Errors
    min() and max() raise IndexError on an empty tree; get() and remove()
    raise KeyError for a value that is not there, as set.remove() does.
    Nothing changes then.

Memory
    Python frees a value when nothing refers to it any more, so the tree must
    not keep a reference to a value it no longer holds.
"""

from collections.abc import Callable, Iterator
from typing import Any

__all__ = ["BST"]


class BST[T]:
    """A binary search tree holding a set of distinct T."""

    def __init__(self, *, key: Callable[[T], Any] | None = None) -> None:
        """Make an empty tree, ordered by key(value), or by value itself.

        Pre: the values (or their keys) can be compared with <, consistently:
        a < b and b < c means a < c. Don't change the part of a stored value
        that decides its order. Post: is_empty(); height() == 0. Cost: O(1).
        """
        raise NotImplementedError

    # ---- changing ----------------------------------------------------------

    def insert(self, value: T) -> bool:
        """Add value as a new leaf and return True.

        If the tree already holds the same value, return False and change
        nothing: the tree keeps the old value. Cost: O(h).
        """
        raise NotImplementedError

    def remove(self, value: T) -> T:
        """Remove the value that is the same as value, and return it.

        Follows the rule in the module's description. Raises KeyError, and
        changes nothing, if there is none. Cost: O(h).
        """
        raise NotImplementedError

    def clear(self) -> None:
        """Remove every value.

        Post: is_empty(); the tree stays usable and keeps its order.
        Cost: O(1), plus what Python spends on freeing the nodes.
        """
        raise NotImplementedError

    # ---- looking up --------------------------------------------------------

    def __contains__(self, value: T) -> bool:
        """Return whether the tree holds value: value in tree. Cost: O(h)."""
        raise NotImplementedError

    def get(self, value: T) -> T:
        """Return the stored value that is the same as value.

        It may differ from value in ways the order ignores. Raises KeyError
        if there is none. Cost: O(h).
        """
        raise NotImplementedError

    def min(self) -> T:
        """Return the value that orders first.

        Raises IndexError if the tree is empty. Cost: O(h).
        """
        raise NotImplementedError

    def max(self) -> T:
        """Return the value that orders last.

        Raises IndexError if the tree is empty. Cost: O(h).
        """
        raise NotImplementedError

    # ---- traversals --------------------------------------------------------
    #
    # Each returns a new iterator, for a for loop. The tree must not be
    # changed while the loop runs.

    def in_order(self) -> Iterator[T]:
        """Visit the left subtree, the node, then the right subtree.

        That is every value in order. Cost: O(n) for them all, if each level
        of the tree is walked once (`yield from` in a recursive generator
        costs O(h) per value).
        """
        raise NotImplementedError

    def pre_order(self) -> Iterator[T]:
        """Visit each node before its subtrees: node, left, right.

        Inserted into an empty tree in this order, the values rebuild the
        same shape. Cost: as in_order.
        """
        raise NotImplementedError

    def post_order(self) -> Iterator[T]:
        """Visit each node after its subtrees: left, right, node.

        Cost: as in_order.
        """
        raise NotImplementedError

    def level_order(self) -> Iterator[T]:
        """Visit the nodes level by level from the root, left to right.

        Cost: O(n) for them all, plus memory for the widest level.
        """
        raise NotImplementedError

    # ---- size and copy -----------------------------------------------------

    def __len__(self) -> int:
        """Return the number of values: len(tree). Cost: O(1)."""
        raise NotImplementedError

    def is_empty(self) -> bool:
        """Return whether the tree holds no values. Cost: O(1)."""
        raise NotImplementedError

    def height(self) -> int:
        """Return the number of nodes on the longest path down to a leaf.

        0 for an empty tree, 1 for a single node. Cost: O(n).
        """
        raise NotImplementedError

    def copy(self) -> "BST[T]":
        """Return a new tree with the same values, shape and key function.

        A change to one never shows in the other. The copy is shallow: both
        trees refer to the same values, but each has its own nodes.
        Cost: O(n): copy node by node, don't insert again.
        """
        raise NotImplementedError
