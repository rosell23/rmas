/******************************************************************************
 *                                                                            *
 *                           rmas - a simple assembler                        *
 *                                  rmas-state.h                              *
 *                                                                            *
 *                                     State                                  *
 *                                                                            *
 *                        Copyright (c) 2026 Mario Rosell                     *
 *                                                                            *
 *                         Under the BSD-3-Clause license                     *
 *                                                                            *
 ******************************************************************************/

#ifndef RMAS_STATE_H
#define RMAS_STATE_H

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "rmas-ir.h"

struct afile {
	char* name;
	FILE* fp;
	int lineno;
	bool finished;
};

typedef struct afile AFile;
extern AFile* curfile;

/* Function to get parsed instructions from parser */
Instr** get_instruction_list(int* count);

#endif
