/**
 * Tests the HashTable ADT through its public methods only.
 *
 * A Map serves as the model the table is checked against. Some tests pass a
 * hash function of their own, to make keys collide or to give awkward hashes.
 */

import assert from "node:assert/strict";
import {
  assertHidden,
  collect,
  randomInts,
  test,
  Watch,
  type Watched,
} from "../../common/testing.ts";
import {
  defaultHash,
  HashTable,
  type HashTableOptions,
} from "../src/hashtable.ts";

function makeTable<K, V>(entries: Iterable<[K, V]>, options?: HashTableOptions<K>): HashTable<K, V> {
  const table = new HashTable<K, V>(options);
  for (const [k, v] of entries) {
    table.put(k, v);
  }
  return table;
}

/** Returns the entries [k, value(k)] for k in first..first + n - 1. */
function entries<V>(first: number, n: number, value: (k: number) => V): [number, V][] {
  return Array.from({ length: n }, (_, i) => [first + i, value(first + i)]);
}

/** Checks the load-factor contract. */
function assertLoad(table: HashTable<any, any>, peak: number): void {
  const n = table.size;
  const buckets = table.bucketCount;
  assert.ok(n * 4 <= buckets * 3, `${n} entries in ${buckets} buckets`);
  assert.ok(buckets <= 16 * Math.max(1, peak), `${buckets} buckets for at most ${peak} entries`);
}

/** Checks every way of reading the table against want. */
function assertTable<K, V>(table: HashTable<K, V>, want: Map<K, V>): void {
  assert.equal(table.size, want.size);
  assert.equal(table.isEmpty(), want.size === 0);
  const found = collect(table, want.size + 1000);
  assert.equal(found.length, want.size, "each entry comes once");
  const keys = collect(table.keys(), want.size + 1000);
  assert.equal(keys.length, want.size, "each key comes once");
  assert.equal(new Set(keys).size, want.size, "no key comes twice");
  for (const k of keys) {
    assert.ok(want.has(k), "keys() gives a key that is not there");
  }
  const map = new Map(found);
  for (const [k, v] of want) {
    assert.ok(map.has(k), "a loop misses a key");
    assert.equal(map.get(k), v);
    assert.equal(table.get(k), v);
    assert.equal(table.contains(k), true);
  }
}

// ---- lifecycle -------------------------------------------------------------

test("a new table is empty", () => {
  const table = new HashTable<number, number>();
  assertTable(table, new Map());
  assert.equal(table.get(0), undefined);
  assert.equal(table.remove(0), undefined);
  assert.equal(table.contains(0), false);
  assert.equal(table.size, 0);
  assertLoad(table, 0);
});

test("tables are independent", () => {
  const a = new HashTable<number, number>();
  const b = new HashTable<number, number>();
  a.put(1, 1);
  assertTable(b, new Map());
});

test("the representation is hidden", () => {
  const table = makeTable([["one", 1]]);
  assertHidden(table);
  // An entry that a loop gives is the caller's: changing it is harmless.
  for (const entry of table) {
    entry[0] = "two";
    entry[1] = 2;
  }
  assertTable(table, new Map([["one", 1]]));
});

// ---- put and look up -------------------------------------------------------

test("put new keys", () => {
  const table = new HashTable<string, number>();
  assert.equal(table.put("one", 1), true);
  assert.equal(table.put("two", 2), true);
  assertTable(table, new Map([["one", 1], ["two", 2]]));
  assert.equal(table.get("three"), undefined);
  assert.equal(table.contains("three"), false);
});

test("putting an existing key replaces the value", () => {
  const table = new HashTable<number, string>();
  assert.equal(table.put(1, "one"), true);
  assert.equal(table.put(1, "uno"), false);
  assert.equal(table.put(1, "eins"), false);
  assertTable(table, new Map([[1, "eins"]]));
});

test("undefined, null and falsy keys and values", () => {
  const table = new HashTable<unknown, unknown>();
  assert.equal(table.contains(undefined), false);
  const want = new Map<unknown, unknown>([
    [undefined, undefined],
    [null, null],
    [0, false],
    ["", 0],
    [false, ""],
    [NaN, NaN],
  ]);
  for (const [k, v] of want) {
    assert.equal(table.put(k, v), true);
  }
  assertTable(table, want); // contains(undefined) is true, though get gives undefined
  assert.equal(table.put(undefined, 1), false);
  assert.equal(table.put(NaN, 2), false); // the same key, though NaN !== NaN
  assert.equal(table.put(-0, 3), false); // 0 === -0
  assert.equal(table.remove(undefined), 1);
  assert.equal(table.contains(undefined), false);
  want.delete(undefined);
  want.set(NaN, 2).set(0, 3);
  assertTable(table, want);
});

test("keys of different types are different keys", () => {
  // Unlike with a plain object, which turns its keys into strings.
  const want = new Map<unknown, string>([
    [1, "number"],
    ["1", "string"],
    [1n, "bigint"],
    [true, "boolean"],
    ["true", "string"],
    ["__proto__", "string"],
  ]);
  assertTable(makeTable(want), want);
});

test("objects need a hash function", () => {
  const table = makeTable<unknown, number>([[1, 1]]);
  assert.throws(() => table.put({}, 2), TypeError); // thrown by defaultHash
  assertTable(table, new Map<unknown, number>([[1, 1]]));
});

test("the options decide which keys are the same", () => {
  const table = new HashTable<string, number>({
    hash: (key) => defaultHash(key.toLowerCase()),
    equals: (a, b) => a.toLowerCase() === b.toLowerCase(),
  });
  assert.equal(table.put("One", 1), true);
  assert.equal(table.put("ONE", 2), false);
  assertTable(table, new Map([["One", 2]])); // the old key stays
  assert.equal(table.get("one"), 2);
  assert.equal(table.remove("oNe"), 2);
  assert.equal(table.isEmpty(), true);
});

test("negative keys", () => {
  const want = new Map(entries(-50, 100, (k) => k * 2));
  assertTable(makeTable(want), want);
});

test("any safe integer is a hash", () => {
  const hashes: Record<string, (key: number) => number> = {
    negative: (key) => -key,
    "all bits set": (key) => ~key,
    "more than 32 bits": (key) => Number.MAX_SAFE_INTEGER - key,
    "very negative": (key) => Number.MIN_SAFE_INTEGER + key,
    "minus zero": () => -0,
  };
  for (const [name, hash] of Object.entries(hashes)) {
    const want = new Map(entries(0, 100, (k) => `${name} ${k}`));
    const table = makeTable(want, { hash });
    assertTable(table, want);
    for (const [k, v] of want) {
      assert.equal(table.remove(k), v, name);
    }
    assertTable(table, new Map());
  }
});

test("remove", () => {
  const want = new Map(entries(0, 10, (k) => k * 100));
  const table = makeTable(want);
  assert.equal(table.remove(3), 300);
  assert.equal(table.remove(3), undefined); // already gone
  assert.equal(table.remove(42), undefined);
  assert.equal(table.get(3), undefined);
  want.delete(3);
  assertTable(table, want);
});

test("remove everything, then reuse", () => {
  const table = makeTable(entries(0, 100, (k) => k));
  for (let k = 0; k < 100; k++) {
    assert.equal(table.remove(k), k);
  }
  assertTable(table, new Map());
  assertLoad(table, 100);
  const want = new Map(entries(0, 100, (k) => -k));
  for (const [k, v] of want) {
    assert.equal(table.put(k, v), true);
  }
  assertTable(table, want);
});

test("loops have iterators of their own", () => {
  const table = makeTable([[1, "a"], [2, "b"], [3, "c"]]);
  const keys = collect(table.keys());
  const a = table.keys();
  const b = table.keys();
  assert.equal(a.next().value, keys[0]);
  assert.equal(b.next().value, keys[0]);
  assert.deepEqual(collect(a), keys.slice(1));
  let steps = 0;
  for (const _ of table) {
    for (const _ of table) {
      steps++;
      assert.ok(steps <= 9, "too many steps");
    }
  }
  assert.equal(steps, 9);
});

// ---- growth and speed ------------------------------------------------------

test("grows and keeps every entry", () => {
  const want = new Map(entries(0, 10_000, (k) => k + 1));
  const table = new HashTable<number, number>();
  for (const [k, v] of want) {
    assert.equal(table.put(k, v), true);
    assertLoad(table, k + 1);
  }
  assertTable(table, want);
});

test("churn does not grow without bound", () => {
  // Never more than 9 entries, but 20,000 different keys come and go:
  // tombstones must not pile up and force the table to keep growing.
  const window = 8;
  const table = new HashTable<number, number>();
  for (let k = 0; k < 20_000; k++) {
    table.put(k, k);
    if (k >= window) {
      assert.equal(table.remove(k - window), k - window);
    }
    assertLoad(table, window + 1);
  }
  assert.equal(table.size, window);
});

test("lookups compare few keys", () => {
  // With spread-out hashes a lookup meets only a few keys, however many the
  // table holds. Searching every bucket would compare 1000 each.
  const n = 1000;
  let compared = 0;
  const table = makeTable(entries(0, n, (k) => k), {
    equals: (a, b) => {
      compared++;
      return a === b;
    },
  });
  compared = 0;
  for (let k = 0; k < n; k++) {
    assert.equal(table.get(k), k);
    assert.equal(table.contains(k), true);
    assert.equal(table.contains(k + n), false);
  }
  assert.ok(compared < 30 * n, `${compared} comparisons for ${3 * n} lookups`);
});

// ---- collisions ------------------------------------------------------------

test("all keys colliding", () => {
  const want = new Map(entries(0, 100, (k) => k * 3));
  const table = makeTable(want, { hash: () => 7 });
  assertTable(table, want);
  for (let k = 0; k < 100; k += 2) {
    assert.equal(table.remove(k), k * 3);
    want.delete(k);
  }
  assertTable(table, want);
  assert.equal(table.get(0), undefined);
});

test("put after removing an earlier colliding key", () => {
  // With open addressing, 2 sits after 1 in the probe run. Once 1 is removed,
  // putting 2 again must find the 2 that is there, not stop at the first free
  // slot and add a second one.
  const table = makeTable([[1, "a"], [2, "b"]], { hash: () => 0 });
  assert.equal(table.remove(1), "a");
  assert.equal(table.put(2, "c"), false);
  assert.equal(table.size, 1);
  assert.equal(table.remove(2), "c");
  assert.equal(table.contains(2), false); // no second 2 left behind
  assertTable(table, new Map());
});

const randomHashes: Record<string, (key: number) => number> = {
  spread: (key) => key * 31,
  colliding: (key) => (key % 7) - 3,
};
for (const [name, hash] of Object.entries(randomHashes)) {
  test(`random operations match a Map (${name} hashes)`, () => {
    const table = new HashTable<number, number>({ hash });
    const model = new Map<number, number>();
    let peak = 0;
    const random = randomInts(2024); // fixed seed: every run is the same
    for (let step = 0; step < 8000; step++) {
      const k = random(150);
      const v = random(1000);
      const op = random(6);
      if (op < 3) {
        assert.equal(table.put(k, v), !model.has(k));
        model.set(k, v);
      } else if (op < 5) {
        assert.equal(table.remove(k), model.get(k));
        model.delete(k);
      } else {
        assert.equal(table.get(k), model.get(k));
        assert.equal(table.contains(k), model.has(k));
      }
      peak = Math.max(peak, model.size);
      assert.equal(table.size, model.size);
      assertLoad(table, peak);
    }
    assertTable(table, model);
  });
}

// ---- clear and memory ------------------------------------------------------

test("clear keeps the table usable", () => {
  const table = makeTable(entries(0, 20, (k) => k));
  table.clear();
  assertTable(table, new Map());
  assert.equal(table.get(5), undefined);
  assertLoad(table, 20);
  table.clear(); // clearing an empty table is fine
  table.put(5, 50);
  assertTable(table, new Map([[5, 50]]));
});

test("removed entries are let go", () => {
  // Watches the keys as well as the values.
  const table = new HashTable<Watched, Watched | null>({
    hash: (key) => key.id,
    equals: (a, b) => a.id === b.id,
  });
  const keys = new Watch();
  const values = new Watch();
  for (let id = 0; id < 6; id++) {
    keys.add((k) => values.add((v) => table.put(k, v), [id]), [id]);
  }
  table.remove({ id: 0 });
  table.put({ id: 1 }, null); // lets go of the old value only
  assert.deepEqual(keys.alive(), [1, 2, 3, 4, 5]);
  assert.deepEqual(values.alive(), [2, 3, 4, 5]);
  table.clear();
  assert.deepEqual(keys.alive(), []);
  assert.deepEqual(values.alive(), []);
  assert.equal(table.size, 0);
});

// ---- clone -----------------------------------------------------------------

test("a clone is independent", () => {
  const want = new Map(entries(0, 30, (k) => `${k}`));
  const a = makeTable(want, { hash: (key) => key % 7 });
  const b = a.clone();
  assert.ok(b instanceof HashTable);
  assertTable(b, want);
  const changed = new Map(want);
  b.put(100, "new");
  changed.set(100, "new");
  b.remove(0);
  changed.delete(0);
  b.put(1, "changed"); // an entry they must not share
  changed.set(1, "changed");
  assertTable(a, want);
  assertTable(b, changed);
  a.clear();
  assertTable(b, changed);
});

test("a clone of a table with removed entries", () => {
  // With open addressing the clone has the tombstones too, and must count
  // them: a table without a single empty slot never ends a probe.
  const a = new HashTable<number, number>();
  for (let k = 0; k < 5; k++) {
    a.put(k, k);
    a.remove(k);
  }
  const b = a.clone();
  for (let k = 5; k < 200; k++) {
    assert.equal(b.put(k, k), true);
    assert.equal(b.remove(k), k);
    assert.equal(b.contains(-1), false);
    assertLoad(b, 1);
  }
  assertTable(b, new Map());
});

test("a clone keeps hash and equals", () => {
  const b = makeTable([[{ id: 1 }, "a"]], {
    hash: (key) => key.id,
    equals: (x, y) => x.id === y.id,
  }).clone();
  assert.equal(b.put({ id: 1 }, "b"), false);
  assert.equal(b.get({ id: 1 }), "b");
  b.clear();
  assert.equal(b.put({ id: 1 }, "c"), true);
  assert.equal(b.get({ id: 1 }), "c");
});

test("a clone is shallow", () => {
  const value = { a: 1 };
  assert.equal(makeTable([[1, value]]).clone().get(1), value);
});

test("a clone of an empty table", () => {
  const a = new HashTable<string, number>();
  const b = a.clone();
  assertTable(b, new Map());
  b.put("x", 1);
  assertTable(a, new Map());
});
