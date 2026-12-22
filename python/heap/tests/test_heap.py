"""Tests the Heap ADT through its public functions only.

A sorted list serves as the model the heap is checked against. Values that
order alike may come out in any order, so the tests never ask which of them
came first.
"""

import random
from operator import attrgetter

from adt.heap import Heap, Kind, heap_sort
from adt_testing import AdtTestCase, LessCounter, Tracked, add_tracked


def push_all(kind, values):
    """Make a heap by pushing the values one by one."""
    h = Heap(kind)
    for v in values:
        h.push(v)
    return h


def drain(h):
    """Pop every value and return them in the order they came out."""
    return [h.pop() for _ in range(len(h))]


def in_heap_order(kind, values):
    """Return the values in the order a heap of this kind hands them out."""
    return sorted(values, reverse=kind is Kind.MAX)


def last_digit(v):
    return v % 10


class HeapTest(AdtTestCase):
    def assert_empty(self, h):
        self.assertEqual(len(h), 0)
        self.assertIs(h.is_empty(), True)
        self.assertRaises(IndexError, h.peek)
        self.assertRaises(IndexError, h.pop)
        self.assertRaises(IndexError, h.replace, 5)
        self.assertEqual(len(h), 0)  # replace did not add its value

    # ---- lifecycle ---------------------------------------------------------

    def test_new_heaps_are_empty(self):
        for kind in Kind:
            h = Heap(kind)
            self.assert_empty(h)
            self.assertIs(h.kind, kind)

    def test_heaps_are_independent(self):
        a, b = Heap(Kind.MIN), Heap(Kind.MIN)
        a.push(1)
        self.assert_empty(b)

    # ---- push, peek, pop ---------------------------------------------------

    def test_min_heap_puts_the_smallest_on_top(self):
        h = push_all(Kind.MIN, [50, 30, 70, 20, 40, 60, 10])
        self.assertEqual(len(h), 7)
        self.assertIs(h.is_empty(), False)
        self.assertEqual(h.peek(), 10)
        self.assertEqual(len(h), 7)  # peek does not remove
        self.assertEqual(drain(h), [10, 20, 30, 40, 50, 60, 70])
        self.assert_empty(h)

    def test_max_heap_puts_the_largest_on_top(self):
        h = push_all(Kind.MAX, [50, 30, 70, 20, 40, 60, 10])
        self.assertEqual(h.peek(), 70)
        self.assertEqual(drain(h), [70, 60, 50, 40, 30, 20, 10])

    def test_top_follows_each_push(self):
        smallest, largest = Heap(Kind.MIN), Heap(Kind.MAX)
        seen = []
        for v in (50, 30, 40, 10, 20, 90):
            smallest.push(v)
            largest.push(v)
            seen.append(v)
            self.assertEqual(smallest.peek(), min(seen))
            self.assertEqual(largest.peek(), max(seen))

    def test_equal_and_false_values_all_come_out(self):
        values = [5, 5, 0, 1, 1, 0, 9, 5]
        for kind in Kind:
            self.assertEqual(drain(push_all(kind, values)), in_heap_order(kind, values))

    def test_strings(self):
        words = ["pear", "apple", "fig", "banana", "kiwi"]
        for kind in Kind:
            self.assertEqual(drain(Heap(kind, words)), in_heap_order(kind, words))

    def test_push_every_size(self):
        rng = random.Random(7)
        for kind in Kind:
            for n in range(65):
                values = [rng.randrange(20) for _ in range(n)]
                h = push_all(kind, values)
                self.assertEqual(drain(h), in_heap_order(kind, values))

    def test_many_values(self):
        rng = random.Random(99)
        values = [rng.randrange(1_000_000) for _ in range(20_000)]
        h = push_all(Kind.MAX, values)
        self.assertEqual(drain(h), in_heap_order(Kind.MAX, values))

    # ---- order -------------------------------------------------------------

    def test_key_gives_the_order(self):
        for kind, want in ((Kind.MIN, [41, 32, 13]), (Kind.MAX, [13, 32, 41])):
            h = Heap(kind, [13, 41], key=last_digit)
            h.push(32)
            self.assertEqual(drain(h), want)

    def test_only_less_than_is_needed(self):
        for kind in Kind:
            h = Heap(kind, [3, 1, 2, 3], key=LessCounter().key)
            h.push(1)
            self.assertEqual(h.pushpop(h.peek()), in_heap_order(kind, [3, 1])[0])
            self.assertEqual(drain(h), in_heap_order(kind, [3, 1, 2, 3, 1]))

    # ---- building from items -----------------------------------------------

    def test_items_every_size(self):
        rng = random.Random(11)
        for kind in Kind:
            for n in range(65):
                values = [rng.randrange(20) for _ in range(n)]
                h = Heap(kind, values)
                self.assertEqual(len(h), n)
                self.assertIs(h.kind, kind)
                self.assertEqual(drain(h), in_heap_order(kind, values))

    def test_items_may_be_any_iterable(self):
        self.assertEqual(drain(Heap(Kind.MIN, (v * v for v in (3, 1, 2)))), [1, 4, 9])
        self.assertEqual(drain(Heap(Kind.MAX, {3, 1, 2})), [3, 2, 1])

    def test_items_are_copied(self):
        items = [5, 4, 3, 2, 1]
        h = Heap(Kind.MIN, items)
        self.assertEqual(items, [5, 4, 3, 2, 1])  # not rearranged
        items[0] = -100
        items.append(100)
        h.push(0)
        self.assertEqual(drain(h), [0, 1, 2, 3, 4, 5])
        self.assertEqual(items, [-100, 4, 3, 2, 1, 100])

    def test_building_takes_linear_time(self):
        # Heapify needs at most 2n comparisons. Pushing these values one by
        # one would need about 40,000, as each one goes all the way up.
        n = 4096
        for kind in Kind:
            counter = LessCounter()
            worst = in_heap_order(kind, range(n))[::-1]
            h = Heap(kind, worst, key=counter.key)
            self.assertLess(counter.count, 5 * n)
            self.assertEqual(h.peek(), worst[-1])

    # ---- replace -----------------------------------------------------------

    def test_replace_returns_the_old_top_and_adds_the_value(self):
        h = Heap(Kind.MIN, [20, 50, 30])
        self.assertEqual(h.replace(40), 20)
        self.assertEqual(len(h), 3)
        self.assertEqual(drain(h), [30, 40, 50])

    def test_replace_with_a_new_top(self):
        # Unlike pushpop, replace returns the old top even if value is better.
        h = Heap(Kind.MIN, [20, 50, 30])
        self.assertEqual(h.replace(5), 20)
        self.assertEqual(h.peek(), 5)
        self.assertEqual(drain(h), [5, 30, 50])

    def test_replace_on_a_max_heap(self):
        h = Heap(Kind.MAX, [20, 50, 30])
        self.assertEqual(h.replace(10), 50)
        self.assertEqual(drain(h), [30, 20, 10])

    # ---- pushpop -----------------------------------------------------------

    def test_pushpop_returns_the_old_top_when_value_is_worse(self):
        h = Heap(Kind.MIN, [20, 50, 30])
        self.assertEqual(h.pushpop(40), 20)
        self.assertEqual(len(h), 3)
        self.assertEqual(h.peek(), 30)
        self.assertEqual(drain(h), [30, 40, 50])

    def test_pushpop_returns_the_value_when_it_would_be_on_top(self):
        h = Heap(Kind.MIN, [20, 50, 30])
        self.assertEqual(h.pushpop(5), 5)  # straight back out
        self.assertEqual(drain(h), [20, 30, 50])

    def test_pushpop_on_an_empty_heap(self):
        h = Heap(Kind.MAX)
        self.assertEqual(h.pushpop(5), 5)
        self.assert_empty(h)

    def test_pushpop_on_a_max_heap(self):
        h = Heap(Kind.MAX, [20, 50, 30])
        self.assertEqual(h.pushpop(60), 60)
        self.assertEqual(h.pushpop(40), 50)
        self.assertEqual(h.peek(), 40)
        self.assertEqual(drain(h), [40, 30, 20])

    def test_pushpop_with_a_tie(self):
        h = Heap(Kind.MIN, [20, 50])
        self.assertEqual(h.pushpop(20), 20)  # either 20 may come out
        self.assertEqual(drain(h), [20, 50])

    # ---- random operations -------------------------------------------------

    def test_random_operations_match_a_sorted_list(self):
        for kind in Kind:
            h, model = Heap(kind), []  # the model is in the order h pops
            rng = random.Random(2024)  # fixed seed: every run is the same
            for _ in range(8000):
                v, op = rng.randrange(100), rng.randrange(10)
                if not model or op < 4:
                    h.push(v)
                    model = in_heap_order(kind, model + [v])
                elif op < 7:
                    self.assertEqual(h.pop(), model.pop(0))
                elif op < 9:
                    self.assertEqual(h.replace(v), model.pop(0))
                    model = in_heap_order(kind, model + [v])
                else:
                    model = in_heap_order(kind, model + [v])
                    self.assertEqual(h.pushpop(v), model.pop(0))
                self.assertEqual(len(h), len(model))
                if model:
                    self.assertEqual(h.peek(), model[0])

    # ---- merge -------------------------------------------------------------

    def test_merge_moves_every_value(self):
        h = Heap(Kind.MIN, [50, 30, 70])
        other = Heap(Kind.MIN, [20, 40, 60, 10, 80])
        self.assertIsNone(h.merge(other))
        self.assertEqual(len(h), 8)
        self.assert_empty(other)
        other.push(5)  # other still works, and shares nothing with h
        other.push(6)
        self.assertEqual(drain(h), [10, 20, 30, 40, 50, 60, 70, 80])
        self.assertEqual(drain(other), [5, 6])

    def test_merge_with_empty_heaps(self):
        h = Heap(Kind.MAX, [3, 1, 2])
        h.merge(Heap(Kind.MAX))  # nothing to move
        self.assertEqual(len(h), 3)
        target = Heap(Kind.MAX)
        target.merge(h)  # into an empty heap
        self.assert_empty(h)
        h.push(100)  # must not go into the list that target now has
        self.assertEqual(drain(target), [3, 2, 1])
        self.assertEqual(drain(h), [100])

    def test_merge_takes_linear_time(self):
        # Heapify needs at most 2 comparisons for each of the 2n values.
        # Pushing other's values one by one would need about 10 for each, as
        # they go all the way up.
        n = 2048
        counter = LessCounter()
        h = Heap(Kind.MIN, range(2 * n, n, -1), key=counter.key)
        other = Heap(Kind.MIN, range(n - 1, -1, -1), key=lambda v: -v)  # largest first
        counter.count = 0
        h.merge(other)
        self.assertLess(counter.count, 3 * 2 * n)
        self.assertEqual(drain(h), list(range(n)) + list(range(n + 1, 2 * n + 1)))

    def test_merge_uses_the_key_of_the_receiver(self):
        h = Heap(Kind.MIN, [15, 21], key=last_digit)
        h.merge(Heap(Kind.MIN, [9, 33, 40]))
        self.assertEqual(drain(h), [40, 21, 33, 15, 9])

    def test_bad_merges_change_nothing(self):
        smallest, largest = Heap(Kind.MIN, [1, 2]), Heap(Kind.MAX, [3, 4])
        self.assertRaises(ValueError, smallest.merge, largest)
        self.assertRaises(ValueError, largest.merge, smallest)
        self.assertRaises(ValueError, smallest.merge, smallest)
        self.assertEqual(drain(smallest), [1, 2])
        self.assertEqual(drain(largest), [4, 3])

    # ---- clear and memory --------------------------------------------------

    def test_clear_keeps_the_heap_usable(self):
        h = Heap(Kind.MAX, [13, 41], key=last_digit)
        h.clear()
        self.assert_empty(h)
        self.assertIs(h.kind, Kind.MAX)
        h.clear()  # clearing an empty heap is fine
        h.push(18)
        h.push(29)
        h.push(30)
        self.assertEqual(drain(h), [29, 18, 30])  # still in its own order

    def test_removed_values_are_let_go(self):
        h, other = (Heap(Kind.MIN, key=attrgetter("id")) for _ in range(2))
        refs = add_tracked(h.push, range(5)) + add_tracked(other.push, range(5, 8))
        h.pop()
        h.pop()
        h.replace(Tracked(100))
        self.assert_released(refs[:3])
        self.assert_alive(refs[3:])
        h.merge(other)
        h.clear()
        self.assert_released(refs)  # other must have let go of its values too
        self.assertEqual((len(h), len(other)), (0, 0))

    def test_an_emptied_heap_holds_no_references(self):
        h = Heap(Kind.MAX, key=attrgetter("id"))
        refs = add_tracked(h.push, range(6))
        while not h.is_empty():
            h.pop()
        self.assert_released(refs)

    # ---- copy --------------------------------------------------------------

    def test_copy_is_independent(self):
        a = Heap(Kind.MAX, [5, 3, 8])
        b = a.copy()
        self.assertIsInstance(b, Heap)
        self.assertIs(b.kind, Kind.MAX)
        b.push(10)
        a.push(1)
        self.assertEqual(drain(b), [10, 8, 5, 3])
        self.assertEqual(drain(a), [8, 5, 3, 1])

    def test_copy_keeps_the_key(self):
        b = Heap(Kind.MAX, [13, 41], key=last_digit).copy()
        b.push(32)
        self.assertEqual(drain(b), [13, 32, 41])

    def test_copy_is_shallow(self):
        value = [1]
        self.assertIs(Heap(Kind.MIN, [value]).copy().pop(), value)

    def test_copy_of_an_empty_heap(self):
        a = Heap(Kind.MAX)
        b = a.copy()
        self.assert_empty(b)
        b.push(1)
        self.assert_empty(a)


class HeapSortTest(AdtTestCase):
    def test_sorts_in_place(self):
        values = [50, 30, 70, 20, 40, 60, 10]
        self.assertIsNone(heap_sort(values))  # as list.sort()
        self.assertEqual(values, [10, 20, 30, 40, 50, 60, 70])
        words = ["pear", "apple", "fig"]
        heap_sort(words)
        self.assertEqual(words, ["apple", "fig", "pear"])

    def test_every_size(self):
        rng = random.Random(3)
        for n in range(65):
            values = [rng.randrange(20) for _ in range(n)]
            want = sorted(values)
            heap_sort(values)
            self.assertEqual(values, want)

    def test_special_orders(self):
        orders = {
            "sorted": list(range(200)),
            "reversed": list(range(200, 0, -1)),
            "equal": [7] * 200,
        }
        for name, values in orders.items():
            with self.subTest(name):
                want = sorted(values)
                heap_sort(values)
                self.assertEqual(values, want)

    def test_key_gives_the_order(self):
        values = [3, 9, 1, 7, 5]
        heap_sort(values, key=lambda v: -v)
        self.assertEqual(values, [9, 7, 5, 3, 1])
        values = [13, 41, 32, 20]
        heap_sort(values, key=last_digit)
        self.assertEqual(values, [20, 41, 32, 13])

    def test_only_less_than_is_needed(self):
        values = [3, 1, 2, 3, 1]
        heap_sort(values, key=LessCounter().key)
        self.assertEqual(values, [1, 1, 2, 3, 3])

    def test_many_values(self):
        rng = random.Random(77)
        values = [rng.randrange(1_000_000) for _ in range(20_000)]
        want = sorted(values)
        heap_sort(values)
        self.assertEqual(values, want)
