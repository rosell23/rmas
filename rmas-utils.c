/******************************************************************************
 *                                                                            *
 *                           rmas - a simple assembler                        *
 *                                  rmas-utils.c                              *
 *                                                                            *
 *                                 Some utilities                             *
 *                                                                            *
 *                        Copyright (c) 2026 Mario Rosell                     *
 *                                                                            *
 *                         Under the BSD-3-Clause license                     *
 *                                                                            *
 ******************************************************************************/

#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "rmas-utils.h" /*  <-- implementing */

void die(const char* fmt, ...) {
	va_list ap;
	va_start(ap, fmt);
	fprintf(stderr, "rmas - error: ");
	vfprintf(stderr, fmt, ap);
	fprintf(stderr, "\n");
	va_end(ap);
	exit(1);
}

static void* xmalloc(size_t n) {
	void* lp = calloc(n, 1); /* used calloc() to null out allocated memory */
	if (lp == NULL) {
		die("allocation failure");
		return NULL;
	}

	return lp;
}
