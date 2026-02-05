CC=gcc
CFLAGS=-std=c11 -Wall -Wextra -Wpedantic -g -O0

all: hello test_dlist

hello: hello.c
	$(CC) $(CFLAGS) -o $@ $<

test_dlist: main.c dlist.c dlist.h
	$(CC) $(CFLAGS) -o $@ main.c dlist.c

run_hello: hello
	./hello

run_test: test_dlist
	./test_dlist

clean:
	rm -f hello test_dlist *.o

.PHONY: all clean run_hello run_test

