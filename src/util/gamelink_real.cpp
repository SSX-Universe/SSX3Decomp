// util/gamelink_real.cpp (retail assert path d:/ssx/code/source/util/gamelink_real.cpp, used by gameLinkAlloc):
// the system functions handed to the GAMELINK library, and the istr* ones.
#include "common.h"
#include "realtimer.h"
#include "bx/memman.h"
#include "util/gamelinkalloc.h"
#include "realmem.h"
#include "thread.h"
#include "mutex.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#ifndef SKIP_ASM
// .sdata: the small literals and file data the asm functions reach by name (strings, words; the C++ bodies
// emit their own). Each object is at most 8 bytes, like everything GCC puts in .sdata.
char D_004A3898[] = "mutex";
#endif

INCLUDE_ASM("util/gamelink_real", gameLinkGetTick__Fv);
#ifdef SKIP_ASM
int gameLinkGetTick()
{
    return TIMER_gettick();
}
#endif

INCLUDE_ASM("util/gamelink_real", gameLinkAlloc__FPCcii);
#ifdef SKIP_ASM
// The allocator in GameLinkSetFuncs's function table. The caller's name isn't used.
void* gameLinkAlloc(const char* name, int size, int temporary)
{
    return new ("GAMELINK data", temporary ? 0x100 : 0, 0) char[size];
}
#endif

INCLUDE_ASM("util/gamelink_real", gameLinkFree__FPv);
#ifdef SKIP_ASM
bool gameLinkFree(void* block)
{
    return MEM_free(block) != 0;
}
#endif

INCLUDE_ASM("util/gamelink_real", gameLinkMemcpy__FPvPCvi);
#ifdef SKIP_ASM
void* gameLinkMemcpy(void* dest, const void* source, int count)
{
    MEM_copy(dest, source, count);
    return dest;
}
#endif

INCLUDE_ASM("util/gamelink_real", gameLinkRealloc__FPvPCcii);
#ifdef SKIP_ASM
// The GAMELINK realloc (unnamed): allocates for a null block, frees for size 0, else moves the block to the new
// size with the memory manager locked.
void* gameLinkRealloc(void* block, const char* name, int size, int temporary)
{
    if (!block) {
        return gameLinkAlloc(name, size, temporary);
    }
    if (!size) {
        gameLinkFree(block);
        return 0;
    }
    MUTEX_lock(&cMemMan::m_mutex);
    block = resizeBlock(block, size);
    MUTEX_unlock(&cMemMan::m_mutex);
    return block;
}
#endif

INCLUDE_ASM("util/gamelink_real", gameLinkCreateThread__FPFPv_vPvi);
#ifdef SKIP_ASM
// A thread of the GAMELINK function table with its stack (no source name). Size 0xC.
struct tGameLinkThread {
    /* 0x0 */ void* Stack;
    /* 0x4 */ THREAD Thread;
};

// Frees a thread and its stack (gameLinkDestroyThread without its first test; no source name).
static inline void destroyThread(tGameLinkThread* thread)
{
    if (thread) {
        if (thread->Stack) {
            gameLinkFree(thread->Stack);
        }
        gameLinkFree(thread);
    }
}

// Whether the stack was made (keeps the stack pointer in one register for both tests).
static inline int stackValid(void* stack)
{
    return stack != 0;
}

// The thread creator of the GAMELINK function table: allocates the thread and its stack and starts entry(arg) at
// priority 99. Returns 0 when it can't (unnamed; gameLinkDestroyThread frees what it returns).
tGameLinkThread* gameLinkCreateThread(void (*entry)(void* arg), void* arg, int stackSize)
{
    tGameLinkThread* thread = static_cast<tGameLinkThread*>(gameLinkAlloc(0, sizeof(tGameLinkThread), 0));
    thread->Stack = 0;
    thread->Stack = gameLinkAlloc("threadstack", stackSize, 0);
    if (thread->Stack) {
        if (!THREAD_createparam(&thread->Thread, entry, arg, thread->Stack, stackSize, 99)) {
            gameLinkFree(thread->Stack);
            thread->Stack = 0;
        }
    }
    if (stackValid(thread->Stack)) {
        return thread;
    }
    destroyThread(thread);
    return 0;
}
#endif

INCLUDE_ASM("util/gamelink_real", gameLinkDestroyThread__FPPv);
#ifdef SKIP_ASM
// Frees the block a handle holds, then the handle.
void gameLinkDestroyThread(void** handle)
{
    if (*handle) {
        gameLinkFree(*handle);
        *handle = 0;
    }
    if (handle) {
        if (*handle) {
            gameLinkFree(*handle);
        }
        gameLinkFree(handle);
    }
}
#endif

INCLUDE_ASM("util/gamelink_real", gameLinkYield__Fi);
#ifdef SKIP_ASM
void gameLinkYield(int unknown)
{
    THREAD_yield(unknown);
}
#endif

INCLUDE_ASM("util/gamelink_real", gameLinkCreateMutex__Fv);
#ifdef SKIP_ASM
// Allocates and creates a mutex.
MUTEX* gameLinkCreateMutex()
{
    MUTEX* mutex = static_cast<MUTEX*>(gameLinkAlloc("mutex", sizeof(MUTEX), 0));
    MUTEX_create(mutex);
    return mutex;
}
#endif

INCLUDE_ASM("util/gamelink_real", gameLinkDestroyMutex__FP5MUTEX);
#ifdef SKIP_ASM
void gameLinkDestroyMutex(MUTEX* mutex)
{
    MUTEX_destroy(mutex);
    gameLinkFree(mutex);
}
#endif

INCLUDE_ASM("util/gamelink_real", gameLinkLockMutex__FP5MUTEX);
#ifdef SKIP_ASM
void gameLinkLockMutex(MUTEX* mutex)
{
    MUTEX_lock(mutex);
}
#endif

INCLUDE_ASM("util/gamelink_real", gameLinkUnlockMutex__FP5MUTEX);
#ifdef SKIP_ASM
void gameLinkUnlockMutex(MUTEX* mutex)
{
    MUTEX_unlock(mutex);
}
#endif

INCLUDE_ASM("util/gamelink_real", GameLinkSetFuncs__FP14tGameLinkFuncs);
#ifdef SKIP_ASM
// The system functions the GAMELINK library is given: strings, threads, mutexes, memory and the timer. (The real
// name isn't known.)
struct tGameLinkFuncs {
    /* 0x00 */ int Unknown00;
    /* 0x04 */ size_t (*Strlen)(const char* string);
    /* 0x08 */ char* (*Strcpy)(char* dest, const char* source);
    /* 0x0C */ int (*Strcmp)(const char* a, const char* b);
    /* 0x10 */ int (*Atoi)(const char* string);
    /* 0x14 */ double (*Atof)(const char* string);
    /* 0x18 */ void (*Qsort)(void* base, size_t count, size_t size, int (*compare)(const void* a, const void* b));
    /* 0x1C */ void* (*Bsearch)(const void* key, const void* base, size_t count, size_t size,
                                int (*compare)(const void* a, const void* b));
    /* 0x20 */ tGameLinkThread* (*CreateThread)(void (*entry)(void* arg), void* arg, int stackSize);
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
void GameLinkSetFuncs(tGameLinkFuncs* funcs)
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

INCLUDE_ASM("util/gamelink_real", istrAlloc__FPCcii);
#ifdef SKIP_ASM
// A second copy of the allocator, for the "ISTR" function table (istrFillFuncs).
void* istrAlloc(const char* name, int size, int temporary)
{
    return new ("ISTR data", temporary ? 0x100 : 0, 0) char[size];
}
#endif

INCLUDE_ASM("util/gamelink_real", istrFree__FPv);
#ifdef SKIP_ASM
bool istrFree(void* block)
{
    return MEM_free(block) != 0;
}
#endif

INCLUDE_ASM("util/gamelink_real", istrMemcpy__FPvPCvi);
#ifdef SKIP_ASM
void* istrMemcpy(void* dest, const void* source, int count)
{
    MEM_copy(dest, source, count);
    return dest;
}
#endif

INCLUDE_ASM("util/gamelink_real", istrRealloc__FPvPCcii);
#ifdef SKIP_ASM
// The allocate and free functions of this function table (unnamed; gameLinkAlloc and gameLinkFree copies).
void* istrAlloc(const char* name, int size, int temporary);
bool istrFree(void* block);

// A realloc of a link function table (unnamed; a copy of gameLinkRealloc): allocates for a null block, frees for
// size 0, else moves the block with the memory manager locked.
void* istrRealloc(void* block, const char* name, int size, int temporary)
{
    if (!block) {
        return istrAlloc(name, size, temporary);
    }
    if (!size) {
        istrFree(block);
        return 0;
    }
    MUTEX_lock(&cMemMan::m_mutex);
    block = resizeBlock(block, size);
    MUTEX_unlock(&cMemMan::m_mutex);
    return block;
}
#endif

INCLUDE_ASM("util/gamelink_real", istrWideLength__FPCUs);
#ifdef SKIP_ASM
// The length of a 16-bit string.
int istrWideLength(const unsigned short* string)
{
    int length = 0;
    while (*string++) {
        length++;
    }
    return length;
}
#endif

INCLUDE_ASM("util/gamelink_real", istrFillFuncs__FP10tIstrFuncs);
#ifdef SKIP_ASM
// The memory and string functions an EA library is given ("ISTR data" allocations). (The real name isn't known.)
struct tIstrFuncs {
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
void istrFillFuncs(tIstrFuncs* funcs)
{
    funcs->Alloc = istrAlloc;
    funcs->Realloc = istrRealloc;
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
