#include "common.h"
#include "eekernel.h"
#include "thread.h"

// The main thread's id: reserved[1] of the main thread's THREAD (the PSP build's static s_PspMainThread).
// Only this word is used here; July 17 checked, no name.
extern int D_00450DFC;

INCLUDE_ASM("realcore/system/ps2/threads", THREAD_yieldticks);

INCLUDE_ASM("realcore/system/ps2/threads", THREAD_yield);

INCLUDE_ASM("realcore/system/ps2/threads", THREAD_iscurrent);
#ifdef SKIP_ASM
int THREAD_iscurrent(THREAD* thread)
{
    int id;

    id = GetThreadId();
    if (thread == 0) {
        return id == D_00450DFC;
    }
    if (thread == (THREAD*)-1) {
        return 1;
    }
    return id == thread->reserved[1];
}
#endif
