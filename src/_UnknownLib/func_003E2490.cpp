#include "common.h"
#include "ctype.h"

INCLUDE_ASM("_UnknownLib/func_003E2490", BIG_stricmp__FPCcT0);
#ifdef SKIP_ASM
// Folds an upper-case letter (class bit 1 of the _ctype_ table) to lower case.
static inline int lower(const unsigned char* table, int c)
{
    int r = c;
    if (*(const unsigned char*)(c + (int)table) & 1) {
        r = c + 0x20;
    }
    return r;
}

// Compares two strings ignoring case; the difference at the first mismatch, or 0. PSP name and signature (C++
// linkage there, BIG_stricmp__FPCcT0), at the same place: just before BIG_typeofheader.
int BIG_stricmp(const char* s1, const char* s2)
{
    const unsigned char* table = reinterpret_cast<const unsigned char*>(_ctype_ + 1);
    const signed char* a = reinterpret_cast<const signed char*>(s1);
    const signed char* b = reinterpret_cast<const signed char*>(s2);
    signed char ca = *a;
    signed char cb = *b;
    int diff;
    while ((diff = lower(table, ca) - lower(table, cb)) == 0 && ca != 0) {
        b++;
        a++;
        ca = *a;
        cb = *b;
    }
    return diff;
}
#endif
