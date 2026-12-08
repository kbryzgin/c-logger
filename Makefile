CC = gcc
CFLAGS = -Wall -Wextra -Wpedantic -std=c11 -g
CPPFLAGS = -Iinclude

logger.o: src/logger.c include/logger.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -c src/logger.c -o logger.o

test_logger: tests/test_logger.c logger.o
	$(CC) $(CPPFLAGS) $(CFLAGS) tests/test_logger.c logger.o -o test_logger 

test: test_logger
	./test_logger

demo: examples/main.c logger.o
	$(CC) $(CPPFLAGS) $(CFLAGS) examples/main.c logger.o -o demo

clean:
	rm -f logger.o test_logger

.PHONY: clean test
