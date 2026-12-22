/**
 * Tests the Queue ADT through its public methods only.
 *
 * An array serves as the model the queue is checked against.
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
import { Queue } from "../src/queue.ts";

function makeQueue<T>(...values: T[]): Queue<T> {
  const q = new Queue<T>();
  for (const v of values) {
    q.enqueue(v);
  }
  return q;
}

/** Dequeues every value and returns them in the order they came out. */
function drain<T>(q: Queue<T>): T[] {
  return Array.from({ length: q.size }, () => q.dequeue());
}

/** Returns first, first + 1, ..., n numbers in all. */
function numbers(first: number, n: number): number[] {
  return Array.from({ length: n }, (_, i) => first + i);
}

function assertEmpty<T>(q: Queue<T>): void {
  assert.equal(q.size, 0);
  assert.equal(q.isEmpty(), true);
  assertRangeError(() => q.peek());
  assertRangeError(() => q.dequeue());
  assert.equal(q.size, 0); // a failed dequeue changes nothing
}

// ---- lifecycle -------------------------------------------------------------

test("a new queue is empty", () => {
  assertEmpty(new Queue<number>());
});

test("queues are independent", () => {
  const a = new Queue<number>();
  const b = new Queue<number>();
  a.enqueue(1);
  assertEmpty(b);
  b.enqueue(2);
  assertValues(drain(a), [1]);
});

test("the representation is hidden", () => {
  assertHidden(makeQueue(1, 2));
});

// ---- enqueue, peek, dequeue ------------------------------------------------

test("enqueue one, then peek and dequeue", () => {
  const q = makeQueue(42);
  assert.equal(q.size, 1);
  assert.equal(q.isEmpty(), false);
  assert.equal(q.peek(), 42);
  assert.equal(q.size, 1); // peek does not remove
  assert.equal(q.dequeue(), 42);
  assertEmpty(q);
});

test("dequeue returns the first value in first", () => {
  const q = new Queue<number>();
  for (let i = 1; i <= 5; i++) {
    q.enqueue(i);
    assert.equal(q.peek(), 1); // the front stays the first
  }
  assert.equal(q.size, 5);
  assertValues(drain(q), [1, 2, 3, 4, 5]);
});

test("interleaved operations keep the order", () => {
  const q = makeQueue(1, 2);
  assert.equal(q.dequeue(), 1);
  q.enqueue(3);
  assert.equal(q.peek(), 2);
  assert.equal(q.dequeue(), 2);
  assert.equal(q.dequeue(), 3);
  assertEmpty(q);
  q.enqueue(4); // a linked list must have reset its last node
  q.enqueue(5);
  assertValues(drain(q), [4, 5]);
});

test("undefined, null and falsy values are values", () => {
  // A ring buffer must not take a stored undefined for a free slot.
  const q = makeQueue<unknown>(undefined, null, 0, "", NaN, false, undefined);
  assert.equal(q.size, 7);
  assert.equal(q.isEmpty(), false);
  assert.equal(q.peek(), undefined);
  assertValues(drain(q), [undefined, null, 0, "", NaN, false, undefined]);
  assertEmpty(q);
});

test("the same object comes back", () => {
  const value = { a: 1 };
  const q = makeQueue(value);
  assert.equal(q.peek(), value);
  assert.equal(q.dequeue(), value);
});

test("a steady state keeps the order", () => {
  // Two in, one out, many times: a ring buffer wraps around again and again
  // while it grows.
  const q = new Queue<number>();
  for (let i = 0; i < 1000; i++) {
    q.enqueue(2 * i);
    q.enqueue(2 * i + 1);
    assert.equal(q.dequeue(), i);
    assert.equal(q.peek(), i + 1);
  }
  assert.equal(q.size, 1000);
});

test("every offset and fill", () => {
  // Moves the front to each offset, then adds 1..40 values, so a ring buffer
  // grows while it is wrapped at every possible point.
  for (let offset = 0; offset < 40; offset++) {
    for (let fill = 1; fill <= 40; fill++) {
      const q = makeQueue(...numbers(0, offset));
      assertValues(drain(q), numbers(0, offset));
      const want = numbers(100, fill);
      for (const v of want) {
        q.enqueue(v);
      }
      assert.equal(q.size, fill);
      assertValues(drain(q), want);
    }
  }
});

test("many values", () => {
  const values = numbers(0, 100_000);
  const q = new Queue<number>();
  for (const v of values) {
    q.enqueue(v);
  }
  assert.equal(q.size, values.length);
  assertValues(drain(q), values);
  assertEmpty(q);
});

test("random operations match an array", () => {
  const q = new Queue<number>();
  const model: number[] = [];
  const random = randomInts(2024); // fixed seed: every run is the same
  for (let step = 0; step < 20_000; step++) {
    if (model.length === 0 || random(20) < 11) {
      const v = random(1000);
      q.enqueue(v);
      model.push(v);
    } else {
      assert.equal(q.peek(), model[0]);
      assert.equal(q.dequeue(), model.shift());
    }
    assert.equal(q.size, model.length);
    assert.equal(q.isEmpty(), model.length === 0);
  }
  assertValues(drain(q), model);
});

// ---- clear and memory ------------------------------------------------------

test("clear keeps the queue usable", () => {
  const q = makeQueue(...numbers(0, 10));
  for (let i = 0; i < 7; i++) {
    q.dequeue();
  }
  q.clear();
  assertEmpty(q);
  q.clear(); // clearing an empty queue is fine
  for (const v of numbers(20, 5)) {
    q.enqueue(v);
  }
  assertValues(drain(q), [20, 21, 22, 23, 24]);
});

test("dequeue lets go of the value", () => {
  const q = new Queue<Watched>();
  const watch = new Watch();
  watch.add((v) => q.enqueue(v), [0, 1, 2, 3]);
  q.dequeue();
  q.dequeue();
  assert.deepEqual(watch.alive(), [2, 3]);
  assert.equal(q.size, 2);
});

test("the last value is let go", () => {
  // A reference to the last node left behind would keep it alive.
  const q = new Queue<Watched>();
  const watch = new Watch();
  watch.add((v) => q.enqueue(v), [1]);
  q.dequeue();
  assert.deepEqual(watch.alive(), []);
  assert.equal(q.size, 0);
});

test("clear lets go of the values", () => {
  const q = new Queue<Watched>();
  const watch = new Watch();
  watch.add((v) => q.enqueue(v), [0, 1, 2, 3]);
  q.clear();
  assert.deepEqual(watch.alive(), []);
  assert.equal(q.size, 0);
});

// ---- clone -----------------------------------------------------------------

test("a clone is independent", () => {
  const a = makeQueue(1, 2);
  const b = a.clone();
  assert.ok(b instanceof Queue);
  assert.equal(b.size, 2);
  b.enqueue(3);
  a.enqueue(4);
  assertValues(drain(b), [1, 2, 3]);
  assertValues(drain(a), [1, 2, 4]);
});

test("a clone at every offset and size", () => {
  // So a ring buffer has its front in the middle of the array, and is
  // wrapped, in many of the clones.
  for (let offset = 0; offset < 20; offset++) {
    for (let n = 0; n < 20; n++) {
      const a = makeQueue(...numbers(0, offset));
      drain(a);
      const want = numbers(0, n);
      for (const v of want) {
        a.enqueue(v);
      }
      const b = a.clone();
      a.enqueue(100);
      b.enqueue(200);
      assertValues(drain(a), [...want, 100]);
      assertValues(drain(b), [...want, 200]);
    }
  }
});

test("a clone is shallow", () => {
  const value = { a: 1 };
  assert.equal(makeQueue(value).clone().dequeue(), value);
});

test("a clone of an empty queue", () => {
  const a = new Queue<number>();
  const b = a.clone();
  assertEmpty(b);
  b.enqueue(1);
  assertEmpty(a);
});
