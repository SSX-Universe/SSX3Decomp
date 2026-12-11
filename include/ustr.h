#ifndef USTR_H
#define USTR_H

#include <stdarg.h>

// Stand-in for EA's C wide-string library (USTR_*), until its real header is reconstructed.

#ifdef __cplusplus
extern "C" {
#endif

int USTR_length(const unsigned short* str);
// Index of the first ch in str, or 0xFFFF (unnamed; not in the PSP build's ustrcore).
int USTR_findchar(const unsigned short* str, unsigned short ch);
// Index of the first occurrence of sub in str, or 0xFFFF (unnamed).
int USTR_find(const unsigned short* str, const unsigned short* sub);
// Widens a byte string.
void USTR_copycstr(unsigned short* dest, const char* src);
// PSP names; compare is ncompare with no length limit (0x7FFFFFFF).
int USTR_compare(const unsigned short* a, const unsigned short* b);
int USTR_ncompare(const unsigned short* a, const unsigned short* b, int count);
void USTR_copy(unsigned short* dest, const unsigned short* src);
void USTR_ncopy(unsigned short* dest, const unsigned short* src, int count);
// Copies format to output, replacing %1 and %2 with first and second (unnamed; not in the PSP map). format1 passes
// no second string.
void USTR_format1(unsigned short* output, const unsigned short* format, const unsigned short* first);
void USTR_format2(unsigned short* output, const unsigned short* format, const unsigned short* first,
                  const unsigned short* second);
// Widens a byte string. A "\x" escape with four lower-case hex digits (as USTR_strcpyW writes them) becomes
// one wide character; the six bytes are always skipped.
void USTR_strcpyA(unsigned short* dest, const char* src);
// Copies a wide string into a byte string.
void USTR_strcpyW(char* dest, const unsigned short* src);
void USTR_vsprintf(unsigned short* dest, const unsigned short* format, va_list args);
void USTR_sprintf(unsigned short* dest, const unsigned short* format, ...);
// USTR_vsprintf's number writers (unnamed): each writes backwards from end and returns the first
// character. Unsigned, signed (magnitude only) and floating point.
unsigned short* output_unsigned(unsigned short* end, unsigned int value, unsigned int base,
                              const unsigned short* digits);
unsigned short* output_signed(unsigned short* end, int value, unsigned int base, const unsigned short* digits);
unsigned short* output_float(unsigned short* end, double value, int precision);

#ifdef __cplusplus
}
#endif

#endif /* USTR_H */
