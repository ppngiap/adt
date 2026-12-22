"""Tests the BST ADT through its public methods only.

A sorted list serves as the model the tree is checked against.
"""

import bisect
import random
from operator import attrgetter

from adt.bst import BST
from adt_testing import AdtTestCase, LessCounter, Tracked, add_tracked


def make_tree(*values, key=None):
    """Insert the values in order."""
    tree = BST(key=key)
    for v in values:
        tree.insert(v)
    return tree


def balanced():
    """Return this tree:

          50
      30      70
    20  40  60  80
    """
    return make_tree(50, 30, 70, 20, 40, 60, 80)


class BSTTest(AdtTestCase):
    def assert_empty(self, tree):
        self.assertEqual(len(tree), 0)
        self.assertIs(tree.is_empty(), True)
        self.assertEqual(tree.height(), 0)
        self.assertRaises(IndexError, tree.min)
        self.assertRaises(IndexError, tree.max)
        for order in (tree.in_order, tree.pre_order, tree.post_order, tree.level_order):
            self.assertEqual(list(order()), [])

    # ---- lifecycle ---------------------------------------------------------

    def test_new_tree_is_empty(self):
        tree = BST()
        self.assert_empty(tree)
        self.assertNotIn(0, tree)
        self.assertRaises(KeyError, tree.get, 0)
        self.assertRaises(KeyError, tree.remove, 0)

    def test_trees_are_independent(self):
        a, b = BST(), BST()
        a.insert(1)
        self.assert_empty(b)

    # ---- insert and look up ------------------------------------------------

    def test_insert_one(self):
        tree = BST()
        self.assertIs(tree.insert(42), True)
        self.assertEqual(len(tree), 1)
        self.assertIs(tree.is_empty(), False)
        self.assertEqual(tree.height(), 1)
        self.assertIn(42, tree)
        self.assertEqual((tree.min(), tree.max()), (42, 42))

    def test_insert_rejects_the_same_value(self):
        tree = balanced()
        self.assertIs(tree.insert(40), False)
        self.assertIs(tree.insert(50), False)
        self.assertEqual(len(tree), 7)
        self.assertEqual(list(tree.pre_order()), [50, 30, 20, 40, 70, 60, 80])

    def test_contains_and_get(self):
        tree = balanced()
        for v in (50, 30, 70, 20, 40, 60, 80):
            self.assertIs(v in tree, True)
            self.assertEqual(tree.get(v), v)
        for v in (0, 25, 55, 90):
            self.assertIs(v in tree, False)
            self.assertRaises(KeyError, tree.get, v)

    def test_min_and_max(self):
        tree = balanced()
        self.assertEqual((tree.min(), tree.max()), (20, 80))
        chain = make_tree(3, 2, 1)
        self.assertEqual((chain.min(), chain.max()), (1, 3))

    def test_zero_is_a_value(self):
        # Test for a missing node with `is None`: a value may be false.
        tree = make_tree(0, 1, -1)
        self.assertIn(0, tree)
        self.assertEqual(tree.get(0), 0)
        self.assertEqual(list(tree.in_order()), [-1, 0, 1])
        self.assertEqual(tree.remove(0), 0)
        self.assertNotIn(0, tree)
        self.assertRaises(KeyError, tree.remove, 0)

    def test_strings(self):
        tree = make_tree("pear", "apple", "fig", "kiwi")
        self.assertEqual(list(tree.in_order()), ["apple", "fig", "kiwi", "pear"])
        self.assertEqual(tree.remove("apple"), "apple")
        self.assertEqual(tree.min(), "fig")

    # ---- order -------------------------------------------------------------

    def test_key_gives_the_order(self):
        tree = make_tree(50, 30, 70, 20, 40, 60, 80, key=lambda v: -v)
        self.assertEqual(list(tree.in_order()), [80, 70, 60, 50, 40, 30, 20])
        self.assertEqual(list(tree.pre_order()), [50, 70, 80, 60, 30, 40, 20])
        self.assertEqual((tree.min(), tree.max()), (80, 20))
        self.assertEqual(tree.remove(50), 50)
        self.assertEqual(list(tree.pre_order()), [40, 70, 80, 60, 30, 20])

    def test_key_decides_what_is_the_same(self):
        # Ordered by the id only, so two users with one id are the same.
        tree = BST(key=lambda user: user[0])
        self.assertIs(tree.insert((1, "ann")), True)
        self.assertIs(tree.insert((2, "bob")), True)
        self.assertIs(tree.insert((1, "eve")), False)
        self.assertIn((1, "anyone"), tree)
        self.assertEqual(tree.get((1, "anyone")), (1, "ann"))  # the stored one
        self.assertEqual(tree.remove((1, "anyone")), (1, "ann"))
        self.assertEqual(len(tree), 1)

    def test_only_less_than_is_needed(self):
        # These keys have <, but no useful == and no <=.
        tree = make_tree(2, 1, 3, 2, 1, key=LessCounter().key)
        self.assertEqual(list(tree.in_order()), [1, 2, 3])
        self.assertEqual(tree.get(2), 2)
        self.assertEqual(tree.remove(2), 2)
        self.assertEqual((tree.min(), tree.max()), (1, 3))

    # ---- traversals and height ---------------------------------------------

    def test_traversals_of_a_balanced_tree(self):
        tree = balanced()
        self.assertEqual(list(tree.in_order()), [20, 30, 40, 50, 60, 70, 80])
        self.assertEqual(list(tree.pre_order()), [50, 30, 20, 40, 70, 60, 80])
        self.assertEqual(list(tree.post_order()), [20, 40, 30, 60, 80, 70, 50])
        self.assertEqual(list(tree.level_order()), [50, 30, 70, 20, 40, 60, 80])
        self.assertEqual(tree.height(), 3)

    def test_traversals_of_an_uneven_tree(self):
        #        50
        #      30  70
        #    20      80
        #  10
        tree = make_tree(50, 30, 70, 20, 80, 10)
        self.assertEqual(list(tree.level_order()), [50, 30, 70, 20, 80, 10])
        self.assertEqual(list(tree.pre_order()), [50, 30, 20, 10, 70, 80])
        self.assertEqual(list(tree.post_order()), [10, 20, 30, 80, 70, 50])
        self.assertEqual(tree.height(), 4)

    def test_each_traversal_is_an_iterator_of_its_own(self):
        tree = balanced()
        for order in (tree.in_order, tree.pre_order, tree.post_order, tree.level_order):
            with self.subTest(order.__name__):
                values = list(order())
                a, b = order(), order()
                self.assertEqual(next(a), values[0])
                self.assertEqual(next(a), values[1])
                self.assertEqual(next(b), values[0])
                self.assertEqual(list(a), values[2:])

    # ---- recursion ---------------------------------------------------------

    def test_sorted_inserts_make_a_chain(self):
        n = 200
        values = list(range(n))
        tree = make_tree(*values)
        self.assertEqual(tree.height(), n)
        for order in (tree.in_order, tree.pre_order, tree.level_order):
            self.assertEqual(list(order()), values)
        self.assertEqual(list(tree.post_order()), values[::-1])
        self.assertEqual(tree.copy().height(), n)

    def test_a_chain_taller_than_the_recursion_limit(self):
        # Inserting, looking up and removing must loop, not recurse.
        n = 2000
        tree = make_tree(*range(n))
        self.assertEqual(len(tree), n)
        self.assertIn(n - 1, tree)
        self.assertNotIn(n, tree)
        self.assertEqual(tree.get(n - 1), n - 1)
        self.assertEqual((tree.min(), tree.max()), (0, n - 1))
        self.assertEqual(tree.remove(n - 1), n - 1)
        for v in range(n - 1):
            self.assertEqual(tree.remove(v), v)  # always the root
        self.assert_empty(tree)

    # ---- remove ------------------------------------------------------------

    def test_remove_shapes(self):
        full = (50, 30, 70, 20, 40, 60, 80)
        cases = [
            ("leaf", full, 20, [50, 30, 40, 70, 60, 80]),
            ("only a left child", (50, 30, 70, 20), 30, [50, 20, 70]),
            ("only a right child", (50, 30, 70, 40), 30, [50, 40, 70]),
            ("root, only a left child", (50, 30, 20, 40), 50, [30, 20, 40]),
            ("root, only a right child", (50, 70, 60, 80), 50, [70, 60, 80]),
            ("two children", full, 50, [60, 30, 20, 40, 70, 80]),
            ("two children, below the root", full, 30, [50, 40, 20, 70, 60, 80]),
            ("successor is the right child", (50, 30, 70, 80), 50, [70, 30, 80]),
            ("successor has a right child",
             (50, 30, 70, 60, 80, 65), 50, [60, 30, 70, 65, 80]),
        ]
        for name, values, target, pre_order in cases:
            with self.subTest(name):
                tree = make_tree(*values)
                self.assertEqual(tree.remove(target), target)
                self.assertNotIn(target, tree)
                self.assertEqual(len(tree), len(values) - 1)
                self.assertEqual(list(tree.pre_order()), pre_order)

    def test_remove_the_root_until_empty(self):
        tree = balanced()
        left = [20, 30, 40, 50, 60, 70, 80]
        while left:
            root = next(tree.pre_order())
            self.assertEqual(tree.remove(root), root)
            left.remove(root)
            self.assertEqual(list(tree.in_order()), left)
        self.assert_empty(tree)
        self.assertIs(tree.insert(1), True)
        self.assertEqual(list(tree.in_order()), [1])

    def test_remove_a_missing_value(self):
        tree = balanced()
        self.assertRaises(KeyError, tree.remove, 55)
        self.assertRaises(KeyError, tree.remove, 10)
        self.assertEqual(len(tree), 7)
        self.assertEqual(list(tree.pre_order()), [50, 30, 20, 40, 70, 60, 80])

    def test_random_operations_match_a_sorted_list(self):
        tree, model = BST(), []
        rng = random.Random(2024)  # fixed seed: every run is the same
        for _ in range(6000):
            v = rng.randrange(200)
            found = v in model
            op = rng.randrange(5)
            if op < 2:
                self.assertIs(tree.insert(v), not found)
                if not found:
                    bisect.insort(model, v)
            elif op < 4 and found:
                self.assertEqual(tree.remove(v), v)
                model.remove(v)
            elif op < 4:
                self.assertRaises(KeyError, tree.remove, v)
            else:
                self.assertIs(v in tree, found)
            self.assertEqual(len(tree), len(model))
            self.assertEqual(list(tree.in_order()), model)
            if model:
                self.assertEqual((tree.min(), tree.max()), (model[0], model[-1]))

    # ---- clear and memory --------------------------------------------------

    def test_clear_keeps_the_tree_usable(self):
        tree = make_tree(1, 2, key=lambda v: -v)
        tree.clear()
        self.assert_empty(tree)
        tree.clear()  # clearing an empty tree is fine
        tree.insert(5)
        tree.insert(6)
        self.assertEqual(list(tree.in_order()), [6, 5])  # still in its own order

    def test_removed_values_are_let_go(self):
        tree = BST(key=attrgetter("id"))
        ids = [50, 30, 70, 20, 40, 60, 80]
        refs = dict(zip(ids, add_tracked(tree.insert, ids)))
        for id in (20, 50):  # a leaf, and a node with two children
            self.assertEqual(tree.remove(Tracked(id)).id, id)
            self.assert_released([refs.pop(id)])
        self.assert_alive(refs.values())
        tree.clear()
        self.assert_released(refs.values())
        self.assertEqual(len(tree), 0)

    # ---- copy --------------------------------------------------------------

    def test_copy_keeps_the_shape(self):
        c = make_tree(50, 30, 70, 20, 80, 10).copy()
        self.assertIsInstance(c, BST)
        self.assertEqual(len(c), 6)
        self.assertEqual(c.height(), 4)
        self.assertEqual(list(c.pre_order()), [50, 30, 20, 10, 70, 80])
        self.assertEqual(list(c.in_order()), [10, 20, 30, 50, 70, 80])

    def test_copy_is_independent(self):
        a = balanced()
        b = a.copy()
        b.insert(65)
        b.remove(50)
        b.remove(20)
        self.assertEqual(list(a.pre_order()), [50, 30, 20, 40, 70, 60, 80])
        self.assertEqual(len(a), 7)
        a.clear()
        self.assertEqual(list(b.in_order()), [30, 40, 60, 65, 70, 80])

    def test_copy_keeps_the_key(self):
        b = make_tree(1, key=lambda v: -v).copy()
        b.insert(2)
        b.insert(0)
        self.assertEqual(list(b.in_order()), [2, 1, 0])

    def test_copy_is_shallow(self):
        value = Tracked(1)
        tree = make_tree(value, key=attrgetter("id"))
        self.assertIs(tree.copy().min(), value)

    def test_copy_of_an_empty_tree(self):
        a = BST()
        b = a.copy()
        self.assert_empty(b)
        b.insert(1)
        self.assert_empty(a)
