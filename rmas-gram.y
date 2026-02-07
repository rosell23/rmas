%{
#include <stdio.h>
#include <stdlib.h>

#include "rmas-utils.h"

extern int yylex(void);
int yyerror(const char* s);
%}

/* Semantic value */
%union {
    int   ival;
    char* sval;
    void* pval;
}

/* Tokens */
%token <sval> LABEL OP REGISTER
%token <ival> IVAL
%token <pval> PVAL
%token COLON COMMA PERCENT

%type <pval> instruction operands operand

%%

top:
        /* empty */
      | lines
      ;

lines:
        line
      | lines line    /* i love yacc */
      ;

line:
        instruction '\n'
      | labeldef '\n'
      ;

labeldef:
        LABEL COLON
        {
            printf("info: made label %s\n", $1);
            free($1);
        }
      ;

instruction:
        OP operands
        {
            /* placeholder action */
        }
      ;

operands:
        operand
      | operand COMMA operands
      ;

operand:
        PERCENT REGISTER
        {
            /* register operand */
        }
      | PVAL
        {
            /* pointer operand */
        }
      | IVAL
        {
            /* immediate operand */
        }
      ;

%%

int yyerror(const char *s)
{
	die("syntactic error: %s\n", s);
	return 0;
}

