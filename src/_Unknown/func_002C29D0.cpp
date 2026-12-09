#include "common.h"
#include "thread.h"
#include "util/gamelinkalloc.h"

INCLUDE_ASM("_Unknown/func_002C29D0", func_002C29D0__FPFPv_vPvi);
#ifdef SKIP_ASM
// A thread of the GAMELINK function table with its stack (no source name). Size 0xC.
struct tUnknownGameLinkThread {
    /* 0x0 */ void* Stack;
    /* 0x4 */ THREAD Thread;
};

// Frees a thread and its stack (func_002C2AA8 without its first test; no source name).
static inline void destroyThread(tUnknownGameLinkThread* thread)
{
    if (thread) {
        if (thread->Stack) {
            func_002C28F8(thread->Stack);
        }
        func_002C28F8(thread);
    }
}

// Whether the stack was made (keeps the stack pointer in one register for both tests).
static inline int stackValid(void* stack)
{
    return stack != 0;
}

// The thread creator of the GAMELINK function table: allocates the thread and its stack and starts entry(arg) at
// priority 99. Returns 0 when it can't (unnamed; func_002C2AA8 frees what it returns).
tUnknownGameLinkThread* func_002C29D0(void (*entry)(void* arg), void* arg, int stackSize)
{
    tUnknownGameLinkThread* thread = static_cast<tUnknownGameLinkThread*>(func_002C28C0(0, sizeof(tUnknownGameLinkThread), 0));
    thread->Stack = 0;
    thread->Stack = func_002C28C0("threadstack", stackSize, 0);
    if (thread->Stack) {
        if (!THREAD_createparam(&thread->Thread, entry, arg, thread->Stack, stackSize, 99)) {
            func_002C28F8(thread->Stack);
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
