"""The DList ADT (doubly linked list).

A DList is a sequence of values of any type, numbered from 0 at the front.
Values can be added and removed at the front, at the back and at any
position, and read with get() or a for loop.

    >>> values = DList()
    >>> values.push_back("b")
    >>> values.push_front("a")
    >>> list(values)
    ['a', 'b']

Representation
    Hidden. Python does not enforce that; by convention, a name that starts
    with an underscore is private. Name every attribute and helper that way
    (and the node class: _Node), so callers know to keep to the methods below
    and the representation can change without changing any caller. Every body
    raises NotImplementedError: write them until `make test-dlist` passes.

    Suggested representation: a chain of nodes,

        class _Node:
            __slots__ = ("value", "prev", "next")

    with a head, a tail and a size in the DList. (__slots__ lists the only
    attributes a node has: that saves memory, and a misspelt one is an
    error.) Keep these true after every operation:
      - head and tail are both None exactly when size is 0;
      - head.prev and tail.next are None;
      - n.next.prev is n and n.prev.next is n, wherever those exist.

    Write the linking once: one helper that puts a node before a given one,
    one that unlinks a node, and one that walks to a position from the
    nearer end. Every other operation is a line or two on top of them. A
    sentinel node (a dummy that links the last node to the first) removes the
    special cases at the ends.

    Write __iter__ and __reversed__ as generators (methods with yield in
    them): each loop then gets an iterator of its own.

    Don't wrap a list or collections.deque: the lesson is the links.

Errors
    A position that does not exist raises IndexError, and so does taking a
    value from an empty list; nothing changes then. Unlike with Python's own
    list, a negative index is out of range too. The list may hold None, so
    never take a None value for a missing one.

Memory
    Python frees a value when nothing refers to it any more, so the list must
    not keep a reference to a value it no longer holds (a stale head or
    tail would). Two nodes that refer to each other are a cycle: Python's
    garbage collector frees those a little later, once nothing outside the
    cycle refers to them.
"""

from collections.abc import Iterator

__all__ = ["DList"]


class DList[T]:
    """A doubly linked list of T."""

    def __init__(self) -> None:
        """Make an empty list.

        Post: is_empty(). Cost: O(1).
        """
        raise NotImplementedError

    # ---- adding ------------------------------------------------------------

    def push_front(self, value: T) -> None:
        """Add value at the front.

        Post: len() grew by one; front() returns value. Cost: O(1).
        """
        raise NotImplementedError

    def push_back(self, value: T) -> None:
        """Add value at the back.

        Post: len() grew by one; back() returns value. Cost: O(1).
        """
        raise NotImplementedError

    def insert(self, index: int, value: T) -> None:
        """Put value at position index, moving the later values one back.

        Index len() adds at the back. Raises IndexError, and changes nothing,
        unless 0 <= index <= len(). Post: get(index) returns value; len()
        grew by one. Cost: O(min(index, len() - index)).
        """
        raise NotImplementedError

    # ---- removing ----------------------------------------------------------

    def pop_front(self) -> T:
        """Remove the front value and return it.

        Raises IndexError if the list is empty. Cost: O(1).
        """
        raise NotImplementedError

    def pop_back(self) -> T:
        """Remove the back value and return it.

        Raises IndexError if the list is empty. Cost: O(1).
        """
        raise NotImplementedError

    def remove(self, index: int) -> T:
        """Remove the value at position index and return it.

        The later values move one place forward. Raises IndexError, and
        changes nothing, unless 0 <= index < len(). Cost: O(min(index, len() - index)).
        """
        raise NotImplementedError

    def clear(self) -> None:
        """Remove every value.

        Post: is_empty(); the list stays usable, and no longer refers to the
        values it held. Cost: O(1), plus what Python spends on freeing the
        nodes.
        """
        raise NotImplementedError

    # ---- reading and changing in place -------------------------------------

    def front(self) -> T:
        """Return the front value.

        Raises IndexError if the list is empty. Cost: O(1).
        """
        raise NotImplementedError

    def back(self) -> T:
        """Return the back value.

        Raises IndexError if the list is empty. Cost: O(1).
        """
        raise NotImplementedError

    def get(self, index: int) -> T:
        """Return the value at position index.

        Raises IndexError unless 0 <= index < len(). Cost: O(min(index, len() - index)).
        """
        raise NotImplementedError

    def set(self, index: int, value: T) -> None:
        """Replace the value at position index.

        Raises IndexError, and changes nothing, unless 0 <= index < len().
        Cost: O(min(index, len() - index)).
        """
        raise NotImplementedError

    def find(self, value: T) -> int | None:
        """Return the position of the first value == value, or None.

        Callers must test the result with `is None`: position 0 is false in
        an if. Cost: O(n).
        """
        raise NotImplementedError

    def __iter__(self) -> Iterator[T]:
        """Return a new iterator over the values, front to back.

        This is what `for value in values` calls. Every call starts at the
        front, and loops may be nested. The list must not be changed while a
        loop runs. Cost: O(1) per value.
        """
        raise NotImplementedError

    def __reversed__(self) -> Iterator[T]:
        """Return a new iterator over the values, back to front.

        This is what `for value in reversed(values)` calls; otherwise it is
        as __iter__. Cost: O(1) per value.
        """
        raise NotImplementedError

    def __len__(self) -> int:
        """Return the number of values: len(values). Cost: O(1)."""
        raise NotImplementedError

    def is_empty(self) -> bool:
        """Return whether the list holds no values. Cost: O(1)."""
        raise NotImplementedError

    # ---- the whole list ----------------------------------------------------

    def reverse(self) -> None:
        """Reverse the order of the values in place, by relinking the nodes.

        Cost: O(n), without making new nodes.
        """
        raise NotImplementedError

    def copy(self) -> "DList[T]":
        """Return a new list with the same values in the same order.

        A change to one never shows in the other. The copy is shallow, as
        list.copy() is: both lists refer to the same values, but each has its
        own nodes. Cost: O(n).
        """
        raise NotImplementedError
