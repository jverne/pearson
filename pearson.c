/*
 * Pearson hash: maps a string to an 8-bit value.
 *
 * Usage: pearson <string>
 *
 * Reference: Peter K. Pearson, "Fast Hashing of Variable-Length Text Strings",
 * CACM 33(6), June 1990.
 *
 * The algorithm needs a fixed permutation of 0..255. Rather than paste a magic
 * 256-entry table, we build one deterministically with a seeded Fisher-Yates
 * shuffle, so the result is stable across runs but still a valid permutation.
 */

#include <stdio.h>

static unsigned char T[256];

/* Tiny LCG (Numerical Recipes constants) so the shuffle needs no <stdlib.h> rand. */
static unsigned long lcg_state = 0x9e3779b9UL;

static unsigned long lcg_next(void)
{
	lcg_state = lcg_state * 1664525UL + 1013904223UL;
	return (lcg_state >> 16) & 0xffff;
}

static void build_table(void)
{
	int i;

	for (i = 0; i < 256; i++)
		T[i] = (unsigned char)i;

	for (i = 255; i > 0; i--) {
		int j = (int)(lcg_next() % (unsigned long)(i + 1));
		unsigned char tmp = T[i];
		T[i] = T[j];
		T[j] = tmp;
	}
}

static unsigned char pearson_hash(const char *s)
{
	unsigned char h = 0;

	while (*s)
		h = T[h ^ (unsigned char)*s++];

	return h;
}

int main(int argc, char **argv)
{
	if (argc != 2) {
		fprintf(stderr, "usage: %s <string>\n", argv[0]);
		return 2;
	}

	build_table();
	unsigned char h = pearson_hash(argv[1]);
	printf("String hash: %u [0x%2.2X] [0b%8.8b]\n", h, h, h);
	printf("Example result: %4.4b %4.4b %8.8b %8.8b %8.8b\n",
		0x0, 0x06, 0x0, h, 0x01);
	return 0;
}
