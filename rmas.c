/******************************************************************************
 *                                                                            *
 *                           rmas - a simple assembler                        *
*                                  rmas-gramtree.c                                   *
 *                                                                            *
 *                        Main file for the rmas assembler                    *
 *                                                                            *
 *                        Copyright (c) 2026 Mario Rosell                     *
 *                                                                            *
 *                         Under the BSD-3-Clause license                     *
 *                                                                            *
 ******************************************************************************/

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <getopt.h>

#include "rmas-utils.h"

/* Prototypes */

int main(int argc, char** argv);

/* Main */
int main(int argc, char** argv) {
	if (argc < 2) {
		die("Usage is [| OPTIONS |] <file>");
		return EXIT_FAILURE;
	}

        char c;
	while ((c = getopt(argc, argv, "hv")) != -1) {
                switch (c)
                {
                case 'h':
                        puts("Usage: rmas [| OPTIONS |] <file>");
                        puts("\nOPTIONS:");
                        puts("        * -h: print this help message");
                        puts("        * -v: print version information");
                        return EXIT_SUCCESS;
                        break;
                case 'v':
                        puts(VERSION); /* defined from CPPFLAGS on compilation */
				break;
                default:
                        break;
                }
        }

	return EXIT_SUCCESS;
}
