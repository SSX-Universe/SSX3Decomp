#include "common.h"
#include <stdlib.h>
#include <string.h>
#include "mutex.h"
#include "util/gamelinkalloc.h"

INCLUDE_ASM("_Unknown/func_002C2BD8", func_002C2BD8__FP21tUnknownGameLinkFuncs);
#ifdef SKIP_ASM
int func_002C28A0();
extern "C" void* func_002C2940(void* block, const char* name, int size, int temporary);
void* func_002C29D0(void (*entry)(void* arg), void* arg, int stackSize);
void func_002C2AA8(void** handle);
void func_002C2B08(int unknown);
MUTEX* func_002C2B28();
void func_002C2B68(MUTEX* mutex);
void func_002C2B98(MUTEX* mutex);
void func_002C2BB8(MUTEX* mutex);
// A C library function between atoi and _mbtowc_r (bsearch?).
extern "C" void* func_004187E8(const void* key, const void* base, size_t count, size_t size,
                               int (*compare)(const void* a, const void* b));

// The system functions the GAMELINK library is given: strings, threads, mutexes, memory and the timer. (The real
// name isn't known.)
struct tUnknownGameLinkFuncs {
    /* 0x00 */ int Unknown00;
    /* 0x04 */ size_t (*Strlen)(const char* string);
    /* 0x08 */ char* (*Strcpy)(char* dest, const char* source);
    /* 0x0C */ int (*Strcmp)(const char* a, const char* b);
    /* 0x10 */ int (*Atoi)(const char* string);
    /* 0x14 */ double (*Atof)(const char* string);
    /* 0x18 */ void (*Qsort)(void* base, size_t count, size_t size, int (*compare)(const void* a, const void* b));
    /* 0x1C */ void* (*Bsearch)(const void* key, const void* base, size_t count, size_t size,
                                int (*compare)(const void* a, const void* b));
    /* 0x20 */ void* (*CreateThread)(void (*entry)(void* arg), void* arg, int stackSize);
    /* 0x24 */ void (*DestroyThread)(void** handle);
    /* 0x28 */ void (*Yield)(int unknown);
    /* 0x2C */ MUTEX* (*CreateMutex)();
    /* 0x30 */ void (*DestroyMutex)(MUTEX* mutex);
    /* 0x34 */ void (*LockMutex)(MUTEX* mutex);
    /* 0x38 */ void (*UnlockMutex)(MUTEX* mutex);
    /* 0x3C */ void* (*Alloc)(const char* name, int size, int temporary);
    /* 0x40 */ void* (*Realloc)(void* block, const char* name, int size, int temporary);
    /* 0x44 */ bool (*Free)(void* block);
    /* 0x48 */ void* (*Memset)(void* dest, int value, size_t count);
    /* 0x4C */ void* (*Memcpy)(void* dest, const void* source, size_t count);
    /* 0x50 */ void* (*Memmove)(void* dest, const void* source, size_t count);
    /* 0x54 */ int (*Memcmp)(const void* a, const void* b, size_t count);
    /* 0x58 */ int (*GetTick)();
};

// Fills in the GAMELINK function table (unnamed; the "ISTR" table's filler is func_002C2E78).
void func_002C2BD8(tUnknownGameLinkFuncs* funcs)
{
    funcs->Alloc = func_002C28C0;
    funcs->Realloc = func_002C2940;
    funcs->Free = func_002C28F8;
    funcs->Memset = memset;
    funcs->Memmove = memmove;
    funcs->Memcmp = memcmp;
    funcs->Memcpy = memcpy;
    funcs->GetTick = func_002C28A0;
    funcs->Atof = atof;
    funcs->Atoi = atoi;
    funcs->Bsearch = func_004187E8;
    funcs->Qsort = qsort;
    funcs->Strcmp = strcmp;
    funcs->Strcpy = strcpy;
    funcs->Strlen = strlen;
    funcs->CreateThread = func_002C29D0;
    funcs->DestroyThread = func_002C2AA8;
    funcs->Yield = func_002C2B08;
    funcs->CreateMutex = func_002C2B28;
    funcs->DestroyMutex = func_002C2B68;
    funcs->LockMutex = func_002C2B98;
    funcs->UnlockMutex = func_002C2BB8;
}
#endif
