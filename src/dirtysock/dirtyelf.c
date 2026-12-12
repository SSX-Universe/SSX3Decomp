#include "common.h"
#include "dirtyelf.h"
#include <string.h>

void _DirtyElfRelocateSection(DirtyElfT* elf, const char* name, const char* relName, const DirtyElfImportsT* imports);

INCLUDE_ASM("dirtysock/dirtyelf", _DirtyElfValidateHeader);
#ifdef SKIP_ASM
int _DirtyElfValidateHeader(const unsigned int* header)
{
    return *header == 0x464C457F; // "\x7FELF"
}
#endif

INCLUDE_ASM("dirtysock/dirtyelf", _DirtyElfGetSectionByNum);
#ifdef SKIP_ASM
DirtyElfSectionT* _DirtyElfGetSectionByNum(DirtyElfT* elf, int index)
{
    return (DirtyElfSectionT*)(elf->image + ((DirtyElfHeaderT*)elf->image)->shoff + index * sizeof(DirtyElfSectionT));
}
#endif

INCLUDE_ASM("dirtysock/dirtyelf", _DirtyElfGetSectionByName);
#ifdef SKIP_ASM
DirtyElfSectionT* _DirtyElfGetSectionByName(DirtyElfT* elf, const char* name)
{
    char* image = elf->image;
    DirtyElfHeaderT* header = (DirtyElfHeaderT*)image;
    DirtyElfSectionT* section = (DirtyElfSectionT*)(image + header->shoff);
    unsigned int names = section[header->shstrndx].offset;
    unsigned int i;

    for (i = 0; i < header->shnum; i++, section++) {
        if (strcmp(image + (names + section->name), name) == 0) {
            return section;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("dirtysock/dirtyelf", _DirtyElfGetSectionOffset);
#ifdef SKIP_ASM
unsigned int _DirtyElfGetSectionOffset(DirtyElfT* elf, unsigned int index)
{
    unsigned int offset;

    if (index < 0xFF00) { // SHN_LORESERVE
        offset = _DirtyElfGetSectionByNum(elf, index)->offset;
    } else {
        offset = index == 0xFFF1 ? 0xFFF00000 : 0; // SHN_ABS
    }
    return offset;
}
#endif

INCLUDE_ASM("dirtysock/dirtyelf", _DirtyElfRelocateSection);
#ifdef SKIP_ASM
// A relocation (Elf32_Rel).
typedef struct DirtyElfRelT {
    unsigned int offset;
    unsigned int info; // symbol index << 8 | type
} DirtyElfRelT;

// A R_MIPS_HI16 waiting for its R_MIPS_LO16.
typedef struct DirtyElfHi16T {
    unsigned int index; // word index in the section
    unsigned int insn;
} DirtyElfHi16T;

void _DirtyElfRelocateSection(DirtyElfT* elf, const char* name, const char* relName, const DirtyElfImportsT* imports)
{
    char symbolName[256];
    DirtyElfHi16T hi16[31];
    DirtyElfSectionT* section;
    DirtyElfSectionT* relSection;

    section = _DirtyElfGetSectionByName(elf, name);
    relSection = _DirtyElfGetSectionByName(elf, relName);
    if (section != 0 && relSection != 0) {
        unsigned int numHi16 = 0;
        unsigned int numRels = relSection->size >> 3;
        unsigned int* rel = (unsigned int*)(elf->image + relSection->offset);
        unsigned int* data = (unsigned int*)(elf->image + section->offset);
        unsigned int i;
        for (i = 0; i < numRels; i++, rel += 2) {
            unsigned int index = rel[0] >> 2;
            unsigned int type = rel[1] & 0xFF;
            unsigned int insn = data[index];
            unsigned int address = (unsigned int)DirtyElfGetSymbolAddrByIndex(elf, rel[1] >> 8, symbolName);
            if (address >= (unsigned int)imports->base && address < (unsigned int)imports->base + imports->size) {
                address = *(unsigned int*)(address - (unsigned int)imports->base + (unsigned int)imports->table);
            }
            switch (type) {
            case 2: // R_MIPS_32
                insn += address;
                data[index] = insn;
                break;
            case 4: // R_MIPS_26
                insn += address >> 2;
                data[index] = insn;
                break;
            case 5: // R_MIPS_HI16
                if (numHi16 < 31) {
                    hi16[numHi16].index = index;
                    hi16[numHi16].insn = insn;
                    numHi16++;
                }
                break;
            case 6: { // R_MIPS_LO16
                unsigned int j;
                unsigned int carry;
                address += ((hi16[0].insn & 0xFFFF) << 16) + (short)insn;
                data[index] = (insn & 0xFFFF0000) | (address & 0xFFFF);
                carry = (address & 0x8000) != 0;
                for (j = 0; j < numHi16; j++) {
                    data[hi16[j].index] = (hi16[j].insn & 0xFFFF0000) | ((address >> 16) + carry);
                }
                numHi16 = 0;
                break;
            }
            }
        }
    }
}
#endif

INCLUDE_ASM("dirtysock/dirtyelf", DirtyElfParse);
#ifdef SKIP_ASM
int DirtyElfParse(DirtyElfT* elf, char* image, int size)
{
    DirtyElfSectionT* text;
    DirtyElfSectionT* symtab;
    DirtyElfSectionT* strtab;
    int result = 0;

    // ET_REL, EM_MIPS
    if (_DirtyElfValidateHeader((const unsigned int*)image) && *(unsigned int*)&((DirtyElfHeaderT*)image)->type == 0x80001) {
        elf->size = size;
        elf->image = image;
        result = 1;
        text = _DirtyElfGetSectionByName(elf, ".text");
        symtab = _DirtyElfGetSectionByName(elf, ".symtab");
        strtab = _DirtyElfGetSectionByName(elf, ".strtab");
        if (text != 0) {
            elf->text = image + text->offset;
            elf->textSize = text->size;
        }
        if (strtab != 0) {
            elf->strings = image + strtab->offset;
        }
        if (symtab != 0) {
            elf->numSymbols = symtab->size / sizeof(DirtyElfSymbolT);
            elf->symbols = (DirtyElfSymbolT*)(image + symtab->offset);
        }
    }
    return result;
}
#endif

INCLUDE_ASM("dirtysock/dirtyelf", DirtyElfRelocate);
#ifdef SKIP_ASM
void DirtyElfRelocate(DirtyElfT* elf, const DirtyElfImportsT* imports)
{
    _DirtyElfRelocateSection(elf, ".text", ".rel.text", imports);
    _DirtyElfRelocateSection(elf, ".data", ".rel.data", imports);
    _DirtyElfRelocateSection(elf, ".rodata", ".rel.rodata", imports);
}
#endif

INCLUDE_ASM("dirtysock/dirtyelf", DirtyElfGetSymbolAddrByIndex);
#ifdef SKIP_ASM
char* DirtyElfGetSymbolAddrByIndex(DirtyElfT* elf, int index, char* name)
{
    char* address = 0;
    DirtyElfSymbolT* symbol;

    if (elf->symbols != 0 && elf->strings != 0) {
        // Indexed in integer arithmetic: symbols + index changes the register allocation.
        symbol = (DirtyElfSymbolT*)(index * sizeof(DirtyElfSymbolT) + (int)elf->symbols);
        strcpy(name, elf->strings + symbol->name);
        address = elf->image + _DirtyElfGetSectionOffset(elf, symbol->shndx) + symbol->value;
    }
    return address;
}
#endif

INCLUDE_ASM("dirtysock/dirtyelf", DirtyElfGetSymbolAddrByName);
#ifdef SKIP_ASM
char* DirtyElfGetSymbolAddrByName(DirtyElfT* elf, const char* name)
{
    char* address = 0;
    DirtyElfSymbolT* symbol;
    unsigned int i;

    if (elf->symbols != 0 && elf->strings != 0) {
        symbol = elf->symbols;
        for (i = 0; i < elf->numSymbols; i++) {
            if (strcmp(elf->strings + symbol->name, name) == 0) {
                address = elf->image + _DirtyElfGetSectionOffset(elf, symbol->shndx) + symbol->value;
                break;
            }
            symbol++;
        }
    }
    return address;
}
#endif
