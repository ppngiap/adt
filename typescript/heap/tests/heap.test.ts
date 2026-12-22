/**
 * Tests the Heap ADT through its public methods and functions only.
 *
 * A sorted array serves as the model the heap is checked against. Values that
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
import { Heap, heapSort, type Kind } from "../src/heap.ts";

const KINDS: Kind[] = ["min", "max"];

/** Makes a heap by pushing the values one by one. */
function pushAll<T>(kind: Kind, values: Iterable<T>): Heap<T> {
  const h = new Heap<T>(kind);
  for (const v of values) {
    h.push(v);
  }
  return h;
}

/** Pops every value and returns them in the order they came out. */
function drain<T>(h: Heap<T>): T[] {
  return Array.from({ length: h.size }, () => h.pop());
}

/** Returns the numbers in the order a heap of this kind hands them out. */
function inHeapOrder(kind: Kind, values: number[]): number[] {
  return values.toSorted((a, b) => (kind === "min" ? a - b : b - a));
}

/** Returns 0, 1, ..., n - 1. */
function numbers(n: number): number[] {
  return Array.from({ length: n }, (_, i) => i);
}

/** Returns n random integers in 0..below-1. */
function randomValues(random: (below: number) => number, n: number, below: number): number[] {
  return Array.from({ length: n }, () => random(below));
}

/** Note that it returns more than just -1, 0 and 1. */
function byLastDigit(a: number, b: number): number {
  return (a % 10) - (b % 10);
}

function byId(a: Watched, b: Watched): number {
  return a.id - b.id;
}

function assertEmpty(h: Heap<any>): void {
  assert.equal(h.size, 0);
  assert.equal(h.isEmpty(), true);
  assertRangeError(() => h.peek());
  assertRangeError(() => h.pop());
  assertRangeError(() => h.replace(5));
  assert.equal(h.size, 0); // replace did not add its value
}

// ---- lifecycle -------------------------------------------------------------

test("new heaps are empty", () => {
  for (const kind of KINDS) {
    const h = new Heap<number>(kind);
    assertEmpty(h);
    assert.equal(h.kind, kind);
  }
});

test("a kind that does not exist", () => {
  // @ts-expect-error: the type checker finds this one too.
  assertRangeError(() => new Heap("middle"));
});

test("heaps are independent", () => {
  const a = new Heap<number>("min");
  const b = new Heap<number>("min");
  a.push(1);
  assertEmpty(b);
});

test("the representation is hidden", () => {
  assertHidden(new Heap("min", [1, 2]));
});

// ---- push, peek, pop -------------------------------------------------------

test("a min-heap puts the smallest on top", () => {
  const h = pushAll("min", [50, 30, 70, 20, 40, 60, 10]);
  assert.equal(h.size, 7);
  assert.equal(h.isEmpty(), false);
  assert.equal(h.peek(), 10);
  assert.equal(h.size, 7); // peek does not remove
  assertValues(drain(h), [10, 20, 30, 40, 50, 60, 70]);
  assertEmpty(h);
});

test("a max-heap puts the largest on top", () => {
  const h = pushAll("max", [50, 30, 70, 20, 40, 60, 10]);
  assert.equal(h.peek(), 70);
  assertValues(drain(h), [70, 60, 50, 40, 30, 20, 10]);
});

test("the top follows each push", () => {
  const smallest = new Heap<number>("min");
  const largest = new Heap<number>("max");
  const seen: number[] = [];
  for (const v of [50, 30, 40, 10, 20, 90]) {
    smallest.push(v);
    largest.push(v);
    seen.push(v);
    assert.equal(smallest.peek(), Math.min(...seen));
    assert.equal(largest.peek(), Math.max(...seen));
  }
});

test("equal and falsy values all come out", () => {
  const values = [5, 5, 0, 1, 1, 0, 9, 5];
  for (const kind of KINDS) {
    assertValues(drain(pushAll(kind, values)), inHeapOrder(kind, values));
  }
});

test("strings", () => {
  const words = ["pear", "apple", "fig", "banana", "kiwi"];
  assertValues(drain(new Heap("min", words)), ["apple", "banana", "fig", "kiwi", "pear"]);
  assertValues(drain(new Heap("max", words)), ["pear", "kiwi", "fig", "banana", "apple"]);
});

test("numbers are ordered as numbers", () => {
  // Not as strings, the way an array's sort() orders them.
  assertValues(drain(new Heap("min", [10, 9, 100, 1])), [1, 9, 10, 100]);
});

test("push every size", () => {
  const random = randomInts(7);
  for (const kind of KINDS) {
    for (let n = 0; n < 65; n++) {
      const values = randomValues(random, n, 20);
      assertValues(drain(pushAll(kind, values)), inHeapOrder(kind, values));
    }
  }
});

test("many values", () => {
  const values = randomValues(randomInts(99), 100_000, 1_000_000);
  assertValues(drain(pushAll("max", values)), inHeapOrder("max", values));
});

// ---- order -----------------------------------------------------------------

test("the compare function gives the order", () => {
  for (const [kind, want] of [["min", [41, 32, 13]], ["max", [13, 32, 41]]] as const) {
    const h = new Heap(kind, [13, 41], byLastDigit);
    h.push(32);
    assertValues(drain(h), want);
  }
});

// ---- building from items ---------------------------------------------------

test("items of every size", () => {
  const random = randomInts(11);
  for (const kind of KINDS) {
    for (let n = 0; n < 65; n++) {
      const values = randomValues(random, n, 20);
      const h = new Heap(kind, values);
      assert.equal(h.size, n);
      assert.equal(h.kind, kind);
      assertValues(drain(h), inHeapOrder(kind, values));
    }
  }
});

test("items may be any iterable", () => {
  function* squares() {
    yield 9;
    yield 1;
    yield 4;
  }
  assertValues(drain(new Heap("min", squares())), [1, 4, 9]);
  assertValues(drain(new Heap("max", new Set([3, 1, 2]))), [3, 2, 1]);
});

test("items are copied", () => {
  const items = [5, 4, 3, 2, 1];
  const h = new Heap("min", items);
  assert.deepEqual(items, [5, 4, 3, 2, 1]); // not rearranged
  items[0] = -100;
  items.push(100);
  h.push(0);
  assertValues(drain(h), [0, 1, 2, 3, 4, 5]);
  assert.deepEqual(items, [-100, 4, 3, 2, 1, 100]);
});

test("building takes linear time", () => {
  // Heapify needs at most 2n comparisons. Pushing these values one by one
  // would need about 40,000, as each one goes all the way up.
  const n = 4096;
  for (const kind of KINDS) {
    const worst = inHeapOrder(kind, numbers(n)).reverse();
    let compared = 0;
    const h = new Heap(kind, worst, (a, b) => {
      compared++;
      return a - b;
    });
    assert.ok(compared < 5 * n, `${compared} comparisons for ${n} values`);
    assert.equal(h.peek(), worst.at(-1));
  }
});

// ---- replace ---------------------------------------------------------------

test("replace returns the old top and adds the value", () => {
  const h = new Heap("min", [20, 50, 30]);
  assert.equal(h.replace(40), 20);
  assert.equal(h.size, 3);
  assertValues(drain(h), [30, 40, 50]);
});

test("replace with a new top", () => {
  // Unlike pushPop, replace returns the old top even if value is better.
  const h = new Heap("min", [20, 50, 30]);
  assert.equal(h.replace(5), 20);
  assert.equal(h.peek(), 5);
  assertValues(drain(h), [5, 30, 50]);
});

test("replace on a max-heap", () => {
  const h = new Heap("max", [20, 50, 30]);
  assert.equal(h.replace(10), 50);
  assertValues(drain(h), [30, 20, 10]);
});

// ---- pushPop ---------------------------------------------------------------

test("pushPop returns the old top when value is worse", () => {
  const h = new Heap("min", [20, 50, 30]);
  assert.equal(h.pushPop(40), 20);
  assert.equal(h.size, 3);
  assert.equal(h.peek(), 30);
  assertValues(drain(h), [30, 40, 50]);
});

test("pushPop returns the value when it would be on top", () => {
  const h = new Heap("min", [20, 50, 30]);
  assert.equal(h.pushPop(5), 5); // straight back out
  assertValues(drain(h), [20, 30, 50]);
});

test("pushPop on an empty heap", () => {
  const h = new Heap<number>("max");
  assert.equal(h.pushPop(5), 5);
  assertEmpty(h);
  // There is no top to compare with: byId would fail on an undefined one.
  const value = { id: 1 };
  assert.equal(new Heap<Watched>("min", [], byId).pushPop(value), value);
});

test("pushPop on a max-heap", () => {
  const h = new Heap("max", [20, 50, 30]);
  assert.equal(h.pushPop(60), 60);
  assert.equal(h.pushPop(40), 50);
  assert.equal(h.peek(), 40);
  assertValues(drain(h), [40, 30, 20]);
});

test("pushPop with a tie", () => {
  const h = new Heap("min", [20, 50]);
  assert.equal(h.pushPop(20), 20); // either 20 may come out
  assertValues(drain(h), [20, 50]);
});

// ---- random operations -----------------------------------------------------

for (const kind of KINDS) {
  test(`random operations match a sorted array (${kind})`, () => {
    const h = new Heap<number>(kind);
    let model: number[] = []; // in the order h pops
    const random = randomInts(2024); // fixed seed: every run is the same
    for (let step = 0; step < 8000; step++) {
      const v = random(100);
      const op = random(10);
      if (model.length === 0 || op < 4) {
        h.push(v);
        model = inHeapOrder(kind, [...model, v]);
      } else if (op < 7) {
        assert.equal(h.pop(), model.shift());
      } else if (op < 9) {
        assert.equal(h.replace(v), model.shift());
        model = inHeapOrder(kind, [...model, v]);
      } else {
        model = inHeapOrder(kind, [...model, v]);
        assert.equal(h.pushPop(v), model.shift());
      }
      assert.equal(h.size, model.length);
      if (model.length > 0) {
        assert.equal(h.peek(), model[0]);
      }
    }
  });
}

// ---- merge -----------------------------------------------------------------

test("merge moves every value", () => {
  const h = new Heap("min", [50, 30, 70]);
  const other = new Heap("min", [20, 40, 60, 10, 80]);
  h.merge(other);
  assert.equal(h.size, 8);
  assertEmpty(other);
  other.push(5); // other still works, and shares nothing with h
  other.push(6);
  assertValues(drain(h), [10, 20, 30, 40, 50, 60, 70, 80]);
  assertValues(drain(other), [5, 6]);
});

test("merge with empty heaps", () => {
  const h = new Heap("max", [3, 1, 2]);
  h.merge(new Heap<number>("max")); // nothing to move
  assert.equal(h.size, 3);
  const target = new Heap<number>("max");
  target.merge(h); // into an empty heap
  assertEmpty(h);
  h.push(100); // must not go into the array that target now has
  assertValues(drain(target), [3, 2, 1]);
  assertValues(drain(h), [100]);
});

test("merge a large heap", () => {
  // Too many values to pass as arguments: items.push(...values) would run out
  // of stack.
  const n = 200_000;
  const h = new Heap("min", [n]);
  h.merge(new Heap("min", numbers(n)));
  assert.equal(h.size, n + 1);
  assert.equal(h.peek(), 0);
});

test("merge takes linear time", () => {
  // Heapify needs at most 2 comparisons for each of the 2n values. Pushing
  // other's values one by one would need about 10 for each, as they go all the
  // way up.
  const n = 2048;
  let compared = 0;
  const h = new Heap("min", numbers(n).map((v) => n + v), (a, b) => {
    compared++;
    return a - b;
  });
  const largestFirst = numbers(n).reverse();
  const other = new Heap("min", largestFirst, (a, b) => b - a);
  compared = 0;
  h.merge(other);
  assert.ok(compared < 3 * 2 * n, `${compared} comparisons for ${2 * n} values`);
  assertValues(drain(h), numbers(2 * n));
});

test("merge uses the compare function of the receiver", () => {
  const h = new Heap("min", [15, 21], byLastDigit);
  h.merge(new Heap("min", [9, 33, 40]));
  assertValues(drain(h), [40, 21, 33, 15, 9]);
});

test("bad merges change nothing", () => {
  const smallest = new Heap("min", [1, 2]);
  const largest = new Heap("max", [3, 4]);
  assertRangeError(() => smallest.merge(largest));
  assertRangeError(() => largest.merge(smallest));
  assertRangeError(() => smallest.merge(smallest));
  assertValues(drain(smallest), [1, 2]);
  assertValues(drain(largest), [4, 3]);
});

// ---- clear and memory ------------------------------------------------------

test("clear keeps the heap usable", () => {
  const h = new Heap("max", [13, 41], byLastDigit);
  h.clear();
  assertEmpty(h);
  assert.equal(h.kind, "max");
  h.clear(); // clearing an empty heap is fine
  h.push(18);
  h.push(29);
  h.push(30);
  assertValues(drain(h), [29, 18, 30]); // still in its own order
});

test("removed values are let go", () => {
  const h = new Heap<Watched>("min", [], byId);
  const other = new Heap<Watched>("min", [], byId);
  const watch = new Watch();
  watch.add((v) => h.push(v), [0, 1, 2, 3, 4]);
  watch.add((v) => other.push(v), [5, 6, 7]);
  h.pop();
  h.pop();
  h.replace({ id: 100 });
  assert.deepEqual(watch.alive(), [3, 4, 5, 6, 7]);
  h.merge(other);
  h.clear();
  assert.deepEqual(watch.alive(), []); // other let go of its values too
  assert.equal(h.size, 0);
  assert.equal(other.size, 0);
});

test("an emptied heap holds no references", () => {
  const h = new Heap<Watched>("max", [], byId);
  const watch = new Watch();
  watch.add((v) => h.push(v), [0, 1, 2, 3, 4, 5]);
  drain(h);
  assert.deepEqual(watch.alive(), []);
  assert.equal(h.size, 0);
});

// ---- clone -----------------------------------------------------------------

test("a clone is independent", () => {
  const a = new Heap("max", [5, 3, 8]);
  const b = a.clone();
  assert.ok(b instanceof Heap);
  assert.equal(b.kind, "max");
  b.push(10);
  a.push(1);
  assertValues(drain(b), [10, 8, 5, 3]);
  assertValues(drain(a), [8, 5, 3, 1]);
});

test("a clone keeps the compare function", () => {
  const b = new Heap("max", [13, 41], byLastDigit).clone();
  b.push(32);
  assertValues(drain(b), [13, 32, 41]);
});

test("a clone is shallow", () => {
  const value = { id: 1 };
  assert.equal(new Heap("min", [value], byId).clone().pop(), value);
});

test("a clone of an empty heap", () => {
  const a = new Heap<number>("max");
  const b = a.clone();
  assertEmpty(b);
  b.push(1);
  assertEmpty(a);
});

// ---- heapSort --------------------------------------------------------------

test("heapSort sorts in place", () => {
  const values = [50, 30, 70, 20, 40, 60, 10];
  heapSort(values);
  assert.deepEqual(values, [10, 20, 30, 40, 50, 60, 70]);
  const words = ["pear", "apple", "fig"];
  heapSort(words);
  assert.deepEqual(words, ["apple", "fig", "pear"]);
  const mixed = [10, 9, 100, 1]; // sort() would give 1, 10, 100, 9
  heapSort(mixed);
  assert.deepEqual(mixed, [1, 9, 10, 100]);
});

test("heapSort at every size", () => {
  const random = randomInts(3);
  for (let n = 0; n < 65; n++) {
    const values = randomValues(random, n, 20);
    const want = inHeapOrder("min", values);
    heapSort(values);
    assertValues(values, want);
  }
});

test("heapSort of special orders", () => {
  const sorted = numbers(200);
  for (const values of [numbers(200), numbers(200).reverse()]) {
    heapSort(values);
    assertValues(values, sorted);
  }
  const equal = new Array<number>(200).fill(7);
  heapSort(equal);
  assertValues(equal, new Array<number>(200).fill(7));
});

test("heapSort uses the compare function", () => {
  const values = [3, 9, 1, 7, 5];
  heapSort(values, (a, b) => b - a);
  assert.deepEqual(values, [9, 7, 5, 3, 1]);
  const others = [13, 41, 32, 20];
  heapSort(others, byLastDigit);
  assert.deepEqual(others, [20, 41, 32, 13]);
});

test("heapSort of many values", () => {
  const values = randomValues(randomInts(77), 100_000, 1_000_000);
  const want = inHeapOrder("min", values);
  heapSort(values);
  assertValues(values, want);
});
