#ifndef STDLIB_H
#define STDLIB_H

// Minimal stand-in for the EE C library's <stdlib.h> (newlib), until the SDK headers are added.

#ifndef _SIZE_T
#define _SIZE_T
typedef unsigned int size_t;
#endif

#ifdef __cplusplus
extern "C" {
#endif

void qsort(void* base, size_t count, size_t size, int (*compare)(const void*, const void*));
long strtol(const char* str, char** end, int base);
int atoi(const char* str);
double atof(const char* str);

#ifdef __cplusplus
}
#endif

#endif /* STDLIB_H */
