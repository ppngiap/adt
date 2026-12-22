# Makefile for every Go ADT. It only wraps the go command; each ADT is a
# package in the module that go.mod declares, found by its directory.
#
#   make              build every ADT and vet it, tests included
#   make test         build and test every ADT (a failing ADT does not stop
#                     the others)
#   make clean        drop go's cached test results (build output lives in
#                     go's own cache, not in this directory)
#   make test-stack   build and test one ADT (also all-<adt>, clean-<adt>)
#   make help         list the ADTs found
#
# The time limit stops an implementation that loops forever. To list every
# test as it runs: make test-stack TESTFLAGS=-v

GO        ?= go
TESTFLAGS ?= -timeout 60s
ADTS      := $(sort $(patsubst %/,%,$(dir $(wildcard */*.go))))

.PHONY: all test clean help

all:
	$(GO) build ./...
	$(GO) vet ./...

test:
	$(GO) test $(TESTFLAGS) ./...

clean:
	$(GO) clean -testcache

all-%:
	$(GO) build ./$*/...
	$(GO) vet ./$*/...

test-%:
	$(GO) test $(TESTFLAGS) ./$*/...

clean-%:
	$(GO) clean ./$*/...

help:
	@echo ADTs: $(ADTS)
	@echo Targets: all, test, clean, test-ADT, all-ADT, clean-ADT, help
	@echo Options: GO=path-to-go  TESTFLAGS=flags-for-go-test
