/* SPDX-License-Identifier: ISC
 * SPDX-FileCopyrightText: 2026 kurth4cker <kurth4cker@disroot.org>
 */

#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef __STDC__
	#ifndef __STDC_VERSION__
		typedef int bool;
		#define true 1
		#define false 0
	#endif /* __STDC_VERSION__ */
#endif /* __STDC__ */

#define USAGE "usage: guessing-game random_seed"

static void
x_fgets(char *s, int s_size, FILE *f)
{
	/* Just get the string */
	char const *result;
	errno = 0;
	result = fgets(s, s_size, f);
	if (!result) {
		if (errno) {
			fprintf(stderr, "error: cannot read user input: %s\n", strerror(errno));
		}
		else {
			fprintf(stderr, "error: stdin closed\n");
		}
		exit(1);
	}
}

static bool
uint_scan_from_cstr(unsigned int *num, const char *input)
{
	unsigned int num_temp = 0;
	const char *ch;
	for (ch = input; *ch != '\0'; ch++) {
		if (isspace(*ch)) {
			break;
		}
		if (*ch < '0' || *ch > '9') {
			return false;
		}
		num_temp *= 10;
		num_temp += *ch - '0';
	}
	*num = num_temp;
	return true;
}

static unsigned int
uint_restrict(unsigned int num, unsigned int min, unsigned int max)
{
	num %= max - min;
	num += min;
	return num;
}

int
main(int argc, char const *const *argv)
{
	unsigned int secret_number;

	if (argc < 2) {
		fprintf(stderr, USAGE "\n");
		exit(EXIT_FAILURE);
	}

	{
		unsigned int seed;
		if (!uint_scan_from_cstr(&seed, argv[1])) {
			fprintf(stderr, "error: cannot parse seed '%s'\n", argv[1]);
			fprintf(stderr, USAGE "\n");
			exit(EXIT_FAILURE);
		}
		srand(seed);
	}

	printf("Guess the number!\n");

	secret_number = uint_restrict(rand(), 0, 100);
	for (;;) {
		unsigned int guess;

		printf("Please input your guess: ");
		fflush(stdout);

		{
			char guess_bytes[16] = { 0 };
			size_t guess_bytes_size = sizeof(guess_bytes);
			x_fgets(guess_bytes, guess_bytes_size, stdin);

			if (!uint_scan_from_cstr(&guess, guess_bytes)) {
				printf("Invalid number '%s': try again\n", guess_bytes);
				continue;
			}
		}


		printf("You guessed: %u\n", guess);

		if (guess < secret_number) {
			printf("Too small!\n");
		}
		else if (guess > secret_number) {
			printf("Too big!\n");
		}
		else {
			printf("You win!\n");
			break;
		}
	}
	return 0;
}
