"""The Heap ADT (binary heap, min or max).

A Heap is a priority queue that exposes heap operations beyond push and pop.
Its Kind picks which end of the order is on top:
  - Kind.MIN: the value that orders first (the smallest);
  - Kind.MAX: the value that orders last (the largest).

    >>> h = Heap(Kind.MAX, [10, 30, 20])
    >>> h.replace(5), h.peek()
    (30, 20)

Beyond push, pop and peek it offers:
  - replace(): pop then push, in one sift;
  - pushpop(): push then pop, in one sift (or none);
  - merge(): move in every value of another heap, in O(n+m);
  - heap_sort(), a function: sort a list in place with the heap algorithm.

Order
    Values are ordered by <, or, given a key function, by the < of their
    keys, as in sorted(values, key=...). Compare with < only: it is all that
    sorted() asks of a value, so it is all a value may have. One order serves
    both kinds. Values that order alike may come out in any order.

Representation
    Hidden. Python does not enforce that; by convention, a name that starts
    with an underscore is private. Name every attribute and helper that way,
    so callers know to keep to the methods below and the representation can
    change without changing any caller. Every body raises
    NotImplementedError: write them until `make test-heap` passes.

    Suggested representation: a binary heap stored in a list, with the kind
    and the key function. The children of index i are 2i+1 and 2i+2; its
    parent is (i-1)//2.

    Suggested structure: let one function decide which of two values belongs
    higher up,

        above(a, b)  is  a < b for a min-heap, b < a for a max-heap

    (of their keys), and write _sift_up, _sift_down and _heapify once, as
    functions on a plain list that take such an above. The methods call them
    on the heap's list, and heap_sort calls the same functions on the
    caller's list, as a max-heap: one algorithm serves both.
      - push: append, sift up.
      - pop: take index 0, move the last value there, shrink, sift down.
      - heapify in O(n): sift down every index from n//2-1 down to 0.
      - replace: put value at index 0, sift down, return the old top.
      - pushpop: if the heap is empty, or the top does not belong above
        value, return value; otherwise do as replace does.
      - merge: append other's values, heapify the whole list, clear other.
      - heap_sort: heapify as a max-heap, then for end = n-1 down to 1: swap
        index 0 with index end, and sift index 0 down within the first end
        values. (Give _sift_down a size to stay within: items[:end] would
        be a copy.)

    Don't use heapq, sorted() or list.sort().

Errors
    Operations that need a value raise IndexError on an empty heap, as
    list.pop() does; merge raises ValueError for a heap it can't merge.
    Nothing changes then.

Memory
    Python frees a value when nothing refers to it any more, so the heap must
    not keep a reference to a value it no longer holds.
"""

from collections.abc import Callable, Iterable
from enum import Enum
from typing import Any

__all__ = ["Heap", "Kind", "heap_sort"]


class Kind(Enum):
    """Which end of the order a Heap keeps on top."""

    MIN = "min"
    MAX = "max"


class Heap[T]:
    """A binary heap of T."""

    def __init__(
        self,
        kind: Kind,
        items: Iterable[T] = (),
        *,
        key: Callable[[T], Any] | None = None,
    ) -> None:
        """Make a heap of this kind holding items, ordered by key or by <.

        items may be any iterable, a generator too: read it once. The heap
        makes a list of its own, and neither changes the caller's nor sees
        later changes to it.

        Pre: the values (or their keys) can be compared with <, consistently:
        a < b and b < c means a < c. Don't change the part of a stored value
        that decides its order. Post: len() is the number of items.
        Cost: O(n), by building the heap bottom-up (heapify), not by n
        pushes.
        """
        raise NotImplementedError

    @property
    def kind(self) -> Kind:
        """The kind given to the constructor: h.kind. It can't be set."""
        raise NotImplementedError

    # ---- the usual priority queue operations -------------------------------

    def push(self, value: T) -> None:
        """Add value.

        Post: len() grew by one. Cost: O(log n) (amortized, as the list
        grows).
        """
        raise NotImplementedError

    def pop(self) -> T:
        """Remove the top value and return it.

        Raises IndexError if the heap is empty. Post: len() shrank by one;
        the heap no longer refers to the value. Cost: O(log n).
        """
        raise NotImplementedError

    def peek(self) -> T:
        """Return the top value without removing it.

        Raises IndexError if the heap is empty. Cost: O(1).
        """
        raise NotImplementedError

    # ---- heap-only operations ----------------------------------------------

    def replace(self, value: T) -> T:
        """Remove the top value, add value, and return the old top.

        It returns the old top even if value belongs above it: unlike with
        pushpop, value always stays in the heap. Raises IndexError if the
        heap is empty: there is no top to replace, and value is not added.
        Post: len() is unchanged. Cost: O(log n), one sift down.
        """
        raise NotImplementedError

    def pushpop(self, value: T) -> T:
        """Add value, then remove the top and return it.

        If the heap is empty, or value itself would be on top, value comes
        straight back and the heap does not change. On a tie with the top,
        either may come out. Post: len() is unchanged. Cost: O(log n), at
        most one sift down.
        """
        raise NotImplementedError

    def merge(self, other: "Heap[T]") -> None:
        """Move every value of other into this heap.

        They follow this heap's key function from then on. Raises ValueError,
        and changes neither heap, if other is of another kind, or is this
        heap itself. Post: len() grew by other's old len(); other is empty,
        stays usable, and shares nothing with this heap.
        Cost: O(n+m): append, then heapify (not m pushes).
        """
        raise NotImplementedError

    # ---- size and copy -----------------------------------------------------

    def __len__(self) -> int:
        """Return the number of values: len(h). Cost: O(1)."""
        raise NotImplementedError

    def is_empty(self) -> bool:
        """Return whether the heap holds no values. Cost: O(1)."""
        raise NotImplementedError

    def clear(self) -> None:
        """Remove every value.

        Post: is_empty(); the heap stays usable, keeps its kind and its
        order, and no longer refers to the values it held. Cost: O(n) at
        most.
        """
        raise NotImplementedError

    def copy(self) -> "Heap[T]":
        """Return a new heap with the same values, kind and key function.

        A change to one never shows in the other. The copy is shallow: both
        heaps refer to the same values. Cost: O(n).
        """
        raise NotImplementedError


def heap_sort[T](items: list[T], *, key: Callable[[T], Any] | None = None) -> None:
    """Sort items in place, smallest first, with the heap sort algorithm.

    The order is as in list.sort(key=...), but this is not stable: values
    that order alike may change places. Returns None, as list.sort() does.
    Cost: O(n log n), without making another list.
    """
    raise NotImplementedError
