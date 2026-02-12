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

enum encoding {
	ENC_ELF,
	ENC_COFF,
};

struct afile {
	char* name;
	FILE* fp;
	int lineno;
	bool finished;
};

struct ofile {
	char* name;
	FILE* fp;
	enum encoding enc;
};

typedef struct afile AFile;
typedef struct ofile OFile;

extern AFile* curfile;
extern OFile* curout;

/* Get parsed instructions from parser */
Instr** get_instrlist(int* count);

#endif
