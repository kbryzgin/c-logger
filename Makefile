CC = gcc
CFLAGS = -Wall -Wextra -Wpedantic -std=c11 -g
CPPFLAGS = -Iinclude

logger.o: src/logger.c include/logger.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -c src/logger.c -o logger.o

clean:
	rm -f logger.o

.PHONY: clean
