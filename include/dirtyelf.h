#ifndef DIRTYELF_H
#define DIRTYELF_H

// DirtySock's ELF loader (dirtyelf.c): parses and relocates a relocatable MIPS ELF in memory.
// DirtyDnasInit uses it to load the DNAS overlay. Names come from Burnout 3's PS2 symbols.

#ifdef __cplusplus
extern "C" {
#endif

// The ELF file header (Elf32_Ehdr).
typedef struct DirtyElfHeaderT {
    unsigned char ident[16];
    unsigned short type;    // 0x10
    unsigned short machine; // 0x12
    unsigned int version;
    unsigned int entry;
    unsigned int phoff;
    unsigned int shoff; // 0x20: where the section headers start
    unsigned int flags;
    unsigned short ehsize;
    unsigned short phentsize;
    unsigned short phnum;
    unsigned short shentsize;
    unsigned short shnum;    // 0x30
    unsigned short shstrndx; // 0x32: the section holding the section names
} DirtyElfHeaderT;

// A section header (Elf32_Shdr), 0x28 bytes.
typedef struct DirtyElfSectionT {
    unsigned int name;
    unsigned int type;
    unsigned int flags;
    unsigned int addr;
    unsigned int offset; // 0x10
    unsigned int size;   // 0x14
    unsigned int link;
    unsigned int info;
    unsigned int addralign;
    unsigned int entsize;
} DirtyElfSectionT;

// A symbol (Elf32_Sym), 0x10 bytes.
typedef struct DirtyElfSymbolT {
    unsigned int name;
    unsigned int value; // 0x04
    unsigned int size;
    unsigned char info;
    unsigned char other;
    unsigned short shndx; // 0x0E
} DirtyElfSymbolT;

// What DirtyElfParse fills in.
typedef struct DirtyElfT {
    char* image;               // 0x00: the ELF file in memory
    int size;                  // 0x04
    char* text;                // 0x08: .text
    unsigned int textSize;     // 0x0C
    DirtyElfSymbolT* symbols;  // 0x10: .symtab
    unsigned int numSymbols;   // 0x14
    int unk18;
    int unk1C;
    char* strings;             // 0x20: .strtab
} DirtyElfT;

// Where the overlay's import slots (the "_reloctable" symbol) are and what to put in them: a symbol address
// inside [base, base + size) is replaced by the word at the same offset in table.
typedef struct DirtyElfImportsT {
    unsigned int size; // 0x00
    char* base;        // 0x04
    char* table;       // 0x08
} DirtyElfImportsT;

int DirtyElfParse(DirtyElfT* elf, char* image, int size);
void DirtyElfRelocate(DirtyElfT* elf, const DirtyElfImportsT* imports);
char* DirtyElfGetSymbolAddrByIndex(DirtyElfT* elf, int index, char* name);
char* DirtyElfGetSymbolAddrByName(DirtyElfT* elf, const char* name);

#ifdef __cplusplus
}
#endif

#endif
