"""The Stack ADT (last in, first out).

A Stack holds values of any type. The newest value is on top: push() puts a
value on top, pop() removes and returns it.

    >>> s = Stack()
    >>> s.push("a")
    >>> s.push("b")
    >>> s.pop(), len(s)
    ('b', 1)

Representation
    Hidden. Python does not enforce that; by convention, a name that starts
    with an underscore is private. Name every attribute and helper that way
    (self._items), so callers know to keep to the methods below and the
    representation can change without changing any caller. Every body raises
    NotImplementedError: write them until `make test-stack` passes.

    Suggested representations (pick one; the tests do not care which):
      - a list, with the top at the end: append() and pop() there are
        amortized O(1), while at the front every other value would move;
      - a singly linked list of nodes with the top as the head: push and pop
        are O(1).

    Don't wrap collections.deque or queue.LifoQueue.

Errors
    Operations that need a value raise IndexError on an empty stack, as
    list.pop() does, and change nothing. Don't return None instead: None is
    a value a stack may hold.

Memory
    Python frees a value when nothing refers to it any more, so the stack
    must not keep a reference to a value it no longer holds.
"""

__all__ = ["Stack"]


class Stack[T]:
    """A last-in, first-out stack of T."""

    def __init__(self) -> None:
        """Make an empty stack.

        Post: is_empty(). Cost: O(1).
        """
        raise NotImplementedError

    def push(self, value: T) -> None:
        """Put value on top.

        Post: len() grew by one; peek() returns value. Cost: O(1) (amortized,
        if backed by a list).
        """
        raise NotImplementedError

    def pop(self) -> T:
        """Remove the top value and return it.

        Raises IndexError if the stack is empty. Post: len() shrank by one;
        the stack no longer refers to the value. Cost: O(1).
        """
        raise NotImplementedError

    def peek(self) -> T:
        """Return the top value without removing it.

        Raises IndexError if the stack is empty. Cost: O(1).
        """
        raise NotImplementedError

    def __len__(self) -> int:
        """Return the number of values: len(s). Cost: O(1)."""
        raise NotImplementedError

    def is_empty(self) -> bool:
        """Return whether the stack holds no values. Cost: O(1)."""
        raise NotImplementedError

    def clear(self) -> None:
        """Remove every value.

        Post: is_empty(); the stack stays usable, and no longer refers to the
        values it held. Cost: O(n) at most.
        """
        raise NotImplementedError

    def copy(self) -> "Stack[T]":
        """Return a new stack with the same values in the same order.

        A push or pop on one never shows in the other. The copy is shallow,
        as list.copy() is: both stacks refer to the same values.
        Cost: O(n).
        """
        raise NotImplementedError
