"""Tests the Stack ADT through its public methods only.

A list serves as the model the stack is checked against.
"""

import random
import unittest

from adt.stack import Stack
from adt_testing import AdtTestCase, add_tracked


def make_stack(*values):
    """Push the values in order: the last one ends up on top."""
    s = Stack()
    for v in values:
        s.push(v)
    return s


def drain(s):
    """Pop every value and return them in the order they came out."""
    return [s.pop() for _ in range(len(s))]


class StackTest(AdtTestCase):
    def assert_empty(self, s):
        self.assertEqual(len(s), 0)
        self.assertIs(s.is_empty(), True)
        self.assertRaises(IndexError, s.peek)
        self.assertRaises(IndexError, s.pop)
        self.assertEqual(len(s), 0)  # a failed pop changes nothing

    # ---- lifecycle ---------------------------------------------------------

    def test_new_stack_is_empty(self):
        self.assert_empty(Stack())

    def test_stacks_are_independent(self):
        # Fields belong in __init__: a list in the class body is shared.
        a, b = Stack(), Stack()
        a.push(1)
        self.assert_empty(b)

    # ---- push, peek, pop ---------------------------------------------------

    def test_push_one_then_peek_and_pop(self):
        s = make_stack(42)
        self.assertEqual(len(s), 1)
        self.assertIs(s.is_empty(), False)
        self.assertEqual(s.peek(), 42)
        self.assertEqual(len(s), 1)  # peek does not remove
        self.assertEqual(s.pop(), 42)
        self.assert_empty(s)

    def test_pop_returns_last_in_first_out(self):
        s = Stack()
        for i in range(1, 6):
            s.push(i)
            self.assertEqual(s.peek(), i)
        self.assertEqual(len(s), 5)
        self.assertEqual(drain(s), [5, 4, 3, 2, 1])

    def test_pop_until_empty_then_push_again(self):
        s = make_stack(1, 2)
        self.assertEqual(drain(s), [2, 1])
        self.assert_empty(s)
        s.push(3)
        self.assertEqual(s.peek(), 3)
        self.assertEqual(len(s), 1)

    def test_none_and_false_values_are_values(self):
        s = make_stack(None, 0, "", None)
        self.assertEqual(len(s), 4)
        self.assertIs(s.is_empty(), False)
        self.assertIsNone(s.peek())
        self.assertEqual(drain(s), [None, "", 0, None])
        self.assert_empty(s)

    def test_the_same_object_comes_back(self):
        value = [1, 2]
        s = make_stack(value)
        self.assertIs(s.peek(), value)
        self.assertIs(s.pop(), value)

    def test_many_values(self):
        n = 100_000
        s = Stack()
        for i in range(n):
            s.push(i)
        self.assertEqual(len(s), n)
        self.assertEqual(drain(s), list(range(n - 1, -1, -1)))
        self.assert_empty(s)

    def test_random_operations_match_a_list(self):
        s, model = Stack(), []
        rng = random.Random(2024)  # fixed seed: every run is the same
        for _ in range(20_000):
            if not model or rng.randrange(3):
                v = rng.randrange(1000)
                s.push(v)
                model.append(v)
            else:
                self.assertEqual(s.peek(), model[-1])
                self.assertEqual(s.pop(), model.pop())
            self.assertEqual(len(s), len(model))
            self.assertEqual(s.is_empty(), not model)

    # ---- clear and memory --------------------------------------------------

    def test_clear_keeps_the_stack_usable(self):
        s = make_stack(1, 2, 3)
        s.clear()
        self.assert_empty(s)
        s.clear()  # clearing an empty stack is fine
        s.push(8)
        s.push(9)
        self.assertEqual(drain(s), [9, 8])

    def test_pop_lets_go_of_the_value(self):
        s = Stack()
        refs = add_tracked(s.push, range(4))
        s.pop()
        s.pop()
        self.assert_released(refs[2:])
        self.assert_alive(refs[:2])
        self.assertEqual(s.peek().id, 1)

    def test_clear_lets_go_of_the_values(self):
        s = Stack()
        refs = add_tracked(s.push, range(4))
        s.clear()
        self.assert_released(refs)
        self.assertEqual(len(s), 0)

    # ---- copy --------------------------------------------------------------

    def test_copy_is_independent(self):
        a = make_stack(1, 2)
        b = a.copy()
        self.assertIsInstance(b, Stack)
        self.assertEqual(len(b), 2)
        b.push(3)
        self.assertEqual(a.pop(), 2)
        self.assertEqual(drain(b), [3, 2, 1])
        self.assertEqual(drain(a), [1])

    def test_copy_is_shallow(self):
        value = [1]
        a = make_stack(value)
        self.assertIs(a.copy().pop(), value)

    def test_copy_of_an_empty_stack(self):
        a = Stack()
        b = a.copy()
        self.assert_empty(b)
        b.push(1)
        self.assert_empty(a)


