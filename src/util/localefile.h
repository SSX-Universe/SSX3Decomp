#ifndef UTIL_LOCALEFILE_H
#define UTIL_LOCALEFILE_H

#include "common.h"

// One loaded string table. Only the members used by decompiled code are declared.
class cLocaleFile {
public:
    cLocaleFile() : mLanguage(-1), mpStringTableData(0), Unknown0C(0) {}
    ~cLocaleFile();
    // Loads the string table file; the language is a PS2-only second argument.
    void InitLocale(const char* path, char language);

    /* 0x00 */ char mLanguage;
    /* 0x04 */ char* mpStringTableData;
    /* 0x08 */ char Unknown08[0x4];
    /* 0x0C */ int Unknown0C;
    /* 0x10 */ char Unknown10[0x4];
};

#endif /* UTIL_LOCALEFILE_H */
