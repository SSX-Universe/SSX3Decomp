#include "common.h"
#include "ustr.h"

INCLUDE_ASM("realcore/std/cmn/ustrcore", USTR_length);
#ifdef SKIP_ASM
int USTR_length(const unsigned short* str)
{
    int length = 0;
    while (*str != 0) {
        str++;
        length++;
    }
    return length;
}
#endif

INCLUDE_ASM("realcore/std/cmn/ustrcore", func_003DBCD8);

INCLUDE_ASM("realcore/std/cmn/ustrcore", func_003DBD18);

INCLUDE_ASM("realcore/std/cmn/ustrcore", USTR_compare);
#ifdef SKIP_ASM
int USTR_compare(const unsigned short* a, const unsigned short* b)
{
    return USTR_ncompare(a, b, 0x7FFFFFFF);
}
#endif

INCLUDE_ASM("realcore/std/cmn/ustrcore", USTR_ncompare);

INCLUDE_ASM("realcore/std/cmn/ustrcore", USTR_copy);
#ifdef SKIP_ASM
void USTR_copy(unsigned short* dest, const unsigned short* src)
{
    USTR_ncopy(dest, src, 0x7FFFFFFF);
}
#endif

INCLUDE_ASM("realcore/std/cmn/ustrcore", USTR_ncopy);

INCLUDE_ASM("realcore/std/cmn/ustrcore", USTR_copycstr);
