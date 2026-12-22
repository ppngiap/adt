"""The PQueue ADT (priority queue, smallest first).

A PQueue holds values and hands them out in order, the one that orders first
coming out first. Values that order alike may come out in any order.

    >>> q = PQueue([30, 10])
    >>> q.push(20)
    >>> q.pop(), len(q)
    (10, 2)

Order
    Values are ordered by <, or, given a key function, by the < of their
    keys, as in sorted(values, key=...). Compare with < only: it is all that
    sorted() asks of a value, so it is all a value may have. For numbers,
    key=lambda x: -x puts the largest first.

Representation
    Hidden. Python does not enforce that; by convention, a name that starts
    with an underscore is private. Name every attribute and helper that way,
    so callers know to keep to the methods below and the representation can
    change without changing any caller. Every body raises
    NotImplementedError: write them until `make test-pqueue` passes.

    Suggested representation: a binary min-heap stored in a list. The
    children of index i are 2i+1 and 2i+2, its parent is (i-1)//2, and no
    value orders before its parent, so the first one is at index 0.
      - push: append, then sift up (swap with the parent while it orders
        before it).
      - pop: take index 0, move the last value there, shrink, then sift down
        (swap with the child that orders first, while that orders before it).
      - __init__ with items, in O(n): sift down every index from n//2-1 down
        to 0 (heapify), not n pushes.

    Don't use heapq or queue.PriorityQueue, and don't sort.

Errors
    Operations that need a value raise IndexError on an empty queue, as
    list.pop() does, and change nothing.

Memory
    Python frees a value when nothing refers to it any more, so the queue
    must not keep a reference to a value it no longer holds.
"""

from collections.abc import Callable, Iterable
from typing import Any

__all__ = ["PQueue"]


class PQueue[T]:
    """A priority queue of T."""

    def __init__(
        self, items: Iterable[T] = (), *, key: Callable[[T], Any] | None = None
    ) -> None:
        """Make a queue holding items, ordered by key(value) or by value.

        items may be any iterable, a generator too: read it once. The queue
        makes a list of its own, and neither changes the caller's nor sees
        later changes to it.

        Pre: the values (or their keys) can be compared with <, consistently:
        a < b and b < c means a < c. Don't change the part of a stored value
        that decides its order. Post: len() is the number of items.
        Cost: O(n), by building the heap bottom-up (heapify).
        """
        raise NotImplementedError

    def push(self, value: T) -> None:
        """Add value.

        Post: len() grew by one. Cost: O(log n) (amortized, as the list
        grows).
        """
        raise NotImplementedError

    def pop(self) -> T:
        """Remove the value that orders first and return it.

        Raises IndexError if the queue is empty. Post: len() shrank by one;
        the queue no longer refers to the value. Cost: O(log n).
        """
        raise NotImplementedError

    def peek(self) -> T:
        """Return the value that orders first without removing it.

        Raises IndexError if the queue is empty. Cost: O(1).
        """
        raise NotImplementedError

    def __len__(self) -> int:
        """Return the number of values: len(q). Cost: O(1)."""
        raise NotImplementedError

    def is_empty(self) -> bool:
        """Return whether the queue holds no values. Cost: O(1)."""
        raise NotImplementedError

    def clear(self) -> None:
        """Remove every value.

        Post: is_empty(); the queue stays usable and keeps its order, and no
        longer refers to the values it held. Cost: O(n) at most.
        """
        raise NotImplementedError

    def copy(self) -> "PQueue[T]":
        """Return a new queue with the same values and key function.

        A change to one never shows in the other. The copy is shallow: both
        queues refer to the same values. Cost: O(n).
        """
        raise NotImplementedError
