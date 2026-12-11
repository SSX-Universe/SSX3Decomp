#include "common.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

INCLUDE_ASM("_Unknown/func_002C2E78", istrFillFuncs__FP17tUnknownIstrFuncs);
#ifdef SKIP_ASM
void* istrAlloc(const char* name, int size, int temporary);
extern "C" void* func_002C2DB0(void* block, const char* name, int size, int temporary);
bool istrFree(void* block);
void* istrMemcpy(void* dest, const void* source, int count);
int istrWideLength(const unsigned short* string);

// The memory and string functions an EA library is given ("ISTR data" allocations). (The real name isn't known.)
struct tUnknownIstrFuncs {
    /* 0x00 */ int Unknown00;
    /* 0x04 */ char* (*Strcat)(char* dest, const char* source);
    /* 0x08 */ size_t (*Strlen)(const char* string);
    /* 0x0C */ int (*UStrlen)(const unsigned short* string);
    /* 0x10 */ int (*Sprintf)(char* dest, const char* format, ...);
    /* 0x14 */ char* (*Strcpy)(char* dest, const char* source);
    /* 0x18 */ int (*Atoi)(const char* string);
    /* 0x1C */ void* (*Alloc)(const char* name, int size, int temporary);
    /* 0x20 */ void* (*Realloc)(void* block, const char* name, int size, int temporary);
    /* 0x24 */ bool (*Free)(void* block);
    /* 0x28 */ void* (*Memset)(void* dest, int value, size_t count);
    /* 0x2C */ void* (*Memcpy)(void* dest, const void* source, int count);
    /* 0x30 */ void* (*Memmove)(void* dest, const void* source, size_t count);
    /* 0x34 */ int (*Memcmp)(const void* a, const void* b, size_t count);
};

// Fills in the function table (unnamed; the "GAMELINK" table's filler is GameLinkSetFuncs).
void istrFillFuncs(tUnknownIstrFuncs* funcs)
{
    funcs->Alloc = istrAlloc;
    funcs->Realloc = func_002C2DB0;
    funcs->Free = istrFree;
    funcs->Memcpy = istrMemcpy;
    funcs->Memset = memset;
    funcs->Memmove = memmove;
    funcs->Memcmp = memcmp;
    funcs->Strcat = strcat;
    funcs->Strlen = strlen;
    funcs->UStrlen = istrWideLength;
    funcs->Sprintf = sprintf;
    funcs->Strcpy = strcpy;
    funcs->Atoi = atoi;
}
#endif
