/******************************************************************************
 *                                                                            *
 *                           rmas - a simple assembler                        *
 *                                  rmas-encode.c                             *
 *                                                                            *
 *                                    Encoding                                *
 *                                                                            *
 *                        Copyright (c) 2026 Mario Rosell                     *
 *                                                                            *
 *                         Under the BSD-3-Clause license                     *
 *                                                                            *
 ******************************************************************************/

#ifndef RMAS_ENCODE_H
#define RMAS_ENCODE_H

#include "encode-symcurrent.h" /* symlink, elf.h or coff.h */
#include "rmas-ir.h"
#include "rmas-state.h"

void encode(Instr*[], int); /* encode a given list of instructions to a file */

#if defined(ON_ELF)
#   define BINTYPE "ELF"
#   define ELFTEMPLATE elftemp.bin
#elif defined(OS_COFF)
#   define BINTYPE "COFF"
#   define COFFTEMPLATE cofftemp.bin
#else
#   error Internal error: unknown target format. You probably changed the source. 
#   error If not, please report this as a bug. If you did, then get trunk again.
#   error Report link: https://issues.mariorosell.es/rmas/reporting/
#endif

#endif
