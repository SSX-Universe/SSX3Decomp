#ifndef UTIL_LOCALEFILE_H
#define UTIL_LOCALEFILE_H

#include "common.h"

// A string's hash and its ID (PSP layout). Size 0x8.
struct tHashEntry {
    /* 0x0 */ unsigned int mHashID;
    /* 0x4 */ unsigned int mID;
};

// Unnamed routines of the string table library (see docs/unnamed_symbols.md).
int func_003DB9D8(const char* data, int arg);
unsigned int func_003DBB68(const char* data, unsigned int id);

// One loaded string table. Only the members used by decompiled code are declared.
class cLocaleFile {
public:
    cLocaleFile() : mLanguage(-1), mpStringTableData(0), mpHashTableHeader(0) {}
    ~cLocaleFile();
    // Loads the string table file; the language is a PS2-only second argument.
    void InitLocale(const char* path, char language);
    unsigned int func_002C6DC0(unsigned int id);

    /* 0x00 */ char mLanguage;
    /* 0x04 */ char* mpStringTableData;
    /* 0x08 */ unsigned int mNumEntries;
    /* 0x0C */ char* mpHashTableHeader;
    /* 0x10 */ tHashEntry* mpHashTableData;
};

#endif /* UTIL_LOCALEFILE_H */
