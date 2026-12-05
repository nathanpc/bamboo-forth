# Environment
PLATFORM := $(shell uname -s)

# Paths
BUILDDIR := build
SOURCES  := forth/forth.c forth/builtins.c forth/dict.c forth/stack.c \
			utils/strutils.c
OBJECTS  := $(patsubst %.c, $(BUILDDIR)/%.o, $(SOURCES))
TARGETS  := $(OBJECTS) $(BUILDDIR)/bamboo

# Tools
CC    = gcc
GDB   = gdb --args
RM    = rm -f
MKDIR = mkdir -p
TOUCH = touch

# Handle OS X-specific tools.
ifeq ($(PLATFORM), Darwin)
	CC  = clang
	GDB = lldb
endif

# Flags
CFLAGS  = -Wall -Wno-psabi --std=gnu89

.PHONY: all compile run debug memcheck compiledb clean

all: compile

$(BUILDDIR)/stamp:
	$(MKDIR) $(@D) $(@D)/forth $(@D)/repl $(@D)/utils
	$(TOUCH) $@

$(BUILDDIR)/%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILDDIR)/bamboo: $(OBJECTS) $(BUILDDIR)/repl/repl.o
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

compile: $(BUILDDIR)/stamp $(TARGETS)

run: $(BUILDDIR)/bamboo
	$^

debug: CFLAGS += -g3 -D_DEBUG
debug: compile

memcheck: CFLAGS += -g3 -D_DEBUG -DMEMCHECK
memcheck: compile

compiledb: clean
	compiledb -n make compile

clean:
	$(RM) -r $(BUILDDIR)
