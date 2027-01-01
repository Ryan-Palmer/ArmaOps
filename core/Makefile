CFLAGS ?= -std=c99 -Wall -Wextra -pedantic -O2

test: run_tests
	./run_tests cases.txt

run_tests: test.c armaops.c armaops.h
	$(CC) $(CFLAGS) -o $@ test.c armaops.c -lm

clean:
	rm -f run_tests

.PHONY: test clean
