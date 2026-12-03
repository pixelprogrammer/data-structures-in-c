CC      = gcc
CFLAGS  = -Wall -Wextra -std=c23 -Isrc

LIB_SRCS  = $(filter-out src/main.c src/tests.c src/%.test.c, $(wildcard src/*.c src/*/*.c))

SRCS    = src/main.c $(LIB_SRCS)
OBJS    = $(SRCS:.c=.o)
TARGET  = bin/data-structures

TEST_SRCS   = src/tests.c $(LIB_SRCS)
TEST_TARGET = bin/data-structures-tests

.PHONY: all clean test

all:
	$(MAKE) $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

$(TEST_TARGET): $(TEST_SRCS)
	$(CC) $(CFLAGS) -o $@ $^

test:
	$(MAKE) $(TEST_TARGET)
	./$(TEST_TARGET)

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

clean:
	rm -f $(OBJS) $(TARGET) $(TEST_TARGET)
