#include "common.h"
#include <stdlib.h>
#include <string.h>
#include "mutex.h"
#include "util/gamelinkalloc.h"

INCLUDE_ASM("_Unknown/func_002C2BD8", GameLinkSetFuncs__FP21tUnknownGameLinkFuncs);
#ifdef SKIP_ASM
int gameLinkGetTick();
extern "C" void* gameLinkRealloc(void* block, const char* name, int size, int temporary);
void* gameLinkCreateThread(void (*entry)(void* arg), void* arg, int stackSize);
void gameLinkDestroyThread(void** handle);
void gameLinkYield(int unknown);
MUTEX* gameLinkCreateMutex();
void gameLinkDestroyMutex(MUTEX* mutex);
void gameLinkLockMutex(MUTEX* mutex);
void gameLinkUnlockMutex(MUTEX* mutex);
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

// Fills in the GAMELINK function table (unnamed; the "ISTR" table's filler is istrFillFuncs).
void GameLinkSetFuncs(tUnknownGameLinkFuncs* funcs)
{
    funcs->Alloc = gameLinkAlloc;
    funcs->Realloc = gameLinkRealloc;
    funcs->Free = gameLinkFree;
    funcs->Memset = memset;
    funcs->Memmove = memmove;
    funcs->Memcmp = memcmp;
    funcs->Memcpy = memcpy;
    funcs->GetTick = gameLinkGetTick;
    funcs->Atof = atof;
    funcs->Atoi = atoi;
    funcs->Bsearch = func_004187E8;
    funcs->Qsort = qsort;
    funcs->Strcmp = strcmp;
    funcs->Strcpy = strcpy;
    funcs->Strlen = strlen;
    funcs->CreateThread = gameLinkCreateThread;
    funcs->DestroyThread = gameLinkDestroyThread;
    funcs->Yield = gameLinkYield;
    funcs->CreateMutex = gameLinkCreateMutex;
    funcs->DestroyMutex = gameLinkDestroyMutex;
    funcs->LockMutex = gameLinkLockMutex;
    funcs->UnlockMutex = gameLinkUnlockMutex;
}
#endif
