#ifndef USTR_H
#define USTR_H

#include <stdarg.h>

// Stand-in for EA's C wide-string library (USTR_*), until its real header is reconstructed.

#ifdef __cplusplus
extern "C" {
#endif

int USTR_length(const unsigned short* str);
void USTR_copy(unsigned short* dest, const unsigned short* src);
// Copies a wide string into a byte string.
void USTR_strcpyW(char* dest, const unsigned short* src);
int USTR_vsprintf(unsigned short* dest, const unsigned short* format, va_list args);

#ifdef __cplusplus
}
#endif

#endif /* USTR_H */
