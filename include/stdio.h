#ifndef STDIO_H
#define STDIO_H

#include "stdarg.h"

// Minimal stand-in for the EE C library's <stdio.h> (newlib), until the SDK headers are added.

#ifdef __cplusplus
extern "C" {
#endif

int printf(const char* format, ...); // newlib (0x4175C8: vfprintf to _impure_ptr->_stdout)
int sprintf(char* str, const char* format, ...);
int sscanf(const char* str, const char* format, ...);
int vsprintf(char* str, const char* format, va_list args);

#ifdef __cplusplus
}
#endif

#endif /* STDIO_H */
