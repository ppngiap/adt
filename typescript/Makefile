# Makefile for every TypeScript ADT. It only wraps node and npm: node runs the
# .ts files as they are and finds the tests by their names, so there is
# nothing to build.
#
#   make              check the types of every ADT, tests included. The first
#                     time this installs the type checker into node_modules/
#   make test         test every ADT (a failing ADT does not stop the others).
#                     Needs only node: this does not check the types
#   make clean        remove node_modules/
#   make test-stack   test one ADT
#   make help         list the ADTs found
#
# To run just the tests with "clone" in their name:
#   make test-stack TESTFLAGS=--test-name-pattern=clone

NODE      ?= node
NPM       ?= npm
TESTFLAGS ?=
ADTS      := $(sort $(patsubst %/src/,%,$(dir $(wildcard */src/*.ts))))

# Node 24.2 and older warn that running .ts files is experimental.
RUN = $(NODE) --disable-warning=ExperimentalWarning --test $(TESTFLAGS)

.PHONY: all test clean help check-node

all: node_modules/typescript/package.json
	$(NODE) node_modules/typescript/bin/tsc

node_modules/typescript/package.json: package.json package-lock.json
	$(NPM) ci

check-node:
	@$(NODE) common/check-node.js

test: check-node
	$(RUN) "*/tests/*.test.ts"

test-%: check-node
	$(RUN) $*/tests/$*.test.ts

clean:
	$(NODE) -e "fs.rmSync('node_modules', { recursive: true, force: true })"

help:
	@echo ADTs: $(ADTS)
	@echo Targets: all, test, clean, test-ADT, help
	@echo Options: NODE=path-to-node  NPM=path-to-npm  TESTFLAGS=flags-for-node
