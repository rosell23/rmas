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

/* Type of operand */
enum opkind {
	OPK_PTR,
	OPK_IMM,
	OPK_REG,
};

/* Operand */
struct op {
	enum opkind kind;
	union {
		void* pval;
		int ival;
		char* rval; /* I'm sorry */
	} v;
};

/* Classic linkedlist implementation */
struct oplist {
	struct op v;
	struct oplist* n;
};

/* Instruction */
struct instr {
	char* opcname;
	struct oplist ops;

	bool processed;
	struct {
		char opcval;
		char modrm;
		char ops[4]; /* 4 operands is enough for every x86 instruction */
	} procdata;
};

/*** Functions ***/

struct op op_imm(int);
struct op op_reg(char*);

/* oplist helpers */
void oplist_append(struct oplist*, struct op);
void oplist_free(struct oplist*);

/* instruction helpers */
struct instr* instr_new(const char*, struct oplist* ops)l
void instr_free(struct instr*);

