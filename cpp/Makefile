# Makefile for every C++ ADT. Each subdirectory that has a Makefile is an ADT;
# this file only runs those Makefiles, so adding an ADT needs no edit here.
#
#   make              build every ADT
#   make test         build and test every ADT (add -k to keep going after
#                     a failing ADT)
#   make clean        clean every ADT
#   make test-stack   build and test one ADT (also all-<adt>, clean-<adt>)
#   make help         list the ADTs found

ADTS := $(patsubst %/,%,$(dir $(wildcard */Makefile)))

.PHONY: all test clean help

all:   $(addprefix all-,$(ADTS))
test:  $(addprefix test-,$(ADTS))
clean: $(addprefix clean-,$(ADTS))

all-%:
	$(MAKE) -C $* all

test-%:
	$(MAKE) -C $* test

clean-%:
	$(MAKE) -C $* clean

help:
	@echo ADTs: $(ADTS)
	@echo Targets: all, test, clean, test-ADT, all-ADT, clean-ADT, help
	@echo Options: CXX=compiler  SANITIZE=1
