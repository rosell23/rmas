/******************************************************************************
 *                                                                            *
 *                           rmas - a simple assembler                        *
 *                                  rmas-utils.c                              *
 *                                                                            *
 *                                 Some utilities                             *
 *                                                                            *
 *                        Copyright (c) 2026 Mario Rosell                     *
 *                                                                           *
 *                         Under the BSD-3-Clause license                     *
 *                                                                            *
 ******************************************************************************/

/* die() -- print a (formatted) error message */
inline void die(const char*, ...);

/* xmalloc() -- calloc(), with error checking powered by die() and exit() */
static void* xmalloc(size_t);

/*** MACROS ***/
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define ARRSIZE(arr) (sizeof(arr) / sizeof((arr)[0]))

#define USED(x) ((void)(x))
