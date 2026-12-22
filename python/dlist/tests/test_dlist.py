"""Tests the DList ADT through its public methods only.

A Python list serves as the model the list is checked against.
"""

import random

from adt.dlist import DList
from adt_testing import AdtTestCase, add_tracked


def make_list(*values):
    lst = DList()
    for v in values:
        lst.push_back(v)
    return lst


class DListTest(AdtTestCase):
    def assert_list(self, lst, want):
        """Check every way of reading the list against want."""
        self.assertEqual(list(lst), want)
        self.assertEqual(list(reversed(lst)), want[::-1])  # checks the prev links
        self.assertEqual(len(lst), len(want))
        self.assertIs(lst.is_empty(), not want)
        self.assertEqual([lst.get(i) for i in range(len(want))], want)
        for index in (-1, len(want)):
            self.assertRaises(IndexError, lst.get, index)
        if want:
            self.assertEqual((lst.front(), lst.back()), (want[0], want[-1]))
        else:
            self.assertRaises(IndexError, lst.front)
            self.assertRaises(IndexError, lst.back)

    # ---- lifecycle ---------------------------------------------------------

    def test_new_list_is_empty(self):
        self.assert_list(DList(), [])

    def test_lists_are_independent(self):
        a, b = DList(), DList()
        a.push_back(1)
        self.assert_list(b, [])

    # ---- adding ------------------------------------------------------------

    def test_push_front(self):
        lst = DList()
        for i in range(1, 5):
            lst.push_front(i)
            self.assertEqual((lst.front(), lst.back()), (i, 1))
        self.assert_list(lst, [4, 3, 2, 1])

    def test_push_back(self):
        lst = DList()
        for i in range(1, 5):
            lst.push_back(i)
            self.assertEqual((lst.front(), lst.back()), (1, i))
        self.assert_list(lst, [1, 2, 3, 4])

    def test_push_front_then_push_back(self):
        lst = DList()
        lst.push_front(2)  # must set the tail too
        lst.push_back(3)
        lst.push_front(1)
        lst.push_back(4)
        self.assert_list(lst, [1, 2, 3, 4])

    def test_insert_at_front_middle_and_back(self):
        lst = make_list(2, 4)
        lst.insert(0, 1)
        lst.insert(2, 3)
        lst.insert(4, 5)  # index len(): the back
        self.assert_list(lst, [1, 2, 3, 4, 5])
        lst.push_back(6)  # the tail moved with the insert
        self.assert_list(lst, [1, 2, 3, 4, 5, 6])

    def test_insert_into_an_empty_list(self):
        lst = DList()
        lst.insert(0, 7)
        self.assert_list(lst, [7])
        lst.push_back(8)
        self.assert_list(lst, [7, 8])

    def test_insert_out_of_range(self):
        # list.insert() accepts any index; this one does not.
        lst, empty = make_list(1, 2), DList()
        self.assertRaises(IndexError, lst.insert, 3, 9)
        self.assertRaises(IndexError, lst.insert, -1, 9)
        self.assertRaises(IndexError, empty.insert, 1, 9)
        self.assert_list(lst, [1, 2])
        self.assert_list(empty, [])

    # ---- removing ----------------------------------------------------------

    def test_pop_front(self):
        lst = make_list(1, 2, 3)
        self.assertEqual(lst.pop_front(), 1)
        self.assert_list(lst, [2, 3])
        self.assertEqual(lst.pop_front(), 2)
        self.assertEqual(lst.pop_front(), 3)
        self.assertRaises(IndexError, lst.pop_front)
        self.assert_list(lst, [])

    def test_pop_back(self):
        lst = make_list(1, 2, 3)
        self.assertEqual(lst.pop_back(), 3)
        self.assert_list(lst, [1, 2])
        lst.push_back(4)  # links after the new tail
        self.assert_list(lst, [1, 2, 4])
        self.assertEqual(lst.pop_back(), 4)
        self.assertEqual(lst.pop_back(), 2)
        self.assertEqual(lst.pop_back(), 1)
        self.assertRaises(IndexError, lst.pop_back)
        self.assert_list(lst, [])

    def test_an_emptied_list_is_usable_again(self):
        # However the last value goes, a stale head or tail must not be used.
        ways = {
            "pop_front": lambda lst: lst.pop_front(),
            "pop_back": lambda lst: lst.pop_back(),
            "remove": lambda lst: lst.remove(0),
            "clear": lambda lst: lst.clear(),
        }
        for name, empty in ways.items():
            with self.subTest(name):
                lst = make_list(1)
                empty(lst)
                self.assert_list(lst, [])
                lst.push_back(2)
                lst.push_back(3)
                self.assert_list(lst, [2, 3])
                lst.clear()
                lst.push_front(4)
                self.assert_list(lst, [4])

    def test_remove_first_middle_and_last(self):
        lst = make_list(1, 2, 3, 4, 5)
        self.assertEqual(lst.remove(0), 1)
        self.assert_list(lst, [2, 3, 4, 5])
        self.assertEqual(lst.remove(1), 3)
        self.assert_list(lst, [2, 4, 5])
        self.assertEqual(lst.remove(2), 5)
        self.assert_list(lst, [2, 4])
        lst.push_back(6)  # the tail moved with the remove
        self.assert_list(lst, [2, 4, 6])

    def test_remove_out_of_range(self):
        lst = make_list(1, 2)
        self.assertRaises(IndexError, lst.remove, 2)
        self.assertRaises(IndexError, lst.remove, -1)
        self.assert_list(lst, [1, 2])
        self.assertRaises(IndexError, DList().remove, 0)

    # ---- reading and changing in place -------------------------------------

    def test_set(self):
        lst = make_list(1, 2, 3)
        lst.set(0, 10)
        lst.set(2, 30)
        self.assertRaises(IndexError, lst.set, 3, 40)
        self.assertRaises(IndexError, lst.set, -1, 40)
        self.assert_list(lst, [10, 2, 30])

    def test_find_returns_the_first_match(self):
        lst = make_list("a", "b", "c", "b")
        self.assertEqual(lst.find("a"), 0)
        self.assertEqual(lst.find("b"), 1)  # not 3
        self.assertEqual(lst.find("c"), 2)
        self.assertIsNone(lst.find("d"))
        self.assertIsNone(DList().find("a"))

    def test_find_compares_with_equals(self):
        lst = make_list([1], [2])
        self.assertEqual(lst.find([2]), 1)  # an equal list, not the same one

    def test_none_and_false_values_are_values(self):
        lst = make_list(None, 0, "", None)
        self.assert_list(lst, [None, 0, "", None])
        self.assertEqual(lst.find(None), 0)
        self.assertIsNone(lst.pop_front())
        self.assertIsNone(lst.pop_back())
        self.assert_list(lst, [0, ""])

    def test_every_loop_starts_at_the_front(self):
        lst = make_list(1, 2, 3)
        for v in lst:
            if v == 2:
                break
        self.assertEqual(list(lst), [1, 2, 3])
        self.assertEqual(list(lst), [1, 2, 3])

    def test_nested_loops(self):
        # Each loop needs an iterator of its own: __iter__ must not return
        # self with the position stored in the list.
        lst = make_list(1, 2, 3)
        pairs = [(a, b) for a in lst for b in lst]
        self.assertEqual(pairs, [(a, b) for a in (1, 2, 3) for b in (1, 2, 3)])
        pairs = [(a, b) for a in lst for b in reversed(lst)]
        self.assertEqual(pairs, [(a, b) for a in (1, 2, 3) for b in (3, 2, 1)])

    def test_insert_and_remove_at_every_position(self):
        # Positions are reached from the nearer end: this tries both halves
        # and the middle, for even and odd lengths.
        for n in range(1, 9):
            for i in range(n):
                lst, model = make_list(*range(n)), list(range(n))
                lst.insert(i, 100)
                model.insert(i, 100)
                self.assert_list(lst, model)
                self.assertEqual(lst.remove(i), 100)
                self.assertEqual(lst.remove(i), i)
                del model[i:i + 2]
                self.assert_list(lst, model)

    # ---- the whole list ----------------------------------------------------

    def test_reverse(self):
        empty = DList()
        empty.reverse()
        self.assert_list(empty, [])
        one = make_list(1)
        one.reverse()
        self.assert_list(one, [1])
        many = make_list(1, 2, 3, 4, 5)
        many.reverse()
        self.assert_list(many, [5, 4, 3, 2, 1])
        many.push_back(0)  # the tail is now the old head
        many.push_front(6)
        self.assert_list(many, [6, 5, 4, 3, 2, 1, 0])
        many.reverse()
        self.assert_list(many, [0, 1, 2, 3, 4, 5, 6])

    def test_clear_twice(self):
        lst = make_list(1, 2, 3)
        lst.clear()
        lst.clear()  # clearing an empty list is fine
        self.assert_list(lst, [])

    def test_many_values(self):
        # push_back is O(1): this would take minutes if it walked. Recursion
        # along the list would fail at about 1000 nodes.
        n = 100_000
        lst = DList()
        for i in range(n):
            lst.push_back(i)
        self.assertEqual(len(lst), n)
        self.assertEqual(lst.find(n - 1), n - 1)
        lst = lst.copy()
        lst.reverse()
        self.assertEqual(list(lst), list(range(n - 1, -1, -1)))
        # The back is as cheap as the front: these too would take minutes.
        self.assertEqual([lst.get(len(lst) - 2) for _ in range(n)], [1] * n)
        self.assertEqual([lst.pop_back() for _ in range(n)], list(range(n)))
        self.assert_list(lst, [])

    def test_random_operations_match_a_list(self):
        lst, model = DList(), []
        rng = random.Random(2024)  # fixed seed: every run is the same
        for _ in range(4000):
            v = rng.randrange(100)
            i = rng.randrange(-1, len(model) + 2)  # sometimes out of range
            inside = 0 <= i < len(model)
            match rng.randrange(9):
                case 0:
                    lst.push_front(v)
                    model.insert(0, v)
                case 1:
                    lst.push_back(v)
                    model.append(v)
                case 2 if inside or i == len(model):
                    lst.insert(i, v)
                    model.insert(i, v)
                case 2:
                    self.assertRaises(IndexError, lst.insert, i, v)
                case 3 if model:
                    self.assertEqual(lst.pop_front(), model.pop(0))
                case 4 if model:
                    self.assertEqual(lst.pop_back(), model.pop())
                case 5 if inside:
                    self.assertEqual(lst.remove(i), model.pop(i))
                case 5:
                    self.assertRaises(IndexError, lst.remove, i)
                case 6 if inside:
                    lst.set(i, v)
                    model[i] = v
                case 7:
                    lst.reverse()
                    model.reverse()
                case 8:
                    want = model.index(v) if v in model else None
                    self.assertEqual(lst.find(v), want)
            self.assert_list(lst, model)

    # ---- memory ------------------------------------------------------------

    def test_removed_values_are_let_go(self):
        lst = DList()
        refs = add_tracked(lst.push_back, range(6))
        lst.pop_front()
        lst.pop_back()
        lst.remove(1)
        self.assert_released([refs[0], refs[5], refs[2]])
        self.assert_alive([refs[1], refs[3], refs[4]])
        lst.clear()
        self.assert_released(refs)
        self.assertEqual(len(lst), 0)

    def test_the_last_value_is_let_go(self):
        # A head or tail left behind would keep the node, and its value, alive.
        lst = DList()
        for add, take in [
            (lst.push_back, lst.pop_front),
            (lst.push_front, lst.pop_back),
        ]:
            refs = add_tracked(add, [1])
            take()
            self.assert_released(refs)

    # ---- copy --------------------------------------------------------------

    def test_copy_is_independent(self):
        a = make_list(1, 2, 3)
        b = a.copy()
        self.assertIsInstance(b, DList)
        self.assert_list(b, [1, 2, 3])
        b.push_back(4)  # the copy has its own tail
        b.push_front(0)
        b.set(1, 10)
        self.assert_list(a, [1, 2, 3])
        self.assert_list(b, [0, 10, 2, 3, 4])
        a.clear()
        self.assert_list(b, [0, 10, 2, 3, 4])

    def test_copy_is_shallow(self):
        value = [1]
        self.assertIs(make_list(value).copy().front(), value)

    def test_copy_of_an_empty_list(self):
        a = DList()
        b = a.copy()
        self.assert_list(b, [])
        b.push_back(1)
        self.assert_list(b, [1])
        self.assert_list(a, [])
