#ifndef UTIL_LOCALEFILE_H
#define UTIL_LOCALEFILE_H

#include "common.h"

// One loaded string table. Only the members used by decompiled code are declared.
class cLocaleFile {
public:
    ~cLocaleFile();

    /* 0x0 */ char mLanguage;
    /* 0x4 */ char* mpStringTableData;
};

#endif /* UTIL_LOCALEFILE_H */
