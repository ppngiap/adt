# Makefile for every Rust ADT. It only wraps cargo; the crates are listed in
# Cargo.toml's [workspace] members.
#
#   make              build every ADT, tests included
#   make test         build and test every ADT (keeps going past a failing
#                     ADT, like make -k)
#   make clean        remove target/
#   make test-stack   build and test one ADT (also all-<adt>, clean-<adt>)
#   make help         list the ADTs found
#
# Warnings are errors, as -Werror is for C and C++: override with
# `make RUSTFLAGS=` to build with warnings while you work.

CARGO ?= cargo
RUSTFLAGS ?= -D warnings
export RUSTFLAGS
ADTS  := $(patsubst %/,%,$(dir $(wildcard */Cargo.toml)))

.PHONY: all test clean help

all:
	$(CARGO) build --workspace --all-targets

test:
	$(CARGO) test --workspace --no-fail-fast

clean:
	$(CARGO) clean

all-%:
	$(CARGO) build -p $* --all-targets

test-%:
	$(CARGO) test -p $*

clean-%:
	$(CARGO) clean -p $*

help:
	@echo ADTs: $(ADTS)
	@echo Targets: all, test, clean, test-ADT, all-ADT, clean-ADT, help
	@echo Options: CARGO=path-to-cargo  RUSTFLAGS=flags
