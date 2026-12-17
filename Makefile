# Makefile for purec_3d_astar
# Builds a single shared library (libastar.so) with only FindPathSimple/FreePath exported.

CC      := gcc
CFLAGS  := -O2 -fPIC -Wall -Wextra -I include -I src/core -I src/astar
LDFLAGS := -shared -lm -Wl,--version-script=src/astar/astar.map

SRC_CORE  := $(wildcard src/core/*.c)
SRC_ASTAR := $(wildcard src/astar/*.c)
SRC_ALL   := $(SRC_CORE) $(SRC_ASTAR)
OBJ_ALL   := $(SRC_ALL:.c=.o)

LIB_DIR  := bin
LIB      := $(LIB_DIR)/libastar.so

.PHONY: all clean test

all: $(LIB)

$(LIB_DIR):
	mkdir -p $(LIB_DIR)

$(LIB): $(OBJ_ALL) | $(LIB_DIR)
	$(CC) $(LDFLAGS) -o $@ $(OBJ_ALL)

src/core/%.o: src/core/%.c
	$(CC) $(CFLAGS) -c -o $@ $<

src/astar/%.o: src/astar/%.c
	$(CC) $(CFLAGS) -c -o $@ $<

clean:
	rm -f $(OBJ_ALL) $(LIB)

test: $(LIB)
	$(CC) -O2 -o /tmp/test_lib tests/test_lib.c -L$(LIB_DIR) -lastar -lm -I include -I src/core -I src/astar -Wl,-rpath,$(abspath $(LIB_DIR))
	LD_LIBRARY_PATH=$(abspath $(LIB_DIR)) /tmp/test_lib
