# platform.mk - platform differences for every C++ Makefile.
#
# Works with GNU Make on Windows (cmd.exe, MSYS2 or Git Bash), macOS and
# Linux. Recipes must use these variables instead of shell commands, so that
# the same Makefile runs everywhere.

# Executable suffix.
ifeq ($(OS),Windows_NT)
    EXE := .exe
else
    EXE :=
endif

# Which shell runs the recipes. Native Windows make uses cmd.exe, which does
# not expand $PATH; MSYS2, Git Bash, macOS and Linux use a POSIX sh.
ifeq ($(shell echo $$PATH),$$PATH)
    SHELL_TYPE := cmd
else
    SHELL_TYPE := posix
endif

ifeq ($(SHELL_TYPE),cmd)
    FIXPATH = $(subst /,\,$(1))
    MKDIR   = if not exist "$(call FIXPATH,$(1))" mkdir "$(call FIXPATH,$(1))"
    RMDIR   = if exist "$(call FIXPATH,$(1))" rmdir /S /Q "$(call FIXPATH,$(1))"
    RUN     = $(call FIXPATH,$(1))
else
    FIXPATH = $(1)
    MKDIR   = mkdir -p $(1)
    RMDIR   = rm -rf $(1)
    RUN     = ./$(1)
endif

# Compiler: c++ on macOS/Linux, g++ on Windows (the name every MinGW has).
# Override with e.g. `make CXX=clang++`.
ifeq ($(origin CXX),default)
    ifeq ($(OS),Windows_NT)
        CXX := g++
    else
        CXX := c++
    endif
endif

CXXFLAGS += -std=c++17 -Wall -Wextra -Wpedantic -Werror -g

# `make SANITIZE=1` turns on AddressSanitizer and UBSan (not on MinGW).
ifeq ($(SANITIZE),1)
    ifeq ($(OS),Windows_NT)
        $(warning SANITIZE=1 is not supported on Windows; ignored)
    else
        CXXFLAGS += -fsanitize=address,undefined -fno-omit-frame-pointer
        LDFLAGS  += -fsanitize=address,undefined
    endif
endif
