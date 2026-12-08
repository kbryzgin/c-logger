CC = gcc
AR = ar

CFLAGS = -Wall -Wextra -Wpedantic -std=c11 -g
CPPFLAGS = -Iinclude

.PHONY: all test clean

all: liblogger.a demo

logger.o: src/logger.c include/logger.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -c src/logger.c -o logger.o

liblogger.a: logger.o
	$(AR) rcs liblogger.a logger.o

demo: examples/main.c liblogger.a
	$(CC) $(CPPFLAGS) $(CFLAGS) -rdynamic examples/main.c -L. -llogger -o demo

test_logger: tests/test_logger.c liblogger.a
	$(CC) $(CPPFLAGS) $(CFLAGS) tests/test_logger.c -L. -llogger -o test_logger

test: test_logger
	./test_logger

clean:
	rm -f logger.o liblogger.a demo test_logger
