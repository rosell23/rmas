%{
#include <stdio.h>
#include <stdlib.h>

#include "rmas-utils.h"
#include "rmas-state.h"
#include "rmas-ir.h"

extern int yylex(void);
int yyerror(const char* s);

/* Global instruction list for storing parsed instructions */
static Instr* current_instr = NULL;
static Op operand_buffer[4];
static int operand_count = 0;

/* Instruction storage */
#define MAX_INSTRUCTIONS 1000
static Instr* instruction_list[MAX_INSTRUCTIONS];
static int instruction_count = 0;

/* Function to get the instruction list */
Instr** get_instruction_list(int* count) {
    *count = instruction_count;
    return instruction_list;
}
%}

/* Semantic value */
%union {
    int   ival;
    char* sval;
    void* pval;
    void* opval;
    void* instrval;
}

/* Tokens */
%token <sval> LABEL OP REGISTER
%token <ival> IVAL
%token <pval> PVAL
%token COLON COMMA PERCENT

%type <instrval> instruction
%type <opval> operand operands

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
            Instr* instr = instr_new($1, operand_buffer);
            current_instr = instr;
            $$ = instr;
            
            /* Store instruction in global list */
            if (instruction_count < MAX_INSTRUCTIONS) {
                instruction_list[instruction_count++] = instr;
            } else {
                yyerror("too many instructions (max 1000)");
            }
            
            printf("info: created instruction '%s' with %d operands\n", $1, operand_count);
            free($1);
            operand_count = 0; /* Reset for next instruction */
        }
      ;

operands:
        operand
      | operand COMMA operands
      ;

operand:
        PERCENT REGISTER
        {
            if (operand_count < 4) {
                Op reg_op = op_reg($2);
                operand_buffer[operand_count++] = reg_op;
                $$ = &reg_op; /* Store pointer to the operand */
                printf("info: added register operand '%s'\n", $2);
                free($2);
            } else {
                yyerror("too many operands (max 4)");
            }
        }
      | PVAL
        {
            if (operand_count < 4) {
                Op ptr_op = op_ptr($1);
                operand_buffer[operand_count++] = ptr_op;
                $$ = &ptr_op; /* Store pointer to the operand */
                printf("info: added pointer operand '%s'\n", (char*)$1);
                free($1);
            } else {
                yyerror("too many operands (max 4)");
            }
        }
      | IVAL
        {
            if (operand_count < 4) {
                Op imm_op = op_imm($1);
                operand_buffer[operand_count++] = imm_op;
                $$ = &imm_op; /* Store pointer to the operand */
                printf("info: added immediate operand %d\n", $1);
            } else {
                yyerror("too many operands (max 4)");
            }
        }
      ;

%%

extern int yylineno;
int yyerror(const char *s)
{
	die("%s at line no. %d (file %s)\n", s, yylineno, curfile->name);
	return 0;
}

