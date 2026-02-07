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

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

struct afile {
	char* name;
	FILE* fp;
	int lineno;
	bool finished;
};

typedef struct afile AFile;
AFile* curfile = (AFile*)NULL;
