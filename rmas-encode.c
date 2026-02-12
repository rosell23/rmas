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

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <errno.h>

#include "rmas-encode.h"
#include "rmas-state.h"
#include "rmas-utils.h"

/* ELF header structure */
typedef struct {
    uint8_t e_ident[16];     /* Magic number and other info */
    uint16_t e_type;         /* Object file type */
    uint16_t e_machine;      /* Architecture */
    uint32_t e_version;      /* Object file version */
    uint64_t e_entry;        /* Entry point virtual address */
    uint64_t e_phoff;        /* Program header table file offset */
    uint64_t e_shoff;        /* Section header table file offset */
    uint32_t e_flags;        /* Processor-specific flags */
    uint16_t e_ehsize;       /* ELF header size in bytes */
    uint16_t e_phentsize;    /* Program header table entry size */
    uint16_t e_phnum;        /* Program header table entry count */
    uint16_t e_shentsize;    /* Section header table entry size */
    uint16_t e_shnum;        /* Section header table entry count */
    uint16_t e_shstrndx;     /* Section header string table index */
} __attribute__((packed)) Elf64_Ehdr;

/* Section header structure */
typedef struct {
    uint32_t sh_name;        /* Section name (string tbl index) */
    uint32_t sh_type;        /* Section type */
    uint64_t sh_flags;       /* Section flags */
    uint64_t sh_addr;        /* Section virtual addr at execution */
    uint64_t sh_offset;      /* Section file offset */
    uint64_t sh_size;        /* Section size in bytes */
    uint32_t sh_link;        /* Link to another section */
    uint32_t sh_info;        /* Additional section information */
    uint64_t sh_addralign;   /* Section alignment */
    uint64_t sh_entsize;     /* Entry size if section holds table */
} __attribute__((packed)) Elf64_Shdr;

/* ELF constants */
#define ET_REL 1             /* Relocatable file */
#define EM_X86_64 62         /* x86-64 architecture */
#define EV_CURRENT 1         /* Current ELF version */
#define SHT_NULL 0           /* Section header table entry unused */
#define SHT_PROGBITS 1       /* Program data */
#define SHT_STRTAB 3         /* String table */
#define SHT_SYMTAB 2         /* Symbol table */
#define SHF_WRITE 0x1        /* Writable */
#define SHF_ALLOC 0x2        /* Occupies memory during execution */
#define SHF_EXECINSTR 0x4    /* Executable */

#define EI_NIDENT 16         /* Size of e_ident array */
#define ELFMAG0 0x7f         /* Magic number byte 0 */
#define ELFMAG1 'E'          /* Magic number byte 1 */
#define ELFMAG2 'L'          /* Magic number byte 2 */
#define ELFMAG3 'F'          /* Magic number byte 3 */
#define ELFCLASS64 2         /* 64-bit objects */
#define ELFDATA2LSB 1        /* 2's complement, little endian */
#define ELFOSABI_NONE 0      /* UNIX System V ABI */

/* External function declarations */
extern Instr** get_instrlist(int* count);

/* Helper function to write data to file */
static void write_data(FILE* fp, const void* data, size_t size) {
    if (fwrite(data, 1, size, fp) != size) {
        die("Failed to write data to output file");
    }
}

/* Helper function to write a byte */
static void write_byte(FILE* fp, uint8_t value) {
    write_data(fp, &value, 1);
}

/* Helper function to write a 16-bit value (little endian) */
static void write_word(FILE* fp, uint16_t value) {
    uint8_t bytes[2] = { value & 0xFF, (value >> 8) & 0xFF };
    write_data(fp, bytes, 2);
}

/* Helper function to write a 32-bit value (little endian) */
static void write_dword(FILE* fp, uint32_t value) {
    uint8_t bytes[4] = { 
        value & 0xFF, 
        (value >> 8) & 0xFF, 
        (value >> 16) & 0xFF, 
        (value >> 24) & 0xFF 
    };
    write_data(fp, bytes, 4);
}

/* Helper function to write a 64-bit value (little endian) */
static void write_qword(FILE* fp, uint64_t value) {
    uint8_t bytes[8] = { 
        value & 0xFF, 
        (value >> 8) & 0xFF, 
        (value >> 16) & 0xFF, 
        (value >> 24) & 0xFF,
        (value >> 32) & 0xFF, 
        (value >> 40) & 0xFF, 
        (value >> 48) & 0xFF, 
        (value >> 56) & 0xFF 
    };
    write_data(fp, bytes, 8);
}

/* Process a single instruction - this would contain the x86 encoding logic */
void instr_process(Instr* instr) {
    if (!instr || instr->processed) {
        return;
    }
    
    /* TODO: Implement actual x86 instruction encoding here */
    /* For now, we'll just mark it as processed */
    instr->processed = true;
}

/* Main encoding function */
void encode(Instr* instructions[], int count) {
    if (!instructions || count <= 0) {
        die("No instructions to encode");
    }
    
    /* Process all instructions */
    for (int i = 0; i < count; i++) {
        instr_process(instructions[i]);
    }
    
    /* Open output file */
    FILE* fp = fopen("a.out", "wb");
    if (!fp) {
        die("Failed to open output file");
    }
    
    /* Calculate section sizes and offsets */
    size_t text_size = 0;
    for (int i = 0; i < count; i++) {
        /* TODO: Calculate actual encoded instruction size */
        text_size += 16; /* Placeholder - actual size varies */
    }
    
    /* String table content */
    const char* shstrtab_content = "\0.text\0.shstrtab\0.symtab\0.strtab\0";
    size_t shstrtab_size = strlen(shstrtab_content) + 1;
    
    const char* strtab_content = "\0";
    size_t strtab_size = 1;
    
    /* Calculate offsets */
    size_t elf_header_size = sizeof(Elf64_Ehdr);
    size_t section_count = 4; /* .text, .shstrtab, .symtab, .strtab */
    size_t section_header_size = sizeof(Elf64_Shdr) * section_count;
    size_t text_offset = elf_header_size;
    size_t shstrtab_offset = text_offset + text_size;
    size_t strtab_offset = shstrtab_offset + shstrtab_size;
    size_t symtab_offset = strtab_offset + strtab_size;
    size_t section_header_offset = symtab_offset; /* No symbols for now */
    
    /* Write ELF header */
    Elf64_Ehdr ehdr = {0};
    
    /* Magic number and identification */
    ehdr.e_ident[0] = ELFMAG0;
    ehdr.e_ident[1] = ELFMAG1;
    ehdr.e_ident[2] = ELFMAG2;
    ehdr.e_ident[3] = ELFMAG3;
    ehdr.e_ident[4] = ELFCLASS64;
    ehdr.e_ident[5] = ELFDATA2LSB;
    ehdr.e_ident[6] = ELFOSABI_NONE;
    ehdr.e_ident[7] = 0; /* ABI version */
    
    /* Rest of identification */
    for (int i = 8; i < EI_NIDENT; i++) {
        ehdr.e_ident[i] = 0;
    }
    
    ehdr.e_type = ET_REL;
    ehdr.e_machine = EM_X86_64;
    ehdr.e_version = EV_CURRENT;
    ehdr.e_entry = 0; /* No entry point for relocatable */
    ehdr.e_phoff = 0; /* No program headers */
    ehdr.e_shoff = section_header_offset;
    ehdr.e_flags = 0;
    ehdr.e_ehsize = sizeof(Elf64_Ehdr);
    ehdr.e_phentsize = 0;
    ehdr.e_phnum = 0;
    ehdr.e_shentsize = sizeof(Elf64_Shdr);
    ehdr.e_shnum = section_count;
    ehdr.e_shstrndx = 1; /* .shstrtab is section 1 */
    
    /* Write ELF header */
    write_data(fp, &ehdr, sizeof(ehdr));
    
    /* Write .text section (placeholder) */
    for (int i = 0; i < count; i++) {
        /* TODO: Write actual encoded instructions */
        uint8_t placeholder[16] = {0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90,
                                   0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90};
        write_data(fp, placeholder, 16);
    }
    
    /* Write .shstrtab section */
    write_data(fp, shstrtab_content, shstrtab_size);
    
    /* Write .strtab section */
    write_data(fp, strtab_content, strtab_size);
    
    /* Write section headers */
    
    /* Section header 0: NULL */
    Elf64_Shdr shdr_null = {0};
    write_data(fp, &shdr_null, sizeof(shdr_null));
    
    /* Section header 1: .shstrtab */
    Elf64_Shdr shdr_shstrtab = {0};
    shdr_shstrtab.sh_name = 1; /* Offset in string table */
    shdr_shstrtab.sh_type = SHT_STRTAB;
    shdr_shstrtab.sh_flags = 0;
    shdr_shstrtab.sh_addr = 0;
    shdr_shstrtab.sh_offset = shstrtab_offset;
    shdr_shstrtab.sh_size = shstrtab_size;
    shdr_shstrtab.sh_link = 0;
    shdr_shstrtab.sh_info = 0;
    shdr_shstrtab.sh_addralign = 1;
    shdr_shstrtab.sh_entsize = 0;
    write_data(fp, &shdr_shstrtab, sizeof(shdr_shstrtab));
    
    /* Section header 2: .text */
    Elf64_Shdr shdr_text = {0};
    shdr_text.sh_name = 11; /* Offset in string table */
    shdr_text.sh_type = SHT_PROGBITS;
    shdr_text.sh_flags = SHF_ALLOC | SHF_EXECINSTR;
    shdr_text.sh_addr = 0;
    shdr_text.sh_offset = text_offset;
    shdr_text.sh_size = text_size;
    shdr_text.sh_link = 0;
    shdr_text.sh_info = 0;
    shdr_text.sh_addralign = 16;
    shdr_text.sh_entsize = 0;
    write_data(fp, &shdr_text, sizeof(shdr_text));
    
    /* Section header 3: .strtab */
    Elf64_Shdr shdr_strtab = {0};
    shdr_strtab.sh_name = 21; /* Offset in string table */
    shdr_strtab.sh_type = SHT_STRTAB;
    shdr_strtab.sh_flags = 0;
    shdr_strtab.sh_addr = 0;
    shdr_strtab.sh_offset = strtab_offset;
    shdr_strtab.sh_size = strtab_size;
    shdr_strtab.sh_link = 0;
    shdr_strtab.sh_info = 0;
    shdr_strtab.sh_addralign = 1;
    shdr_strtab.sh_entsize = 0;
    write_data(fp, &shdr_strtab, sizeof(shdr_strtab));
    
    fclose(fp);
}
