"""The Queue ADT (first in, first out).

A Queue holds values of any type. enqueue() adds a value at the back,
dequeue() removes and returns the one at the front, which has waited longest.

    >>> q = Queue()
    >>> q.enqueue("a")
    >>> q.enqueue("b")
    >>> q.dequeue(), len(q)
    ('a', 1)

Representation
    Hidden. Python does not enforce that; by convention, a name that starts
    with an underscore is private. Name every attribute and helper that way,
    so callers know to keep to the methods below and the representation can
    change without changing any caller. Every body raises
    NotImplementedError: write them until `make test-queue` passes.

    Suggested representations (pick one; the tests do not care which):
      - a ring buffer: a list used as a fixed array of slots ([None] * n),
        the index of the front, and the number of values. The back is at
        (front + size) % len(slots). When it is full, make a list of twice
        the slots and copy the values over in queue order, starting at index
        0. Enqueue is amortized O(1), dequeue O(1).
      - a singly linked list with references to its first and last node:
        enqueue links after the last, dequeue unlinks the first. Both are
        O(1). Dequeuing the only value must reset both references.

    Don't use list.pop(0): it is O(n), because every value left moves one
    place. Don't wrap collections.deque or queue.Queue.

Errors
    Operations that need a value raise IndexError on an empty queue, as
    list.pop() does, and change nothing. Don't return None instead, and
    don't tell a free slot by the None in it: None is a value a queue may
    hold.

Memory
    Python frees a value when nothing refers to it any more, so the queue
    must not keep a reference to a value it no longer holds. In a ring
    buffer, set the slot of a dequeued value back to None.
"""

__all__ = ["Queue"]


class Queue[T]:
    """A first-in, first-out queue of T."""

    def __init__(self) -> None:
        """Make an empty queue.

        Post: is_empty(). Cost: O(1).
        """
        raise NotImplementedError

    def enqueue(self, value: T) -> None:
        """Add value at the back.

        Post: len() grew by one; value comes out after every value already in
        the queue. Cost: O(1) (amortized, if an array grows).
        """
        raise NotImplementedError

    def dequeue(self) -> T:
        """Remove the front value and return it.

        Raises IndexError if the queue is empty. Post: len() shrank by one;
        the queue no longer refers to the value. Cost: O(1).
        """
        raise NotImplementedError

    def peek(self) -> T:
        """Return the front value (the next to come out) without removing it.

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

        Post: is_empty(); the queue stays usable, and no longer refers to the
        values it held. Cost: O(n) at most.
        """
        raise NotImplementedError

    def copy(self) -> "Queue[T]":
        """Return a new queue with the same values in the same order.

        A change to one never shows in the other. The copy is shallow, as
        list.copy() is: both queues refer to the same values. Cost: O(n).
        """
        raise NotImplementedError
