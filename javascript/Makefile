# Makefile for every JavaScript ADT. It only wraps node, which finds the tests
# by their names. There is nothing to build or to install.
#
#   make              check the syntax of every file
#   make test         test every ADT (a failing ADT does not stop the others)
#   make test-stack   test one ADT
#   make help         list the ADTs found
#
# To run just the tests with "clone" in their name:
#   make test-stack TESTFLAGS=--test-name-pattern=clone

NODE      ?= node
TESTFLAGS ?=
FILES     := $(sort $(wildcard */*.js */*/*.js))
ADTS      := $(sort $(patsubst %/src/,%,$(dir $(wildcard */src/*.js))))

RUN = $(NODE) --disable-warning=ExperimentalWarning --test $(TESTFLAGS)

.PHONY: all test clean help check-node $(FILES:%=syntax-%)

all: $(FILES:%=syntax-%)

$(FILES:%=syntax-%): syntax-%:
	$(NODE) --check $*

check-node:
	@$(NODE) common/check-node.js

test: check-node
	$(RUN) "*/tests/*.test.js"

test-%: check-node
	$(RUN) $*/tests/$*.test.js

# Nothing is ever written, so there is nothing to remove.
clean:

help:
	@echo ADTs: $(ADTS)
	@echo Targets: all, test, clean, test-ADT, help
	@echo Options: NODE=path-to-node  TESTFLAGS=flags-for-node
