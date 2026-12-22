"""What the tests of every ADT share: watching references and comparisons.

Everything else the tests need is in the standard library's unittest.
"""

import gc
import unittest
import weakref
from collections.abc import Callable, Iterable
from typing import Any


class Tracked:
    """A value the tests can watch: a weak reference tells when it is gone."""

    __slots__ = ("id", "__weakref__")

    def __init__(self, id: int) -> None:
        self.id = id

    def __repr__(self) -> str:
        return f"Tracked({self.id})"


type Ref = weakref.ref[Tracked]


def add_tracked(add: Callable[[Tracked], Any], ids: Iterable[int]) -> list[Ref]:
    """Pass a new Tracked for each id to add, and return weak references.

    The container is then the only one that holds the values. (A loop in the
    test itself would keep the last one alive in its loop variable.)
    """
    refs = []
    for id in ids:
        value = Tracked(id)
        refs.append(weakref.ref(value))
        add(value)
    return refs


class LessCounter:
    """Makes keys that support < and nothing else, and counts its uses.

    Pass counter.key as the key function of an ordered ADT. Two such keys are
    never ==, and <= raises TypeError.
    """

    def __init__(self) -> None:
        self.count = 0

    def key(self, value: Any) -> "_LessKey":
        return _LessKey(value, self)


class _LessKey:
    __slots__ = ("value", "counter")

    def __init__(self, value: Any, counter: LessCounter) -> None:
        self.value = value
        self.counter = counter

    def __lt__(self, other: "_LessKey") -> bool:
        self.counter.count += 1
        return self.value < other.value


class AdtTestCase(unittest.TestCase):
    """unittest.TestCase, plus assertions about references.

    assertEqual() on long lists and dicts reports only the first difference:
    the full comparison that unittest prints can take minutes to work out.
    """

    LONG = 200

    def setUp(self) -> None:
        self.addTypeEqualityFunc(list, self._assert_lists_equal)
        self.addTypeEqualityFunc(dict, self._assert_dicts_equal)

    def _assert_lists_equal(self, got: list, want: list, msg: Any = None) -> None:
        if max(len(got), len(want)) <= self.LONG:
            self.assertListEqual(got, want, msg)
        elif got != want:
            for i, (a, b) in enumerate(zip(got, want)):
                if a != b:
                    self.fail(f"at position {i}: got {a!r}, want {b!r}")
            self.fail(f"got {len(got)} values, want {len(want)}")

    def _assert_dicts_equal(self, got: dict, want: dict, msg: Any = None) -> None:
        if max(len(got), len(want)) <= self.LONG:
            self.assertDictEqual(got, want, msg)
        elif got != want:
            for key in want:
                if key not in got:
                    self.fail(f"key {key!r} is missing")
                if got[key] != want[key]:
                    self.fail(f"key {key!r}: got {got[key]!r}, want {want[key]!r}")
            self.fail(f"got {len(got)} entries, want {len(want)}")

    def assert_released(self, refs: Iterable[Ref]) -> None:
        """Fail unless nothing refers to these values any more."""
        gc.collect()  # frees nodes that refer to each other in a cycle
        held = [value for ref in refs if (value := ref()) is not None]
        if held:
            self.fail(f"the container still holds a reference to {held}")

    def assert_alive(self, refs: Iterable[Ref]) -> None:
        """Fail if one of these values is gone."""
        if any(ref() is None for ref in refs):
            self.fail("the container lost a value it should still hold")
