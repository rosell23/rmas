/******************************************************************************
 *                                                                            *
 *                           rmas - a simple assembler                        *
 *                                    rmas-ir.c                               *
 *                                                                            *
 *                                    IR code                                 *
 *                                                                            *
 *                        Copyright (c) 2026 Mario Rosell                     *
 *                                                                            *
 *                         Under the BSD-3-Clause license                     *
 *                                                                            *
 ******************************************************************************/

#include <stdlib.h>
#include <string.h>

#include "rmas-ir.h"
#include "rmas-utils.h"

/*** Initializator functions ***/

/*
 * good thing this is c99 and we've got designated initializers,
 * else this would be, pretty unsufferable
*/

Op op_imm(int v) { return (Op){ .kind = OPK_IMM, .v.ival = v }; }
Op op_reg(char* r) { return (Op){ .kind = OPK_REG, .v.regval = r }; }
Op op_ptr(void* p) { return (Op){ .kind = OPK_PTR, .v.pval = p }; }

Instr*
instr_new(const char* name, Op ops[4]) {
    Instr* i = xmalloc(sizeof(Instr));
    i->opcname = strdup(name);
    i->processed = false;
    memcpy(i->ops, ops, sizeof(i->ops));
    return i;
}

void
instr_free(Instr* i) {
    free(i->opcname); /* from strdup() on instr_new() */
    free(i);
}
