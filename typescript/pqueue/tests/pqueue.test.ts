/**
 * Tests the PQueue ADT through its public methods only.
 *
 * A sorted array serves as the model the queue is checked against. Values that
 * order alike may come out in any order, so the tests never ask which of them
 * came first.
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
import { PQueue } from "../src/pqueue.ts";

/** Makes a queue by pushing the values one by one. */
function pushAll<T>(values: Iterable<T>): PQueue<T> {
  const q = new PQueue<T>();
  for (const v of values) {
    q.push(v);
  }
  return q;
}

/** Pops every value and returns them in the order they came out. */
function drain<T>(q: PQueue<T>): T[] {
  return Array.from({ length: q.size }, () => q.pop());
}

function ascending(a: number, b: number): number {
  return a - b;
}

/** The largest first. Note that it returns more than just -1, 0 and 1. */
function descending(a: number, b: number): number {
  return b - a;
}

function byId(a: Watched, b: Watched): number {
  return a.id - b.id;
}

/** Returns n random integers in 0..below-1. */
function randomValues(random: (below: number) => number, n: number, below: number): number[] {
  return Array.from({ length: n }, () => random(below));
}

function assertEmpty<T>(q: PQueue<T>): void {
  assert.equal(q.size, 0);
  assert.equal(q.isEmpty(), true);
  assertRangeError(() => q.peek());
  assertRangeError(() => q.pop());
  assert.equal(q.size, 0); // a failed pop changes nothing
}

// ---- lifecycle -------------------------------------------------------------

test("a new queue is empty", () => {
  assertEmpty(new PQueue<number>());
});

test("queues are independent", () => {
  const a = new PQueue<number>();
  const b = new PQueue<number>();
  a.push(1);
  assertEmpty(b);
});

test("the representation is hidden", () => {
  assertHidden(new PQueue([1, 2]));
});

// ---- push, peek, pop -------------------------------------------------------

test("push one, then peek and pop", () => {
  const q = pushAll([42]);
  assert.equal(q.size, 1);
  assert.equal(q.isEmpty(), false);
  assert.equal(q.peek(), 42);
  assert.equal(q.size, 1); // peek does not remove
  assert.equal(q.pop(), 42);
  assertEmpty(q);
});

test("pop returns the smallest first", () => {
  const q = pushAll([50, 30, 70, 20, 40, 60, 10]);
  assert.equal(q.size, 7);
  assertValues(drain(q), [10, 20, 30, 40, 50, 60, 70]);
});

test("peek follows each push", () => {
  const q = new PQueue<number>();
  for (const [v, first] of [[50, 50], [30, 30], [40, 30], [10, 10], [20, 10], [90, 10]] as const) {
    q.push(v);
    assert.equal(q.peek(), first);
  }
});

test("equal and falsy values all come out", () => {
  assertValues(drain(pushAll([5, 5, 0, 1, 1, 0, 9, 5])), [0, 0, 1, 1, 5, 5, 5, 9]);
});

test("strings", () => {
  const q = new PQueue(["pear", "apple", "fig"]);
  q.push("banana");
  assertValues(drain(q), ["apple", "banana", "fig", "pear"]);
});

test("numbers are ordered as numbers", () => {
  // Not as strings, the way an array's sort() orders them.
  assertValues(drain(new PQueue([10, 9, 100, 1])), [1, 9, 10, 100]);
});

test("interleaved push and pop", () => {
  const q = new PQueue([5, 3]);
  assert.equal(q.pop(), 3);
  q.push(1);
  q.push(4);
  assert.equal(q.pop(), 1);
  q.push(2);
  assertValues(drain(q), [2, 4, 5]);
  q.push(6);
  assert.equal(q.peek(), 6);
});

test("push every size", () => {
  const random = randomInts(7);
  for (let n = 0; n < 65; n++) {
    const values = randomValues(random, n, 20);
    assertValues(drain(pushAll(values)), values.toSorted(ascending));
  }
});

test("many values", () => {
  const values = randomValues(randomInts(99), 100_000, 1_000_000);
  assertValues(drain(pushAll(values)), values.toSorted(ascending));
});

// ---- order -----------------------------------------------------------------

test("the compare function gives the order", () => {
  const q = new PQueue([3, 9, 1], descending);
  q.push(7);
  q.push(5);
  assert.equal(q.peek(), 9);
  assertValues(drain(q), [9, 7, 5, 3, 1]);
});

test("values that only the compare function can order", () => {
  // Objects are neither < nor > each other.
  const tasks = [
    { priority: 2, name: "a" },
    { priority: 1, name: "b" },
    { priority: 2, name: "c" },
  ];
  const q = new PQueue(tasks, (a, b) => a.priority - b.priority);
  q.push({ priority: 1, name: "d" });
  assert.deepEqual(drain(q).map((task) => task.priority), [1, 1, 2, 2]);
});

// ---- building from items ---------------------------------------------------

test("items of every size", () => {
  const random = randomInts(11);
  for (let n = 0; n < 65; n++) {
    const values = randomValues(random, n, 20);
    const q = new PQueue(values);
    assert.equal(q.size, n);
    assertValues(drain(q), values.toSorted(ascending));
  }
});

test("items may be any iterable", () => {
  function* squares() {
    yield 9;
    yield 1;
    yield 4;
  }
  assertValues(drain(new PQueue(squares())), [1, 4, 9]);
  assertValues(drain(new PQueue(new Set([3, 1, 2]))), [1, 2, 3]);
  assertValues(drain(new PQueue("cab")), ["a", "b", "c"]);
});

test("items are copied", () => {
  const items = [5, 4, 3, 2, 1];
  const q = new PQueue(items);
  assert.deepEqual(items, [5, 4, 3, 2, 1]); // not rearranged
  items[0] = -100;
  items.push(100);
  q.push(0);
  assertValues(drain(q), [0, 1, 2, 3, 4, 5]);
  assert.deepEqual(items, [-100, 4, 3, 2, 1, 100]);
});

test("building takes linear time", () => {
  // Heapify needs at most 2n comparisons. Pushing these values one by one
  // would need about 40,000, as each one goes all the way up.
  const n = 4096;
  const largestFirst = Array.from({ length: n }, (_, i) => n - i);
  let compared = 0;
  const q = new PQueue(largestFirst, (a, b) => {
    compared++;
    return a - b;
  });
  assert.ok(compared < 5 * n, `${compared} comparisons for ${n} values`);
  assert.equal(q.peek(), 1);
});

// ---- random operations -----------------------------------------------------

test("random operations match a sorted array", () => {
  const q = new PQueue<number>();
  const model: number[] = [];
  const random = randomInts(2024); // fixed seed: every run is the same
  for (let step = 0; step < 20_000; step++) {
    if (model.length === 0 || random(20) < 11) {
      const v = random(100);
      q.push(v);
      model.push(v);
      model.sort(ascending);
    } else {
      assert.equal(q.peek(), model[0]);
      assert.equal(q.pop(), model.shift());
    }
    assert.equal(q.size, model.length);
  }
  assertValues(drain(q), model);
});

// ---- clear and memory ------------------------------------------------------

test("clear keeps the queue usable", () => {
  const q = new PQueue([3, 1, 2], descending);
  q.clear();
  assertEmpty(q);
  q.clear(); // clearing an empty queue is fine
  q.push(8);
  q.push(9);
  assertValues(drain(q), [9, 8]); // still in its own order
});

test("removed values are let go", () => {
  const q = new PQueue<Watched>([], byId);
  const watch = new Watch();
  watch.add((v) => q.push(v), [0, 1, 2, 3, 4, 5]);
  q.pop();
  q.pop();
  q.pop();
  assert.deepEqual(watch.alive(), [3, 4, 5]);
  q.clear();
  assert.deepEqual(watch.alive(), []);
  assert.equal(q.size, 0);
});

test("an emptied queue holds no references", () => {
  const q = new PQueue<Watched>([], byId);
  const watch = new Watch();
  watch.add((v) => q.push(v), [0, 1, 2, 3, 4, 5]);
  drain(q);
  assert.deepEqual(watch.alive(), []);
  assert.equal(q.size, 0);
});

// ---- clone -----------------------------------------------------------------

test("a clone is independent", () => {
  const a = new PQueue([5, 3, 8], descending);
  const b = a.clone();
  assert.ok(b instanceof PQueue);
  b.push(10);
  a.push(1);
  assert.equal(a.size, 4);
  assertValues(drain(b), [10, 8, 5, 3]); // the clone keeps the order
  assertValues(drain(a), [8, 5, 3, 1]);
});

test("a clone is shallow", () => {
  const value = { id: 1 };
  assert.equal(new PQueue([value], byId).clone().pop(), value);
});

test("a clone of an empty queue", () => {
  const a = new PQueue<number>();
  const b = a.clone();
  assertEmpty(b);
  b.push(1);
  assertEmpty(a);
});
