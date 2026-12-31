CC ?= gcc
CFLAGS ?= -std=c11 -O2 -Wall -Wextra -Wpedantic
SRC := $(wildcard c_engine/*.c)
TARGET := build/deltarescue

all: $(TARGET)

$(TARGET): $(SRC)
	mkdir -p build
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

run: all
	./$(TARGET) demo

test: all
	./$(TARGET) test

clean:
	rm -rf build

.PHONY: all run test clean
