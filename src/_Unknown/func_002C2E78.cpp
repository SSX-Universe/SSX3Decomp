#include "common.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

INCLUDE_ASM("_Unknown/func_002C2E78", func_002C2E78__FP17tUnknownIstrFuncs);
#ifdef SKIP_ASM
void* func_002C2D30(const char* name, int size, int temporary);
extern "C" void* func_002C2DB0(void* block, const char* name, int size, int temporary);
bool func_002C2D68(void* block);
void* func_002C2D88(void* dest, const void* source, int count);
int func_002C2E40(const unsigned short* string);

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

// Fills in the function table (unnamed; the "GAMELINK" table's filler is func_002C2BD8).
void func_002C2E78(tUnknownIstrFuncs* funcs)
{
    funcs->Alloc = func_002C2D30;
    funcs->Realloc = func_002C2DB0;
    funcs->Free = func_002C2D68;
    funcs->Memcpy = func_002C2D88;
    funcs->Memset = memset;
    funcs->Memmove = memmove;
    funcs->Memcmp = memcmp;
    funcs->Strcat = strcat;
    funcs->Strlen = strlen;
    funcs->UStrlen = func_002C2E40;
    funcs->Sprintf = sprintf;
    funcs->Strcpy = strcpy;
    funcs->Atoi = atoi;
}
#endif
