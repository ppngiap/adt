# CLAUDE.md

## Purpose

This directory is for **learning Abstract Data Types (ADTs)**: stack, queue,
list, set, map, priority queue, and so on. Each ADT is implemented in more
than one language (`c/`, `cpp/`, `rust/`) so the same interface can be
compared across languages.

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
  `std::optional` in C++, `Option`/`Result` in Rust. No silent failure, no
  `abort()` in library code.
- **Explicit lifecycle.** Every ADT has a constructor and a destructor
  (`stack_create` / `stack_destroy` in C; RAII in C++ and Rust). Nothing leaks.
- **Consistent naming.** C functions are prefixed with the ADT name
  (`stack_push`, `stack_pop`, `stack_size`). C++ code lives in
  `namespace adt`.

## What each ADT has

1. **Interface** – the header (`.h` / `.hpp`), or for Rust the public API of
   the module. Documented as above.
2. **Stub implementation** – compiles and links, but does no real work. Each
   stub returns a failure/default value (C), throws
   `std::logic_error("not implemented")` (C++), or calls `todo!()` (Rust).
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
└── rust/
    ├── Makefile                  (wraps cargo)
    ├── Cargo.toml                (workspace listing every ADT crate)
    ├── stack/
    │   ├── Cargo.toml
    │   ├── src/lib.rs            (interface + stub)
    │   └── tests/stack_test.rs   (test harness)
    └── bst/ ...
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
- The Rust `Makefile` only wraps cargo: `cargo build`, `cargo test`,
  `cargo clean`, and `cargo test -p <adt>` for `test-<adt>`.

## Continuous integration

`.github/workflows/test.yml` runs on every push and pull request:
`make -C c -k test` and `make -C cpp -k test` on Ubuntu, macOS and Windows
(MSYS2 with MinGW GCC), plus both again with `SANITIZE=1` on Ubuntu, where
LeakSanitizer also catches leaks. Each step runs even if an earlier one
failed. CI calls the language Makefiles, so a new ADT is tested with no
change to the workflow. Stubs fail their tests by design, so a red check on
an unimplemented ADT is expected. When `rust/` gets ADTs, add a step for
`make -C rust test`.

## Adding a new ADT

1. Create the ADT directory in the language folder (`c/bst/`), with
   `include/`, `src/` and `tests/` (for Rust: a new crate, added to the
   workspace's `Cargo.toml`).
2. Write the interface (`include/bst.h`, or the crate's public API) with the
   contract for each operation.
3. Write the stub (`src/bst.c`), which compiles but does nothing.
4. Write the test harness (`tests/test_bst.c`).
5. Write the ADT's `Makefile` and `compile_flags.txt` (copy another ADT's
   and change `ADT :=`).
6. Run `make test-bst` from the language folder: it should build, and the
   tests should fail.
7. The user writes the implementation until the tests pass.
