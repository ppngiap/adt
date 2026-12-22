/**
 * Tests the BST ADT through its public methods only.
 *
 * A sorted array serves as the model the tree is checked against.
 */

import assert from "node:assert/strict";
import {
  assertHidden,
  assertRangeError,
  assertValues,
  collect,
  randomInts,
  test,
  Watch,
  type Watched,
} from "../../common/testing.ts";
import { BST } from "../src/bst.ts";

/** Inserts the values in order. */
function makeTree<T>(values: Iterable<T>, compare?: (a: T, b: T) => number): BST<T> {
  const tree = new BST<T>(compare);
  for (const v of values) {
    tree.insert(v);
  }
  return tree;
}

const BALANCED = [50, 30, 70, 20, 40, 60, 80];

/**
 * Returns this tree:
 *
 *         50
 *     30      70
 *   20  40  60  80
 */
function balanced(): BST<number> {
  return makeTree(BALANCED);
}

/** Returns 0, 1, ..., n - 1. */
function numbers(n: number): number[] {
  return Array.from({ length: n }, (_, i) => i);
}

/** The largest first. Note that it returns more than just -1, 0 and 1. */
function descending(a: number, b: number): number {
  return b - a;
}

/** The four traversals, by name. */
function traversals<T>(tree: BST<T>): [string, () => IterableIterator<T>][] {
  return [
    ["inOrder", () => tree.inOrder()],
    ["preOrder", () => tree.preOrder()],
    ["postOrder", () => tree.postOrder()],
    ["levelOrder", () => tree.levelOrder()],
  ];
}

function assertEmpty<T>(tree: BST<T>): void {
  assert.equal(tree.size, 0);
  assert.equal(tree.isEmpty(), true);
  assert.equal(tree.height(), 0);
  assertRangeError(() => tree.min());
  assertRangeError(() => tree.max());
  for (const [, traverse] of traversals(tree)) {
    assertValues(traverse(), []);
  }
}

// ---- lifecycle -------------------------------------------------------------

test("a new tree is empty", () => {
  const tree = new BST<number>();
  assertEmpty(tree);
  assert.equal(tree.contains(0), false);
  assert.equal(tree.get(0), undefined);
  assert.equal(tree.remove(0), undefined);
  assertEmpty(tree);
});

test("trees are independent", () => {
  const a = new BST<number>();
  const b = new BST<number>();
  a.insert(1);
  assertEmpty(b);
});

test("the representation is hidden", () => {
  assertHidden(balanced());
});

// ---- insert and look up ----------------------------------------------------

test("insert one", () => {
  const tree = new BST<number>();
  assert.equal(tree.insert(42), true);
  assert.equal(tree.size, 1);
  assert.equal(tree.isEmpty(), false);
  assert.equal(tree.height(), 1);
  assert.equal(tree.contains(42), true);
  assert.equal(tree.min(), 42);
  assert.equal(tree.max(), 42);
});

test("insert rejects the same value", () => {
  const tree = balanced();
  assert.equal(tree.insert(40), false);
  assert.equal(tree.insert(50), false);
  assert.equal(tree.size, 7);
  assertValues(tree.preOrder(), [50, 30, 20, 40, 70, 60, 80]);
});

test("contains and get", () => {
  const tree = balanced();
  for (const v of BALANCED) {
    assert.equal(tree.contains(v), true);
    assert.equal(tree.get(v), v);
  }
  for (const v of [0, 25, 55, 90]) {
    assert.equal(tree.contains(v), false);
    assert.equal(tree.get(v), undefined);
  }
});

test("min and max", () => {
  assert.equal(balanced().min(), 20);
  assert.equal(balanced().max(), 80);
  const chain = makeTree([3, 2, 1]);
  assert.equal(chain.min(), 1);
  assert.equal(chain.max(), 3);
});

test("falsy values are values", () => {
  // Compare a missing node with null: a value may be false in an if.
  const tree = makeTree([0, 1, -1]);
  assert.equal(tree.contains(0), true);
  assert.equal(tree.get(0), 0);
  assertValues(tree.inOrder(), [-1, 0, 1]);
  assert.equal(tree.remove(0), 0);
  assert.equal(tree.contains(0), false);
  assert.equal(tree.remove(0), undefined);
  assert.equal(makeTree(["b", "", "a"]).min(), "");
});

test("strings", () => {
  const tree = makeTree(["pear", "apple", "fig", "kiwi"]);
  assertValues(tree.inOrder(), ["apple", "fig", "kiwi", "pear"]);
  assert.equal(tree.remove("apple"), "apple");
  assert.equal(tree.min(), "fig");
});

test("numbers are ordered as numbers", () => {
  // Not as strings, the way an array's sort() orders them.
  assertValues(makeTree([10, 9, 100, 1]).inOrder(), [1, 9, 10, 100]);
});

// ---- order -----------------------------------------------------------------

test("the compare function gives the order", () => {
  const tree = makeTree(BALANCED, descending);
  assertValues(tree.inOrder(), [80, 70, 60, 50, 40, 30, 20]);
  assertValues(tree.preOrder(), [50, 70, 80, 60, 30, 40, 20]);
  assert.equal(tree.min(), 80);
  assert.equal(tree.max(), 20);
  assert.equal(tree.contains(60), true);
  assert.equal(tree.remove(50), 50);
  assertValues(tree.preOrder(), [40, 70, 80, 60, 30, 20]);
});

test("the compare function decides what is the same", () => {
  // Ordered by the id only, so two users with one id are the same.
  interface User {
    id: number;
    name: string;
  }
  const ann = { id: 1, name: "ann" };
  const anyone = { id: 1, name: "anyone" };
  const tree = new BST<User>((a, b) => a.id - b.id);
  assert.equal(tree.insert(ann), true);
  assert.equal(tree.insert({ id: 2, name: "bob" }), true);
  assert.equal(tree.insert({ id: 1, name: "eve" }), false);
  assert.equal(tree.contains(anyone), true);
  assert.equal(tree.get(anyone), ann); // the stored one
  assert.equal(tree.remove(anyone), ann);
  assert.equal(tree.size, 1);
});

// ---- traversals and height -------------------------------------------------

test("traversals of a balanced tree", () => {
  const tree = balanced();
  assertValues(tree.inOrder(), [20, 30, 40, 50, 60, 70, 80]);
  assertValues(tree.preOrder(), [50, 30, 20, 40, 70, 60, 80]);
  assertValues(tree.postOrder(), [20, 40, 30, 60, 80, 70, 50]);
  assertValues(tree.levelOrder(), [50, 30, 70, 20, 40, 60, 80]);
  assert.equal(tree.height(), 3);
});

test("traversals of an uneven tree", () => {
  //        50
  //      30  70
  //    20      80
  //  10
  const tree = makeTree([50, 30, 70, 20, 80, 10]);
  assertValues(tree.levelOrder(), [50, 30, 70, 20, 80, 10]);
  assertValues(tree.preOrder(), [50, 30, 20, 10, 70, 80]);
  assertValues(tree.postOrder(), [10, 20, 30, 80, 70, 50]);
  assert.equal(tree.height(), 4);
});

test("each traversal is an iterator of its own", () => {
  for (const [name, traverse] of traversals(balanced())) {
    const values = collect(traverse());
    const a = traverse();
    const b = traverse();
    assert.equal(a.next().value, values[0], name);
    assert.equal(a.next().value, values[1], name);
    assert.equal(b.next().value, values[0], name);
    assertValues(a, values.slice(2));
  }
});

// ---- recursion -------------------------------------------------------------

test("sorted inserts make a chain", () => {
  const values = numbers(200);
  const tree = makeTree(values);
  assert.equal(tree.height(), 200);
  assertValues(tree.inOrder(), values);
  assertValues(tree.preOrder(), values);
  assertValues(tree.levelOrder(), values);
  assertValues(tree.postOrder(), values.toReversed());
  assert.equal(tree.clone().height(), 200);
});

test("a chain too tall for recursion", () => {
  // Inserting, looking up and removing must loop, not recurse. Making the
  // chain takes a few seconds: each insert walks all of it.
  const n = 20_000;
  const tree = makeTree(numbers(n));
  assert.equal(tree.size, n);
  assert.equal(tree.contains(n - 1), true);
  assert.equal(tree.contains(n), false);
  assert.equal(tree.get(n - 1), n - 1);
  assert.equal(tree.min(), 0);
  assert.equal(tree.max(), n - 1);
  assert.equal(tree.remove(n - 1), n - 1);
  for (let v = 0; v < n - 1; v++) {
    assert.equal(tree.remove(v), v); // always the root
  }
  assertEmpty(tree);
}, 60);

// ---- remove ----------------------------------------------------------------

const removeCases: [string, number[], number, number[]][] = [
  // what, inserted values, value to remove, preOrder afterwards
  ["a leaf", BALANCED, 20, [50, 30, 40, 70, 60, 80]],
  ["a node with only a left child", [50, 30, 70, 20], 30, [50, 20, 70]],
  ["a node with only a right child", [50, 30, 70, 40], 30, [50, 40, 70]],
  ["the root with only a left child", [50, 30, 20, 40], 50, [30, 20, 40]],
  ["the root with only a right child", [50, 70, 60, 80], 50, [70, 60, 80]],
  ["the root with two children", BALANCED, 50, [60, 30, 20, 40, 70, 80]],
  ["a lower node with two children", BALANCED, 30, [50, 40, 20, 70, 60, 80]],
  ["a node whose right child is the successor", [50, 30, 70, 80], 50, [70, 30, 80]],
  ["a node whose successor has a child", [50, 30, 70, 60, 80, 65], 50, [60, 30, 70, 65, 80]],
];
for (const [name, values, target, preOrder] of removeCases) {
  test(`remove ${name}`, () => {
    const tree = makeTree(values);
    assert.equal(tree.remove(target), target);
    assert.equal(tree.contains(target), false);
    assert.equal(tree.size, values.length - 1);
    assertValues(tree.preOrder(), preOrder);
  });
}

test("remove the root until empty", () => {
  const tree = balanced();
  let left = [20, 30, 40, 50, 60, 70, 80];
  while (left.length > 0) {
    const root = collect(tree.preOrder())[0]!;
    assert.equal(tree.remove(root), root);
    left = left.filter((v) => v !== root);
    assertValues(tree.inOrder(), left);
  }
  assertEmpty(tree);
  assert.equal(tree.insert(1), true);
  assertValues(tree.inOrder(), [1]);
});

test("remove a missing value", () => {
  const tree = balanced();
  assert.equal(tree.remove(55), undefined);
  assert.equal(tree.remove(10), undefined);
  assert.equal(tree.size, 7);
  assertValues(tree.preOrder(), [50, 30, 20, 40, 70, 60, 80]);
});

test("random operations match a sorted array", () => {
  const tree = new BST<number>();
  let model: number[] = [];
  const random = randomInts(2024); // fixed seed: every run is the same
  for (let step = 0; step < 6000; step++) {
    const v = random(200);
    const found = model.includes(v);
    const op = random(5);
    if (op < 2) {
      assert.equal(tree.insert(v), !found);
      if (!found) {
        model = [...model, v].sort((a, b) => a - b);
      }
    } else if (op < 4) {
      assert.equal(tree.remove(v), found ? v : undefined);
      model = model.filter((other) => other !== v);
    } else {
      assert.equal(tree.contains(v), found);
    }
    assert.equal(tree.size, model.length);
    assertValues(tree.inOrder(), model);
    if (model.length > 0) {
      assert.equal(tree.min(), model[0]);
      assert.equal(tree.max(), model.at(-1));
    }
  }
});

// ---- clear and memory ------------------------------------------------------

test("clear keeps the tree usable", () => {
  const tree = makeTree([1, 2], descending);
  tree.clear();
  assertEmpty(tree);
  tree.clear(); // clearing an empty tree is fine
  tree.insert(5);
  tree.insert(6);
  assertValues(tree.inOrder(), [6, 5]); // still in its own order
});

test("removed values are let go", () => {
  const tree = new BST<Watched>((a, b) => a.id - b.id);
  const watch = new Watch();
  watch.add((v) => tree.insert(v), BALANCED);
  assert.equal(tree.remove({ id: 20 })?.id, 20); // a leaf
  assert.deepEqual(watch.alive(), [30, 40, 50, 60, 70, 80]);
  assert.equal(tree.remove({ id: 50 })?.id, 50); // a node with two children
  assert.deepEqual(watch.alive(), [30, 40, 60, 70, 80]);
  tree.clear();
  assert.deepEqual(watch.alive(), []);
  assert.equal(tree.size, 0);
});

// ---- clone -----------------------------------------------------------------

test("a clone has the same shape", () => {
  const c = makeTree([50, 30, 70, 20, 80, 10]).clone();
  assert.ok(c instanceof BST);
  assert.equal(c.size, 6);
  assert.equal(c.height(), 4);
  assertValues(c.preOrder(), [50, 30, 20, 10, 70, 80]);
  assertValues(c.inOrder(), [10, 20, 30, 50, 70, 80]);
});

test("a clone is independent", () => {
  const a = balanced();
  const b = a.clone();
  b.insert(65);
  b.remove(50);
  b.remove(20);
  assertValues(a.preOrder(), [50, 30, 20, 40, 70, 60, 80]);
  assert.equal(a.size, 7);
  a.clear();
  assertValues(b.inOrder(), [30, 40, 60, 65, 70, 80]);
});

test("a clone keeps the compare function", () => {
  const b = makeTree([1], descending).clone();
  b.insert(2);
  b.insert(0);
  assertValues(b.inOrder(), [2, 1, 0]);
});

test("a clone is shallow", () => {
  const value = { id: 1 };
  const tree = makeTree([value], (a, b) => a.id - b.id);
  assert.equal(tree.clone().min(), value);
});

test("a clone of an empty tree", () => {
  const a = new BST<number>();
  const b = a.clone();
  assertEmpty(b);
  b.insert(1);
  assertEmpty(a);
});
