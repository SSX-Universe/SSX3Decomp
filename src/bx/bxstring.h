#ifndef BX_BXSTRING_H
#define BX_BXSTRING_H

#include "common.h"

// Heap-allocated string class. Size 0x4. Only the parts used by decompiled code are declared so far.
// Strings are reference counted: the count lives in a header in front of Str (Str[-12]), and an empty
// string points at EmptyString.
class cBXString {
public:
    cBXString() { Str = (char*)EmptyString; }
    cBXString(const cBXString& other);
    cBXString(const char* str);
    ~cBXString();

    int find(char ch, int start) const;
    void printf(const char* format, ...);

    operator const char*() const { return Str; }

    /* 0x0 */ char* Str;

    static const char* EmptyString;
};

#endif /* BX_BXSTRING_H */
