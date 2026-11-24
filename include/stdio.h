#ifndef STDIO_H
#define STDIO_H

#include "stdarg.h"

// Minimal stand-in for the EE C library's <stdio.h> (newlib), until the SDK headers are added.

#ifdef __cplusplus
extern "C" {
#endif

int sprintf(char* str, const char* format, ...);
int sscanf(const char* str, const char* format, ...);
int vsprintf(char* str, const char* format, va_list args);

#ifdef __cplusplus
}
#endif

#endif /* STDIO_H */
