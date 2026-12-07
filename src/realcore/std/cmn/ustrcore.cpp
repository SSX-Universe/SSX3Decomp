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
int func_003DBCD8(const unsigned short* str, unsigned short ch)
{
    int index;
    for (index = 0; str[index] != 0; index++) {
        if (str[index] == ch) {
            return index;
        }
    }
    return 0xFFFF;
}
#endif

INCLUDE_ASM("realcore/std/cmn/ustrcore", func_003DBD18);
#ifdef SKIP_ASM
int func_003DBD18(const unsigned short* str, const unsigned short* sub)
{
    int length = USTR_length(sub);
    int index;
    for (index = 0; str[index] != 0; index++) {
        if (USTR_ncompare(&str[index], sub, length) == 0) {
            return index;
        }
    }
    return 0xFFFF;
}
#endif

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
void USTR_ncopy(unsigned short* dest, const unsigned short* src, int count)
{
    int i;
    for (i = 0; i < count && src[i] != 0; i++) {
        dest[i] = src[i];
    }
    dest[i] = 0;
}
#endif

INCLUDE_ASM("realcore/std/cmn/ustrcore", USTR_copycstr);
#ifdef SKIP_ASM
void USTR_copycstr(unsigned short* dest, const char* src)
{
    int i = 0;
    while (*src != 0) {
        dest[i] = (unsigned char)*src;
        i++;
        src++;
    }
    dest[i] = 0;
}
#endif
