/**
 * Tests the DList ADT through its public methods only.
 *
 * An array serves as the model the list is checked against.
 */

import assert from "node:assert/strict";
import {
  assertHidden,
  assertRangeError,
  assertValues,
  randomInts,
  test,
  Watch,
  type Watched,
} from "../../common/testing.ts";
import { DList } from "../src/dlist.ts";

function makeList<T>(...values: T[]): DList<T> {
  const list = new DList<T>();
  for (const v of values) {
    list.pushBack(v);
  }
  return list;
}

/** Returns 0, 1, ..., n - 1. */
function numbers(n: number): number[] {
  return Array.from({ length: n }, (_, i) => i);
}

/** Checks every way of reading the list against want. */
function assertList<T>(list: DList<T>, want: T[]): void {
  assertValues(list, want);
  assertValues(list.reversed(), want.toReversed()); // checks the prev links
  assert.equal(list.size, want.length);
  assert.equal(list.isEmpty(), want.length === 0);
  want.forEach((v, i) => assert.equal(list.get(i), v));
  assertRangeError(() => list.get(-1));
  assertRangeError(() => list.get(want.length));
  if (want.length > 0) {
    assert.equal(list.front(), want[0]);
    assert.equal(list.back(), want.at(-1));
  } else {
    assertRangeError(() => list.front());
    assertRangeError(() => list.back());
  }
}

// ---- lifecycle -------------------------------------------------------------

test("a new list is empty", () => {
  assertList(new DList<number>(), []);
});

test("lists are independent", () => {
  const a = new DList<number>();
  const b = new DList<number>();
  a.pushBack(1);
  assertList(b, []);
});

test("the representation is hidden", () => {
  assertHidden(makeList(1, 2));
});

// ---- adding ----------------------------------------------------------------

test("pushFront", () => {
  const list = new DList<number>();
  for (let i = 1; i < 5; i++) {
    list.pushFront(i);
    assert.equal(list.front(), i);
    assert.equal(list.back(), 1);
  }
  assertList(list, [4, 3, 2, 1]);
});

test("pushBack", () => {
  const list = new DList<number>();
  for (let i = 1; i < 5; i++) {
    list.pushBack(i);
    assert.equal(list.front(), 1);
    assert.equal(list.back(), i);
  }
  assertList(list, [1, 2, 3, 4]);
});

test("pushFront, then pushBack", () => {
  const list = new DList<number>();
  list.pushFront(2); // must set the tail too
  list.pushBack(3);
  list.pushFront(1);
  list.pushBack(4);
  assertList(list, [1, 2, 3, 4]);
});

test("insert at the front, in the middle and at the back", () => {
  const list = makeList(2, 4);
  list.insert(0, 1);
  list.insert(2, 3);
  list.insert(4, 5); // index size: the back
  assertList(list, [1, 2, 3, 4, 5]);
  list.pushBack(6); // the tail moved with the insert
  assertList(list, [1, 2, 3, 4, 5, 6]);
});

test("insert into an empty list", () => {
  const list = new DList<number>();
  list.insert(0, 7);
  assertList(list, [7]);
  list.pushBack(8);
  assertList(list, [7, 8]);
});

test("insert out of range", () => {
  // An array's splice() accepts any index; this does not.
  const list = makeList(1, 2);
  for (const index of [3, -1, 0.5, NaN, Infinity]) {
    assertRangeError(() => list.insert(index, 9));
  }
  assertList(list, [1, 2]);
  const empty = new DList<number>();
  assertRangeError(() => empty.insert(1, 9));
  assertList(empty, []);
});

// ---- removing --------------------------------------------------------------

test("popFront", () => {
  const list = makeList(1, 2, 3);
  assert.equal(list.popFront(), 1);
  assertList(list, [2, 3]);
  assert.equal(list.popFront(), 2);
  assert.equal(list.popFront(), 3);
  assertRangeError(() => list.popFront());
  assertList(list, []);
});

test("popBack", () => {
  const list = makeList(1, 2, 3);
  assert.equal(list.popBack(), 3);
  assertList(list, [1, 2]);
  list.pushBack(4); // links after the new tail
  assertList(list, [1, 2, 4]);
  assert.equal(list.popBack(), 4);
  assert.equal(list.popBack(), 2);
  assert.equal(list.popBack(), 1);
  assertRangeError(() => list.popBack());
  assertList(list, []);
});

// However the last value goes, a stale head or tail must not be used.
const waysToEmpty: Record<string, (list: DList<number>) => unknown> = {
  popFront: (list) => list.popFront(),
  popBack: (list) => list.popBack(),
  remove: (list) => list.remove(0),
  clear: (list) => list.clear(),
};
for (const [name, empty] of Object.entries(waysToEmpty)) {
  test(`a list emptied by ${name} is usable again`, () => {
    const list = makeList(1);
    empty(list);
    assertList(list, []);
    list.pushBack(2);
    list.pushBack(3);
    assertList(list, [2, 3]);
    list.clear();
    list.pushFront(4);
    assertList(list, [4]);
  });
}

test("remove the first, a middle and the last value", () => {
  const list = makeList(1, 2, 3, 4, 5);
  assert.equal(list.remove(0), 1);
  assertList(list, [2, 3, 4, 5]);
  assert.equal(list.remove(1), 3);
  assertList(list, [2, 4, 5]);
  assert.equal(list.remove(2), 5);
  assertList(list, [2, 4]);
  list.pushBack(6); // the tail moved with the remove
  assertList(list, [2, 4, 6]);
});

test("remove out of range", () => {
  const list = makeList(1, 2);
  for (const index of [2, -1, 0.5, NaN]) {
    assertRangeError(() => list.remove(index));
  }
  assertList(list, [1, 2]);
  assertRangeError(() => new DList<number>().remove(0));
});

// ---- reading and changing in place -----------------------------------------

test("get takes integers only", () => {
  const list = makeList(1, 2, 3);
  for (const index of [0.5, 1.5, NaN, Infinity]) {
    assertRangeError(() => list.get(index));
  }
});

test("set", () => {
  const list = makeList(1, 2, 3);
  list.set(0, 10);
  list.set(2, 30);
  for (const index of [3, -1, 0.5, NaN]) {
    assertRangeError(() => list.set(index, 40));
  }
  assertList(list, [10, 2, 30]);
});

test("find returns the first match", () => {
  const list = makeList("a", "b", "c", "b");
  assert.equal(list.find("a"), 0);
  assert.equal(list.find("b"), 1); // not 3
  assert.equal(list.find("c"), 2);
  assert.equal(list.find("d"), -1);
  assert.equal(new DList<string>().find("a"), -1);
});

test("find compares as includes() does", () => {
  const value = { a: 1 };
  const list = makeList<unknown>("1", 0, NaN, { a: 1 }, value);
  assert.equal(list.find(1), -1); // "1" == 1, but not ===
  assert.equal(list.find(-0), 1); // 0 === -0
  assert.equal(list.find(NaN), 2); // though NaN !== NaN
  assert.equal(list.find(value), 4); // the object itself, not one like it
  assert.equal(list.find({ a: 1 }), -1);
});

test("undefined, null and falsy values are values", () => {
  const list = makeList<unknown>(undefined, null, 0, "", false, undefined);
  assertList(list, [undefined, null, 0, "", false, undefined]);
  assert.equal(list.find(undefined), 0);
  assert.equal(list.find(null), 1);
  assert.equal(list.find(false), 4);
  assert.equal(list.popFront(), undefined);
  assert.equal(list.popBack(), undefined);
  assertList(list, [null, 0, "", false]);
});

test("every loop starts at the front", () => {
  const list = makeList(1, 2, 3);
  for (const v of list) {
    if (v === 2) {
      break;
    }
  }
  assertValues(list, [1, 2, 3]);
  assertValues(list, [1, 2, 3]);
});

test("nested loops", () => {
  // Each loop needs an iterator of its own: [Symbol.iterator] must not return
  // the list, with the position stored in it.
  const list = makeList(1, 2, 3);
  const nested: string[] = [];
  for (const a of list) {
    for (const b of list) {
      nested.push(`${a}${b}`);
      assert.ok(nested.length <= 9, "too many steps");
    }
  }
  assert.deepEqual(nested, ["11", "12", "13", "21", "22", "23", "31", "32", "33"]);
});

test("reversed gives an iterator", () => {
  const values = makeList(1, 2, 3).reversed();
  assert.deepEqual(values.next(), { value: 3, done: false });
  assertValues(values, [2, 1]);
  assert.equal(values.next().done, true);
});

test("nested loops in both directions", () => {
  const list = makeList(1, 2);
  const nested: string[] = [];
  for (const a of list.reversed()) {
    for (const b of list) {
      for (const c of list.reversed()) {
        nested.push(`${a}${b}${c}`);
        assert.ok(nested.length <= 8, "too many steps");
      }
    }
  }
  assert.deepEqual(nested, ["212", "211", "222", "221", "112", "111", "122", "121"]);
});

test("insert and remove at every position", () => {
  // Positions are reached from the nearer end: this tries both halves and the
  // middle, for even and odd lengths.
  for (let n = 1; n < 9; n++) {
    for (let i = 0; i < n; i++) {
      const list = makeList(...numbers(n));
      const model = numbers(n);
      list.insert(i, 100);
      model.splice(i, 0, 100);
      assertList(list, model);
      assert.equal(list.remove(i), 100);
      assert.equal(list.remove(i), i);
      model.splice(i, 2);
      assertList(list, model);
    }
  }
});

// ---- the whole list --------------------------------------------------------

test("reverse", () => {
  const empty = new DList<number>();
  empty.reverse();
  assertList(empty, []);
  const one = makeList(1);
  one.reverse();
  assertList(one, [1]);
  const many = makeList(1, 2, 3, 4, 5);
  many.reverse();
  assertList(many, [5, 4, 3, 2, 1]);
  many.pushBack(0); // the tail is now the old head
  many.pushFront(6);
  assertList(many, [6, 5, 4, 3, 2, 1, 0]);
  many.reverse();
  assertList(many, [0, 1, 2, 3, 4, 5, 6]);
});

test("clear twice", () => {
  const list = makeList(1, 2, 3);
  list.clear();
  list.clear(); // clearing an empty list is fine
  assertList(list, []);
});

test("many values", () => {
  // pushBack is O(1): this would run out of time if it walked. Recursion along
  // the list would run out of stack.
  const values = numbers(100_000);
  const n = values.length;
  let list = new DList<number>();
  for (const v of values) {
    list.pushBack(v);
  }
  assert.equal(list.size, n);
  assert.equal(list.find(n - 1), n - 1);
  list = list.clone();
  list.reverse();
  assertValues(list, values.toReversed());
  // The back is as cheap as the front: these too would run out of time.
  assert.ok(values.every(() => list.get(n - 2) === 1));
  assertValues(values.map(() => list.popBack()), values);
  assertList(list, []);
});

test("random operations match an array", () => {
  const list = new DList<number>();
  const model: number[] = [];
  const random = randomInts(2024); // fixed seed: every run is the same
  for (let step = 0; step < 4000; step++) {
    const v = random(100);
    const i = random(model.length + 3) - 1; // sometimes out of range
    const inside = i >= 0 && i < model.length;
    switch (random(9)) {
      case 0:
        list.pushFront(v);
        model.unshift(v);
        break;
      case 1:
        list.pushBack(v);
        model.push(v);
        break;
      case 2:
        if (inside || i === model.length) {
          list.insert(i, v);
          model.splice(i, 0, v);
        } else {
          assertRangeError(() => list.insert(i, v));
        }
        break;
      case 3:
        if (model.length > 0) {
          assert.equal(list.popFront(), model.shift());
        }
        break;
      case 4:
        if (model.length > 0) {
          assert.equal(list.popBack(), model.pop());
        }
        break;
      case 5:
        if (inside) {
          assert.equal(list.remove(i), model.splice(i, 1)[0]);
        } else {
          assertRangeError(() => list.remove(i));
        }
        break;
      case 6:
        if (inside) {
          list.set(i, v);
          model[i] = v;
        }
        break;
      case 7:
        list.reverse();
        model.reverse();
        break;
      case 8:
        assert.equal(list.find(v), model.indexOf(v));
        break;
    }
    assertList(list, model);
  }
});

// ---- memory ----------------------------------------------------------------

test("removed values are let go", () => {
  const list = new DList<Watched>();
  const watch = new Watch();
  watch.add((v) => list.pushBack(v), numbers(6));
  list.popFront();
  list.popBack();
  list.remove(1);
  assert.deepEqual(watch.alive(), [1, 3, 4]);
  list.clear();
  assert.deepEqual(watch.alive(), []);
  assert.equal(list.size, 0);
});

test("the last value is let go", () => {
  // A head or tail left behind would keep the node, and its value, alive.
  const list = new DList<Watched>();
  const watch = new Watch();
  watch.add((v) => list.pushBack(v), [1]);
  list.popFront();
  assert.deepEqual(watch.alive(), []);
  watch.add((v) => list.pushFront(v), [2]);
  list.popBack();
  assert.deepEqual(watch.alive(), []);
  assert.equal(list.size, 0);
});

// ---- clone -----------------------------------------------------------------

test("a clone is independent", () => {
  const a = makeList(1, 2, 3);
  const b = a.clone();
  assert.ok(b instanceof DList);
  assertList(b, [1, 2, 3]);
  b.pushBack(4); // the clone has its own tail
  b.pushFront(0);
  b.set(1, 10);
  assertList(a, [1, 2, 3]);
  assertList(b, [0, 10, 2, 3, 4]);
  a.clear();
  assertList(b, [0, 10, 2, 3, 4]);
});

test("a clone is shallow", () => {
  const value = { a: 1 };
  assert.equal(makeList(value).clone().front(), value);
});

test("a clone of an empty list", () => {
  const a = new DList<number>();
  const b = a.clone();
  assertList(b, []);
  b.pushBack(1);
  assertList(b, [1]);
  assertList(a, []);
});
