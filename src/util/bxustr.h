#ifndef UTIL_BXUSTR_H
#define UTIL_BXUSTR_H

#include "common.h"

// UTF-16 string helpers (util/bxustr.cpp in the PSP build). C++ overloads of the C library names.
int strlen(const unsigned short* s);
unsigned short* strcpy(unsigned short* d, const unsigned short* s);
unsigned short* strcpy(unsigned short* d, const char* s);
char* strcpy(char* d, const unsigned short* s);
void sprintf(unsigned short* s, const unsigned short* fmt, ...);
void sprintf(unsigned short* s, const char* fmt, ...);
void usprintf(unsigned short* s, const char* fmt, ...);
// Copies at most size units (unnamed; see docs/unnamed_symbols.md).
unsigned short* strncpy(unsigned short* dest, const unsigned short* src, int size);

// Appends src to dest (unnamed; see docs/unnamed_symbols.md).
unsigned short* strcat(unsigned short* d, const unsigned short* s); // PSP name

#endif /* UTIL_BXUSTR_H */
