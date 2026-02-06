/******************************************************************************
 *                                                                            *
 *                           rmas - a simple assembler                        *
 *                                   rmas.c                                   *
 *                                                                            *
 *                        Main file for the rmas assembler                    *
 *                                                                            *
 *                        Copyright (c) 2026 Mario Rosell                     *
 *                                                                           *
 *                         Under the BSD-3-Clause license                     *
 *                                                                            *
 ******************************************************************************/

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include "rmas-utils.h"

/* Prototypes */

int main(int argc, char** argv);

/* Main */
int main(int argc, char** argv) {
	if (argc < 2) {
		die("Usage is [| OPTIONS |] <file>");
		return EXIT_FAILURE;
	}

	die("yeah, todo");

	return EXIT_SUCCESS;
}
