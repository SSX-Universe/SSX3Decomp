#include "common.h"

// A locale (.loc) file's header (little-endian fields); only what func_003DB9D8 reads is named.
struct tUnknownLocaleHeader {
    /* 0x00 */ char Unknown00[8];
    /* 0x08 */ unsigned char Flags[4]; // bit 0: has an index
    /* 0x0C */ unsigned char LanguageCount[2];
    /* 0x0E */ unsigned short LanguageId; // read as a halfword where it indexes the language table
};
// One language's chunk; only its string count is named.
struct tUnknownLocaleLanguage {
    /* 0x00 */ char Unknown00[0xC];
    /* 0x0C */ unsigned char StringCount[4];
};

// Little-endian 32- and 16-bit file fields, read byte by byte.
static inline int get32(const void* field)
{
    const unsigned char* q = (const unsigned char*)field;
    return (q[3] << 24) | (q[2] << 16) | (q[1] << 8) | q[0];
}
static inline int get16(const void* field)
{
    const unsigned char* q = (const unsigned char*)field;
    return (q[1] << 8) | q[0];
}

INCLUDE_ASM("_UnknownLib/func_003DB9D8", func_003DB9D8__FPCci);
#ifdef SKIP_ASM
// A value of a locale file's header, read little-endian (LOCALE_getstate in DevvyDont's decomp; name kept func_):
// state 0 the current language id, 1 the language count, 2 the current language's string count (its chunk's offset is
// entry [language id] of the table after the header), 3 whether the file has an index (bit 0 of the flags); 0 for any
// other state. cLocaleFile reads state 2. 93.5%: retail keeps the string count field pointer in its own register.
int func_003DB9D8(const char* table, int state)
{
    const tUnknownLocaleHeader* header = (const tUnknownLocaleHeader*)table;
    const tUnknownLocaleLanguage* language;

    switch (state) {
    case 0:
        return get16(&header->LanguageId);
    case 1:
        return get16(&header->LanguageCount);
    case 2:
        language = (const tUnknownLocaleLanguage*)(table + get32((const unsigned int*)(header + 1) + header->LanguageId));
        return get32(&language->StringCount);
    case 3:
        return get32(&header->Flags) & 1;
    }
    return 0;
}
#endif
