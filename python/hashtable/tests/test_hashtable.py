"""Tests the HashTable ADT through its public methods only.

A dict serves as the model the table is checked against. The hash of a small
int is the int itself, so int keys spread evenly, unless their hashes are
chosen to collide (see Key).
"""

import random
import weakref

from adt.hashtable import HashTable
from adt_testing import AdtTestCase, Tracked


class Key:
    """A key with a hash of the test's choice, that counts its ==."""

    compared = 0

    def __init__(self, id, hash):
        self.id = id
        self.hash = hash

    def __hash__(self):
        return self.hash

    def __eq__(self, other):
        Key.compared += 1
        return isinstance(other, Key) and self.id == other.id

    def __repr__(self):
        return f"Key({self.id}, hash={self.hash})"


def make_table(entries):
    table = HashTable()
    for k, v in entries.items():
        table.put(k, v)
    return table


class HashTableTest(AdtTestCase):
    def assert_load(self, table, peak):
        """Check the load-factor contract."""
        n, buckets = len(table), table.bucket_count()
        self.assertLessEqual(n * 4, buckets * 3, f"{n} entries in {buckets} buckets")
        self.assertLessEqual(buckets, 16 * max(1, peak), f"for at most {peak} entries")

    def assert_table(self, table, want):
        """Check every way of reading the table against want, a dict."""
        self.assertEqual(len(table), len(want))
        self.assertIs(table.is_empty(), not want)
        entries, keys = list(table.items()), list(table)
        self.assertEqual(len(entries), len(want))  # each entry once
        self.assertEqual(dict(entries), want)
        self.assertEqual(len(keys), len(want))
        self.assertTrue(set(keys) == set(want), "a loop gives the wrong keys")
        for k, v in want.items():
            self.assertEqual(table.get(k), v)
            self.assertIs(k in table, True)

    # ---- lifecycle ---------------------------------------------------------

    def test_new_table_is_empty(self):
        table = HashTable()
        self.assert_table(table, {})
        self.assertRaises(KeyError, table.get, 0)
        self.assertRaises(KeyError, table.remove, 0)
        self.assertIs(0 in table, False)
        self.assert_load(table, 0)

    def test_tables_are_independent(self):
        a, b = HashTable(), HashTable()
        a.put(1, 1)
        self.assert_table(b, {})

    # ---- put and look up ---------------------------------------------------

    def test_put_new_keys(self):
        table = HashTable()
        self.assertIs(table.put("one", 1), True)
        self.assertIs(table.put("two", 2), True)
        self.assert_table(table, {"one": 1, "two": 2})
        self.assertRaises(KeyError, table.get, "three")
        self.assertIs("three" in table, False)

    def test_put_an_existing_key_replaces_the_value(self):
        table = HashTable()
        table.put(1, "one")
        self.assertIs(table.put(1, "uno"), False)
        self.assertIs(table.put(1, "eins"), False)
        self.assert_table(table, {1: "eins"})

    def test_none_and_false_keys_and_values(self):
        # None is a key, and a stored None is not the same as no entry.
        table = HashTable()
        self.assertIs(None in table, False)
        self.assertRaises(KeyError, table.get, None)
        want = {None: None, 0: None, "": 0, (): False}
        for k, v in want.items():
            self.assertIs(table.put(k, v), True)
        self.assert_table(table, want)
        self.assertIs(table.put(None, None), False)
        self.assertIsNone(table.remove(None))
        self.assertRaises(KeyError, table.remove, None)
        del want[None]
        self.assert_table(table, want)

    def test_equal_keys_are_the_same_key(self):
        table = HashTable()
        table.put(1, "int")
        self.assertIs(table.put(1.0, "float"), False)  # 1 == 1.0
        self.assert_table(table, {1: "float"})
        self.assertIsInstance(next(iter(table)), int)  # the old key stays
        table.put((1, 2), "a")
        self.assertEqual(table.get(tuple([1, 2])), "a")  # equal, not identical

    def test_keys_that_have_no_hash(self):
        table = make_table({1: 1})
        self.assertRaises(TypeError, table.put, [1], 1)
        self.assertRaises(TypeError, table.get, [1])
        self.assert_table(table, {1: 1})

    def test_negative_hashes(self):
        want = {k: k * 2 for k in range(-50, 50)}
        self.assert_table(make_table(want), want)

    def test_remove(self):
        want = {k: k * 100 for k in range(10)}
        table = make_table(want)
        self.assertEqual(table.remove(3), 300)
        self.assertRaises(KeyError, table.remove, 3)  # already gone
        self.assertRaises(KeyError, table.remove, 42)
        self.assertRaises(KeyError, table.get, 3)
        del want[3]
        self.assert_table(table, want)

    def test_remove_everything_then_reuse(self):
        table = make_table({k: k for k in range(100)})
        for k in range(100):
            self.assertEqual(table.remove(k), k)
        self.assert_table(table, {})
        self.assert_load(table, 100)
        want = {k: -k for k in range(100)}
        for k, v in want.items():
            self.assertIs(table.put(k, v), True)
        self.assert_table(table, want)

    def test_loops_have_iterators_of_their_own(self):
        table = make_table({1: "a", 2: "b", 3: "c"})
        for loop in (table.__iter__, table.items):
            values = list(loop())
            a, b = loop(), loop()
            self.assertEqual(next(a), values[0])
            self.assertEqual(next(b), values[0])
            self.assertEqual(list(a), values[1:])

    # ---- growth and speed --------------------------------------------------

    def test_grows_and_keeps_every_entry(self):
        n = 10_000
        table = HashTable()
        for k in range(n):
            self.assertIs(table.put(k, k + 1), True)
            self.assert_load(table, k + 1)
        self.assert_table(table, {k: k + 1 for k in range(n)})

    def test_churn_does_not_grow_without_bound(self):
        # Never more than 9 entries, but 20,000 different keys come and go:
        # tombstones must not pile up and force the table to keep growing.
        window = 8
        table = HashTable()
        for k in range(20_000):
            table.put(k, k)
            if k >= window:
                self.assertEqual(table.remove(k - window), k - window)
            self.assert_load(table, window + 1)
        self.assertEqual(len(table), window)

    def test_lookups_compare_few_keys(self):
        # With spread-out hashes a lookup meets only a few keys, however many
        # the table holds. Searching every bucket would compare 1000 each.
        n = 1000
        table = make_table({Key(i, i): i for i in range(n)})
        Key.compared = 0
        for i in range(n):
            self.assertEqual(table.get(Key(i, i)), i)
            self.assertIs(Key(i, i) in table, True)
            self.assertIs(Key(-i - 1, i + n) in table, False)
        self.assertLess(Key.compared, 30 * n)

    # ---- collisions --------------------------------------------------------

    def test_all_keys_colliding(self):
        want = {Key(i, 7): i * 3 for i in range(100)}
        table = make_table(want)
        self.assert_table(table, want)
        for i in range(0, 100, 2):
            self.assertEqual(table.remove(Key(i, 7)), i * 3)
            del want[Key(i, 7)]
        self.assert_table(table, want)
        self.assertRaises(KeyError, table.get, Key(0, 7))

    def test_put_after_removing_an_earlier_colliding_key(self):
        # With open addressing, k2 sits after k1 in the probe run. Once k1 is
        # removed, putting k2 again must find the k2 that is there, not stop
        # at the first free slot and add a second one.
        k1, k2 = Key(1, 0), Key(2, 0)
        table = make_table({k1: "a", k2: "b"})
        self.assertEqual(table.remove(k1), "a")
        self.assertIs(table.put(k2, "c"), False)
        self.assertEqual(len(table), 1)
        self.assertEqual(table.remove(k2), "c")
        self.assertRaises(KeyError, table.get, k2)  # no second k2 left behind
        self.assert_table(table, {})

    def test_random_operations_match_a_dict(self):
        ways = {
            "spread": lambda i: Key(i, i * 31),
            "colliding": lambda i: Key(i, i % 7),
        }
        for name, make_key in ways.items():
            with self.subTest(name):
                table, model, peak = HashTable(), {}, 0
                rng = random.Random(2024)  # fixed seed: every run is the same
                for _ in range(8000):
                    k, v = make_key(rng.randrange(150)), rng.randrange(1000)
                    op = rng.randrange(6)
                    if op < 3:
                        self.assertIs(table.put(k, v), k not in model)
                        model[k] = v
                    elif k not in model:
                        read = table.remove if op < 5 else table.get
                        self.assertRaises(KeyError, read, k)
                    elif op < 5:
                        self.assertEqual(table.remove(k), model.pop(k))
                    else:
                        self.assertEqual(table.get(k), model[k])
                    peak = max(peak, len(model))
                    self.assertEqual(len(table), len(model))
                    self.assert_load(table, peak)
                self.assert_table(table, model)

    # ---- clear and memory --------------------------------------------------

    def test_clear_keeps_the_table_usable(self):
        table = make_table({k: k for k in range(20)})
        table.clear()
        self.assert_table(table, {})
        self.assertRaises(KeyError, table.get, 5)
        self.assert_load(table, 20)
        table.clear()  # clearing an empty table is fine
        table.put(5, 50)
        self.assert_table(table, {5: 50})

    def test_removed_entries_are_let_go(self):
        # Watches the keys as well as the values.
        table = HashTable()
        keys, values = [], []

        def add(k):
            keys.append(weakref.ref(k))
            v = Tracked(100 + k.id)
            values.append(weakref.ref(v))
            table.put(k, v)

        for i in range(6):
            add(Tracked(i))
        table.remove(keys[0]())
        table.put(keys[1](), None)  # lets go of the old value only
        self.assert_released([keys[0], values[0], values[1]])
        self.assert_alive(keys[1:] + values[2:])
        table.clear()
        self.assert_released(keys + values)
        self.assertEqual(len(table), 0)

    # ---- copy --------------------------------------------------------------

    def test_copy_is_independent(self):
        want = {Key(i, i % 7): str(i) for i in range(30)}
        a = make_table(want)
        b = a.copy()
        self.assertIsInstance(b, HashTable)
        self.assert_table(b, want)
        changed = dict(want)
        b.put(Key(100, 3), "new")
        changed[Key(100, 3)] = "new"
        b.remove(Key(0, 0))
        del changed[Key(0, 0)]
        b.put(Key(1, 1), "changed")  # an entry they must not share
        changed[Key(1, 1)] = "changed"
        self.assert_table(a, want)
        self.assert_table(b, changed)
        a.clear()
        self.assert_table(b, changed)

    def test_copy_of_a_table_with_removed_entries(self):
        # With open addressing the copy has the tombstones too, and must
        # count them: a table without a single empty slot never ends a probe.
        a = HashTable()
        for k in range(5):
            a.put(k, k)
            a.remove(k)
        b = a.copy()
        for k in range(5, 200):
            self.assertIs(b.put(k, k), True)
            self.assertEqual(b.remove(k), k)
            self.assertIs(-1 in b, False)
            self.assert_load(b, 1)
        self.assert_table(b, {})

    def test_copy_is_shallow(self):
        value = [1]
        self.assertIs(make_table({1: value}).copy().get(1), value)

    def test_copy_of_an_empty_table(self):
        a = HashTable()
        b = a.copy()
        self.assert_table(b, {})
        b.put("x", 1)
        self.assert_table(a, {})
