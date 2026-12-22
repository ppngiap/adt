# CLAUDE.md

## Purpose

This directory is for **learning Abstract Data Types (ADTs)**: stack, queue,
list, set, map, priority queue, and so on. Each ADT is implemented in more than
one language (`c/`, `cpp/`, `rust/`, `go/`, `python/`, `typescript/`,
`javascript/`) so the same interface can be compared across languages.

Because this is a learning repo, the user writes the implementations. Unless
asked otherwise, Claude creates the **interface, the stub, and the tests**, and
leaves the stub bodies for the user to fill in.

## Software engineering principles

Every ADT follows these rules:

- **Information hiding.** Callers see only the interface, never the
  representation. Internal fields, helper functions and invariants stay in the
  implementation file.
  - C: opaque pointer. The header declares `typedef struct Stack Stack;`; the
    `struct` is defined only in the `.c` file. Helpers are `static`.
  - C++: data members are `private`. Use the pimpl idiom
    (`std::unique_ptr<Impl>`) when the representation should not show in the
    header at all.
  - Rust: struct fields are private (no `pub` on fields); only the methods
    that make up the interface are `pub`.
  - Go: struct fields and helpers are unexported (lowercase); only the
    interface is exported.
  - Python: attributes, helpers and the node class start with an underscore
    (a convention, not enforced); `__all__` lists the interface.
  - TypeScript, JavaScript: fields and helper methods are `#private`, which the
    language enforces (TypeScript's `private` is gone at run time); only the
    interface is exported.
- **Loose coupling.** An ADT depends on no other ADT's internals. Tests use
  only the public interface, so the representation can change (array to
  linked list, say) without changing a test. No global or static mutable state.
- **High cohesion.** One ADT per header/source/test triple. Each function does
  one thing.
- **Design by contract.** Each operation in the interface documents its
  preconditions, postconditions, complexity (Big-O), and who owns any memory
  passed in or returned.
- **Explicit errors.** Operations that can fail (pop on empty, allocation
  failure) report it: a status/`bool` return in C, an exception or
  `std::optional` in C++, `Option`/`Result` in Rust, `(value, ok)` or an
  `error` in Go, a built-in exception in Python, a `RangeError` in TypeScript
  and JavaScript. No silent failure, no `abort()` in library code.
- **Explicit lifecycle.** Every ADT has a constructor and a destructor
  (`stack_create` / `stack_destroy` in C; RAII in C++ and Rust). Nothing leaks.
  In Go, Python, TypeScript and JavaScript a constructor creates and the
  language frees, so the rule becomes: keep no reference to a value that was
  removed.
- **Consistent naming.** C functions are prefixed with the ADT name
  (`stack_push`, `stack_pop`, `stack_size`). C++ code lives in
  `namespace adt`.

## What each ADT has

1. **Interface** – the header (`.h` / `.hpp`), or for the other languages the
   public API of the crate, package or module. Documented as above.
2. **Stub implementation** – compiles and links, but does no real work. Each
   stub returns a failure/default value (C), throws
   `std::logic_error("not implemented")` (C++), calls `todo!()` (Rust), calls
   `panic(notImplemented)` (Go), raises `NotImplementedError`
   (Python), or throws `new Error("not implemented")` (TypeScript, JavaScript).
   Unused parameters are silenced (`(void)param;` in C) so the stub builds
   with warnings as errors. The tests must **build and then fail** against a
   stub, never fail to build.
3. **Test harness** – tests for every operation, including edge cases (empty,
   one element, many elements, error paths, destroy after use). Tests depend
   only on the interface.

## Directory layout

Each ADT has **its own directory** inside each language folder (`stack/`,
`queue/`, `bst/`, `hashmap/`, ...), named in lowercase. Each ADT directory is
self-contained and can be built and tested on its own. Inside it, interface,
implementation and tests live in separate directories:

```
adt/
├── .github/workflows/test.yml    (CI: runs the tests on every push and PR)
├── c/
│   ├── Makefile                  (runs every ADT's Makefile)
│   ├── common/
│   │   ├── test_harness.h        (shared minimal test macros)
│   │   ├── platform.mk           (OS, shell, compiler and flags)
│   │   └── adt.mk                (build rules every ADT includes)
│   ├── stack/
│   │   ├── Makefile              (sets ADT := stack, includes adt.mk)
│   │   ├── compile_flags.txt     (include paths for clangd/editors)
│   │   ├── include/stack.h       (interface)
│   │   ├── src/stack.c           (implementation / stub)
│   │   ├── tests/test_stack.c    (test harness)
│   │   └── build/                (generated, never committed)
│   └── bst/
│       ├── Makefile
│       ├── include/bst.h
│       ├── src/bst.c
│       ├── tests/test_bst.c
│       └── build/
├── cpp/
│   ├── Makefile                  (runs every ADT's Makefile)
│   ├── common/
│   │   ├── test_harness.hpp      (shared minimal test macros)
│   │   ├── platform.mk           (OS, shell, compiler and flags)
│   │   └── adt.mk                (build rules every ADT includes)
│   ├── stack/
│   │   ├── Makefile
│   │   ├── compile_flags.txt
│   │   ├── include/stack.hpp
│   │   ├── src/stack.cpp
│   │   ├── tests/test_stack.cpp
│   │   └── build/
│   └── bst/ ...
├── rust/
│   ├── Makefile                  (wraps cargo)
│   ├── Cargo.toml                (workspace listing every ADT crate)
│   ├── stack/
│   │   ├── Cargo.toml
│   │   ├── src/lib.rs            (interface + stub)
│   │   └── tests/stack_test.rs   (test harness)
│   ├── bst/ ...
│   └── target/                   (generated by cargo, never committed)
├── go/
│   ├── Makefile                  (wraps the go command)
│   ├── go.mod                    (one module for every ADT)
│   ├── common/check/check.go     (shared test assertions)
│   ├── stack/
│   │   ├── stack.go              (interface + stub)
│   │   └── tests/stack_test.go   (test harness)
│   └── bst/ ...
├── python/
│   ├── Makefile                  (wraps run_tests.py)
│   ├── run_tests.py              (runs each ADT's tests in its own process)
│   ├── pyproject.toml            (import paths for editors and pytest)
│   ├── common/adt_testing.py     (shared test helpers)
│   ├── stack/
│   │   ├── src/adt/stack.py      (interface + stub)
│   │   └── tests/test_stack.py   (test harness)
│   └── bst/ ...
├── typescript/
│   ├── Makefile                  (wraps node and npm)
│   ├── package.json              (npm test; the type checker's version)
│   ├── package-lock.json
│   ├── tsconfig.json             (settings for checking types)
│   ├── common/testing.ts         (shared test helpers)
│   ├── common/check-node.js      (says so if node is too old)
│   ├── stack/
│   │   ├── src/stack.ts          (interface + stub)
│   │   └── tests/stack.test.ts   (test harness)
│   ├── bst/ ...
│   └── node_modules/             (generated by npm, never committed)
└── javascript/ ...               (the same, without types)
```

- An ADT directory never includes or links files from another ADT's
  directory. The only shared code is in `common/`: the test harness and the
  build rules.
- If one ADT is built on another (a queue on a list, say), it uses only that
  ADT's public header, and its Makefile says so explicitly. Avoid this unless
  the lesson is about it.

Rust has no headers: each ADT is its own library crate in a cargo workspace.
The interface is the crate's `pub` items (a `trait` where several
implementations share one interface), the stub is their `todo!()` bodies, and
the tests sit in `tests/` as integration tests, so they can reach only the
public API.

Go has no headers either: each ADT is a package in one module. The interface
is its exported names and the stub is their bodies. Go projects usually keep
`stack_test.go` next to `stack.go`; here it sits in `tests/`, as in the other
languages, which also makes it a separate package that can reach only the
exported API.

In Python each ADT is a module of the package `adt` (`from adt.stack import
Stack`), as in C++'s `namespace adt`. The package has no `__init__.py`, so
every ADT directory can hold its own part of it in `src/adt/`. The prefix is
needed: a top-level module named `queue` would hide the standard library's.

In TypeScript and JavaScript each ADT is a module, imported by its relative
path, extension included. `javascript/` is laid out like `typescript/`, with
`.js` files, a `jsconfig.json` and no `package-lock.json`.

### Test harness

- No third-party test framework in C or C++: `common/test_harness.h` gives a
  few macros (`TEST(name)`, `ASSERT_TRUE`, `ASSERT_FALSE`, `ASSERT_EQ_INT`,
  `ASSERT_EQ_PTR`, `ASSERT_NULL`, `ASSERT_NOT_NULL`, `RUN_TEST`,
  `TEST_SUMMARY`). A failed assertion returns from that test, so the other
  tests still run. It counts
  passes and failures, prints a summary, and makes the test executable exit
  non-zero if any test failed.
- C++ has its own `common/test_harness.hpp` with `TEST(name)`, `ASSERT_TRUE`,
  `ASSERT_FALSE`, `ASSERT_EQ(expected, actual)` (any types with `==`; prints
  values, vectors and optionals; compares integers of mixed signedness
  without a warning), `ASSERT_THROWS(expr, type)`, `RUN_TEST` and
  `TEST_SUMMARY`. An exception that escapes a test (such as the stub's
  `std::logic_error`) fails that test only.
- One test executable per ADT (`stack/build/test_stack`).
- Rust uses the built-in `#[test]` and `cargo test`.
- Go uses the standard `testing` package and `go test`, with the assertions in
  `go/common/check`: `Equal`, `Values` (slices), `True`, `ErrorIs`, and
  `Got(s.Pop()).Is(t, 42)` / `.IsNone(t)` for `(value, ok)` results. Every
  test (and every `t.Run` body) starts with `defer check.Recover(t)`: a panic
  that escapes a Go test ends the whole test program, so without it one stub
  would hide all the other results.
- Python uses the standard `unittest`, run by `python/run_tests.py`. Test
  classes extend `AdtTestCase` from `common/adt_testing.py`, which reports only
  the first difference between long lists (unittest's own diff of them takes
  minutes) and adds `assert_released` / `assert_alive` for weak references.
- TypeScript and JavaScript use Node's own `node:test` and
  `node:assert/strict`, with `common/testing`: its `test(name, body)` also stops
  a loop that never ends (node:test cannot) and fails just that test. It adds
  `assertValues` (any iterable; the first difference only for long ones),
  `assertRangeError` (running out of stack does not count), `assertHidden`,
  `randomInts(seed)` and `Watch`, which tells which values are still in memory.
  Test bodies must not be `async`.

### C++ conventions

Every C++ ADT follows the same pattern (see `cpp/stack/` for the simplest):

- **Templates, defined in the `.cpp`.** The header declares a class
  template (`adt::Stack<T>`); `src/<adt>.cpp` defines its members and ends
  with explicit instantiations (`template class Stack<int>;`) for the types
  the tests use. Another element type needs one more such line.
- **Pimpl.** The only data member is `std::unique_ptr<Impl> impl_`; `Impl`
  is defined in the `.cpp`. The stub defines an empty `Impl` that the
  constructor creates, so construction and destruction work in the stub.
- **Rule of five.** Deep copy constructor and copy assignment (strong
  guarantee, self-assignment safe; copy-and-swap suggested); move
  constructor and move assignment are `noexcept` and `= default` in the
  `.cpp`, already done in the stub. A moved-from object may only be
  destroyed or assigned to.
- **Errors are exceptions.** `std::out_of_range` for an empty container or
  a bad index, `std::invalid_argument` for a bad argument,
  `std::bad_alloc` from allocation. Lookups that may miss return `bool`,
  `std::optional` or a pointer (`nullptr`). Every throwing operation leaves
  the object unchanged.
- **Interface style.** Insert operations take `T value` by value (callers
  move in); traversals take `const std::function<void(const T &)> &`.
  Ordered ADTs take a `Compare` template parameter (`std::less<T>` by
  default); `adt::IntOrder` / `adt::IntHash` (a `std::function`) are also
  instantiated, so tests can use a comparator or hash with state and check
  that copies keep it.
- **Stubs throw `std::logic_error("not implemented")`** from every
  operation. Don't mark a stubbed function `noexcept`: the throw would call
  `std::terminate` and stop the whole test run. Document "never throws" in
  the contract comment instead.
- Each stub's comment suggests a representation and says which standard
  containers not to wrap (for example `std::stack` for the stack).

### Rust conventions

Every Rust ADT follows the same pattern (see `rust/stack/` for the simplest):

- **One crate per ADT**, named after it (`stack`), listed in the
  workspace's `members`. Its `Cargo.toml` takes version, edition (2024)
  and lints from the workspace (`version.workspace = true`, `[lints]
  workspace = true`). The workspace warns on `missing_docs`, so every
  `pub` item documents its contract in `///` comments, and the crate's
  `//!` comment describes the ADT, the suggested representation, errors
  and ownership.
- **Generic over `T`.** Ordered ADTs need `T: Ord`; another order comes
  from wrapping the values (`std::cmp::Reverse`, or a newtype with its own
  `impl Ord`), not from a comparator parameter. The hash table takes a
  `BuildHasher` type parameter (`S = RandomState`), so tests can pass a
  hasher that forces collisions. Lookups take `&Q where T: Borrow<Q>`, like
  the standard collections.
- **Stub:** the struct has a single private placeholder field,
  `_todo: PhantomData<T>`, that the student replaces, and every body is
  `todo!()` (after `let _ = param;`). `Default` (calling `new`) is already
  written. The stub has **no `impl Drop`**: a `todo!()` there would panic
  while unwinding and abort the test run. The crate docs tell the student
  when they need one (a `Box` chain must drop its nodes in a loop).
- **Errors are values, never panics:** `Option` for a missing value or
  position, `Result<_, T>` handing the argument back when an operation
  can't take it (`insert` past the end), or a small error type
  (`heap::KindMismatch`).
- **Clone** is a deep copy (`impl<T: Clone> Clone`). Moves need no code.
- **Iteration:** the lists return an iterator type (`pub struct Iter<'a,
  T>` with private fields; the dlist's is double-ended); trees and the
  hash table take a visit closure (`impl FnMut(&T)`).
- **Tests** count drops with a `Tracked` type (each value dropped exactly
  once), use a fixed-seed `Rng` for random model checks against a
  standard collection, and check that long lists drop without overflowing
  the stack. (A stack overflow aborts the whole test binary, not just one
  test.)
- Each crate's docs suggest a representation and say which standard
  collections not to wrap (for example `VecDeque` for the queue).

### Go conventions

Every Go ADT follows the same pattern (see `go/stack/` for the simplest):

- **One package per ADT** in the module `github.com/ppngiap/adt/go`, needing
  Go 1.24 (`weak`, `maphash.Comparable`, range-over-func iterators) and no
  dependencies. The type's name does not repeat the package's: `stack.Stack`,
  `queue.Queue`, `slist.List`, `dlist.List`, `bst.Tree`, `hashtable.Table`,
  `pqueue.Queue`, `heap.Heap`.
- **Generic structs with unexported fields**, made by `New`, which returns a
  pointer. The zero value is not ready for use. The package comment covers
  the representation, errors, memory and use; each exported name documents
  its contract.
- **Order and hashing:** `New` takes `cmp.Ordered` (or `comparable`) types;
  `NewFunc` takes a compare function like `slices.SortFunc`'s, or a hash
  function (the tests pass one that makes keys collide). `New` and `Sort` are
  already written, on top of `NewFunc` and `SortFunc`. Constructors that take
  `items ...T` must copy them: `New(s...)` passes the caller's own slice.
- **Errors are values, never panics:** `(value, ok)` where there is a value to
  return, otherwise an `error` that is an exported variable
  (`slist.ErrOutOfRange`, `heap.ErrKindMismatch`).
- **Iteration** returns `iter.Seq` (or `iter.Seq2`), for `range`. It must stop
  when `yield` returns false; the tests break out at every point.
- **Clone** gives an independent container; the values are copied by
  assignment. It must share no array or node with the original.
- **Memory:** removed values must not stay referenced from unused slots or
  stale pointers. Tests watch this with weak pointers (`check.Track`,
  `check.Released`, then `runtime.KeepAlive` on the container).
- **Stubs** call `panic(notImplemented)`, a constant in each package that the
  student deletes with the last stub.
- Each package comment suggests a representation and says which standard
  packages not to use (for example `container/list` for the lists).

### Python conventions

Every Python ADT follows the same pattern (see `python/stack/` for the
simplest):

- **One module per ADT**, standard library only, needing Python 3.12 (`class
  Stack[T]:`). Classes: `Stack`, `Queue`, `SList`, `DList`, `BST`,
  `HashTable`, `PQueue`, `Heap` (with the enum `Kind` and the function
  `heap_sort`). Signatures have type hints. The module docstring covers the
  representation, errors and memory; each method's covers its contract.
- **Special methods** where Python has syntax for the operation: `len(s)`,
  `for v in lst`, `reversed(lst)`, `v in tree`, `key in table`. Everything else
  has the same name as in the other languages (`push_back`, `get`, `put`).
- **Errors are built-in exceptions:** `IndexError` for an empty container or a
  bad index (negative ones too), `KeyError` for a value or key that is not
  there, `ValueError` for a heap that can't be merged. Nothing changes then.
  `None` is a value like any other, never a sign of a missing one; the one
  exception is `find`, which returns `None` for no match.
- **Order** is `<`, or the `<` of `key(value)` with the keyword argument `key`,
  as in `sorted`. Only `<` may be used: the tests pass keys that have nothing
  else (`LessCounter`), which also count comparisons to tell O(n) heapify from
  n pushes. The hash table uses `hash()` and `==`; tests use keys with a
  chosen `__hash__` to force collisions.
- **Iterators** are independent: loops over one container can be nested, so
  write them as generators.
- **Copy** is `copy()`, shallow like `list.copy()`: own nodes, same values.
- **Recursion** stops at about 1000 calls. Lists must not recurse along their
  nodes, nor may the BST's insert, lookups and remove; its traversals,
  `height` and `copy` may.
- Each module docstring suggests a representation and says which standard
  modules not to use (for example `collections.deque` for the queue).

### TypeScript and JavaScript conventions

The two are the same ADTs with the same tests: change both together. Every one
follows the same pattern (see `typescript/stack/` for the simplest):

- **One module per ADT**, with no dependencies at run time. Node runs the `.ts`
  files as they are (24 or later, or 22.18), so only syntax it can ignore is
  allowed: no `enum`, `namespace` or parameter properties. JavaScript needs
  Node 22 and gives its types in JSDoc comments, which editors check.
- **Classes:** `Stack`, `Queue`, `SList`, `DList`, `BST`, `HashTable`, `PQueue`,
  `Heap` (with the type `Kind`, `"min"` or `"max"`, and the function
  `heapSort`). Names are those of the other languages in camelCase; `size`,
  `kind` and `bucketCount` are getters.
- **Hidden means `#private`.** A test checks that an instance has no property a
  caller can see (`assertHidden`), so `_items` and TypeScript's `private` fail.
- **Errors:** a `RangeError` for an empty container or a bad argument; an index
  must be an integer in range (not -1, 1.5 or NaN). A lookup that finds nothing
  is no error: `get` and `remove` by value or key return `undefined`, and
  `find` returns -1. `undefined` and `null` are values like any other.
- **Same value:** `find` and the hash table's default compare like
  `Array.includes` and `Map`: `===`, but `NaN` is the same as `NaN`.
- **Order** comes from a compare function like `Array.sort`'s, by default the
  order of `<` (never of strings). Only its sign counts; the tests pass ones
  that return more than -1, 0 and 1.
- **Hashing:** `new HashTable({ hash, equals })`. `defaultHash` and
  `defaultEquals`, for primitive keys, are already written. A hash may be
  negative or larger than 32 bits.
- **Iterators** are generators: `[Symbol.iterator]()` on the lists and the hash
  table (entries, like a `Map`), `reversed()`, and the BST's traversals.
- **Clone** is `clone()`, shallow: own nodes, same values.
- **Recursion** runs out of stack at some 10,000 calls: the same rule as in
  Python for what must loop.
- **Stubs** have no fields. Where the constructor takes no arguments the stub
  has none: the student adds one only if the fields need it.
- Each module's comment suggests a representation and says what not to use (for
  example an array's `shift()` for the queue).

## Makefiles

Every Makefile must work on **Windows, macOS and Linux** with GNU Make (on
Windows: MSYS2/MinGW or `make` from a package manager).

- **ADT Makefile** (`c/stack/Makefile`): two lines, `ADT := stack` and
  `include ../common/adt.mk`. Targets: `all` (default), `test` (builds and
  runs the test harness), `clean`, `help`.
- **Shared rules** (`c/common/adt.mk`): compiles `src/*.c` and
  `tests/test_<adt>.c` into `build/test_<adt>`, with header dependencies
  (`-MMD -MP`). Change build rules here, not in an ADT's Makefile.
  `cpp/common/adt.mk` and `cpp/common/platform.mk` are the C++ versions
  (`src/*.cpp`, `CXX`, `CXXFLAGS`); keep the two languages' files in step.
- **Language Makefile** (`c/Makefile`): runs each ADT's Makefile with
  `$(MAKE) -C <adt> <target>`. Targets: `all`, `test` (every ADT; add `-k`
  to keep going past a failing ADT), `clean`, `help`, and `test-<adt>`,
  `all-<adt>`, `clean-<adt>` for one ADT (e.g. `make test-bst`). It finds the
  ADTs by looking for subdirectories that hold a `Makefile`
  (`$(dir $(wildcard */Makefile))`), so adding an ADT needs no edit here.
- **Platform differences** live only in `c/common/platform.mk`:
  - `EXE` is `.exe` when `$(OS)` is `Windows_NT`.
  - The recipe shell is detected separately, because Windows make may run
    recipes in `cmd.exe` (native make) or in `sh` (MSYS2, Git Bash):
    `ifeq ($(shell echo $$PATH),$$PATH)` is true only under `cmd.exe`.
  - `$(call MKDIR,dir)`, `$(call RMDIR,dir)`, `$(call RUN,program)` and
    `$(call FIXPATH,path)` expand to the right commands for that shell.
- No shell-specific commands in recipes (no `rm`, `mkdir -p`, `for` loops,
  `&&` chains); go through those variables, or let make do the looping.
- Compilers default to `cc` / `c++` (`gcc` / `g++` on Windows, where MinGW
  has no `cc`) and can be overridden (`make CC=clang`).
- Flags:
  - C: `-std=c11 -Wall -Wextra -Wpedantic -Werror -g -Iinclude -I../common`
  - C++: `-std=c++17 -Wall -Wextra -Wpedantic -Werror -g -Iinclude -I../common`
  - Optional `make SANITIZE=1` adds `-fsanitize=address,undefined` on macOS
    and Linux only (MinGW does not support it).
- Build output goes to the ADT's own `build/`. Object files and executables
  never go into `include/`, `src/` or `tests/`.
- The Rust `Makefile` only wraps cargo: `cargo build`, `cargo test
  --workspace --no-fail-fast`, `cargo clean`, and `cargo test -p <adt>` for
  `test-<adt>`. It sets `RUSTFLAGS=-D warnings` (override with
  `make RUSTFLAGS=`), the Rust counterpart of `-Werror`. It finds the ADTs
  for `help` from `*/Cargo.toml`, but cargo itself builds the workspace's
  `members`, so a new crate must be added there.
- The Go `Makefile` only wraps go: `all` is `go build` and `go vet`, `test` is
  `go test -timeout 60s ./...` (`TESTFLAGS=-v` lists every test), and
  `test-<adt>` runs `./<adt>/...`. Go finds the packages by directory, so a
  new ADT needs no edit anywhere. Format with `gofmt`.
- The Python `Makefile` only wraps `run_tests.py`, which works without make
  (`python run_tests.py stack -v`, `-k TEXT` for some tests). It runs each ADT
  in a process of its own that can import only that ADT, and stops it after 60
  seconds, showing where it hangs. `all` checks that every file compiles. The
  interpreter is `python3` (`python` on Windows); override with `PYTHON=`.

- The TypeScript and JavaScript `Makefile`s only wrap node: `test` is `node
  --test` on every `*/tests/*.test.ts` (or `.js`), and `npm test` does the same
  without make. `TESTFLAGS=--test-name-pattern=TEXT` runs just some tests. The
  tests need no install and do not check types.
- In `typescript/`, `make` checks the types (`tsc`, which writes no files). The
  compiler is the only thing installed: `npm ci` puts it in `node_modules/`, in
  the version `package-lock.json` names. In `javascript/`, `make` only checks
  the syntax. Neither needs an edit for a new ADT.

## Continuous integration

`.github/workflows/test.yml` runs on every push and pull request: `make -C c -k
test`, `make -C cpp -k test`, `make -C rust test`, `make -C go test`, `make -C
python test`, `make -C typescript all`, `make -C typescript test` and `make -C
javascript test` on Ubuntu, macOS and Windows (MSYS2 with MinGW GCC for C and
C++; on Windows the other languages run `cargo test`, `go test`, `python
run_tests.py` and `npm test` from PowerShell, because those are not on the
MSYS2 shell's PATH), plus C and C++ again with `SANITIZE=1` on Ubuntu, where
LeakSanitizer also catches leaks. Each step runs even if an earlier one failed.
CI calls the language Makefiles (and cargo, go, run_tests.py and npm cover
everything in their folder), so a new ADT is tested with no change to the
workflow. Stubs fail their tests by design, so a red check on an unimplemented
ADT is expected.

## Adding a new ADT

1. Create the ADT directory in the language folder (`c/bst/`), with
   `include/`, `src/` and `tests/` (for Rust: a new crate, added to the
   workspace's `Cargo.toml`; for Go: `go/bst/bst.go` and `go/bst/tests/`; for
   Python: `python/bst/src/adt/` and `python/bst/tests/`; for TypeScript and
   JavaScript: `src/bst.ts` and `tests/bst.test.ts`, or `.js`).
2. Write the interface (`include/bst.h`, or the crate's, package's or module's
   public API) with the contract for each operation.
3. Write the stub (`src/bst.c`), which compiles but does nothing.
4. Write the test harness (`tests/test_bst.c`).
5. Write the ADT's `Makefile` and `compile_flags.txt` (copy another ADT's
   and change `ADT :=`). The other languages need neither;
   for Python add the new `src` to the two lists in `pyproject.toml`.
6. Run `make test-bst` from the language folder: it should build, and the
   tests should fail.
7. The user writes the implementation until the tests pass.
