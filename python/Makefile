# Makefile for every Python ADT. It only wraps python; run_tests.py finds the
# ADTs by their directories and works without make too.
#
#   make              check that every file compiles
#   make test         test every ADT (a failing ADT does not stop the others)
#   make clean        remove the __pycache__ directories
#   make test-stack   test one ADT (also all-<adt>, clean-<adt>)
#   make help         list the ADTs found
#
# To list every test as it runs: make test-stack TESTFLAGS=-v

ifeq ($(OS),Windows_NT)
  PYTHON ?= python
else
  PYTHON ?= python3
endif
TESTFLAGS ?=
ADTS      := $(sort $(patsubst %/tests/,%,$(dir $(wildcard */tests/*.py))))

# $(call RMCACHE,dir)
RMCACHE = $(PYTHON) -B -c "import pathlib, shutil; [shutil.rmtree(p) for p in list(pathlib.Path('$1').rglob('__pycache__'))]"

.PHONY: all test clean help

all:
	$(PYTHON) -m compileall -q .

test:
	$(PYTHON) run_tests.py $(TESTFLAGS)

clean:
	$(call RMCACHE,.)

all-%:
	$(PYTHON) -m compileall -q $*

test-%:
	$(PYTHON) run_tests.py $(TESTFLAGS) $*

clean-%:
	$(call RMCACHE,$*)

help:
	@echo ADTs: $(ADTS)
	@echo Targets: all, test, clean, test-ADT, all-ADT, clean-ADT, help
	@echo Options: PYTHON=path-to-python  TESTFLAGS=flags-for-run_tests.py
