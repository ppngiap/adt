"""Tests the Queue ADT through its public methods only.

A list serves as the model the queue is checked against.
"""

import random

from adt.queue import Queue
from adt_testing import AdtTestCase, add_tracked


def make_queue(*values):
    q = Queue()
    for v in values:
        q.enqueue(v)
    return q


def drain(q):
    """Dequeue every value and return them in the order they came out."""
    return [q.dequeue() for _ in range(len(q))]


class QueueTest(AdtTestCase):
    def assert_empty(self, q):
        self.assertEqual(len(q), 0)
        self.assertIs(q.is_empty(), True)
        self.assertRaises(IndexError, q.peek)
        self.assertRaises(IndexError, q.dequeue)
        self.assertEqual(len(q), 0)  # a failed dequeue changes nothing

    # ---- lifecycle ---------------------------------------------------------

    def test_new_queue_is_empty(self):
        self.assert_empty(Queue())

    def test_queues_are_independent(self):
        # Fields belong in __init__: a list in the class body is shared.
        a, b = Queue(), Queue()
        a.enqueue(1)
        self.assert_empty(b)
        b.enqueue(2)
        self.assertEqual(drain(a), [1])

    # ---- enqueue, peek, dequeue --------------------------------------------

    def test_enqueue_one_then_peek_and_dequeue(self):
        q = make_queue(42)
        self.assertEqual(len(q), 1)
        self.assertIs(q.is_empty(), False)
        self.assertEqual(q.peek(), 42)
        self.assertEqual(len(q), 1)  # peek does not remove
        self.assertEqual(q.dequeue(), 42)
        self.assert_empty(q)

    def test_dequeue_returns_first_in_first_out(self):
        q = Queue()
        for i in range(1, 6):
            q.enqueue(i)
            self.assertEqual(q.peek(), 1)  # the front stays the first
        self.assertEqual(len(q), 5)
        self.assertEqual(drain(q), [1, 2, 3, 4, 5])

    def test_interleaved_operations_keep_order(self):
        q = make_queue(1, 2)
        self.assertEqual(q.dequeue(), 1)
        q.enqueue(3)
        self.assertEqual(q.peek(), 2)
        self.assertEqual(q.dequeue(), 2)
        self.assertEqual(q.dequeue(), 3)
        self.assert_empty(q)
        q.enqueue(4)  # a linked list must have reset its last node
        q.enqueue(5)
        self.assertEqual(drain(q), [4, 5])

    def test_none_and_false_values_are_values(self):
        # A ring buffer must not take a stored None for a free slot.
        q = make_queue(None, 0, "", None)
        self.assertEqual(len(q), 4)
        self.assertIs(q.is_empty(), False)
        self.assertIsNone(q.peek())
        self.assertEqual(drain(q), [None, 0, "", None])
        self.assert_empty(q)

    def test_the_same_object_comes_back(self):
        value = [1, 2]
        q = make_queue(value)
        self.assertIs(q.peek(), value)
        self.assertIs(q.dequeue(), value)

    def test_steady_state_keeps_order(self):
        # Two in, one out, many times: a ring buffer wraps around again and
        # again while it grows.
        q = Queue()
        for i in range(1000):
            q.enqueue(2 * i)
            q.enqueue(2 * i + 1)
            self.assertEqual(q.dequeue(), i)
            self.assertEqual(q.peek(), i + 1)
        self.assertEqual(len(q), 1000)

    def test_every_offset_and_fill(self):
        # Moves the front to each offset, then adds 1..40 values, so a ring
        # buffer grows while it is wrapped at every possible point.
        for offset in range(40):
            for fill in range(1, 41):
                q = make_queue(*range(offset))
                self.assertEqual(drain(q), list(range(offset)))
                want = list(range(100, 100 + fill))
                for v in want:
                    q.enqueue(v)
                self.assertEqual(len(q), fill)
                self.assertEqual(drain(q), want)

    def test_many_values(self):
        n = 100_000
        q = Queue()
        for i in range(n):
            q.enqueue(i)
        self.assertEqual(len(q), n)
        self.assertEqual(drain(q), list(range(n)))
        self.assert_empty(q)

    def test_random_operations_match_a_list(self):
        q, model = Queue(), []
        rng = random.Random(2024)  # fixed seed: every run is the same
        for _ in range(20_000):
            if not model or rng.randrange(20) < 11:
                v = rng.randrange(1000)
                q.enqueue(v)
                model.append(v)
            else:
                self.assertEqual(q.peek(), model[0])
                self.assertEqual(q.dequeue(), model.pop(0))
            self.assertEqual(len(q), len(model))
            self.assertEqual(q.is_empty(), not model)
        self.assertEqual(drain(q), model)

    # ---- clear and memory --------------------------------------------------

    def test_clear_keeps_the_queue_usable(self):
        q = make_queue(*range(10))
        for _ in range(7):
            q.dequeue()
        q.clear()
        self.assert_empty(q)
        q.clear()  # clearing an empty queue is fine
        for i in range(20, 25):
            q.enqueue(i)
        self.assertEqual(drain(q), [20, 21, 22, 23, 24])

    def test_dequeue_lets_go_of_the_value(self):
        q = Queue()
        refs = add_tracked(q.enqueue, range(4))
        q.dequeue()
        q.dequeue()
        self.assert_released(refs[:2])
        self.assert_alive(refs[2:])
        self.assertEqual(q.peek().id, 2)

    def test_the_last_value_is_let_go(self):
        # A reference to the last node left behind would keep it alive.
        q = Queue()
        refs = add_tracked(q.enqueue, [1])
        q.dequeue()
        self.assert_released(refs)
        self.assertEqual(len(q), 0)

    def test_clear_lets_go_of_the_values(self):
        q = Queue()
        refs = add_tracked(q.enqueue, range(4))
        q.clear()
        self.assert_released(refs)
        self.assertEqual(len(q), 0)

    # ---- copy --------------------------------------------------------------

    def test_copy_is_independent(self):
        a = make_queue(1, 2)
        b = a.copy()
        self.assertIsInstance(b, Queue)
        self.assertEqual(len(b), 2)
        b.enqueue(3)
        a.enqueue(4)
        self.assertEqual(drain(b), [1, 2, 3])
        self.assertEqual(drain(a), [1, 2, 4])

    def test_copy_at_every_offset_and_size(self):
        # So a ring buffer has its front in the middle of the array, and is
        # wrapped, in many of the copies.
        for offset in range(20):
            for n in range(20):
                a = make_queue(*range(offset))
                drain(a)
                want = list(range(n))
                for v in want:
                    a.enqueue(v)
                b = a.copy()
                a.enqueue(100)
                b.enqueue(200)
                self.assertEqual(drain(a), want + [100])
                self.assertEqual(drain(b), want + [200])

    def test_copy_is_shallow(self):
        value = [1]
        a = make_queue(value)
        self.assertIs(a.copy().dequeue(), value)

    def test_copy_of_an_empty_queue(self):
        a = Queue()
        b = a.copy()
        self.assert_empty(b)
        b.enqueue(1)
        self.assert_empty(a)
