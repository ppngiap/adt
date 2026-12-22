"""Tests the PQueue ADT through its public methods only.

A sorted list serves as the model the queue is checked against. Values that
order alike may come out in any order, so the tests never ask which of them
came first.
"""

import bisect
import random
from operator import attrgetter

from adt.pqueue import PQueue
from adt_testing import AdtTestCase, LessCounter, add_tracked


def push_all(values, key=None):
    """Make a queue by pushing the values one by one."""
    q = PQueue(key=key)
    for v in values:
        q.push(v)
    return q


def drain(q):
    """Pop every value and return them in the order they came out."""
    return [q.pop() for _ in range(len(q))]


class PQueueTest(AdtTestCase):
    def assert_empty(self, q):
        self.assertEqual(len(q), 0)
        self.assertIs(q.is_empty(), True)
        self.assertRaises(IndexError, q.peek)
        self.assertRaises(IndexError, q.pop)
        self.assertEqual(len(q), 0)  # a failed pop changes nothing

    # ---- lifecycle ---------------------------------------------------------

    def test_new_queue_is_empty(self):
        self.assert_empty(PQueue())

    def test_queues_are_independent(self):
        a, b = PQueue(), PQueue()
        a.push(1)
        self.assert_empty(b)

    # ---- push, peek, pop ---------------------------------------------------

    def test_push_one_then_peek_and_pop(self):
        q = push_all([42])
        self.assertEqual(len(q), 1)
        self.assertIs(q.is_empty(), False)
        self.assertEqual(q.peek(), 42)
        self.assertEqual(len(q), 1)  # peek does not remove
        self.assertEqual(q.pop(), 42)
        self.assert_empty(q)

    def test_pop_returns_smallest_first(self):
        q = push_all([50, 30, 70, 20, 40, 60, 10])
        self.assertEqual(len(q), 7)
        self.assertEqual(drain(q), [10, 20, 30, 40, 50, 60, 70])

    def test_peek_follows_each_push(self):
        q = PQueue()
        for v, first in ((50, 50), (30, 30), (40, 30), (10, 10), (20, 10), (90, 10)):
            q.push(v)
            self.assertEqual(q.peek(), first)

    def test_equal_and_false_values_all_come_out(self):
        q = push_all([5, 5, 0, 1, 1, 0, 9, 5])
        self.assertEqual(drain(q), [0, 0, 1, 1, 5, 5, 5, 9])

    def test_strings(self):
        q = PQueue(["pear", "apple", "fig"])
        q.push("banana")
        self.assertEqual(drain(q), ["apple", "banana", "fig", "pear"])

    def test_interleaved_push_and_pop(self):
        q = PQueue([5, 3])
        self.assertEqual(q.pop(), 3)
        q.push(1)
        q.push(4)
        self.assertEqual(q.pop(), 1)
        q.push(2)
        self.assertEqual(drain(q), [2, 4, 5])
        q.push(6)
        self.assertEqual(q.peek(), 6)

    def test_push_every_size(self):
        rng = random.Random(7)
        for n in range(65):
            values = [rng.randrange(20) for _ in range(n)]
            self.assertEqual(drain(push_all(values)), sorted(values))

    def test_many_values(self):
        rng = random.Random(99)
        values = [rng.randrange(1_000_000) for _ in range(20_000)]
        self.assertEqual(drain(push_all(values)), sorted(values))

    # ---- order -------------------------------------------------------------

    def test_key_gives_the_order(self):
        q = PQueue([3, 9, 1], key=lambda v: -v)
        q.push(7)
        q.push(5)
        self.assertEqual(q.peek(), 9)
        self.assertEqual(drain(q), [9, 7, 5, 3, 1])

    def test_values_that_cannot_be_compared_need_only_a_key(self):
        # A tie must not fall back on comparing the values: dicts have no <.
        tasks = [{"priority": p, "name": n} for p, n in [(2, "a"), (1, "b"), (2, "c")]]
        q = PQueue(tasks, key=lambda task: task["priority"])
        q.push({"priority": 1, "name": "d"})
        self.assertEqual([task["priority"] for task in drain(q)], [1, 1, 2, 2])

    def test_only_less_than_is_needed(self):
        values = [3, 1, 2, 3, 1]
        q = PQueue(values, key=LessCounter().key)
        q.push(2)
        self.assertEqual(drain(q), [1, 1, 2, 2, 3, 3])

    # ---- building from items -----------------------------------------------

    def test_items_every_size(self):
        rng = random.Random(11)
        for n in range(65):
            values = [rng.randrange(20) for _ in range(n)]
            q = PQueue(values)
            self.assertEqual(len(q), n)
            self.assertEqual(drain(q), sorted(values))

    def test_items_may_be_any_iterable(self):
        self.assertEqual(drain(PQueue(v * v for v in (3, 1, 2))), [1, 4, 9])
        self.assertEqual(drain(PQueue((3, 1, 2))), [1, 2, 3])
        self.assertEqual(drain(PQueue({3, 1, 2})), [1, 2, 3])

    def test_items_are_copied(self):
        items = [5, 4, 3, 2, 1]
        q = PQueue(items)
        self.assertEqual(items, [5, 4, 3, 2, 1])  # not rearranged
        items[0] = -100
        items.append(100)
        q.push(0)
        self.assertEqual(drain(q), [0, 1, 2, 3, 4, 5])
        self.assertEqual(items, [-100, 4, 3, 2, 1, 100])

    def test_building_takes_linear_time(self):
        # Heapify needs at most 2n comparisons. Pushing these values one by
        # one would need about 40,000, as each one goes all the way up.
        n = 4096
        counter = LessCounter()
        q = PQueue(range(n, 0, -1), key=counter.key)
        self.assertLess(counter.count, 5 * n)
        self.assertEqual(q.peek(), 1)

    # ---- random operations -------------------------------------------------

    def test_random_operations_match_a_sorted_list(self):
        q, model = PQueue(), []
        rng = random.Random(2024)  # fixed seed: every run is the same
        for _ in range(20_000):
            if not model or rng.randrange(20) < 11:
                v = rng.randrange(100)
                q.push(v)
                bisect.insort(model, v)
            else:
                self.assertEqual(q.peek(), model[0])
                self.assertEqual(q.pop(), model.pop(0))
            self.assertEqual(len(q), len(model))
        self.assertEqual(drain(q), model)

    # ---- clear and memory --------------------------------------------------

    def test_clear_keeps_the_queue_usable(self):
        q = PQueue([3, 1, 2], key=lambda v: -v)
        q.clear()
        self.assert_empty(q)
        q.clear()  # clearing an empty queue is fine
        q.push(8)
        q.push(9)
        self.assertEqual(drain(q), [9, 8])  # still in its own order

    def test_removed_values_are_let_go(self):
        q = PQueue(key=attrgetter("id"))
        refs = add_tracked(q.push, range(6))
        for _ in range(3):
            q.pop()
        self.assert_released(refs[:3])
        self.assert_alive(refs[3:])
        q.clear()
        self.assert_released(refs)
        self.assertEqual(len(q), 0)

    def test_an_emptied_queue_holds_no_references(self):
        q = PQueue(key=attrgetter("id"))
        refs = add_tracked(q.push, range(6))
        while not q.is_empty():
            q.pop()
        self.assert_released(refs)

    # ---- copy --------------------------------------------------------------

    def test_copy_is_independent(self):
        a = PQueue([5, 3, 8], key=lambda v: -v)
        b = a.copy()
        self.assertIsInstance(b, PQueue)
        b.push(10)
        a.push(1)
        self.assertEqual(len(a), 4)
        self.assertEqual(drain(b), [10, 8, 5, 3])  # the copy keeps the key
        self.assertEqual(drain(a), [8, 5, 3, 1])

    def test_copy_is_shallow(self):
        value = [1]
        self.assertIs(PQueue([value]).copy().pop(), value)

    def test_copy_of_an_empty_queue(self):
        a = PQueue()
        b = a.copy()
        self.assert_empty(b)
        b.push(1)
        self.assert_empty(a)
