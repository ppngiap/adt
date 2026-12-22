/**
 * What the tests of every ADT share. Everything else they need is in Node's
 * own node:test and node:assert.
 */

import assert from "node:assert/strict";
import { test as nodeTest } from "node:test";
import { inspect } from "node:util";
import { queryObjects } from "node:v8";
import { createContext, runInContext } from "node:vm";

const guarded = createContext({ body: () => {} });

/**
 * Registers a test, which fails if it runs for longer than the limit in
 * seconds. (With a correct ADT nearly every test takes well under one.)
 *
 * node:test has a timeout too, but it cannot interrupt a loop that never
 * ends, such as a walk along a list whose last node links back to the first.
 * node:vm can. The body must not be async.
 */
export function test(name: string, body: () => void, limit = 10): void {
  nodeTest(name, () => {
    guarded.body = body;
    try {
      runInContext("body()", guarded, { timeout: limit * 1000 });
    } catch (error) {
      if ((error as NodeJS.ErrnoException).code === "ERR_SCRIPT_EXECUTION_TIMEOUT") {
        assert.fail(`still running after ${limit} seconds: does a loop never end?`);
      }
      throw error;
    }
  });
}

/** Returns the values of an iterable as an array, unless there are too many. */
export function collect<T>(values: Iterable<T>, limit = 1_000_000): T[] {
  const result: T[] = [];
  for (const value of values) {
    if (result.length === limit) {
      assert.fail(`more than ${limit} values: does the iteration never end?`);
    }
    result.push(value);
  }
  return result;
}

/**
 * Checks that an iterable gives exactly the values in want, in order.
 *
 * For a long list the failure names the first difference only: working out
 * the comparison that node:assert prints could take minutes.
 */
export function assertValues<T>(values: Iterable<T>, want: readonly T[]): void {
  const got = collect(values, want.length + 1000);
  if (Math.max(got.length, want.length) <= 200) {
    assert.deepEqual(got, want);
    return;
  }
  for (let i = 0; i < Math.min(got.length, want.length); i++) {
    if (!Object.is(got[i], want[i])) {
      assert.fail(`at position ${i}: got ${inspect(got[i])}, want ${inspect(want[i])}`);
    }
  }
  assert.equal(got.length, want.length, "the number of values");
}

/** Checks that the operation throws a RangeError. */
export function assertRangeError(operation: () => unknown): void {
  assert.throws(operation, (error) => {
    // Running out of stack is a RangeError as well, but never the right one.
    if (error instanceof RangeError && !/call stack/.test(error.message)) {
      return true;
    }
    throw error;
  });
}

/** Checks that callers cannot see or reach the container's fields. */
export function assertHidden(container: object): void {
  assert.deepEqual(Reflect.ownKeys(container), [], "every field must be #private");
}

/** Returns a function that gives a random integer in 0..below-1. */
export function randomInts(seed: number): (below: number) => number {
  let state = seed;
  return (below) => {
    // The mulberry32 generator: the same seed gives the same numbers.
    state = (state + 0x6d2b79f5) | 0;
    let t = Math.imul(state ^ (state >>> 15), state | 1);
    t ^= t + Math.imul(t ^ (t >>> 7), t | 61);
    return ((t ^ (t >>> 14)) >>> 0) % below;
  };
}

/** A value the tests can watch: see Watch. */
export interface Watched {
  readonly id: number;
}

/**
 * Makes values and tells which of them are still in memory.
 *
 *     const watch = new Watch();
 *     watch.add((value) => stack.push(value), [1, 2]);
 *     stack.pop();
 *     watch.alive(); // [1], if nothing refers to 2 any more
 */
export class Watch {
  // A class of its own for each Watch, so that it finds only its own values.
  readonly #Value = class implements Watched {
    readonly id: number;
    constructor(id: number) {
      this.id = id;
    }
    [inspect.custom](): string {
      return `${this.id}`;
    }
  };

  /** Passes a new value for each id to add, and keeps no reference to it. */
  add(add: (value: Watched) => unknown, ids: Iterable<number>): void {
    for (const id of ids) {
      add(new this.#Value(id));
    }
  }

  /** Collects garbage, and returns the ids of the values left, sorted. */
  alive(): number[] {
    const found: string[] = queryObjects(this.#Value, { format: "summary" });
    return found.map(Number).sort((a, b) => a - b);
  }
}
