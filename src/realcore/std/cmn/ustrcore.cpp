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
#ifdef SKIP_ASM
// 55.9%: same behaviour; retail reloads *str for the compare (docs/problematic_functions.md).
int func_003DBCD8(const unsigned short* str, unsigned short ch)
{
    int index;
    for (index = 0; str[0] != 0; index++) {
        if (*str++ == ch) {
            return index;
        }
    }
    return 0xFFFF;
}
#endif

INCLUDE_ASM("realcore/std/cmn/ustrcore", func_003DBD18);

INCLUDE_ASM("realcore/std/cmn/ustrcore", USTR_compare);
#ifdef SKIP_ASM
int USTR_compare(const unsigned short* a, const unsigned short* b)
{
    return USTR_ncompare(a, b, 0x7FFFFFFF);
}
#endif

INCLUDE_ASM("realcore/std/cmn/ustrcore", USTR_ncompare);
#ifdef SKIP_ASM
int USTR_ncompare(const unsigned short* a, const unsigned short* b, int count)
{
    int i;
    int diff = 0;
    for (i = 0; i < count && diff == 0; i++, b++, a++) {
        diff = *a - *b;
        if (*a == 0) {
            break;
        }
    }
    return diff;
}
#endif

INCLUDE_ASM("realcore/std/cmn/ustrcore", USTR_copy);
#ifdef SKIP_ASM
void USTR_copy(unsigned short* dest, const unsigned short* src)
{
    USTR_ncopy(dest, src, 0x7FFFFFFF);
}
#endif

INCLUDE_ASM("realcore/std/cmn/ustrcore", USTR_ncopy);
#ifdef SKIP_ASM
// 51.6%: same behaviour; retail loads *src twice per character (docs/problematic_functions.md).
void USTR_ncopy(unsigned short* dest, const unsigned short* src, int count)
{
    int i;
    unsigned short* d = dest;
    for (i = 0; i < count && *src != 0; i++) {
        *d++ = *src++;
    }
    dest[i] = 0;
}
#endif

INCLUDE_ASM("realcore/std/cmn/ustrcore", USTR_copycstr);
#ifdef SKIP_ASM
// 81.2%: same behaviour; only where i = 0 is scheduled differs (docs/problematic_functions.md).
void USTR_copycstr(unsigned short* dest, const char* src)
{
    unsigned short* d = dest;
    int i = 0;
    while (*src != 0) {
        *d = (unsigned char)*src;
        i++;
        src++;
        d++;
    }
    dest[i] = 0;
}
#endif
