#ifndef UTIL_BXUSTR_H
#define UTIL_BXUSTR_H

#include "common.h"

// UTF-16 string helpers (util/bxustr.cpp in the PSP build). C++ overloads of the C library names.
int strlen(const unsigned short* string);
unsigned short* strcpy(unsigned short* dest, const unsigned short* src);
unsigned short* strcpy(unsigned short* dest, const char* src);
char* strcpy(char* dest, const unsigned short* src);
void sprintf(unsigned short* dest, const unsigned short* format, ...);
void sprintf(unsigned short* dest, const char* format, ...);
void usprintf(unsigned short* dest, const char* format, ...);
// Copies at most size units (unnamed; see docs/unnamed_symbols.md).
unsigned short* strncpy(unsigned short* dest, const unsigned short* src, int size);

// Appends src to dest (unnamed; see docs/unnamed_symbols.md).
unsigned short* strcat(unsigned short* dest, const unsigned short* src); // descriptive name

#endif /* UTIL_BXUSTR_H */
