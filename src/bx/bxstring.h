#ifndef BX_BXSTRING_H
#define BX_BXSTRING_H

#include "common.h"

// Heap-allocated string class. Size 0x4. Only the parts used by decompiled code are declared so far.
class cBXString {
public:
    cBXString();
    cBXString(const cBXString& other);
    cBXString(const char* str);
    ~cBXString();

    operator const char*() const { return Str; }

    /* 0x0 */ char* Str;
};

#endif /* BX_BXSTRING_H */
