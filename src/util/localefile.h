#ifndef UTIL_LOCALEFILE_H
#define UTIL_LOCALEFILE_H

#include "common.h"
#include "localelib.h"

// A string's hash and its ID (PSP layout). Size 0x8.
struct tHashEntry {
    /* 0x0 */ unsigned int mHashID;
    /* 0x4 */ unsigned int mID;
};


// One loaded string table. Only the members used by decompiled code are declared.
class cLocaleFile {
public:
    cLocaleFile() : mLanguage(-1), mpStringTableData(0), mpHashTableHeader(0) {}
    ~cLocaleFile();
    // Loads the string table file; the language is a PS2-only second argument.
    void InitLocale(const char* path, char language);
    // PSP names and return types (DWARF method list). The parameter types are inferred: the PSP's
    // cFELocale::getStringByIndex/getStringByHash take unsigned int.
    unsigned short* getStringByIndex(unsigned int index);
    unsigned short* getStringByHash(unsigned int hash);

    /* 0x00 */ char mLanguage;
    /* 0x04 */ char* mpStringTableData;
    /* 0x08 */ unsigned int mNumEntries;
    /* 0x0C */ char* mpHashTableHeader;
    /* 0x10 */ tHashEntry* mpHashTableData; // after InitLocale, each mID holds its string's address
};

#endif /* UTIL_LOCALEFILE_H */
