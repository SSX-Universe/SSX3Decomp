#ifndef BX_BXSTRING_H
#define BX_BXSTRING_H

#include "common.h"
#include <stdarg.h>

// Heap-allocated string class. Size 0x4. Only the parts used by decompiled code are declared so far.
// Strings are reference counted: the count lives in a header in front of Str (Str[-12]), and an empty
// string points at EmptyString.
class cBXString {
public:
    cBXString() { Str = (char*)EmptyString; }
    cBXString(const cBXString& other);
    cBXString(const char* str);
    ~cBXString();

    const cBXString& operator=(const char* str);
    void assignCopy(int length, const char* str);
    const cBXString& operator+=(const char* str);
    void concatInPlace(int length, const char* str);
    int find(char ch, int start) const;
    void printf(const char* format, ...);
    void vprintf(const char* format, va_list args);

    operator const char*() const { return Str; }

    /* 0x0 */ char* Str;

    static const char* EmptyString;
};

#endif /* BX_BXSTRING_H */
