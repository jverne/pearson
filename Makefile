# GNU Makefile for the standalone Pearson hash utility.

CC      ?= cc
CFLAGS  ?= -O2 -Wall -Wextra
PROG     = pearson

$(PROG): pearson.c
	$(CC) $(CFLAGS) -o $@ $<

.PHONY: clean check
clean:
	rm -f $(PROG)

check: $(PROG)
	./$(PROG) "hello world"
