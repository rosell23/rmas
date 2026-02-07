/******************************************************************************
 *                                                                            *
 *                           rmas - a simple assembler                        *
 *                                    rmas.c                                  *
 *                                                                            *
 *                        Main file for the rmas assembler                    *
 *                                                                            *
 *                        Copyright (c) 2026 Mario Rosell                     *
 *                                                                            *
 *                         Under the BSD-3-Clause license                     *
 *                                                                            *
 ******************************************************************************/

#include <getopt.h>
#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#include "rmas-state.h"
#include "rmas-utils.h"
#include "y.tab.h" /* parser */

/* Prototypes */

int main(int, char**);
static int initcurfile(const char*);
static int parse(char*);

/* Functions */

static int initcurfile(const char* input) {
        curfile = (AFile*)xmalloc(sizeof(AFile));
        curfile->name = strdup(input);
        curfile->lineno = 1;
        curfile->finished = false;

        curfile->fp = fopen(curfile->name, "r");
        if (!curfile->fp) {
                perror("opening input");
                return 1;
        }

        return 0;
}

static int parse(char* name) {
        pid_t pid;
        int pipefd[2];
        char buf[BUFSIZ];
        ssize_t n;

        (void)name; /* unused for now */

        if (pipe(pipefd) == -1) {
                perror("pipe");
                return 1;
        }

        pid = fork();
        if (pid == -1) {
                perror("fork");
                return 1;
        }

        if (pid == 0) {
                /* ================= CHILD ================= */

                /* close unused write end */
                if (close(pipefd[1]) == -1) {
                        perror("close");
                        _exit(EXIT_FAILURE);
                }

                /* redirect stdin to pipe */
                if (dup2(pipefd[0], STDIN_FILENO) == -1) {
                        perror("dup2");
                        _exit(EXIT_FAILURE);
                }

                close(pipefd[0]);

                /* run parser (reads from stdin) */
                yyparse();

                _exit(EXIT_SUCCESS);
        }

        /* ================= PARENT ================= */

        /* close unused read end */
        if (close(pipefd[0]) == -1) {
                perror("close");
                return 1;
        }

        /* feed input file into pipe */
        while ((n = fread(buf, 1, sizeof(buf), curfile->fp)) > 0) {
                if (write(pipefd[1], buf, n) != n) {
                        perror("write");
                        break;
                }
        }

        close(pipefd[1]);
        fclose(curfile->fp);

        /* wait for parser to finish */
        waitpid(pid, NULL, 0);

        free(curfile->name);
        free(curfile);

        return 0;
}

/* Main */

int main(int argc, char** argv) {
        if (argc < 2) {
                die("Usage: rmas [| OPTIONS |] <file>");
                return EXIT_FAILURE;
        }

        int c;
        while ((c = getopt(argc, argv, ":hv")) != -1) {
                switch (c) {
                case 'h':
                        puts("Usage: rmas [| OPTIONS |] <file>");
                        puts("\nOPTIONS:");
                        puts("        * -h: print this help message");
                        puts("        * -v: print version information");
                        return EXIT_SUCCESS;
                case 'v':
                        puts(VERSION); /* defined via CPPFLAGS */
                        return EXIT_SUCCESS;
                default:
                        break;
                }
        }

        if (initcurfile(argv[argc - 1]))
                return EXIT_FAILURE;

        if (parse(argv[argc - 1]))
                return EXIT_FAILURE;

        return EXIT_SUCCESS;
}
