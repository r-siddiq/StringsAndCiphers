CC = gcc
CFLAGS = -Wall -Wextra -Wpedantic -std=c11 -Isrc -include src/log.h
PKG = $(shell pkg-config --cflags --libs criterion)

SRC = $(wildcard src/*.c)
TESTS = $(wildcard tests/*.c)
OBJ = $(SRC:.c=.o)
TEST_BIN = build/tests_runner

all: run

build:
	mkdir -p build

test: build $(OBJ)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(TESTS) $(OBJ) -o $(TEST_BIN) $(PKG)

run: test
	./$(TEST_BIN)

clean:
	rm -rf build src/*.o