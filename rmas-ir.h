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

/*
 * NOTE: Do NOT try to understand parts related to x86 encoding.
 *
 * x86 encoding is strange and notoriously complex, x86 encoding
 * has over 50 years of compatibility stacking on top of each other,
 * from 16 bit CPUs to modern gaming CPUs.
 *
 * If you need to understand parts related to x86 encoding, you better
 * off reading the Intel ``Software Developer Manual'' (SDM): Volume 2
 * section 2.1; perhaps also Vol. 2 Appendix A if you need a reference
 * for every single instruction (there are perhaps, thousands of them, by the way) 
 *
 * I have also left some comments before each structure, so you can understand
 * a bit better what's going on.
 */

#ifndef RMAS_IR_H
#define RMAS_IR_H

#include <stdbool.h>
#include <stdint.h>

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
		char* regval; /* I'm sorry */
	} v;
};

/* OPcode Prefix */
enum prefix {
	OPCP_NONE = 0x00,
	OPCP_SEG_CS = 0x2E, /* makes default segement CS */
	OPCP_SEG_SS = 0x36, /* makes default segement SS */
	OPCP_SEG_DS = 0x3E, /* this goes on for all OPCP_SEG_* variants */
	OPCP_SEG_ES = 0x26,
	OPCP_SEG_FS = 0x64,
	OPCP_SEG_GS = 0x65,

	OPCP_LOCK = 0xF0, /* locks the next instruction */
	OPCP_REPE = 0xF2, /* repeat until CX=0 or ZF=0 */
	OPCP_REPNE = 0xF0, /* repeat until CX=0 or ZF=1 */

	OPCP_SIZEOVR_OPS = 0x66, /* overrides operand size */
	OPCP_SIZEOVR_ADDR = 0x67, /* overrides address size */
};

/* ModR/M byte structure */
struct modrm {
    unsigned int mod:2; /* addressing mode */
    unsigned int reg:3; /* reg field (often opcode extension) */
    unsigned int rm:3;  /* r/m field (register or memory) */
};

/* SIB byte structure (Scale-Index-Base) */
struct sib {
    unsigned int scale:2; /* scale factor for index */
    unsigned int index:3; /* index register */
    unsigned int base:3;  /* base register */
};

/* Instruction */
struct instr {
    char* opcname;      /* e.g., "mov", "add", "jmp" */
    struct op ops[4];   /* up to 4 operands; most x86 instructions fit here */

    bool processed;     /* has this instruction been encoded yet? */

    struct {
        uint8_t opcval_base;    /* base opcode byte (or first byte) */
        uint8_t opcval_ext;     /* for /0, /1 opcode extensions in ModR/M reg field */
        uint8_t opstypes[4];    /* expected type of each operand: OPK_REG, OPK_IMM, OPK_PTR */
        uint8_t opsizes[4];     /* optional: size in bytes of each operand (8/16/32/64) */
        uint16_t prefixes;      /* OR'd prefixes: segment overrides, operand size, etc. */

        struct modrm modrm;     /* ModR/M byte */
        struct sib sib;         /* SIB byte (optional) */

        /* Immediate value (if present) */
        int64_t imm;   /* can store 8/16/32/64-bit immediate values */

        /* Displacement for memory operands */
        int32_t disp;  /* displacement offset if memory addressing is used */

    } procdata;
};

/*** Functions ***/

struct op op_imm(int);
struct op op_reg(char*);
struct op op_ptr(void*);

/* instruction helpers */
struct instr* instr_new(const char*, struct op[4]);
void instr_free(struct instr*);

/* instruction processing (rmas-encode.c) */
void instr_process(struct instr*);

/*** Aliases ***/

typedef struct op Op;
typedef struct instr Instr;
typedef enum opkind OpKind;
typedef enum prefix Prefix;

#endif
