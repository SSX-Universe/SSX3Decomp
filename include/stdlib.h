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
// Converts value to digits digits, setting the decimal point position and sign (ecvt-shaped; unnamed libc).
char* func_00418D48(double value, int digits, int* point, int* sign);
// Between atoi and _mbtowc_r; util/gamelink_real hands it to GAMELINK as its bsearch (unnamed libc).
void* func_004187E8(const void* key, const void* base, size_t count, size_t size,
                   int (*compare)(const void* a, const void* b));

#ifdef __cplusplus
}
#endif

#endif /* STDLIB_H */
