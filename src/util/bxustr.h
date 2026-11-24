#ifndef UTIL_BXUSTR_H
#define UTIL_BXUSTR_H

#include "common.h"

// UTF-16 string helpers (util/bxustr.cpp in the PSP build). C++ overloads of the C library names.
unsigned short* strcpy(unsigned short* dest, const unsigned short* src);
unsigned short* strcpy(unsigned short* dest, const char* src);
char* strcpy(char* dest, const unsigned short* src);
int sprintf(unsigned short* dest, const unsigned short* format, ...);
int sprintf(unsigned short* dest, const char* format, ...);

#endif /* UTIL_BXUSTR_H */
