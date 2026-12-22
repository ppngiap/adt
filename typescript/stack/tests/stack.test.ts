/**
 * Tests the Stack ADT through its public methods only.
 *
 * An array serves as the model the stack is checked against.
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
import { Stack } from "../src/stack.ts";

/** Pushes the values in order: the last one ends up on top. */
function makeStack<T>(...values: T[]): Stack<T> {
  const s = new Stack<T>();
  for (const v of values) {
    s.push(v);
  }
  return s;
}

/** Pops every value and returns them in the order they came out. */
function drain<T>(s: Stack<T>): T[] {
  return Array.from({ length: s.size }, () => s.pop());
}

function assertEmpty<T>(s: Stack<T>): void {
  assert.equal(s.size, 0);
  assert.equal(s.isEmpty(), true);
  assertRangeError(() => s.peek());
  assertRangeError(() => s.pop());
  assert.equal(s.size, 0); // a failed pop changes nothing
}

// ---- lifecycle -------------------------------------------------------------

test("a new stack is empty", () => {
  assertEmpty(new Stack<number>());
});

test("stacks are independent", () => {
  const a = new Stack<number>();
  const b = new Stack<number>();
  a.push(1);
  assertEmpty(b);
});

test("the representation is hidden", () => {
  assertHidden(makeStack(1, 2));
});

// ---- push, peek, pop -------------------------------------------------------

test("push one, then peek and pop", () => {
  const s = makeStack(42);
  assert.equal(s.size, 1);
  assert.equal(s.isEmpty(), false);
  assert.equal(s.peek(), 42);
  assert.equal(s.size, 1); // peek does not remove
  assert.equal(s.pop(), 42);
  assertEmpty(s);
});

test("pop returns the last value in first", () => {
  const s = new Stack<number>();
  for (let i = 1; i <= 5; i++) {
    s.push(i);
    assert.equal(s.peek(), i);
  }
  assert.equal(s.size, 5);
  assertValues(drain(s), [5, 4, 3, 2, 1]);
});

test("pop until empty, then push again", () => {
  const s = makeStack(1, 2);
  assertValues(drain(s), [2, 1]);
  assertEmpty(s);
  s.push(3);
  assert.equal(s.peek(), 3);
  assert.equal(s.size, 1);
});

test("undefined, null and falsy values are values", () => {
  const s = makeStack<unknown>(undefined, null, 0, "", NaN, false, undefined);
  assert.equal(s.size, 7);
  assert.equal(s.isEmpty(), false);
  assert.equal(s.peek(), undefined);
  assertValues(drain(s), [undefined, false, NaN, "", 0, null, undefined]);
  assertEmpty(s);
});

test("the same object comes back", () => {
  const value = { a: 1 };
  const s = makeStack(value);
  assert.equal(s.peek(), value);
  assert.equal(s.pop(), value);
});

test("many values", () => {
  const values = Array.from({ length: 100_000 }, (_, i) => i);
  const s = makeStack<number>();
  for (const v of values) {
    s.push(v);
  }
  assert.equal(s.size, values.length);
  assertValues(drain(s), values.toReversed());
  assertEmpty(s);
});

test("random operations match an array", () => {
  const s = new Stack<number>();
  const model: number[] = [];
  const random = randomInts(2024); // fixed seed: every run is the same
  for (let step = 0; step < 20_000; step++) {
    if (model.length === 0 || random(3) > 0) {
      const v = random(1000);
      s.push(v);
      model.push(v);
    } else {
      assert.equal(s.peek(), model.at(-1));
      assert.equal(s.pop(), model.pop());
    }
    assert.equal(s.size, model.length);
    assert.equal(s.isEmpty(), model.length === 0);
  }
});

// ---- clear and memory ------------------------------------------------------

test("clear keeps the stack usable", () => {
  const s = makeStack(1, 2, 3);
  s.clear();
  assertEmpty(s);
  s.clear(); // clearing an empty stack is fine
  s.push(8);
  s.push(9);
  assertValues(drain(s), [9, 8]);
});

test("pop lets go of the value", () => {
  const s = new Stack<Watched>();
  const watch = new Watch();
  watch.add((v) => s.push(v), [0, 1, 2, 3]);
  s.pop();
  s.pop();
  assert.deepEqual(watch.alive(), [0, 1]);
  assert.equal(s.size, 2);
});

test("clear lets go of the values", () => {
  const s = new Stack<Watched>();
  const watch = new Watch();
  watch.add((v) => s.push(v), [0, 1, 2, 3]);
  s.clear();
  assert.deepEqual(watch.alive(), []);
  assert.equal(s.size, 0);
});

// ---- clone -----------------------------------------------------------------

test("a clone is independent", () => {
  const a = makeStack(1, 2);
  const b = a.clone();
  assert.ok(b instanceof Stack);
  assert.equal(b.size, 2);
  b.push(3);
  assert.equal(a.pop(), 2);
  assertValues(drain(b), [3, 2, 1]);
  assertValues(drain(a), [1]);
});

test("a clone is shallow", () => {
  const value = { a: 1 };
  assert.equal(makeStack(value).clone().pop(), value);
});

test("a clone of an empty stack", () => {
  const a = new Stack<number>();
  const b = a.clone();
  assertEmpty(b);
  b.push(1);
  assertEmpty(a);
});
